/***************************/
/*      rec_math.cpp       */
/*   funzioni di calcolo   */
/***************************/

#include "rec_defs.h"

#include <memory.h>
#include <math.h> 
#include <float.h>

#include <stdio.h>
#include <string.h>

#include "resource.h"           
#include "rec_sub.h"             
#include "rec_mtrx.h"
#include "rec_arbm.h" 

#define ML .003		/*  1/256=.0039  */
#define MR .001745  /*  .1° in rad   */
#define LE .05		/*  lum error    */

const double PI = acos(-1) ;

/****************************/
/*  Funzioni per il calcolo */
/*   delle caratteristiche  */
/* geometriche e algebriche */
/****************************/

/*	Calcola le coordinate del baricentro */
double GravityCentre(PARRINFO pAI, REALPOINT *prp)
{
PHBYTE	ptr = pAI->arPointer ;
long  	adr, 
		wid=pAI->arWidth,
		hei=pAI->arHeight;
long	val, row, col,
		i, j;          
double 	lum ;
struct {
	double m00 ;
	double m10 ;
	double m01 ;
} mma = { 0, 0, 0} ;

	/*	normalizza il numero delle colonne */
	if ((wid%2)!=0) col=(int)(wid-1)/2 ;
	else col=(int)(wid-2)/2 ;
			
	/*	normalizza il numero delle righe */ 
	if ((hei%2)!=0) row=(int)(hei-1)/2 ;
	else row=(int)(hei-2)/2 ;
	
	/*	calcola area e momenti primi ass. */
	for ( j=-row ; j<(row+1) ; j++ ) {
		for ( i=-col ; i<(col+1) ; i++ ) {
			adr=i+col+wid*(row-j) ;
			val=*(ptr+adr) ;
			lum=1.0-val/255.0 ;
			if (lum>=ML) {
				mma.m00+=lum ;
				mma.m10+=lum*i ;
				mma.m01+=lum*j ; }
			}
	}

	/* 	coordinate del baricentro 
		rispetto al centro immagine */
	prp->x=mma.m10/mma.m00 ;
	prp->y=mma.m01/mma.m00 ;
	
	/*	ritorna la densità */
	return mma.m00/(wid*hei) ;
} ;

double sign(double d)
{
if(d!=0) return d/fabs(d) ;
else	 return 1 ;
}	

/*	Impropriamente chiamata 'Calcolo dei momenti'
	calcola invece gli invarianti di Hu, scrive 
	su disco la matrice dei momenti normalizzati
	rispetto al baricentro, infine calcola la
	direzione dell'asse principale d'inerzia.	*/
void CalculateMoments(PIMAGE pIm)
{                                       
register long i, j ;
PHBYTE 	ptr=pIm->pai->arPointer ;
BYTE	val ;
long  	adr, row, col,
		wid=pIm->pai->arWidth,
		hei=pIm->pai->arHeight;
struct {
	double m00 ;
	double m10 ;
	double m01 ;
} mma = { 0, 0, 0} ;
struct {
	double dx ;
	double dy ;
} brc ;
double	mmt[4][4] ;
double	mms[4][4] ;
double	lum, pot ; 
	
	
	/*	normalizza il numero delle righe
		e delle colonne: l'array dovrebbe
		però essere già normalizzato	*/
	if ((wid%2)!=0) col=(int)(wid-1)/2 ;
	else col=(int)(wid-2)/2 ;
	if ((hei%2)!=0) row=(int)(hei-1)/2 ;
	else row=(int)(hei-2)/2 ;
	
	/* 	azzera le matrici dei momenti */
	memset(&mmt,0,16*sizeof(double)) ;
	memset(&mms,0,16*sizeof(double)) ;

	/*	invarianza alla traslazione */
	for ( j=-row ; j<(row+1) ; j++ ) {
		for ( i=-col ; i<(col+1) ; i++ ) {
			adr=i+col+wid*(row-j) ;
			val=*(ptr+adr) ;
			lum=1.-(double)val/255. ;
			if (lum>=ML) {
				brc.dx=-pIm->g.x+i ;
				brc.dy=-pIm->g.y+j ;
				mmt[0][0]+=lum ;
				mmt[1][1]+=brc.dx*brc.dy*lum ;
				mmt[0][2]+=pow(brc.dy,2)*lum ;
				mmt[2][0]+=pow(brc.dx,2)*lum ;
				mmt[2][1]+=pow(brc.dx,2)*brc.dy*lum ;
				mmt[1][2]+=brc.dx*pow(brc.dy,2)*lum ;
				mmt[3][0]+=pow(brc.dx,3)*lum ;
				mmt[0][3]+=pow(brc.dy,3)*lum ;
			}
    	}
	}

	/* 	invarianza alla scala */
	for ( j=0 ; j<4 ; j++ ) { 
		for ( i=0 ; i<4 ; i++ ) {
			pot=((i+j)/2.0+1.0) ;
			mms[i][j]=mmt[i][j]/pow(mmt[0][0],pot) ;
		}
	}

	/*	invarianti di Hu */
	pIm->phi[0] = mms[2][0]+mms[0][2] ;

	pIm->phi[1] = pow((mms[2][0]-mms[0][2]),2)+4*pow(mms[1][1],2) ;

	pIm->phi[2] = pow((mms[3][0]-3*mms[1][2]),2)+pow((3*mms[2][1]-mms[0][3]),2) ;

	pIm->phi[3] = pow((mms[3][0]+mms[1][2]),2)+pow((mms[2][1]+mms[0][3]),2) ;

	/*	[fix 2026-12-08]	pHI5: pow(3*x,2) was 9*x^2 and the subtraction
		of y^2 happened outside the product (see FIXES.md)	*/
	pIm->phi[4] = (mms[3][0]-3*mms[1][2])*(mms[3][0]+mms[1][2])*(pow((mms[3][0]+mms[1][2]),2)-3*pow((mms[2][1]+mms[0][3]),2))+
       (3*mms[2][1]-mms[0][3])*(mms[2][1]+mms[0][3])*(3*pow((mms[3][0]+mms[1][2]),2)-pow((mms[2][1]+mms[0][3]),2)) ;

	pIm->phi[5] = (mms[2][0]-mms[0][2])*(pow((mms[3][0]+mms[1][2]),2)-pow((mms[2][1]+mms[0][3]),2))+
       4*mms[1][1]*(mms[3][0]+mms[1][2])*(mms[2][1]+mms[0][3]) ;

	pIm->phi[6] = (3*mms[2][1]-mms[0][3])*(mms[3][0]+mms[1][2])*(pow((mms[3][0]+mms[1][2]),2)-3*pow((mms[2][1]+mms[0][3]),2))-
       (mms[3][0]-3*mms[1][2])*(mms[2][1]+mms[0][3])*(3*pow((mms[3][0]+mms[1][2]),2)-pow((mms[2][1]+mms[0][3]),2)) ;  
       
	/* 	scrive su disco la matrice mmt
		in formato testo delimitato da
		tabulazione						*/
	int		c ;
	FILE 	*fp ;
	char 	buf[256] ;
		
	c=_fstrcspn(pIm->pai->arFileName,"\0")-3 ;
	_fmemcpy(buf, pIm->pai->arFileName, c) ;
	_fmemcpy(buf+c,"mat\0",4) ;
	fp=fopen(buf,"w") ;
	if(fp!=NULL) {
		for(i=0;i<4;i++) {
			for(j=0;j<4;j++) 
				fprintf(fp,"%f\t",mmt[i][j]) ;
			fprintf(fp,"\n") ;
			}
		fclose(fp) ;
		}

    /* 	calcola la direzione dell'asse
    	principale d'inerzia			
    */
    pIm->teta=atan2(mmt[2][1]+mmt[0][3],mmt[3][0]+mmt[1][2]) ;
    
} ;                    

