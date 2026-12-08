# -*- coding: utf-8 -*-
"""
RecNet 1995 - Python porting of the engine
==========================================

Faithful porting of the RecNet 1.2 ("Recognition Network") engine, the software
of the graduation thesis "Analisi di immagini in linea per riconoscimento e
presa di componenti meccanici con presentazione casuale" (Vincenzo Cusolito,
Padua, academic year 1994-1995).

What is ported:
  * 64x64 binary silhouettes of planar parts and nearest-neighbour rotation
    (the counterpart of GeomOpArray without the anti-clipping spread);
  * central moments and Hu's seven invariants (CalculateMoments in
    rec_math.cpp), in both versions: the correct phi5 and the 1995 one
    (with the bug);
  * the principal-axis angle with the thesis formula
    (atan2(mu21+mu03, mu30+mu12), a deliberate choice to break the
    low-order symmetry on mirrored figures) and the standard formula;
  * the 6-8-3 network of Rec_bkpx: tansig hidden layer, linear output,
    Nguyen-Widrow initialization, back-propagation with momentum in which
    the step is scaled by (1-mc) as in the original (learnbpm: effective
    lr 5e-4 with momentum 0.95), adaptive learning rate x1.05/x0.7 with
    momentum reset on worsening (the 1995 "10x" rule);
  * the radial scanning of the grip points (TransCatchPoints) and the
    pixel-to-millimetre conversion.

Declared differences from 1995:
  * Hu's phi5 is correct (the 1995 transcription bug, which computed
    pow(3*x,2)=9x^2 and subtracted y^2 outside the product, is reproducible
    with bug_phi5=True);
  * the network inputs are standardized (z-score over the pattern set):
    in 1995 the invariants entered scaled as they were;
  * the training loop restores the weights on worsening: 1995 only
    lowered the rate, without restoring.

Only dependency: numpy.
"""

import math
import numpy as np

N = 64                 # image side (the original: 256, ARRSIDE)
CY = (N - 1) / 2.0

CLASSES = ["L bracket", "Flange", "Plate"]

# parameters from the 1995 recnet.ini
LR, MC = 0.01, 0.95
ERR_GOAL_MME = 0.01     # goal: mean squared error per output
HIDDEN = 8


# --------------------------------------------------------------------------
# Silhouettes and rotation
# --------------------------------------------------------------------------

def shape_L():
    """The L bracket."""
    a = np.zeros((N, N), dtype=np.int8)
    a[14:50, 24:34] = 1
    a[40:50, 24:50] = 1
    return a


def shape_flange():
    """The flange: disc with a central hole."""
    a = np.zeros((N, N), dtype=np.int8)
    yy, xx = np.mgrid[0:N, 0:N]
    r2 = (xx - CY) ** 2 + (yy - CY) ** 2
    a[(r2 <= 20 ** 2) & (r2 >= 7 ** 2)] = 1
    return a


def shape_plate():
    """The rectangular plate."""
    a = np.zeros((N, N), dtype=np.int8)
    a[22:42, 18:46] = 1
    return a


MAKERS = [shape_L, shape_flange, shape_plate]


def rotate(img, deg):
    """Nearest-neighbour rotation around the centre."""
    t = math.radians(deg)
    ct, st = math.cos(t), math.sin(t)
    out = np.zeros_like(img)
    for y in range(N):
        for x in range(N):
            dx, dy = x - CY, y - CY
            sx = int(round(CY + dx * ct + dy * st))
            sy = int(round(CY - dx * st + dy * ct))
            if 0 <= sx < N and 0 <= sy < N:
                out[y, x] = img[sy, sx]
    return out


# --------------------------------------------------------------------------
# Moments and Hu invariants (rec_math.cpp, CalculateMoments)
# --------------------------------------------------------------------------

