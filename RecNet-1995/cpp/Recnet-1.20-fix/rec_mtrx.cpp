/***************************/
/*      rec_mtrx.cpp       */
/*   funzioni matriciali   */
/***************************/

#include "rec_defs.h"

#include <stdio.h>
#include <memory.h>
#include <math.h> 
#include <float.h>

inline double cf(double val)
{
	if((val>0.)&&(val<DBL_MIN))
		return 0. ;
	if((val>(-DBL_MIN))&&(val<0.))
		return 0. ;
	return val ;
}

double Get(PMATRIX pMat,long row,long col)
{
	return *(pMat->mat+row*pMat->nc+col) ;
} ;

double Set(PMATRIX pMat,long row,long col, double val)
{
	return (*(pMat->mat+row*pMat->nc+col)=val) ;
} ;

PMATRIX AllocMat( long rows, long cols)
{
PMATRIX pTemp ;         
DWORD	size ;
	
	pTemp=(PMATRIX)GlobalAllocPtr(GHND,sizeof(MATRIX)) ;
	if(NULL==pTemp) return NULL ;
	
	pTemp->nr=rows ;
	pTemp->nc=cols ;
	
	size=1L*rows*cols*sizeof(double) ;
	pTemp->mat=(PHDOUBLE)GlobalAllocPtr(GHND,size) ;
	if(NULL==pTemp->mat) {
		GlobalFreePtr(pTemp) ;
		return NULL ; }          
	
	return pTemp ;
} ;

int FreeMat(PMATRIX pMat)
{
	if(NULL!=GlobalFreePtr(pMat->mat))
		return 2 ;
	if(NULL!=GlobalFreePtr(pMat))
		return 1 ;
	return 0 ;
} ;

/*	Copy(destinazione, sorgente)	*/
BOOL Copy(PMATRIX pA, PMATRIX pB)
{           
long	i, j;

	if((pA->nr!=pB->nr)||(pA->nc!=pB->nc))
		return FALSE ;
	for(i=0;i<pA->nr;i++) 		// righe
		for(j=0;j<pA->nc;j++) 	// colonne
			*(pA->mat+i*(pA->nc)+j)=*(pB->mat+i*(pB->nc)+j) ;
	return TRUE ;
} ;

BOOL Transpose(PMATRIX pA, PMATRIX pB)
{           
long	i, j;

	if((pA->nr!=pB->nc)||(pA->nc!=pB->nr))
		return FALSE ;
	for(i=0;i<pA->nr;i++) 		// righe
		for(j=0;j<pA->nc;j++) 	// colonne
			*(pA->mat+i*(pA->nc)+j)=*(pB->mat+j*(pB->nc)+i) ;
	return TRUE ;
} ;

BOOL Sum(PMATRIX pC, PMATRIX pA, PMATRIX pB)
{           
long	i, j;

	if((pA->nr!=pB->nr)||(pC->nr!=pA->nr)||(pA->nc!=pB->nc)||(pC->nc!=pA->nc))
		return FALSE ;
	for(i=0;i<pC->nr;i++) 		// righe
		for(j=0;j<pC->nc;j++) 	// colonne
			*(pC->mat+i*(pC->nc)+j)=(*(pA->mat+i*(pA->nc)+j))+(*(pB->mat+i*(pB->nc)+j)) ;
	return TRUE ;
}	

BOOL Diff(PMATRIX pC, PMATRIX pA, PMATRIX pB)
{           
long	i, j;

	if((pA->nr!=pB->nr)||(pC->nr!=pA->nr)||(pA->nc!=pB->nc)||(pC->nc!=pA->nc))
		return FALSE ;
	for(i=0;i<pC->nr;i++) 		// righe
		for(j=0;j<pC->nc;j++) 	// colonne
			*(pC->mat+i*(pC->nc)+j)=(*(pA->mat+i*(pA->nc)+j))-(*(pB->mat+i*(pB->nc)+j)) ;
	return TRUE ;
}	

void Ones(PMATRIX pA, double val)
{           
long	i, j;

	for(i=0;i<pA->nr;i++) 		// righe
		for(j=0;j<pA->nc;j++) 	// colonne
			*(pA->mat+i*(pA->nc)+j)=val ;
} ;

BOOL Prod(PMATRIX pC, PMATRIX pA, PMATRIX pB)
{           
long	i, j, k ;
double	num ;

	if((pA->nc!=pB->nr)||(pC->nr!=pA->nr)||(pC->nc!=pB->nc))
		return FALSE ;
	for(i=0;i<pC->nr;i++) {
		for(k=0;k<pC->nc;k++) {
			num=0. ;
			for(j=0;j<pA->nc;j++)
				//       A     [i]        [j] *    B     [j]        [k]
				num+=(*(pA->mat+i*(pA->nc)+j))*(*(pB->mat+j*(pB->nc)+k)) ;
			// C     [i]        [k]
			*(pC->mat+i*(pC->nc)+k)=num ;
			}
		}
	return TRUE ;
} ;	

BOOL ProdVect(PMATRIX pC, PMATRIX pA, PMATRIX pB)
{           
long	i, j ;

	if((pC->nc!=pA->nc)||(pC->nc!=pB->nc)||(pC->nr!=pA->nr)||(pC->nr!=pB->nr))
		return FALSE ;
	for(i=0;i<pC->nr;i++)
		for(j=0;j<pC->nc;j++)
				*(pC->mat+i*(pC->nc)+j)=
					(*(pA->mat+i*(pA->nc)+j))*(*(pB->mat+i*(pB->nc)+j)) ;
	return TRUE ;
} ;	

void ProdScal(PMATRIX pC, double val)
{           
long	i, j ;
double  num ;

	for(i=0;i<pC->nr;i++)
		for(j=0;j<pC->nc;j++) {
			num=(*(pC->mat+i*(pC->nc)+j)) ;
			*(pC->mat+i*(pC->nc)+j)=val*num ;
			}
} ;	

double SumSqr(PMATRIX pmat)
{           
long	i, j ;
double	num ;

	num=0. ;
	for(i=0;i<pmat->nr;i++) 
		for(j=0;j<pmat->nc;j++) {
			pmat->mat[i*(pmat->nc)+j]=
					cf(pmat->mat[i*(pmat->nc)+j]) ;
			num+=pow(*(pmat->mat+i*(pmat->nc)+j),2) ;
		}
	return num ;
} ;	

double MinMax(PMATRIX pmat)
{           
long	i, j ;
double	num ;

	num=0. ;
	for(i=0;i<pmat->nr;i++) 
		for(j=0;j<pmat->nc;j++)
			num=max(num,fabs(*(pmat->mat+i*(pmat->nc)+j))) ;
	return num ;
} ;

BOOL WriteMatrix(char * fname, PMATRIX pm) 
{
FILE *fp ;
int i,j ;

	if((fp=fopen(fname,"w"))!=NULL) {
		for(i=0;i<pm->nr;i++) {
			for(j=0;j<pm->nc;j++)
				fprintf(fp,"%.15g ",Get(pm,i,j)) ;
			fprintf(fp,"\n") ; }
		fclose(fp) ; 
		return TRUE ;
		}
	return FALSE ;
} ;

