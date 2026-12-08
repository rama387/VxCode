# -*- coding: utf-8 -*-
"""
RecNet 1995 - Porting Python del motore
======================================

Porting fedele del motore di RecNet 1.2 ("Recognition Network"), il software
della tesi di laurea "Analisi di immagini in linea per riconoscimento e
presa di componenti meccanici con presentazione casuale" (Vincenzo
Cusolito, Padova, A.A. 1994-1995).

Cosa e' portato:
  * sagome binarie 64x64 di componenti piane e rotazione a vicino piu'
    prossimo (il corrispettivo di GeomOpArray senza la diffusione
    anti-sforatura);
  * momenti centrali e sette invarianti di Hu (CalculateMoments in rec_math.cpp),
    in entrambe le versioni: la phi5 corretta e quella del 1995 (con il bug);
  * l'angolo dell'asse principale con la formula della tesi
    (atan2(mu21+mu03, mu30+mu12), scelta deliberata per rompere la simmetria
    di basso ordine sulle figure speculari) e la formula standard;
  * la rete 6-8-3 di Rec_bkpx: strato nascosto tansig, uscita lineare,
    inizializzazione Nguyen-Widrow, backpropagation con momento in cui il
    passo e' scalato di (1-mc) come nell'originale (learnbpm: lr effettivo
    5e-4 con momento 0.95), tasso di apprendimento adattivo x1.05/x0.7 con
    azzeramento del momento sul peggioramento (regola del "10x" del 1995);
  * la scansione radiale dei punti di presa (TransCatchPoints) e la
    conversione pixel-millimetri.

Differenze dichiarate rispetto al 1995:
  * phi5 di Hu e' corretta (il bug di trascrizione del 1995, che calcolava
    pow(3*x,2)=9x^2 e sottraeva y^2 fuori dal prodotto, e' riproducibile
    con bug_phi5=True);
  * gli ingressi della rete sono standardizzati (z-score sul pattern set):
    nel 1995 gli invarianti entravano scalati com'erano;
  * il ciclo di addestramento ripristina i pesi sul peggioramento:
    il 1995 si limitava ad abbassare il tasso, senza ripristino.

Solo dipendenza: numpy.
"""

import math
import numpy as np

N = 64                 # lato dell'immagine (l'originale: 256, ARRSIDE)
CY = (N - 1) / 2.0

CLASSES = ["Staffa L", "Flangia", "Piatto"]

# parametri del recnet.ini del 1995
LR, MC = 0.01, 0.95
ERR_GOAL_MME = 0.01     # obiettivo: errore quadratico medio per uscita
HIDDEN = 8


# --------------------------------------------------------------------------
# Silhouettes e rotazione
# --------------------------------------------------------------------------

def shape_L():
    """La staffa ad L."""
    a = np.zeros((N, N), dtype=np.int8)
    a[14:50, 24:34] = 1
    a[40:50, 24:50] = 1
    return a


def shape_flange():
    """La flangia: disco con foro centrale."""
    a = np.zeros((N, N), dtype=np.int8)
    yy, xx = np.mgrid[0:N, 0:N]
    r2 = (xx - CY) ** 2 + (yy - CY) ** 2
    a[(r2 <= 20 ** 2) & (r2 >= 7 ** 2)] = 1
    return a


def shape_plate():
    """Il piatto rettangolare."""
    a = np.zeros((N, N), dtype=np.int8)
    a[22:42, 18:46] = 1
    return a


MAKERS = [shape_L, shape_flange, shape_plate]


def rotate(img, deg):
    """Rotazione a vicino piu' prossimo attorno al centro."""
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
# Momenti e invarianti di Hu (rec_math.cpp, CalculateMoments)
# --------------------------------------------------------------------------

def hu_invariants(img, bug_phi5=False):
    """Ritorna (feat[6], phi[7], momenti dict, (cx,cy), (teta_tesi, teta_std)).

    Convenzione cartesiana: y cresce verso l'alto (come nel port Excel).
    feat = [phi1..phi6]: i sei invarianti che nel 1995 entravano nel primo
    strato (BACKSTRUCTBOX: "Neuroni del primo strato (1..6)"; phi7 serviva
    solo al test di specularita', PrepComp ne usava il segno).
    bug_phi5=True riproduce la formula del 1995.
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
        # il bug del 1995: pow(3*x,2)=9x^2 e -y^2 fuori dal prodotto
        phi[5] = A + B * (3 * X) ** 2 - Y ** 2
    else:
        phi[5] = A + B * (3 * X ** 2 - Y ** 2)
    phi[6] = (h20 - h02) * ((h30 + h12) ** 2 - (h21 + h03) ** 2) \
        - 4 * h11 * (h30 + h12) * (h21 + h03)
    phi[7] = (3 * h21 - h03) * (h30 + h12) * ((h30 + h12) ** 2 - 3 * (h21 + h03) ** 2) \
        - (h30 - 3 * h12) * (h21 + h03) * (3 * (h30 + h12) ** 2 - (h21 + h03) ** 2)

    teta_tesi = math.degrees(math.atan2(h21 + h03, h30 + h12))
    teta_std = 0.5 * math.degrees(math.atan2(2 * h11, h20 - h02))
    feats = [phi[1], phi[2], phi[3], phi[4], phi[5], phi[6]]
    return feats, phi, mu, (cx, cy), (teta_tesi, teta_std)


def mirrored(img):
    """True se la figura e' speculare (segno di phi7, come PrepComp)."""
    _, phi, _, _, _ = hu_invariants(img)
    return phi[7] < 0


# --------------------------------------------------------------------------
# La rete (Rec_bkpx.cpp): 6 -> 8 -> 3, tansig + lineare
# --------------------------------------------------------------------------