def hu_invariants(img, bug_phi5=False):
    """Returns (feat[6], phi[7], moments dict, (cx,cy), (theta_thesis, theta_std)).

    Cartesian convention: y grows upwards (as in the Excel porting).
    feat = [phi1..phi6]: the six invariants that in 1995 fed the first layer
    (BACKSTRUCTBOX: "Neuroni del primo strato (1..6)"; phi7 was only used for
    the mirror test, PrepComp used its sign).
    bug_phi5=True reproduces the 1995 formula.
    """
    ys, xs = np.nonzero(img)
    y = (N - 1) - ys.astype(float)
    x = xs.astype(float)
    m00 = float(len(x))
    cx, cy = x.mean(), y.mean()
    dx, dy = x - cx, y - cy

    mu = {(0, 0): m00}
    for (p, q) in [(2, 0), (0, 2), (1, 1), (3, 0), (2, 1), (1, 2), (0, 3)]:
        mu[(p, q)] = float(np.sum(dx ** p * dy ** q))

    e = {}
    for (p, q) in [(2, 0), (0, 2), (1, 1), (3, 0), (2, 1), (1, 2), (0, 3)]:
        e[(p, q)] = mu[(p, q)] / (m00 ** (1.0 + (p + q) / 2.0))

    h30, h03, h12, h21 = e[(3, 0)], e[(0, 3)], e[(1, 2)], e[(2, 1)]
    h20, h02, h11 = e[(2, 0)], e[(0, 2)], e[(1, 1)]

    phi = {}
    phi[1] = h20 + h02
    phi[2] = (h20 - h02) ** 2 + 4 * h11 ** 2
    phi[3] = (h30 - 3 * h12) ** 2 + (3 * h21 - h03) ** 2
    phi[4] = (h30 + h12) ** 2 + (h21 + h03) ** 2
    A = (h30 - 3 * h12) * (h30 + h12) * ((h30 + h12) ** 2 - 3 * (h21 + h03) ** 2)
    B = (3 * h21 - h03) * (h21 + h03)
    X, Y = (h30 + h12), (h21 + h03)
    if bug_phi5:
        # the 1995 bug: pow(3*x,2)=9x^2 and -y^2 outside the product
        phi[5] = A + B * (3 * X) ** 2 - Y ** 2
    else:
        phi[5] = A + B * (3 * X ** 2 - Y ** 2)
    phi[6] = (h20 - h02) * ((h30 + h12) ** 2 - (h21 + h03) ** 2) \
        - 4 * h11 * (h30 + h12) * (h21 + h03)
    phi[7] = (3 * h21 - h03) * (h30 + h12) * ((h30 + h12) ** 2 - 3 * (h21 + h03) ** 2) \
        - (h30 - 3 * h12) * (h21 + h03) * (3 * (h30 + h12) ** 2 - (h21 + h03) ** 2)

    theta_thesis = math.degrees(math.atan2(h21 + h03, h30 + h12))
    theta_std = 0.5 * math.degrees(math.atan2(2 * h11, h20 - h02))
    feats = [phi[1], phi[2], phi[3], phi[4], phi[5], phi[6]]
    return feats, phi, mu, (cx, cy), (theta_thesis, theta_std)


def mirrored(img):
    """True if the figure is mirrored (sign of phi7, like PrepComp)."""
    _, phi, _, _, _ = hu_invariants(img)
    return phi[7] < 0


# --------------------------------------------------------------------------
# The network (Rec_bkpx.cpp): 6 -> 8 -> 3, tansig + linear
# --------------------------------------------------------------------------

def tansig(v):
    v = np.clip(v, -50, 50)
    return 2.0 / (1.0 + np.exp(-2 * v)) - 1.0