/*****************************************/
/* Funzioni per il calcolo della densità */
/*       e del fattore di zoom           */
/*****************************************/

double ImageDensity(PARRINFO pAI)
{
PHBYTE	ptr = pAI->arPointer ;
long  	adr, 
		wid=pAI->arWidth,
		hei=pAI->arHeight;
long	val, row, col,
		i, j;          
double 	lum, sum ;

	/*	controllo del numero delle colonne	*/
	if ((wid%2)!=0) col=(int)(wid-1)/2 ;
	else col=(int)(wid-2)/2 ;
			
	/*	controllo del numero delle righe	*/
	if ((hei%2)!=0) row=(int)(hei-1)/2 ;
	else row=(int)(hei-2)/2 ;
	
	/*	somma i valori decimali dei toni	*/
	sum = 0. ;
	for ( j=-row ; j<(row+1) ; j++ ) {
		for ( i=-col ; i<(col+1) ; i++ ) {
			adr=i+col+wid*(row-j) ;
			val=*(ptr+adr) ;
			lum=1.0-val/255.0 ;
			sum+=lum ;
			}
	}
	return (sum/(wid*hei)) ;
} ;

double BitmapDensity(PMBINFO pmbi)
{
PARRINFO pai ;
double density ;
	
	/*	converte il bitmap in array	*/
	pai=MBToArray(pmbi) ;          
	/*	calcola la densità	*/
	density=ImageDensity(pai) ;
	/*	elimina il nuovo array	*/
	UnloadArray(pai) ;
	return density ;
} ;

double PrepComp(PIMAGE p1, PIMAGE p2, COMPINFO *cInfo) 
{
char path[PATHMAX] ;	
double drate, arate, rr ;
UINT densityratio ;

	/*	Ottiene il percorso per l'ini	*/
	GetIniPath(path) ;                  
	/*	Ottiene il rapporto  densità/area dall'ini	*/ 
	densityratio=GetPrivateProfileInt("Global", "DensityRatio", 85, path) ;
	/*	Lo converte da percento in decimale	*/
	rr=(double)densityratio/100. ;            
	/*	Denistà ed aree delle ellissi	*/
	cInfo->dens1=p1->density ;
	cInfo->dens2=p2->density ;
	cInfo->area1=PI*(p1->rose.N+p1->rose.S)*(p1->rose.E+p1->rose.W)/4. ;
	cInfo->area2=PI*(p2->rose.N+p2->rose.S)*(p2->rose.E+p2->rose.W)/4. ;
	/*	Controlla la densità dell'immagine di partenza	*/
	if(cInfo->dens1!=0) {
		drate=cInfo->dens2/cInfo->dens1 ;
		drate=pow(drate,.5) ;
		}
	else
		drate=1 ;
	/*	Controlla l'area dell'immagine di partenza	*/
	if(cInfo->area1!=0)
		arate=cInfo->area2/cInfo->area1 ;
	else
		arate=1 ;
	/*	Calcola la norma	*/
	cInfo->ratio=rr*drate+(1.-rr)*arate ;
	
	/*	Controlla la specularità	*/
	if(fabs(p2->phi[6])>FLT_MIN) {
		if((p1->phi[6]/p2->phi[6])>=0.)
			cInfo->mirror=0 ;
		else
			cInfo->mirror=1 ;         
		}
	else
		cInfo->mirror=0 ;
	
	/*	Ritorna la norma	*/
	return cInfo->ratio ;
	
} ;

/****************************************/
/* Funzioni per la modifica degli array */
/****************************************/