def tansig(v):
    v = np.clip(v, -50, 50)
    return 2.0 / (1.0 + np.exp(-2 * v)) - 1.0


class TNet:
    """Rete fedele a Rec_bkpx: learnbpm con passo scalato (1-mc),
    Nguyen-Widrow sullo strato sigmoide, uscita lineare."""

    def __init__(self, n_in=6, n_hid=HIDDEN, n_out=3, seed=1):
        rng = np.random.default_rng(seed)
        self.W1 = rng.uniform(-0.5, 0.5, (n_hid, n_in))
        self.b1 = rng.uniform(-0.5, 0.5, (n_hid, 1))
        beta = 0.7 * n_hid ** (1.0 / n_in)          # Nguyen-Widrow
        norms = np.linalg.norm(self.W1, axis=1, keepdims=True)
        norms[norms == 0] = 1.0
        self.W1 = beta * self.W1 / norms
        self.b1 = beta * np.sign(self.b1) / np.sqrt(n_in)
        self.W2 = rng.uniform(-0.5, 0.5, (n_out, n_hid))   # lineare: 0.5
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
        """Backpropagation con momento (1-mc)*lr*grad + mc*delta_prev e lr adattivo.
        Ritorna (curve, epoche_alla_meta, mme_finale, accuratezza)."""
        n, q = X.shape[0], Y.shape[1]
        goal_sse = goal_mme * n * q
        dW1 = np.zeros_like(self.W1); db1 = np.zeros_like(self.b1)
        dW2 = np.zeros_like(self.W2); db2 = np.zeros_like(self.b2)
        lrmin, lrmax = 1e-5, 10.0
        prev = self.sse(X, Y)
        err_max = prev * 10                 # la regola del "10x" del 1995
        curve = [(0, prev / (n * q))]
        epochs_to_goal = None
        for ep in range(1, max_epoch + 1):
            A1, A2 = self.forward(X)
            E = Y.T - A2                    # target - uscita
            D2 = E
            D1 = (1 - A1 ** 2) * (self.W2.T @ D2)
            dW1n = (1 - mc) * lr * (D1 @ X) / n + mc * dW1
            db1n = (1 - mc) * lr * (D1 @ np.ones((n, 1))) / n + mc * db1
            dW2n = (1 - mc) * lr * (D2 @ A1.T) / n + mc * dW2
            db2n = (1 - mc) * lr * (D2 @ np.ones((n, 1))) / n + mc * db2
            W1n, b1n = self.W1 + dW1n, self.b1 + db1n
            W2n, b2n = self.W2 + dW2n, self.b2 + db2n
            # sse con i pesi candidati
            A1n = tansig(W1n @ X.T + b1n)
            A2n = W2n @ A1n + b2n
            new = float(np.sum((A2n - Y.T) ** 2))
            if new > prev or new > err_max:
                lr = max(lrmin, lr * 0.7)          # abbassa il tasso
                dW1 = np.zeros_like(self.W1); db1 = np.zeros_like(self.b1)
                dW2 = np.zeros_like(self.W2); db2 = np.zeros_like(self.b2)
                new = prev                          # e ripristina i pesi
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
        """z: ingressi standardizzati (6,) -> (indice_classe, uscite)."""
        _, A2 = self.forward(z.reshape(1, -1))
        out = A2.flatten()
        return int(np.argmax(out)), out


# --------------------------------------------------------------------------
# Pattern set (il .PST del 1995)
# --------------------------------------------------------------------------

def build_pattern_set(bug_phi5=False, angles=None):
    """3 classi x 12 rotazioni: ritorna (X (n,6), Y (n,3), meta)."""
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
# Punti di presa (TransCatchPoints + PixelToMetric)
# --------------------------------------------------------------------------

def ray_reach(img, cx, cy, deg):
    """Distanza dal baricentro all'ultimo pixel del pezzo lungo il raggio."""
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
    """Le prese a 'fingers' dita disposte a 'finger_angle' gradi
    (l'EndEffector del recnet.ini: 3 dita, 120 gradi)."""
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
    print("RecNet 1995 - porting Python del motore")
    print("Pattern set: 3 classi x 12 rotazioni (0..330 gradi)\n")

    X, Y, meta = build_pattern_set(bug_phi5=False)
    Xz, mean, std = standardize(X)

    net = TNet(seed=11)
    curve, ep_goal, mme, acc = net.train(Xz, Y)
    print("Addestramento: epoche all'obiettivo (MME <= %.2f): %s | MME finale %.6f | accuratezza %.0f%%"
          % (ERR_GOAL_MME, ep_goal, mme, acc * 100))

    demo = rotate(shape_L(), 17)          # staffa a 17 gradi: generalizza
    feats, phi, mu, (cx, cy), (teta, teta_std) = hu_invariants(demo)
    z = (np.array(feats) - mean) / std
    ci, out = net.classify(z)
    print("\nDemo: staffa L ruotata di 17 gradi")
    print("  classe riconosciuta: %s (uscite: %s)" % (CLASSES[ci], np.round(out, 3)))
    print("  specchiata: %s (segno di phi7)" % ("si" if mirrored(demo) else "no"))
    print("  asse principale (formula tesi): %.1f gradi | standard: %.1f" % (teta, teta_std))

    pts = grip_points(demo, teta, cx, cy)
    print("\nPunti di presa (3 dita a 120 gradi, scala 0.5 mm/px):")
    for p in pts:
        print("  dito %d: direzione %.1f gradi, raggio %d px, "
              "(%.1f, %.1f) px -> (%.1f, %.1f) mm"
              % (p["k"], p["dir"], p["reach"], p["x_px"], p["y_px"],
                 p["x_mm"], p["y_mm"]))