class TNet:
    """Network faithful to Rec_bkpx: learnbpm with (1-mc)-scaled step,
    Nguyen-Widrow on the sigmoid layer, linear output."""

    def __init__(self, n_in=6, n_hid=HIDDEN, n_out=3, seed=1):
        rng = np.random.default_rng(seed)
        self.W1 = rng.uniform(-0.5, 0.5, (n_hid, n_in))
        self.b1 = rng.uniform(-0.5, 0.5, (n_hid, 1))
        beta = 0.7 * n_hid ** (1.0 / n_in)          # Nguyen-Widrow
        norms = np.linalg.norm(self.W1, axis=1, keepdims=True)
        norms[norms == 0] = 1.0
        self.W1 = beta * self.W1 / norms
        self.b1 = beta * np.sign(self.b1) / np.sqrt(n_in)
        self.W2 = rng.uniform(-0.5, 0.5, (n_out, n_hid))   # linear: 0.5
        self.b2 = rng.uniform(-0.5, 0.5, (n_out, 1))

    def forward(self, X):
        """X: (n, n_in) -> (A1 (n_hid, n), A2 (n_out, n))."""
        A1 = tansig(self.W1 @ X.T + self.b1)
        A2 = self.W2 @ A1 + self.b2
        return A1, A2

    def sse(self, X, Y):
        _, A2 = self.forward(X)
        return float(np.sum((A2 - Y.T) ** 2))

    def train(self, X, Y, lr=LR, mc=MC, goal_mme=ERR_GOAL_MME,
              max_epoch=50000, seed_label=""):
        """Back-propagation with momentum (1-mc)*lr*grad + mc*delta_prev and adaptive lr.
        Returns (curve, epochs_to_goal, final_mme, accuracy)."""
        n, q = X.shape[0], Y.shape[1]
        goal_sse = goal_mme * n * q
        dW1 = np.zeros_like(self.W1); db1 = np.zeros_like(self.b1)
        dW2 = np.zeros_like(self.W2); db2 = np.zeros_like(self.b2)
        lrmin, lrmax = 1e-5, 10.0
        prev = self.sse(X, Y)
        err_max = prev * 10                 # the 1995 "10x" rule
        curve = [(0, prev / (n * q))]
        epochs_to_goal = None
        for ep in range(1, max_epoch + 1):
            A1, A2 = self.forward(X)
            E = Y.T - A2                    # target - output
            D2 = E
            D1 = (1 - A1 ** 2) * (self.W2.T @ D2)
            dW1n = (1 - mc) * lr * (D1 @ X) / n + mc * dW1
            db1n = (1 - mc) * lr * (D1 @ np.ones((n, 1))) / n + mc * db1
            dW2n = (1 - mc) * lr * (D2 @ A1.T) / n + mc * dW2
            db2n = (1 - mc) * lr * (D2 @ np.ones((n, 1))) / n + mc * db2
            W1n, b1n = self.W1 + dW1n, self.b1 + db1n
            W2n, b2n = self.W2 + dW2n, self.b2 + db2n
            # sse with the candidate weights
            A1n = tansig(W1n @ X.T + b1n)
            A2n = W2n @ A1n + b2n
            new = float(np.sum((A2n - Y.T) ** 2))
            if new > prev or new > err_max:
                lr = max(lrmin, lr * 0.7)          # lower the rate
                dW1 = np.zeros_like(self.W1); db1 = np.zeros_like(self.b1)
                dW2 = np.zeros_like(self.W2); db2 = np.zeros_like(self.b2)
                new = prev                          # and restore the weights
            else:
                lr = min(lrmax, lr * 1.05)
                self.W1, self.b1, self.W2, self.b2 = W1n, b1n, W2n, b2n
                dW1, db1, dW2, db2 = dW1n, db1n, dW2n, db2n
                prev = new
            if ep % 5 == 0:
                curve.append((ep, prev / (n * q)))
            if prev <= goal_sse:
                epochs_to_goal = ep
                curve.append((ep, prev / (n * q)))
                break
        A2 = self.forward(X)[1]
        acc = float(np.mean(A2.argmax(axis=0) == np.argmax(Y, axis=1)))
        return curve, epochs_to_goal, prev / (n * q), acc

    def classify(self, z):
        """z: standardized inputs (6,) -> (class_index, outputs)."""
        _, A2 = self.forward(z.reshape(1, -1))
        out = A2.flatten()
        return int(np.argmax(out)), out


# --------------------------------------------------------------------------
# Pattern set (the 1995 .PST)
# --------------------------------------------------------------------------