PARRINFO ZoomArray(	PARRINFO pAI,
					double f, int xoff, int yoff,
					BOOL xMirror, BOOL yMirror )
{           
BOOL	 fl ;
HDC      hdc1, hdc2 ;
RECT	 rcSrc, rcDest, rc ;        
POINT	 size ;
BITMAP 	 bmp ;
PMBINFO  pmbi ;        
PARRINFO pNewAI ;           
HBRUSH   hBrush ;
HBITMAP  hbmpNew1, hbmpOld1, hbmpNew2, hbmpOld2 ;
	
	/*	Converte l'array in bitmap	*/
	pmbi=ArrayToMB(pAI) ;
    
    /*	Dimensioni del rettangolo sorgente	*/
    size = GBDIM(pmbi) ;
    rcSrc.left  = 0 ;
    rcSrc.top   = 0 ;   
    rcSrc.right = size.x ;
    rcSrc.bottom= size.y ;

	/*	Semplifica per zoom inferiori a 5/1000	*/
	if (fabs(f-1.)<.005) {          
		CopyRect(&rcDest,&rcSrc) ;
		OffsetRect(&rcDest, xoff, -yoff) ;
		}
	else {
		/*	Ingrandisce	*/
		if (f>1) {
			CopyRect(&rcDest,&rcSrc) ;
			rcSrc.top   =(int)floor(rcDest.bottom*((f-1.)/(2.*f))) ;
			rcSrc.left  =(int)floor(rcDest.right*((f-1.)/(2.*f))) ;
			rcSrc.bottom=(int)floor(rcDest.bottom/f) ;
			rcSrc.right =(int)floor(rcDest.right/f) ; 
			OffsetRect(&rcDest, xoff, -yoff) ; }
		/*	Riduce	*/
		else {
			rcDest.top   =(int)floor(rcSrc.bottom*((1.-f)/2.)) ;
			rcDest.left  =(int)floor(rcSrc.right*((1.-f)/2.)) ;
			rcDest.bottom=(int)floor(rcSrc.bottom*f) ;
			rcDest.right =(int)floor(rcSrc.right*f) ;
			OffsetRect(&rcDest, xoff, -yoff) ; }
		}

    /*	Crea il primo device context e 
    	ci seleziona il bitmap da modificare	*/
	/*
    hdc1=CreateDC("DIB",NULL,NULL,(LPBITMAPINFO) LpDibs(pmbi));
	*/
	hdc1=(HDC)CreateBitmapIndirect((const BITMAP *)LpDibs(pmbi));
    hbmpNew1=CreateDIBitmap(hdc1, (LPBITMAPINFOHEADER) LpDibs(pmbi), CBM_INIT,
	   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi), DIB_RGB_COLORS ) ;
	GetObject(hbmpNew1,sizeof(BITMAP),&bmp) ;
	hbmpOld1=(HBITMAP)SelectObject(hdc1,hbmpNew1) ;
	/*	Crea il secondo device context 
		compatibile con il precendente	*/
    hdc2=CreateCompatibleDC(hdc1) ;
	hbmpNew2=CreateBitmapIndirect(&bmp) ;
	hbmpOld2=(HBITMAP)SelectObject(hdc2,hbmpNew2) ;            
	/*	Pulisce il background del secondo DC	*/
    hBrush=(HBRUSH)GetStockObject(WHITE_BRUSH) ;
    rc.top=0 ; rc.left=0 ;
    rc.right=size.x+1 ; rc.bottom=size.y+1 ;
    FillRect(hdc2, &rc, hBrush) ;
	/*	Effettua lo stretching	*/
	fl=StretchBlt(	hdc2,
					( xMirror ? rcDest.right : rcDest.left ),
					( yMirror ? rcDest.bottom : rcDest.top ),
					( xMirror ? -1 : 1 ) * (rcDest.right-rcDest.left),
					( yMirror ? -1 : 1 ) * (rcDest.bottom-rcDest.top),
		   		  	hdc1, rcSrc.left, rcSrc.top,
		   		  	rcSrc.right-rcSrc.left,
		   		  	rcSrc.bottom-rcSrc.top,
		   		  	SRCCOPY ) ;
	/*	Chiude il primp DC	*/
	hbmpNew1=(HBITMAP)SelectObject(hdc1,hbmpOld1) ;
	DeleteObject(hbmpNew1) ;
    DeleteDC(hdc1) ;
	/*	Ottiene il bitmap modificato
		dal secondo DC e lo elimina */
	hbmpNew2=(HBITMAP)SelectObject(hdc2,hbmpOld2) ;
	GetDIBits(hdc2, hbmpNew2, 0, size.y,
	   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi), DIB_RGB_COLORS ) ;
	DeleteObject(hbmpNew2) ;
    DeleteDC(hdc2) ;

    /*	Converte il bitmap in array	*/
    pNewAI=MBToArray(pmbi) ;        
    /*	Copia nel sorgente	*/
    CopyArray(pAI,pNewAI) ;   
    /*	Elimina l'array temporaneo	*/
    UnloadArray(pNewAI) ;             
    /*	Elimina il bitmap temporaneo	*/
    UnloadBitmap(pmbi) ;  
    
    return pAI ;
} ;                             

/*	Effettua la ripartizione della
	'sovraoscurità' sui punti vicini	*/
_inline void DiffusePoint(PMATRIX pMat, long x, long y, double lum1)
{
int i ;
double lum2, lum3 ;
struct {
	long x ;
	long y ;
  } pt[8] = { -1, -1, 0, -1, 1, -1, -1,  0, 1,  0, -1,  1, 0,  1, 1,  1 } ;

	for (i=0;i<8;i++) {
		lum2=Get(pMat,x+pt[i].x,y+pt[i].y) ;
		lum3=(lum1/8.)+lum2 ;
		Set(pMat,x+pt[i].x,y+pt[i].y,lum3) ; }
}                        

/*	Applica DiffusePoint all'array finchè
	l'errore non sia inferiore al 5/100 o
	non abbia ciclato almeno 5 volte:
	ritorna la percentuale non ripartita	*/
double DiffuseMatrix(PMATRIX pMat)
{
int		cycle ;
long 	i, j, hei, wid ;
double  lum, exces ;
ULONG	count ;

	cycle = 0 ;
	wid = pMat->nc ;
	hei = pMat->nr ;
	do {               
		cycle++ ;
		for(j=0;j<hei;j++) {
			for(i=0;i<wid;i++) {
				lum=Get(pMat,i,j) ;                    
				if (lum>1.) {
					DiffusePoint(pMat,i,j,lum-1.) ; 
					Set(pMat,i,j,1.) ; }
				}
			}       
		count = 0ul ;	
		for(j=0;j<hei;j++) {
			for(i=0;i<wid;i++) {
				lum=Get(pMat,i,j) ;                    
				if (lum>1.) count++ ;
				}
			}
		exces = ((double)count)/(wid*hei) ;
	} while ((exces>LE)&&(cycle<6)) ;       
	return exces ;
}

/*	Funzione non utilizzata ma simpatica:
	ritorna un vettore che contiene
	la distribuzione dei toni di grigio		*/
