# RecNet-1995

Complete reconstruction of **RecNet 1.2**, the software written in 1995 for the graduation
thesis "Analisi di immagini in linea per riconoscimento e presa di componenti meccanici
con presentazione casuale" (in-line image analysis for recognition and grasping of
randomly presented mechanical parts; supervisor prof. F. Angrilli, co-advisor
ing. R. Da Forno, University of Padua, academic year 1994-1995).

RecNet recognized mechanical parts (L bracket, T bracket, flange) presented at arbitrary
position and rotation, extracting Hu moment invariants from binarized images and
classifying them with a feed-forward neural network trained by back-propagation,
then computing the grip points for a 3-finger, 120-degree gripper.

## Repository contents

```
porting-python/            Python/NumPy porting of the engine (faithful to the 1995 C++)
    recnet.py              Engine: shapes, Hu, TNet 6-8-3, training, demo
    experiments.py         Experiments A (phi5 bug) and B (srand bug)
cpp/Recnet-1.20-fix/       Original 1.20 C++ project with 6 fixes marked
                           [fix 2026-12-08] + rebuilt ICO icons and BMP + FIXES.md
```

## Python porting

Requirement: Python 3 with NumPy.

```bash
cd porting-python
python3 recnet.py        # training + demo of the L bracket rotated by 17 degrees
python3 experiments.py   # experiments on the two historical bugs
```

The porting is faithful to the 1995 implementation: the principal-axis formula of the
thesis, Nguyen-Widrow initialization, momentum with (1-mc) scaling as in Rec_bkpx.cpp,
training with weight revert and clamping, radial scanning for the grip points.
It reproduces the 1995 session results: convergence to the goal (MME, mean squared error
per output, <= 0.01) in 99 epochs with 100% accuracy on the 36-item pattern set
(3 classes x 12 rotations).

### Experiment A: the Hu phi5 bug

In `CalculateMoments` (rec_math.cpp) the 1995 phi5 formula contained a transcription
error: `pow(3*x,2)` produced 9x^2 instead of 3x^2, with the subtraction of y^2 outside
the product. Experimental result: the network with the bug converges in 100 epochs
versus 99 for the correct formula, with 100% accuracy in both cases. The bug did not
compromise recognition: the same deterministic formula was applied at both training and
recognition time, so the value remained a discriminant feature. The only cost was a
number that was not Hu's canonical phi5 (1962).

### Experiment B: the srand reseed in the retry loop

`NewWeightBias` called `srand(time(NULL))` at every initialization attempt: attempts
within the same second started from the same weights. Experimental result: with the bug,
the initial error (SSE) over 10 attempts was the constant 55.67; 250 attempts (MaxTry of
recnet.ini) were worth anywhere from 1 (instantaneous attempts, ~37 microseconds
measured in 2026) to 126 distinct initializations (0.5 s per attempt), with estimates
of 3-25 on the 1995 486. Part of the convergence-time variance the thesis attributed to
the Nguyen-Widrow initial conditions was in fact an artifact of the reseed, not of the
method.

## Corrected C++ project

`cpp/Recnet-1.20-fix/` contains the original sources with 6 fixes documented one by
one in [FIXES.md](cpp/Recnet-1.20-fix/FIXES.md): the Hu phi5, the srand reseed, the
wrong slot in SaveTempSet for 3-layer networks, x>hei instead of x>wid in RectSurround,
the uninitialized tkangle copy in the VY branch of LoadSet, and the duplicated ID pairs
in resource.h clarified (in different dialogs, no conflict at runtime).

The seven 32x32, 16-color ICO icons and STATCALC.BMP (48x24, error plot) are rebuilt
deterministically by the `resources.py` script in the C++ project folder (the binary
files are not included in the repository):

```bash
cd cpp/Recnet-1.20-fix
python3 resources.py   # regenerates the 7 ICOs and STATCALC.BMP and verifies their structure
```

## Credits

Original software, thesis and porting: Vincenzo Cusolito (Engineering Studies, 1995).
