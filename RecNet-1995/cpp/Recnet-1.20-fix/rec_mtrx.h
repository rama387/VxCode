/***************************/
/*       rec_mtrx.h        */
/*      header  file       */
/* per funzioni di calcolo */
/***************************/

double Get(PMATRIX, long, long);
double Set(PMATRIX, long, long, double);
PMATRIX AllocMat( long rows, long cols);
int FreeMat(PMATRIX pMat);
BOOL Copy(PMATRIX ,PMATRIX) ;
BOOL Transpose(PMATRIX, PMATRIX) ;
BOOL Sum(PMATRIX ,PMATRIX ,PMATRIX) ;
BOOL Diff(PMATRIX ,PMATRIX ,PMATRIX) ;
BOOL Prod(PMATRIX ,PMATRIX ,PMATRIX) ;
BOOL ProdVect(PMATRIX ,PMATRIX ,PMATRIX) ;
void Ones(PMATRIX, double) ;
void ProdScal(PMATRIX, double) ;
double SumSqr(PMATRIX pmat) ;
double MinMax(PMATRIX pmat) ;
BOOL WriteMatrix(char * fname, PMATRIX pm) ;