double ArrayStat(PARRINFO pai, double *vs)
{           
PHBYTE 	ptr=pai->arPointer ;
long   	i, j,
		wid=pai->arWidth,
		hei=pai->arHeight;                  
double	sum=0ul, t ;

	for ( i=0; i<256; vs[i]=0ul, i++ ) ;
	for(j=0;j<hei;j++) 
		for(i=0;i<wid;i++) 
			vs[*(ptr+i+j*wid)]++ ; 
	for ( i=0; i<256; i++ ) {
		t=*(vs+i) ;
		sum+=(255-i)*t ; }
	return sum ;	
}	

/*	Effettua le oeprazioni di tipo geometrico	*/ 
PARRINFO GeomOpArray(PARRINFO pAI, TRASFORM *pTr)	
{
// angolo di rotazione
double 	beta = pTr->alfa ;
// fattore di zoom
double 	fact = pTr->zoom ;
// parti intere e frazionarie dello spostamento
double 	ixp, fxp, iyp, fyp ;	               
// indirizzo corrente e ingombri
long  	adr, 
		wid=pAI->arWidth,
		hei=pAI->arHeight;      
long	row, col,
		i, j ;          
double 	lum, lum2 ;
char 		path[PATHMAX] ;
REALPOINT 	brc, pt, dpt ;
REALRECT	rect, val ;                      
LONGRECT	rc ;
PMATRIX		pMat ;
PHBYTE		ptr ;                    
BOOL		askovertone,
			askoverbound ;

	/* path del file ini	*/
    GetIniPath(path) ;        
    /* flag sul superamento del nero	*/
	askovertone=GetPrivateProfileInt("Global", "AskOverTone", 1, path) ;
	/* flag sul superamento dei confini	*/
	askoverbound=GetPrivateProfileInt("Global", "AskOverBound", 1, path) ;

	/*	parte frazionaria dello spostamento	*/
	fxp=modf(pTr->xOff, &ixp) ;
	fyp=modf(pTr->yOff, &iyp) ;
	
	if ((beta!=0)||(fxp!=0.)||(fyp!=0.)) {
	
		/*	controllo colonne	*/
		if ((wid%2)!=0) col=(wid-1)/2 ;
		else col=(wid-2)/2 ;
			
		/*	controllo righe	*/
		if ((hei%2)!=0) row=(hei-1)/2 ;
		else row=(hei-2)/2 ;

		/*	matrice temporanea	*/
		pMat=AllocMat(wid,hei) ;
		if (pMat==NULL) return NULL ;

		/*	puntatore all'array	*/
		ptr=pAI->arPointer ;
		
		/*	coordinate del baricentro	*/
		GravityCentre(pAI,&brc) ;

		/*	ciclo sulle ordinate/righe	*/
		for ( j=-row ; j<(row+1) ; j++ ) {		// j -> y
		/*	ciclo sulle ascisse/colonne	*/
		for ( i=-col ; i<(col+1) ; i++ ) {      // i -> x
			
			/*	indirizzo controllo luminosità	*/
			adr=(long)(i+col+wid*(row-j)) ;
			if (adr>wid*hei) goto error ;
			lum=1.0-(*(ptr+adr)/255.0) ;

			/*	operazioni	*/
			if (lum>=ML) {
				
				/*	coordinate rispetto al baricentro	*/
				dpt.x = (double)i-brc.x ;
				dpt.y = (double)j-brc.y ;

				/*	rotazione e spostamento frazionario	*/
				pt.x = col+(dpt.x*cos(beta)-dpt.y*sin(beta)+brc.x+fxp) ;
				pt.y = row-(dpt.x*sin(beta)+dpt.y*cos(beta)+brc.y+fyp) ;

				/*	ripartizione di luminosità	*/
				rect.left 	= pt.x-.5 ;
				rect.up 	= pt.y-.5 ;
				rect.right	= pt.x+.5 ;
				rect.down 	= pt.y+.5 ;

				rc.left		= (long)floor(rect.left) ;
				rc.bottom	= (long)floor(rect.down) ;
				rc.right	= (long)floor(rect.right) ;
				rc.top		= (long)floor(rect.up) ;

				val.left	= lum*(rc.left+1.-rect.left) ;
				val.up		= lum*(rc.top+1.-rect.up) ;
				val.down	= lum*(rect.down-rc.bottom) ;
				val.right	= lum*(rect.right-rc.right) ;
				
				/*	controllo superamnto confini	*/
				if ((rc.left<0)||(rc.top<0)||(rc.right>wid-1)
						||(rc.bottom>hei-1)) {
					if(askoverbound) {
						if(IDYES==MessageBox(NULL,
							"L'immagine esce dal quadro.\nContinuare?",
							NULL, MB_ICONHAND | MB_YESNO)) 
								askoverbound=FALSE ;
							else							
								goto error ;                                               
							}
					}
                else {
					lum2=Get(pMat,rc.left,rc.top) ;
					Set(pMat,rc.left,rc.top,val.up*val.left+lum2) ;
					
					lum2=Get(pMat,rc.left,rc.bottom) ;
					Set(pMat,rc.left,rc.bottom,val.down*val.left+lum2) ;
					
					lum2=Get(pMat,rc.right,rc.top) ;  
					Set(pMat,rc.right,rc.top,val.up*val.right+lum2) ;
					
					lum2=Get(pMat,rc.right,rc.bottom) ;
					Set(pMat,rc.right,rc.bottom,val.down*val.right+lum2) ;
					}					
				}
			}
		}

		/*	diffusione	*/
		lum=DiffuseMatrix(pMat) ;
		/* controllo superamento del nero	*/
		if(lum>LE) {
			if(askovertone)
				if(IDNO==(MessageBox(NULL,
					"La tonalità di alcuni punti supera il nero.\nConservare la trasformazione?",
						"Avviso", MB_ICONEXCLAMATION | MB_YESNO))) {
					FreeMat(pMat) ;
					return pAI ; }
			}	
		/*	conversione matrice->array	*/
		for(j=0;j<hei;j++) {
			for(i=0;i<wid;i++) {
				lum2=Get(pMat,i,j) ;                    
				*(pAI->arPointer+j*wid+i)=(BYTE)((1.-lum2)*255) ;
				}
			}      
		/*	libera la matrice	*/
		FreeMat(pMat) ;
	}

	/*	zoom e spostamento intero	*/
	if ((fact!=1.)||(ixp!=0)||(iyp!=0))
		ZoomArray(pAI, fact, (int)ixp, (int)iyp, 0, 0) ;

	return pAI ;

	/*	condizione d'errore	*/
	error:
		FreeMat(pMat) ;
		return pAI ;

} ;	

