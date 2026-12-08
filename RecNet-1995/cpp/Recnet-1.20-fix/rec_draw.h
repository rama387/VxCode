/*****************/
/*   rec_draw.h  */
/*  header  per  */
/*  rec_draw.cpp */
/*****************/

PMBINFO DrawImage(PIMAGE pim, BOOL dr, BOOL dt) ;

void PaintDirect(HWND hwnd, PMBINFO pmbi, BOOL resize) ;
void PaintImageBetter(HDC hdc, RECT *rc1, PIMAGE pim, int flag) ;
void PaintDirectBetter(HWND hwnd, PIMAGE pmi);

void PaintStatusMsg(HWND hwnd, int id) ;
void PaintCalc(HWND hwnd, PTRSET pSet) ;
int ErrorPlot(HDC hdc ,int X, int Y, PTRSET pSet) ;

void PaintEmptyBoxes(HWND hwnd) ;
void PaintReckBox(HWND hwnd, PMBINFO pmbi, PIMAGE pim, COMPINFO *info, int i, double *output) ;

void WriteErrorWMF(LPSTR szMeta, PTRSET pSet, BOOL bPlace) ;
void WriteCurrentErrorWMF(PTRSET pSet) ;

