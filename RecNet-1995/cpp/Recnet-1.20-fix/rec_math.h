/***************************/
/*       rec_math.h        */
/*      header  file       */
/* per funzioni di calcolo */
/***************************/

void CalculateMoments(PIMAGE) ;
double GravityCentre(PARRINFO pAI, REALPOINT *prp) ;
double ImageDensity(PARRINFO pAI) ;
double BitmapDensity(PMBINFO pmbi) ;
BOOL RectSurround(PIMAGE pIm) ;
void ImageTrasform(PIMAGE pim) ;

PARRINFO GeomOpArray(PARRINFO pAI, TRASFORM * pTR);
PARRINFO ToneOpArray(PARRINFO pAI, PARREDIT pAD) ;
PARRINFO ZoomArray(PARRINFO, double, int, int, BOOL, BOOL) ;

double PrepComp(PIMAGE p1, PIMAGE p2, COMPINFO * cI) ;
void TransCatchPoints(PIMAGE pNew, PIMAGE pOld, BOOL) ;
void PixelToMetric(PTRSET pset, PIMAGE pim) ;
void MetricConversion(PTRSET pset, LPPOINT pt) ;

void Catch3Point(PIMAGE, RECT *) ;
void CatchMorePoints(PIMAGE pim, RECT *pr) ;

PMATRIX MakeInputNetwork(PTRSET pSet) ;

int modulus(int x, int y) ;
int argument(int x, int y) ;
float CompleteRot(int num, float *angle) ;
void CartesianToScreen(RECT *rcSource, RECT *rcDest, POINT FAR* lppt, UINT cPoints) ;