/*	Operazioni sui toni	*/
PARRINFO ToneOpArray(PARRINFO pArrInfo, PARREDIT pAD)
{
PHBYTE	pArr ;
long 	i, j ;
BYTE	THRS ;
	
	THRS=(BYTE)ThresholdValue() ;
	
	switch(pAD->wOp) {    
		/* bianco e nero	*/
		case ID_BLACKWHITE:
			for(i=0;i<pArrInfo->arHeight;i++) {
				for(j=0;j<pArrInfo->arWidth;j++) {
					pArr=pArrInfo->arPointer+i*pArrInfo->arWidth+j ;
					if (*pArr>THRS) *pArr=255 ;
					else *pArr=0 ;
				}
			}       
		  break ;
		/*	sogliatura	*/
		case ID_THRESHOLD:
			for(i=0;i<pArrInfo->arHeight;i++) {
				for(j=0;j<pArrInfo->arWidth;j++) {
					pArr=pArrInfo->arPointer+i*pArrInfo->arWidth+j ;
					( *pArr>pAD->grayThr ? *pArr=255 : 1 ) ;
				}
			}   
		  break ;         
		/*	schiarisce i mezzitoni	*/
		case ID_CLEARHALFTONE:
			for(i=0;i<pArrInfo->arHeight;i++) {
				for(j=0;j<pArrInfo->arWidth;j++) {
					pArr=pArrInfo->arPointer+i*pArrInfo->arWidth+j ;
					*pArr=(BYTE)(46.*log((*pArr)+1)) ;
				}
			}   
		  break ;             
		/*	scurisce i mezzitoni	*/
		case ID_DARKHALFTONE:
			for(i=0;i<pArrInfo->arHeight;i++) {
				for(j=0;j<pArrInfo->arWidth;j++) {
					pArr=pArrInfo->arPointer+i*pArrInfo->arWidth+j ;
					*(pArr)=(BYTE)(pow(*pArr,2)/255.) ;
				}
			}   
		  break ;
		}		
	
	return pArrInfo ;
	
} ; 

/*	Effettua la normalizzazione dell'immagine
	rispetto al baricentro ed all'asse principale,
	calcola gli ingombri lungo gli assi per
	consentire un calcolo approssimativo dell'area	*/
BOOL RectSurround(PIMAGE pIm) 
{               
PARRINFO pAI ;          
ARREDIT  ad = { ID_THRESHOLD, 128 } ;   
long     wid, hei, Width, Height ;
TRASFORM trasf ;
long	 x, y ;
PHBYTE   head ;
PHBYTE 	 ptr ;                  
BYTE	THRS ;
	
	THRS=(BYTE)ThresholdValue() ;

	pAI=AllocArray(pIm->pai) ;
	if (pAI==NULL)
		return FALSE ;
	CopyArray(pAI, pIm->pai) ;                        
	/*	effettua una sogliatura di preparazione:
		omissibile se è certa la qualità dell'imm.	*/
	ToneOpArray(pAI, &ad) ;

	Width = (int)pIm->pai->arWidth ;
	Height = (int)pIm->pai->arHeight ;
	wid = (Width-1)/2 ;
	hei = (Height-1)/2 ;
	head = pAI->arPointer ;        
	/*	sistema di riferimento cartesiano!	*/
	trasf.xOff = -pIm->g.x ;
	trasf.yOff = -pIm->g.y ;
	trasf.alfa = -pIm->teta ; 
	trasf.zoom = 1. ;
	/*	normalizzazione	geometrica	*/
	GeomOpArray(pAI, &trasf) ;	    

	/*	rettangolo d'ingombro	*/
	x = wid ; 
	y = 0 ;
	do { ptr = head+y*Width+x ;
		 y++ ; 								
    } while ((y<hei)&&(*ptr>THRS)) ;
    pIm->rose.N = hei-y ;
    
	x = wid ; 
	y = Height-1 ;
	do { ptr = head+y*Width+x ;
		 y-- ; 								
    } while ((y>hei)&&(*ptr>THRS)) ;
    pIm->rose.S = y-hei ;
    
	x = 0 ; 
	y = hei ;
	do { ptr = head+y*Width+x ;
		 x++ ; 								
    } while ((x<wid)&&(*ptr>THRS)) ;
    pIm->rose.W = wid-x ;
    
	x = Width-1 ; 
	y = hei ;
	do { ptr = head+y*Width+x ;
		 x-- ; 								
    } while ((x>wid)&&(*ptr>THRS)) ;	/*	[fix 2026-12-08]	was x>hei	*/
    pIm->rose.E = x-wid ;
    
    /*	sostituisce l'array
    	temporaneo all'array originale	*/
    UnloadArray(pIm->pai) ;
	pIm->pai=pAI ;
		
	return TRUE ;
} ;  

void ImageTrasform(PIMAGE pim) 
{
TRASFORM tr ;

	/*	calcolo della densità:
		prima del calcolo si riferisce alle
			condizioni effettive dell'immagine,
		dopo subisce l'errore della rotazione	*/
	pim->density=ImageDensity(pim->pai) ;
	/*	non effettua i calcoli se sono stati già effettuati	*/
    if (pim->isCalc==FALSE) {
		GravityCentre(pim->pai,&pim->g) ;
		CalculateMoments(pim) ;
		RectSurround(pim) ;
		pim->isCalc=TRUE ;
		pim->isGeom=TRUE ;
		}
	else {  
		/*	non trasforma se è gia stato fatto	*/
		if(!pim->isGeom) {       
   			tr.alfa=-pim->teta ;
   			tr.xOff=-pim->g.x ;
   			tr.yOff=-pim->g.y ;
   			tr.zoom=1. ;
   			GeomOpArray(pim->pai,&tr) ;
	   		pim->isGeom=TRUE ;
			}
		}               
} ;             

