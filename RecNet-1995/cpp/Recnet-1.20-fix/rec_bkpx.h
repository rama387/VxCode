/*******************/
/*   rec_bkpr.h    */
/* header file per */
/*  rec_bkpr.cpp   */
/*******************/

int BackPropInit(HWND hwnd, PTRSET pSet) ;
BOOL BackPropEpoch(BOOL) ;

int Classify(PTRSET pSet, double *input, double *output) ;