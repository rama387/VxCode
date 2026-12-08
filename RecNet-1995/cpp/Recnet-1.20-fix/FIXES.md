RecNet 1.20 - Fixes 2026-12-08 ("1.20-fix")
==========================================

Project: RecNet ("Recognition Network") - Vincenzo Cusolito, 1995.
This release fixes the bugs found by the December 2026 code review.
Each fix is marked in the code with [fix 2026-12-08].
No bug was found in the back-propagation logic, in the other Hu
invariants, in the geometric normalization, in the PST/ARX format.

FIX 1 - Rec_math.cpp, CalculateMoments: Hu's fifth invariant
  BUG    : the second term used pow(3*x,2), which computes 9*x^2 instead
           of 3*x^2, and the subtraction of y^2 happened outside the
           product:  phi5 = A + 9*B*x^2 - y^2  instead of  A + B*(3*x^2 - y^2)
  FIX    : (3*mms[2][1]-mms[0][3])*(mms[2][1]+mms[0][3])*
           (3*pow(mms[3][0]+mms[1][2],2)-pow(mms[2][1]+mms[0][3],2))
  IMPACT : the feature remained discriminant (the same formula was applied
           at training and recognition), but the value was not Hu's
           canonical phi5 (1962). Pattern sets of the era trained with
           the bug are not compatible with the corrected phi5.

FIX 2 - Rec_bkpx.cpp, SaveTempSet: wrong layer in 3-layer networks
  BUG    : in the LAYERS==2 branch the temporary save (.TMP) recorded
           pLayer[1] in the pm[4] slot reserved for the third layer.
  FIX    : pLayer[2]->savewb(&(TempSet.pm[4]))
  IMPACT : sessions resumed after an interruption on three-layer networks
           restarted with the wrong last layer.

FIX 3 - Rec_bkpx.cpp, NewWeightBias: srand reseed in the retry loop
  BUG    : srand((unsigned)time(NULL)) was called at every attempt: with
           one-second resolution, all attempts within the same second
           generated the same weight sequence (the era's "250 attempts"
           of recnet.ini were mostly copies).
  FIX    : removed the call inside the loop; the single initialization
           stays before the loop. Attempts now continue the same
           sequence and are effectively independent.
  IMPACT : removes the artifact that reduced the diversity of the
           Nguyen-Widrow initializations.

FIX 4 - Rec_math.cpp, RectSurround: East edge
  BUG    : the East edge loop compared the abscissa against the height
           (x>hei, copy-paste from the North/South loops) instead of the
           half-width (x>wid).
  FIX    : while ((x>wid)&&(*ptr>THRS))
  IMPACT : never seen in operation because the arrays were square
           (ARRSIDE 256, "NON MODIFICARE!"); latent on rectangular arrays.

FIX 5 - Rec_arbm.cpp, ArrayROP: HBITMAP/HDC type punning
  BUG    : hdc=(HDC)CreateBitmapIndirect(...): CreateBitmapIndirect
           returns an HBITMAP, then used as an HDC in SelectObject,
           StretchDIBits, GetDIBits and DeleteDC. Invalid handle.
  FIX    : hdc=CreateCompatibleDC(NULL) with error checking and
           bitmap release on failure.
  IMPACT : the most fragile spot of the project (the era's comment
           "!!! Verificare la Sostituzione !!!" was a fair warning).

FIX 6 - Rec_sub.cpp, LoadSet VY branch: random grip angles
  BUG    : in the VY branch the tkangle copy read from pstvx (a structure
           uninitialized in that branch) instead of pstvy.
  FIX    : memcpy(...,&(pstvy.tkangle[0]),AG*sizeof(float))
  IMPACT : random grip angles when loading old VY files.

REBUILT RESOURCES (not original)
--------------------------------
The era's graphic set is missing from the archive; these files are
functional rebuilds in period format (32x32 ICO, 16 colors, AND mask;
4 bpp BMP):

  RECNET.ICO     eye (recognition)
  ARRAY.ICO      pixel grid
  BITMAP.ICO     frame with landscape
  CATCHBOX.ICO   three-finger gripper at 120 degrees
  CALCULUS.ICO   pocket calculator
  RECKON.ICO     magnifying lens
  RECALIB.ICO    calibration reticle
  STATCALC.BMP   error plot (48x24, 4 bpp)

NOTES
-----
* rec_code.cpp is dead code (it does not appear in Recnet.mak): kept in
  the archive for historical fidelity, do not compile.
* The makefile remains the Visual C++ 4.x one (Win32); Recnet.def is the
  Win16 fossil of the thesis era, irrelevant to the 32-bit build.
* The complete porting of the engine (Hu + back-propagation + grasp)
  lives in ../porting-python/ (and, as live formulas, in the Excel
  workbook of the original conversation).