/*****************************************/
/* Funzioni per rettangoli e conversioni */
/*****************************************/

/*	Inverte la diagonale del rettangolo	*/
void ChangeWay(RECT *pr) 
{
POINT p ;
	
	p.x=pr->left ;
	p.y=pr->top ;
	pr->left=pr->right ;
	pr->top=pr->bottom ;
	pr->right=p.x ;
	pr->bottom=p.y ;
} ;

/*	Il rettangolo sorgente e di destinazione
	possono avere dimensioni differenti */
void CartesianToScreen(RECT *rcSource, RECT *rcDest,
						POINT * lppt, UINT cPoints)
{
UINT i ; 
double wrate, hrate ;
    
    wrate=1.*(rcDest->right-rcDest->left)/(rcSource->right-rcSource->left) ;
    hrate=1.*(rcDest->bottom-rcDest->top)/(rcSource->bottom-rcSource->top) ;
    for(i=0;i<cPoints;i++) {
    	lppt[i].x=rcDest->left
    		+(int)(wrate*((rcSource->right+rcSource->left)/2.+lppt[i].x)) ;
    	lppt[i].y=rcDest->top
    		+(int)(hrate*((rcSource->top+rcSource->bottom)/2.-lppt[i].y)) ;
    	}
} ;

/*	c.s.	*/
void ScreenToCartesian(RECT *rcSource, RECT *rcDest,
						POINT * lppt, UINT cPoints)
{
UINT i ; 
double wrate, hrate ;
    
    wrate=1.*(rcDest->right-rcDest->left)/(rcSource->right-rcSource->left) ;
    hrate=1.*(rcDest->bottom-rcDest->top)/(rcSource->bottom-rcSource->top) ;
    for(i=0;i<cPoints;i++) {
    	lppt[i].x=rcDest->left
    		+(int)(wrate*(lppt[i].x-(rcSource->right+rcSource->left)/2.)) ;
    	lppt[i].y=rcDest->top
    		+(int)(hrate*((rcSource->top+rcSource->bottom)/2.-lppt[i].y)) ;
    	}
} ;

/*************************/
/* Funzioni per la presa */
/*************************/

/*	Effettua la presa e colloca
	il risultato nel punto indicato	*/
void CatchPoint(PIMAGE pim, RECT *pr, int idx) 
{
long    x, y,
		x1, y1, x2, y2,
		Width, Height ;
double 	tg;                                          
PHBYTE  head ;
PHBYTE 	ptr ;
BYTE	THRS ;
	
	THRS=(BYTE)ThresholdValue() ;

	head = pim->pai->arPointer ;       
	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;

	x=pr->left ;
	if ((int)fabs(pr->right-pr->left)<=1) {
		y=pr->top ;
		if(pr->bottom>pr->top) {
			do { ptr = head+(long)(y*Width+x) ;
				 y++ ;
			} while ((*ptr>THRS)&&(y<pr->bottom)&&(y<Height)) ;
			pim->cp[idx].x=(int)x ;
			pim->cp[idx].y=(int)--y ; }
		else {
			do { ptr = head+(long)(y*Width+x) ;
				 y-- ;
			} while ((y>0)&&(y>pr->bottom)&&(*ptr>THRS)) ;
			pim->cp[idx].x=(int)x ;
			pim->cp[idx].y=(int)++y ; }
		}
	else {
		tg = (pr->bottom-pr->top)/(double)(pr->right-pr->left) ;
		if (pr->right>pr->left) {
			   do { x1=x ;
					y1=(long)(tg*(x1-pr->left)+pr->top) ;
					x2=x+1 ;
					y2=(long)(tg*(x2-pr->left)+pr->top) ;
					if(y2>y1) {
						do { ptr = head+(long)(y1*Width+x1) ;
							 y1++ ;
							} while ((*ptr>THRS)&&(y1<y2)&&(y1<Height)) ;
						if(*ptr<=THRS) {
							pim->cp[idx].x=(int)x1 ;
							pim->cp[idx].y=(int)--y1 ;
							break ; }
						}
					else {
						do { ptr = head+(long)(y1*Width+x1) ;
							 y1-- ;
							} while ((y1>0)&&(y1>y2)&&(*ptr>THRS)) ;
						if(*ptr<=THRS) {
							pim->cp[idx].x=(int)x1 ;
							pim->cp[idx].y=(int)++y1 ;
							break ; }
						}
				x++ ;
				} while ((x<pr->right)&&(x<Width)) ;
			}
		else {
			   do { x1=x ;
					y1=(long)(tg*(x1-pr->left)+pr->top) ;
					x2=x-1 ;
					y2=(long)(tg*(x2-pr->left)+pr->top) ;
					if(y2>y1) {
						do { ptr = head+(long)(y1*Width+x1) ;
							 y1++ ;
							} while ((*ptr>THRS)&&(y1<y2)&&(y1<Height)) ;
						if(*ptr<=THRS) {
							pim->cp[idx].x=(int)x1 ;
							pim->cp[idx].y=(int)--y1 ;
							break ; }
						}
					else {
						do { ptr = head+(long)(y1*Width+x1) ;
							 y1-- ;
							} while ((y1>0)&&(y1>y2)&&(*ptr>THRS)) ;
						if(*ptr<=THRS) {
							pim->cp[idx].x=(int)x1 ;
							pim->cp[idx].y=(int)++y1 ;
							break ; }
						}
					x-- ;
				} while ((x>0)&&(x>pr->right)) ;
			}   
		}
} ;

/*	Effettua la rotazione della
	diagonale del rettangolo	*/