def build_pattern_set(bug_phi5=False, angles=None):
    """3 classes x 12 rotations: returns (X (n,6), Y (n,3), meta)."""
    angles = angles if angles is not None else list(range(0, 360, 30))
    feats, targets, meta = [], [], []
    for ci, mk in enumerate(MAKERS):
        base = mk()
        for a in angles:
            img = rotate(base, a)
            f, _, _, c, t = hu_invariants(img, bug_phi5=bug_phi5)
            feats.append(f)
            targets.append(ci)
            meta.append((ci, a, img))
    X = np.array(feats, dtype=float)
    Y = np.zeros((len(feats), 3))
    for i, ci in enumerate(targets):
        Y[i, ci] = 1.0
    return X, Y, meta


def standardize(X):
    mean, std = X.mean(axis=0), X.std(axis=0)
    return (X - mean) / std, mean, std


# --------------------------------------------------------------------------
# Grip points (TransCatchPoints + PixelToMetric)
# --------------------------------------------------------------------------

def ray_reach(img, cx, cy, deg):
    """Distance from the centroid to the last part pixel along the ray."""
    a = math.radians(deg)
    ct, st = math.cos(a), math.sin(a)
    for t in range(1, 64):
        ix = int(round(cx + t * ct))
        iy = int(round(cy + t * st))
        if not (0 <= ix < N and 0 <= iy < N):
            return t - 1
        if img[N - 1 - iy, ix] == 0:
            return t - 1
    return 63


def grip_points(img, teta, cx, cy, fingers=3, finger_angle=120.0,
                xorg=0.0, yorg=0.0, scale=0.5):
    """The grips of a 'fingers'-finger hand spaced 'finger_angle' degrees apart
    (the EndEffector of recnet.ini: 3 fingers, 120 degrees)."""
    pts = []
    for k in range(fingers):
        d = teta + k * finger_angle
        r = ray_reach(img, cx, cy, d)
        px = cx + r * math.cos(math.radians(d))
        py = cy + r * math.sin(math.radians(d))
        pts.append({"k": k + 1, "dir": d, "reach": r,
                    "x_px": px, "y_px": py,
                    "x_mm": xorg + px * scale, "y_mm": yorg + py * scale})
    return pts


# --------------------------------------------------------------------------
# Demo
# --------------------------------------------------------------------------

if __name__ == "__main__":
    print("RecNet 1995 - Python porting of the engine")
    print("Pattern set: 3 classes x 12 rotations (0..330 degrees)\n")

    X, Y, meta = build_pattern_set(bug_phi5=False)
    Xz, mean, std = standardize(X)

    net = TNet(seed=11)
    curve, ep_goal, mme, acc = net.train(Xz, Y)
    print("Training: epochs to goal (MME <= %.2f): %s | final MME %.6f | accuracy %.0f%%"
          % (ERR_GOAL_MME, ep_goal, mme, acc * 100))

    demo = rotate(shape_L(), 17)          # L bracket at 17 degrees: generalizes
    feats, phi, mu, (cx, cy), (teta, teta_std) = hu_invariants(demo)
    z = (np.array(feats) - mean) / std
    ci, out = net.classify(z)
    print("\nDemo: L bracket rotated by 17 degrees")
    print("  recognized class: %s (outputs: %s)" % (CLASSES[ci], np.round(out, 3)))
    print("  mirrored: %s (sign of phi7)" % ("yes" if mirrored(demo) else "no"))
    print("  principal axis (thesis formula): %.1f degrees | standard: %.1f" % (teta, teta_std))

    pts = grip_points(demo, teta, cx, cy)
    print("\nGrip points (3 fingers at 120 degrees, 0.5 mm/px scale):")
    for p in pts:
        print("  finger %d: direction %.1f degrees, reach %d px, "
              "(%.1f, %.1f) px -> (%.1f, %.1f) mm"
              % (p["k"], p["dir"], p["reach"], p["x_px"], p["y_px"],
                 p["x_mm"], p["y_mm"]))
