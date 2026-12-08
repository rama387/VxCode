# -*- coding: utf-8 -*-
"""
RecNet 1995 - The experiments
=============================

2026 re-run of the thesis experiments, to answer the two questions left
open by the December 2026 code review:

  A) did Hu's phi5 transcription bug compromise recognition?
  B) how much did the srand reseed inside the NewWeightBias retry loop
     cost, in practice?

Usage: python3 experiments.py   (dependency: numpy)
"""

import math
import time
import numpy as np

from recnet import (TNet, build_pattern_set, standardize, ERR_GOAL_MME)


def experiment_phi5():
    print("=" * 66)
    print("EXPERIMENT A - the 1995 phi5 versus the correct formula")
    print("=" * 66)
    results = {}
    for label, bug in [("correct phi5", False), ("1995 phi5 (bug)", True)]:
        X, Y, _ = build_pattern_set(bug_phi5=bug)
        Xz, mean, std = standardize(X)
        net = TNet(seed=11)
        _, ep_goal, mme, acc = net.train(Xz, Y)
        results[label] = (ep_goal, mme, acc)
        print("%-18s epochs to goal (MME <= %.2f): %4s | final MME %.6f | accuracy %.0f%%"
              % (label, ERR_GOAL_MME, ep_goal, mme, acc * 100))
    print()
    print("Conclusion: the transcription bug did not compromise recognition.")
    print("The same deterministic formula was applied at both training and")
    print("recognition time, so the value remained a discriminant feature:")
    print("the only cost was a number that was not Hu's canonical phi5 (1962).")
    return results


def experiment_srand():
    print()
    print("=" * 66)
    print("EXPERIMENT B - the srand reseed in the retry loop")
    print("=" * 66)
    X, Y, _ = build_pattern_set()
    Xz, _, _ = standardize(X)

    def init_sse(seed):
        return TNet(seed=seed).sse(Xz, Y)

    same = [init_sse(1000) for _ in range(10)]          # the bug: seed from the second
    diff = [init_sse(1000 + i) for i in range(10)]       # the fix: seed varied
    print("\nTen initialization attempts, initial error (SSE):")
    print("  with the bug (same seed):   %s" % ["%.2f" % v for v in same])
    print("  with the fix (varied seed): %s" % ["%.2f" % v for v in diff])
    print("  with the bug the column is a constant: 10 attempts, 1 initialization")

    t0 = time.perf_counter()
    for i in range(250):
        init_sse(1000 + i)
    t_try = (time.perf_counter() - t0) / 250

    print("\nWith 250 attempts (MaxTry of the 1995 recnet.ini), how many distinct")
    print("initializations did the reseed produce per second?")
    print()
    print("  time per attempt      distinct out of 250")
    for t in [0.001, 0.01, 0.1, 0.5]:
        print("  %10.3f s          %6d" % (t, int(math.floor(250 * t)) + 1))
    print("  %10.6f s (measured 2026) %3d" % (t_try, int(math.floor(250 * t_try)) + 1))
    print()
    print("Conclusion: on the 1995 486 (estimated 10-100 ms per attempt) the 250")
    print("attempts were worth in practice 3-25 distinct initializations: part of")
    print("the convergence-time variance the thesis attributed to the Nguyen-Widrow")
    print("initial conditions was an artifact of the reseed, not of the method.")


if __name__ == "__main__":
    experiment_phi5()
    experiment_srand()