int RotateDiag(PIMAGE pim, RECT *pr, float fRot)
{
double 	angle, tg;                                          
int     x, y, Width, Height ;

	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;
	x=pr->left ;
	y=pr->top ;
	angle=-fRot+atan2(pr->bottom-pr->top,pr->right-pr->left) ;

	/*	riporta all'intervallo [-PI,PI]	*/
	// alfa>2PI -> [0,2PI]
	if(angle>2.*PI) angle=angle-2.*PI ;
	// alfa<-2PI -> [0,2PI]
	if(angle<-2.*PI)  angle=angle+2.*PI ;
	// alfa>PI -> [-PI,0]
	if(angle>PI) angle=2.*PI-angle ;
	// alfa<-PI -> [0,PI] 
	if(angle<-PI) angle=2.*PI+angle ;

	/*	affronta i casi particolari	*/
	if (fabs(angle)<=MR) {
		pr->bottom=pr->top ;
		pr->right=Width ; 
		return 1 ;
		}
	if (fabs(angle-PI/2.)<=MR) {
		pr->right=pr->left ;
		pr->bottom=Height-1 ; 
		return 2 ;
		}
	if (fabs(angle-PI)<=MR) {
		pr->bottom=pr->top ;
		pr->right=0 ; 
		return 3 ;
		}
	if (fabs(angle+PI/2.)<=MR) {
		pr->right=pr->left ;
		pr->bottom=0 ; 
		return 4 ;
		}

	/*	caso generale	*/
	tg=tan(angle) ;
	if ((angle>0)&&(angle<PI/2.)) {
		do{ x++ ;
			y=(int)(tg*(x-pr->left)+pr->top) ; 
			} while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
		if (y>=Height) { 
			y=Height-1 ;
			x=(int)((y-pr->top)/tg+pr->left) ; }
		}
	if ((angle>-PI/2.)&&(angle<0)) {
		do{ x++ ;
			y=(int)(tg*(x-pr->left)+pr->top) ; 
			} while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
		if (y<0) { 
			y=0 ;
			x=(int)((y-pr->top)/tg+pr->left) ; }
		}
	if ((angle>PI/2.)&&(angle<PI)) {
		do{ x-- ;
			y=(int)(tg*(x-pr->left)+pr->top) ; 
			} while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
		if (y>=Height) { 
			y=Height-1 ;
			x=(int)((y-pr->top)/tg+pr->left) ; }
		}
	if ((angle>-PI)&&(angle<-PI/2.)) {
		do{ x-- ;
			y=(int)(tg*(x-pr->left)+pr->top) ; 
			} while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
		if (y<0) { 
			y=0 ;
			x=(int)((y-pr->top)/tg+pr->left) ; }
		}
	            
	pr->right=x ;
	pr->bottom=y ;

	return 0 ;
	
} ;

/*	Assegnato la direzione di base
	effettua la presa su quella e
	sulle direzioni derivate		*/
/*	Questa funzione può essere
	ottimizzata in analogia alla succ.	*/
void CatchMorePoints(PIMAGE pim, RECT *pr) 
{                                
int 	i ;           
RECT	rc ;
PHBYTE  head ;
long    Width, Height ;                              
BYTE	THRS ;
	
	THRS=(BYTE)ThresholdValue() ;

	head = pim->pai->arPointer ;       
	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;

	/*	presa esterna	*/
	if (head[(long)(pr->bottom*Width+pr->right)]>THRS) {
	 	pim->catchdir=1 ;
	 	pim->cp[0].x=pr->left ;
	 	pim->cp[0].y=pr->top ;
	 	/* cambia la direzione	*/
	 	ChangeWay(pr) ;
	 	CatchPoint(pim,pr,1) ;
	 	ChangeWay(pr) ;
	 	if(pim->cpnum==2) {
			RotateDiag(pim,pr,(float)PI) ;	 		
		 	ChangeWay(pr) ;
		 	CatchPoint(pim,pr,2) ;
	 		}
	 	else {
			for(i=1;i<pim->cpnum;i++) {
			 	RotateDiag(pim,pr,pim->cpangle[i]) ;
			 	ChangeWay(pr) ;
			 	CatchPoint(pim,pr,i+1) ;
			 	ChangeWay(pr) ;
			 	} ;
			}
	 	}      
	/*	presa interna	*/
	else {
	 	pim->catchdir=0 ;
	 	pim->cp[0].x=pr->left ;
	 	pim->cp[0].y=pr->top ;
	 	CatchPoint(pim,pr,1) ;
	 	if(pim->cpnum==2) {
			RotateDiag(pim,pr,(float)PI) ;	 		
		 	CatchPoint(pim,pr,2) ;
	 		}
	 	else {
			for(i=1;i<pim->cpnum;i++) {
			 	RotateDiag(pim,pr,pim->cpangle[i]) ;
			 	CatchPoint(pim,pr,i+1) ;
			 	} ;
			}
		}
	
	rc.top=rc.left=0 ;
	rc.bottom=(int)pim->pai->arHeight ;
	rc.right=(int)pim->pai->arWidth ;
	ScreenToCartesian(&rc,&rc,pim->cp,pim->cpnum+1) ;
	
	pim->isCatch=TRUE ;
			
} ;

/*	Analoga alla precedente non
	controlla il tipo di presa	*/
void CatchForcedPoints(PIMAGE pim, RECT *pr) 
{                                
int 	i ;           
RECT	rc ;
PHBYTE  head ;
long    Width, Height ;

	head = pim->pai->arPointer ;       
	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;

 	pim->cp[0].x=pr->left ;
 	pim->cp[0].y=pr->top ;
 	if(pim->catchdir) ChangeWay(pr) ;
 	CatchPoint(pim,pr,1) ;
 	if(pim->catchdir) ChangeWay(pr) ;
	for(i=1;i<pim->cpnum;i++) {
	 	RotateDiag(pim,pr,pim->cpangle[i]) ;
	 	if(pim->catchdir) ChangeWay(pr) ;
	 	CatchPoint(pim,pr,i+1) ;
	 	if(pim->catchdir) ChangeWay(pr) ;
	 	} ;
	
	rc.top=rc.left=0 ;
	rc.bottom=(int)pim->pai->arHeight ;
	rc.right=(int)pim->pai->arWidth ;
	ScreenToCartesian(&rc,&rc,pim->cp,pim->cpnum+1) ;
	pim->isCatch=TRUE ;
			
} ;

/*	Trasforma i punti di presa dal riferimento
	solidale all'immagine normalizzata al riferimento
	della nuova immagine dello stesso tipo	*/
