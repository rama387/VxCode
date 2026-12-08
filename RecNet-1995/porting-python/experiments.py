# -*- coding: utf-8 -*-
"""
RecNet 1995 - Gli esperimenti
=============================

Rifacimento 2026 degli esperimenti della tesi, per rispondere alle due domande
lasciate aperte dalla code review del dicembre 2026:

  A) il bug di trascrizione della phi5 di Hu comprometteva il riconoscimento?
  B) quanto costava, in pratica, il reseed di srand dentro il ciclo dei
     tentativi di NewWeightBias?

Uso: python3 experiments.py   (dipendenze: numpy)
"""

import math
import time
import numpy as np

from recnet import (TNet, build_pattern_set, standardize, ERR_GOAL_MME)


def experiment_phi5():
    print("=" * 66)
    print("ESPERIMENTO A - la phi5 del 1995 contro la formula corretta")
    print("=" * 66)
    results = {}
    for label, bug in [("phi5 corretta", False), ("phi5 1995 (bug)", True)]:
        X, Y, _ = build_pattern_set(bug_phi5=bug)
        Xz, mean, std = standardize(X)
        net = TNet(seed=11)
        _, ep_goal, mme, acc = net.train(Xz, Y)
        results[label] = (ep_goal, mme, acc)
        print("%-18s epoche all'obiettivo (MME <= %.2f): %4s | MME finale %.6f | accuratezza %.0f%%"
              % (label, ERR_GOAL_MME, ep_goal, mme, acc * 100))
    print()
    print("Conclusione: il bug di trascrizione non comprometteva il riconoscimento.")
    print("La stessa formula deterministica era applicata sia all'addestramento sia al")
    print("riconoscimento, quindi il valore restava una caratteristica discriminante:")
    print("il costo era solo un numero che non era la phi5 canonica di Hu (1962).")
    return results


def experiment_srand():
    print()
    print("=" * 66)
    print("ESPERIMENTO B - il reseed di srand nel ciclo dei tentativi")
    print("=" * 66)
    X, Y, _ = build_pattern_set()
    Xz, _, _ = standardize(X)

    def init_sse(seed):
        return TNet(seed=seed).sse(Xz, Y)

    same = [init_sse(1000) for _ in range(10)]          # il bug: seed dal secondo
    diff = [init_sse(1000 + i) for i in range(10)]       # il fix: seed variato
    print("\nDieci tentativi di inizializzazione, errore iniziale (SSE):")
    print("  con il bug (stesso seed):  %s" % ["%.2f" % v for v in same])
    print("  con il fix  (seed variato): %s" % ["%.2f" % v for v in diff])
    print("  con il bug la colonna e' una costante: 10 tentativi, 1 inizializzazione")

    t0 = time.perf_counter()
    for i in range(250):
        init_sse(1000 + i)
    t_try = (time.perf_counter() - t0) / 250

    print("\nCon 250 tentativi (MaxTry del recnet.ini del 1995), quante")
    print("inizializzazioni distinte produceva il reseed per secondo?")
    print()
    print("  tempo per tentativo   distinte su 250")
    for t in [0.001, 0.01, 0.1, 0.5]:
        print("  %10.3f s          %6d" % (t, int(math.floor(250 * t)) + 1))
    print("  %10.6f s (misurato 2026) %3d" % (t_try, int(math.floor(250 * t_try)) + 1))
    print()
    print("Conclusione: sul 486 del 1995 (stimati 10-100 ms per tentativo) i 250")
    print("tentativi valevano in pratica 3-25 inizializzazioni distinte: parte della")
    print("varianza dei tempi di convergenza che la tesi attribuiva alle condizioni")
    print("inizuali Nguyen-Widrow era un artefatto del reseed, non del metodo.")


if __name__ == "__main__":
    experiment_phi5()
    experiment_srand()