void TransCatchPoints(PIMAGE pNew, PIMAGE pOld, BOOL yMirror)
{
int  i ;
RECT rc, base ;

	rc.left=pOld->cp[0].x+(int)pNew->g.x ;
	rc.top=pOld->cp[0].y+(int)pNew->g.y ;
	rc.right=pOld->cp[1].x+(int)pNew->g.x ;
	rc.bottom=pOld->cp[1].y+(int)pNew->g.y ;
	
	base.left=base.top=0 ;
	base.right=(int)pNew->pai->arWidth ;
	base.bottom=(int)pNew->pai->arHeight ;

	if(!yMirror) {
		rc.left=(int)((rc.left-(int)pNew->g.x)*cos(pNew->teta))
					-(int)((rc.top-(int)pNew->g.y)*sin(pNew->teta))
					+(int)pNew->g.x ;
		rc.top=(int)((rc.left-(int)pNew->g.x)*sin(pNew->teta))
					+(int)((rc.top-(int)pNew->g.y)*cos(pNew->teta))
					+(int)pNew->g.y ;
		CartesianToScreen(&base,&base,(LPPOINT)&rc,2) ;
		RotateDiag(pNew,&rc,(float)pNew->teta) ;
	    pNew->cpnum=pOld->cpnum ;
	    hmemcpy(pNew->cpangle,pOld->cpangle,(pNew->cpnum+1)*sizeof(float)) ;
	    }
	else {           
		/*	rotazione e riflessione	*/
		rc.left=(int)((rc.left-(int)pNew->g.x)*cos(pNew->teta))
					+(int)((rc.top-(int)pNew->g.y)*sin(pNew->teta))
					+(int)pNew->g.x ;
		rc.top=(int)((rc.left-(int)pNew->g.x)*sin(pNew->teta))
					-(int)((rc.top-(int)pNew->g.y)*cos(pNew->teta))
					+(int)pNew->g.y ;
		CartesianToScreen(&base,&base,(LPPOINT)&rc,2) ;
		RotateDiag(pNew,&rc,(float)pNew->teta) ;
	    pNew->cpnum=pOld->cpnum ;                     
	    /*	inverte l'ordine degli angoli	*/
	    for(i=0;i<(pNew->cpnum+1);i++)
	    	pNew->cpangle[i]=pOld->cpangle[pNew->cpnum-i] ;
		}
	
	// catchdir: TRUE esterno 
	pNew->catchdir=pOld->catchdir ;
	CatchForcedPoints(pNew,&rc) ;

} ;

void PixelToMetric(PTRSET pSet, PIMAGE pim)
{
int i ;                                          
double  XS, YS, 
		XO, YO,
		B ;

	XO = pSet->infometric.xorg ;
	YO = pSet->infometric.yorg ;
	XS = pSet->infometric.xscale ;
	YS = pSet->infometric.yscale ;
	B  = pSet->infometric.angle ;
	pim->rInfo.gamma=pim->teta+B ;
	pim->rInfo.baric.x=XS*pim->g.x+XO ;
	pim->rInfo.baric.y=YS*pim->g.y+YO ;
	for(i=0;i<pim->cpnum+1;i++) {
		pim->rInfo.rcp[i].x=(XS*pim->cp[i].x-pim->rInfo.baric.x)*cos(B)
							-(YS*pim->cp[i].y-pim->rInfo.baric.y)*sin(B)
							+pim->rInfo.baric.x ;
		pim->rInfo.rcp[i].y=(XS*pim->cp[i].x-pim->rInfo.baric.x)*sin(B)
							+(YS*pim->cp[i].y-pim->rInfo.baric.y)*cos(B)
							+pim->rInfo.baric.y ;
		}		
}

void MetricConversion(PTRSET pset, LPPOINT pt)
{                                               
int c ;
char buf[36],path[PATHMAX] ;
IMETRIC	tIm ;

	GetIniPath(path) ;
	c=GetPrivateProfileString("Calibration", "Xpos", "0\0", buf, 36, path) ;
	tIm.xorg=(float)atof(buf) ;
	c+=GetPrivateProfileString("Calibration", "Ypos", "0\0", buf, 36, path) ;
	tIm.yorg=(float)atof(buf) ;
	c+=GetPrivateProfileString("Calibration", "Xlen", "100\0", buf, 36, path) ;
	tIm.xscale=(float)atof(buf) ;
	c+=GetPrivateProfileString("Calibration", "Ylen", "100\0", buf, 36, path) ;
	tIm.yscale=(float)atof(buf) ;
	c+=GetPrivateProfileString("Calibration", "Gamma", "0\0", buf, 36, path) ;
	tIm.angle=(float)atof(buf) ;                   
	pset->infometric.angle=(float)(tIm.angle+atan2(pt[1].y-pt[0].y,pt[1].x-pt[0].x)) ;
	if(pset->infometric.angle>2.*PI) pset->infometric.angle=(float)(pset->infometric.angle-2.*PI) ;
	if(pset->infometric.angle<0.) pset->infometric.angle=(float)(2.*PI-pset->infometric.angle) ;
	pset->infometric.xorg=tIm.xorg ;
	pset->infometric.yorg=tIm.yorg ;
	pset->infometric.xscale=(float)(tIm.xscale/pow(pow(pt[1].y-pt[0].y,2.)+pow(pt[1].x-pt[0].x,2.),.5)) ;
	pset->infometric.yscale=(float)(tIm.yscale/pow(pow(pt[2].y-pt[0].y,2.)+pow(pt[2].x-pt[0].x,2.),.5)) ;
}

/*********************************/
/*   Funzioni per cursorproc e   */
/* completamento della rotazione */
/*********************************/

/*	modulo intero	*/
int modulus(int x, int y)
{   
	return (int)pow(pow(x,2)+pow(y,2),.5) ;
} ;

/*	argomento in gradi	*/
int argument(int x, int y)
{   
double val ;
	val = atan2(y,x) ;
	return (int)(val/PI*180.) ;
} ;

/*	completa l'angolo giro	*/
float CompleteRot(int num, float *angle) 
{
int i ;
double val ;
double PI=acos(-1) ;
	
	val=0 ;
	for(i=1;i<num;i++) 
		val+=angle[i] ;
	if(val>2.*PI)
		return 0 ;
	else {
		angle[0]=(float)(2.*PI-val) ;
		return angle[0] ;
		}
} ;

