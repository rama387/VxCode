 
/****************/
/* rec_bkpx.cpp */
/* rete neurale */
/****************/

#include "rec_defs.h"
#include "resource.h" 
#include "rec_mtrx.h"              
#include "rec_sub.h"
#include "rec_draw.h"

#include <stdlib.h>   
#include <stdio.h>   
#include <string.h>
#include <time.h>
#include <math.h>
#include <float.h>

#define MAXTRY	32

#include "rec_bkpx.hpp"

#define SetWaitCur(hwnd)	SetClassLong((hwnd),GCL_HCURSOR,(WORD)LoadCursor(NULL,IDC_WAIT)) ;
#define SetArrowCur(hwnd)	SetClassLong((hwnd),GCL_HCURSOR,(WORD)LoadCursor(NULL,IDC_ARROW)) ;

/*//////////////////////////////////*/
/*			Funzioni varie			*/
/*//////////////////////////////////*/

/*	Crea dagli invarianti la matrice di input	*/
PMATRIX MakeNetworkInput(PTRSET pSet)  
{      
int     i, j ;  
PMATRIX pmat ;           
PIMAGE  pim ;
	
	pim=pSet->pFirstImage ;
	pmat=AllocMat(pSet->bparm.input_nodes, pSet->images) ;
	if(pmat==NULL) return NULL ;
	for(i=0;i<pSet->images;i++) {
		for(j=0;j<pSet->bparm.input_nodes;j++) 
			Set(pmat,j,i,pim->phi[j]) ;
		pim=pim->lpNext ;
		}                       
	return pmat ;
} ;

/*	Crea la matrice di output: matrice
	diagonale quadrata dei vettori d'input	*/
PMATRIX MakeNetworkTarget(PMATRIX pInput)
{      
int     i, j ;  
PMATRIX pmat ;           
	
	pmat=AllocMat(pInput->nc, pInput->nc) ;
	if(pmat==NULL) return NULL ;
	for(i=0;i<pInput->nc;i++) 
		for(j=0;j<pInput->nc;j++) 
			Set(pmat,i,j,( i==j ? 1 : 0 )) ;
	return pmat ;
} ;                         

/*	Alloca la memoria per le 
	matrici dei pesi e bias	*/
BOOL AllocPatWB(PTRSET pSet, DWORD rc, int layer) 
{
long	nr, nc ;

	nr=LOWORD(rc) ;
	nc=HIWORD(rc) ;
	pSet->pm[2*(layer-1)]=AllocMat(nr,nc) ;
	pSet->pm[2*(layer-1)+1]=AllocMat(nr,1) ;
	
	return TRUE ;
} ;

/*//////////////////////////////////*/
/*			Variabili globali		*/
/*//////////////////////////////////*/

extern  HINSTANCE hInst ;

long  PASCAL  PauseProc(HWND hDialog, UINT message, UINT wParam, LONG lParam) ;

HWND	hCaller ;
PTRSET	pBackSet ;   
ULONG	epoch, reclen ;
double	err_ss, err_mm,
		err_max, MOMENTUM ;
PMATRIX mxInput, mxTarget ;
PMATRIX mxOut[3], mxTOut[3] ;
PMATRIX mxErr, mxTErr ;
TLayer   **pLayer ;
TPresent **pPresent ;      

#define LAYERS (pBackSet->bparm.layers-1)     
#define	COMPS (pBackSet->bparm.input_nodes)  
#define	VECTS (pBackSet->images)  
#define HIDS (pBackSet->bparm.hidden_nodes)
#define	LAY1 (pBackSet->bparm.lay1)
#define	LAY2 (pBackSet->bparm.lay2) 
#define	LAY3 (pBackSet->bparm.lay3) 

/*//////////////////////////////////*/
/*			BackPropagation			*/
/*//////////////////////////////////*/

/*	Salva nel patset le matrici	*/
int BackStore()
{
	pLayer[0]->savewb(&(pBackSet->pm[0])) ;
	if(LAYERS>=1)
		pLayer[1]->savewb(&(pBackSet->pm[2])) ;
	if(LAYERS==2)
		pLayer[2]->savewb(&(pBackSet->pm[4])) ;
	
	return 1 ;
} ;

/*	Libera la memoria degli strati	*/
int BackFree()
{   
int i ;
	
	for(i=0;i<pBackSet->bparm.layers;i++) {
		delete pLayer[i] ;
		delete pPresent[i] ; }
	GFP(pLayer) ;
	GFP(pPresent) ;

	return 1 ;
} ;

/*	Salva un patset temporaneo:
	nome identico, estensione tmp	*/
void SaveTempSet()
{
int		c ;
PATSET 	TempSet ;

	hmemcpy(&TempSet,pBackSet,sizeof(PATSETHDR)) ;
	c=_fstrcspn(pBackSet->psFileName,"\0")-3 ;
	hmemcpy(TempSet.psFileName, pBackSet->psFileName, c) ;
	hmemcpy(TempSet.psFileName+c,"TMP\0",4) ;     
	TempSet.pFirstImage=pBackSet->pFirstImage ;

	AllocPatWB(&TempSet,pLayer[0]->sizewb(),1) ;
    pLayer[0]->savewb(&(TempSet.pm[0])) ;
	if(LAYERS>=1) {
		AllocPatWB(&TempSet,pLayer[1]->sizewb(),2) ;
        pLayer[1]->savewb(&(TempSet.pm[2])) ; }
	if(LAYERS==2) {
		AllocPatWB(&TempSet,pLayer[2]->sizewb(),3) ;
        pLayer[2]->savewb(&(TempSet.pm[4])) ; }	/*	[fix 2026-12-08]	era pLayer[1]	*/
		
	SaveSet(&TempSet) ;
	for(c=0;c<2*TempSet.bparm.layers;c++)
		FreeMat(TempSet.pm[c]) ;
	
}                

/*	Aggiorna il plot dell'errore	*/
void BackDisp()
{
ULONG ddisp ;	    

	pBackSet->cstat.reached_mmerr=(float)err_mm ;
	pBackSet->cstat.reached_sserr=(float)err_ss ;
	pBackSet->cstat.disp_trained++ ;     
	ddisp=pBackSet->cstat.disp_trained-pBackSet->start_disp ;
	pBackSet->record[ddisp%reclen]=(float)err_ss ;
	if((ddisp%reclen)==(reclen-1))
		WriteCurrentErrorWMF(pBackSet) ;
	InvalidateRect(hCaller,NULL,TRUE) ;
	UpdateWindow(hCaller) ; 
} ;
    
/*	Aggiorna la cronistoria	*/
int BackLog(BOOL ss)
{
char   path[PATHMAX] ;
time_t ltime ;
FILE  *fp ;
UINT   rv ;
	
	rv=0 ;
	GetLogPath(path) ;
	fp=fopen(path, "a") ;
	if(fp!=NULL) {
		time( &ltime );  
		if(ss==TRUE) {
			rv=fprintf(fp,"\nSTART %s on %s",
				pBackSet->psFileName, ctime(&ltime) );                        
			rv+=fprintf(fp,"\tElements:%d Layers:%d Input_nodes:%d ",
				pBackSet->images,pBackSet->bparm.layers,pBackSet->bparm.input_nodes );      
			if(pBackSet->bparm.layers==3)
				rv+=fprintf(fp,"Hidden_nodes:%d (", pBackSet->bparm.hidden_nodes );      
			else
				rv+=fprintf(fp,"(" );      
	   		switch(pBackSet->bparm.layers) {
	   			case 3:
	   				rv+=fprintf(fp,"Lay3:%s, ",(!LAY3 ?"lin":"sig")) ;
	   			case 2:
	   				rv+=fprintf(fp,"Lay2:%s, ",(!LAY2 ?"lin":"sig")) ;
	   			case 1:
	   				rv+=fprintf(fp,"Lay1:%s)\n",(!LAY1 ?"lin":"sig")) ;
	   			}                              
	   		}
	   	else {
			rv=fprintf(fp,"\nSTOP %s on %s",
				pBackSet->psFileName, ctime(&ltime)) ;                                       
			rv+=fprintf(fp,"\tEpoch:%lu ErrMin:%g Lrate:%g\n",
				pBackSet->cstat.disp_trained*pBackSet->bparm.disp_freq,
				pBackSet->cstat.mini_sserr,pBackSet->bparm.learn_rate) ; }
	    fclose(fp) ;
		}
	return rv ;
}			

/*	Costruisce un nuovo network	*/
BOOL NewWeightBias(PMATRIX *mxVect)
{
long	nr, nc ;
char	buf[256], path[PATHMAX] ;
UINT	max_try, ini_try, cur_try ;
double 	err_min ;
PMATRIX	pm[3][2] ;
HCURSOR	hCur ;

	/* Ricava dall'ini il max num di prove	*/	
	GetIniPath(path) ;
	ini_try=GetPrivateProfileInt("Global", "MaxTry", MAXTRY, path) ;
	
	/*  Definisce gli obiettivi ed
		alloca le matrici private	*/
	pLayer=(TLayer **)GAP(pBackSet->bparm.layers*sizeof(void  *)) ;
	switch(LAYERS) {
		case 0:
			pLayer[0] = new TLayer(VECTS,mxInput,LAY1) ;  
			mxOut[0]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 1:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(VECTS,mxOut[0],LAY2) ;	
			mxOut[1]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 2:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(HIDS,mxOut[0],LAY2) ;	
			mxOut[1]=AllocMat(HIDS,VECTS) ;
			pLayer[2] = new TLayer(VECTS,mxOut[1],LAY3) ;	
			mxOut[2]=AllocMat(VECTS,VECTS) ;
		  break ;
		}		
    mxErr=AllocMat(mxOut[LAYERS]->nr,mxOut[LAYERS]->nc) ;

	/*	Alloca pesi e bias temporanei	*/
	nr=LOWORD(pLayer[0]->sizewb()) ;
	nc=HIWORD(pLayer[0]->sizewb()) ;
	pm[0][0]=AllocMat(nr,nc) ;
	pm[0][1]=AllocMat(nr,1) ;
	if(LAYERS>=1) {
		nr=LOWORD(pLayer[1]->sizewb()) ;
		nc=HIWORD(pLayer[1]->sizewb()) ;
		pm[1][0]=AllocMat(nr,nc) ;
		pm[1][1]=AllocMat(nr,1) ;	}
	if(LAYERS==2) {	
		nr=LOWORD(pLayer[2]->sizewb()) ;
		nc=HIWORD(pLayer[2]->sizewb()) ;
		pm[2][0]=AllocMat(nr,nc) ;
		pm[2][1]=AllocMat(nr,1) ;	}

	/*	Inizializza i valori delle matrici	*/
	hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
	srand((unsigned)time(NULL)) ;  
	pLayer[0]->random() ;
	pLayer[0]->transfer(mxOut[0],mxInput) ;
	if(LAYERS>=1) {
		pLayer[1]->random() ;
		pLayer[1]->transfer(mxOut[1],mxOut[0]) ;	}
	if(LAYERS==2) {
		pLayer[2]->random() ;
		pLayer[2]->transfer(mxOut[2],mxOut[1]) ;   }
	Diff(mxErr,mxTarget,mxOut[LAYERS]) ;
	err_ss=SumSqr(mxErr) ;

	/*	Registra le matrici nelle temp	*/ 
	pLayer[0]->savewb(pm[0]) ;
	if(LAYERS>=1) 
        pLayer[1]->savewb(pm[1]) ;
	if(LAYERS==2) 
        pLayer[2]->savewb(pm[2]) ;
	SetCursor(hCur) ;
	
	/*	While sul minimo errore	*/
	cur_try=0 ;
	max_try=ini_try ;
	err_min=err_ss ;              

	/* 	etichetta 	*/
	repeat:
	hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
	while(cur_try<max_try) {
		/*	[fix 2026-12-08]	il reseed ad ogni tentativo replicava gli stessi
			pesi di partenza fra tentativi nello stesso secondo:
			l'inizializzazione unica resta prima del ciclo	*/
		pLayer[0]->random() ;
		pLayer[0]->transfer(mxOut[0],mxInput) ;
		if(LAYERS>=1) {
			pLayer[1]->random() ;
			pLayer[1]->transfer(mxOut[1],mxOut[0]) ;	}
		if(LAYERS==2) {
			pLayer[2]->random() ;
			pLayer[2]->transfer(mxOut[2],mxOut[1]) ;   }
		Diff(mxErr,mxTarget,mxOut[LAYERS]) ;
		err_ss=SumSqr(mxErr) ;
		if(err_ss<err_min) {
			pLayer[0]->savewb(pm[0]) ;
			if(LAYERS>=1) 
                pLayer[1]->savewb(pm[1]) ;
			if(LAYERS==2) 
                pLayer[2]->savewb(pm[2]) ;
			err_min=err_ss ; }
		cur_try++ ;
		}                                                                                                    
	SetCursor(hCur) ;
	sprintf(buf,
		"L'errore %g è stato raggiunto dopo %d tentativi.\nIl valore risulta soddisfacente?",
		err_min,max_try) ;
	if(IDNO==MessageBox(hCaller,buf,"Richiesta",MB_YESNO | MB_ICONQUESTION)) {
		max_try+=ini_try ;
		goto repeat ; } 
	err_ss=err_min ;

	/*	Copia nei layer le matrici	*/
    pLayer[0]->loadwb(pm[0]) ;
	FreeMat(pm[0][0]) ;
	FreeMat(pm[0][1]) ;
	if(LAYERS>=1) {
        pLayer[1]->loadwb(pm[1]) ;
		FreeMat(pm[1][0]) ;
		FreeMat(pm[1][1]) ;		}
	if(LAYERS==2) {
        pLayer[2]->loadwb(pm[2]) ;
		FreeMat(pm[2][0]) ;
		FreeMat(pm[2][1]) ;		}

	/*	Alloca e copia nel patset le matrici	*/
	AllocPatWB(pBackSet,pLayer[0]->sizewb(),1) ;
    pLayer[0]->savewb(&(pBackSet->pm[0])) ;
	if(LAYERS>=1) {
		AllocPatWB(pBackSet,pLayer[1]->sizewb(),2) ;
        pLayer[1]->savewb(&(pBackSet->pm[2])) ; }
	if(LAYERS==2) {
		AllocPatWB(pBackSet,pLayer[2]->sizewb(),3) ;
        pLayer[2]->savewb(&(pBackSet->pm[4])) ; }
	err_mm=MinMax(mxErr) ;
	
	/*	Scrive su disco le matrici	*/
	WriteMatrix("input.mat",mxInput) ;
	pLayer[0]->writewb("w1.mat","b1.mat") ;
	if(LAYERS>=1) 
		pLayer[1]->writewb("w2.mat","b2.mat") ;
	if(LAYERS==2) 
		pLayer[2]->writewb("w3.mat","b3.mat") ;
		
	/*	Esporta i target	*/
	mxVect[0]=mxOut[0] ;
	if(LAYERS>=1)
		mxVect[2]=mxOut[1] ;
	if(LAYERS==2)
		mxVect[4]=mxOut[2] ;
	
	return TRUE ;
} ;

/*	Carica dal patset inl network   */
int LoadWeightBias(PMATRIX *mxVect)
{
	/*	Alloca	gli strati	*/
	pLayer=(TLayer **)GAP(pBackSet->bparm.layers*sizeof(void  *)) ;

	switch(LAYERS) {
		case 0:
			pLayer[0] = new TLayer(VECTS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 1:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(VECTS,mxOut[0],LAY2) ;	
			pLayer[1]->loadwb(&(pBackSet->pm[2])) ;
			mxOut[1]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 2:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(HIDS,mxOut[0],LAY2) ;	
			pLayer[1]->loadwb(&(pBackSet->pm[2])) ;
			mxOut[1]=AllocMat(HIDS,VECTS) ;
			pLayer[2] = new TLayer(VECTS,mxOut[1],LAY3) ;	
			pLayer[2]->loadwb(&(pBackSet->pm[4])) ;
			mxOut[2]=AllocMat(VECTS,VECTS) ;
		  break ;
		}		
	mxErr=AllocMat(mxOut[LAYERS]->nr,mxOut[LAYERS]->nc) ;

	/*	Effettua il primo trasferimento	*/
	pLayer[0]->transfer(mxOut[0],mxInput) ;
	if(LAYERS>=1) 
		pLayer[1]->transfer(mxOut[1],mxOut[0]) ;
	if(LAYERS==2) 
		pLayer[2]->transfer(mxOut[2],mxOut[1]) ;
	Diff(mxErr,mxTarget,mxOut[LAYERS]) ;
	err_ss=SumSqr(mxErr) ;
	err_mm=MinMax(mxErr) ;

	/*	Scrive le matrici su disco	*/
	WriteMatrix("input.mat",mxInput) ;
	pLayer[0]->writewb("w1.mat","b1.mat") ;
	if(LAYERS>=1) 
		pLayer[1]->writewb("w2.mat","b2.mat") ;
	if(LAYERS==2) 
		pLayer[2]->writewb("w3.mat","b3.mat") ;

	/*	Esporta gli output	*/
	mxVect[0]=mxOut[0] ;
	if(LAYERS>=1)
		mxVect[2]=mxOut[1] ;
	if(LAYERS==2)
		mxVect[4]=mxOut[2] ;

	return 0 ;
} ;

/*	Presentazione	*/
int BackPresent(PMATRIX *mxVect)
{                      

	if(LAYERS==2) {
        pLayer[2]->deltatrans(mxVect[4],mxErr) ;        
        pLayer[1]->deltatrans(mxVect[2],pLayer[2]->deltaerr()) ;
        pLayer[0]->deltatrans(mxVect[0],pLayer[1]->deltaerr()) ; }
	if(LAYERS==1) {
        pLayer[1]->deltatrans(mxVect[2],mxErr) ;
        pLayer[0]->deltatrans(mxVect[0],pLayer[1]->deltaerr()) ; }
	if(LAYERS==0) {
        pLayer[0]->deltatrans(mxVect[0],mxErr) ; }
	

	/*	Alloca	gli strati	*/
	pPresent=(TPresent **)GAP(pBackSet->bparm.layers*sizeof(void  *)) ;
	switch(LAYERS) {
		case 0:
			pPresent[0] = new TPresent(VECTS,mxInput,LAY1) ;  
			mxTOut[0]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 1:
			pPresent[0] = new TPresent(COMPS,mxInput,LAY1) ;  
			mxTOut[0]=AllocMat(COMPS,VECTS) ;
			pPresent[1] = new TPresent(VECTS,mxOut[0],LAY2) ;	
			mxTOut[1]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 2:
			pPresent[0] = new TPresent(COMPS,mxInput,LAY1) ;  
			mxTOut[0]=AllocMat(COMPS,VECTS) ;
			pPresent[1] = new TPresent(HIDS,mxOut[0],LAY2) ;	
			mxTOut[1]=AllocMat(HIDS,VECTS) ;
			pPresent[2] = new TPresent(VECTS,mxOut[1],LAY3) ;	
			mxTOut[2]=AllocMat(VECTS,VECTS) ;
		  break ;
		}		
	mxTErr=AllocMat(mxTOut[LAYERS]->nr,mxTOut[LAYERS]->nc) ;
	
	return 0 ;
} ;

/*	Calcolo	*/
int BackCalculus()
{                   
double	err_tss ;
PMATRIX mxV[6] ;    

	/*	Apprendimento	*/
	pLayer[0]->learnbpm(mxInput,pBackSet->bparm.learn_rate,MOMENTUM) ;
	if(LAYERS>=1)
		pLayer[1]->learnbpm(mxOut[0],pBackSet->bparm.learn_rate,MOMENTUM) ;
	if(LAYERS==2)
		pLayer[2]->learnbpm(mxOut[1],pBackSet->bparm.learn_rate,MOMENTUM) ;
		
	MOMENTUM=pBackSet->bparm.momentum ;		
	
	/*	Aggiornamento pesi e bias	*/
	pPresent[0]->impsumwb(pLayer[0]->exportwb(mxV,TRUE)) ;
	if(LAYERS>=1)
		pPresent[1]->impsumwb(pLayer[1]->exportwb(mxV,TRUE)) ;
	if(LAYERS==2)
		pPresent[2]->impsumwb(pLayer[2]->exportwb(mxV,TRUE)) ;

	/*	Trasferimento	*/
	pPresent[0]->transfer(mxTOut[0],mxInput) ;
	if(LAYERS>=1)
		pPresent[1]->transfer(mxTOut[1],mxTOut[0]) ;
	if(LAYERS==2)
		pPresent[2]->transfer(mxTOut[2],mxTOut[1]) ;

	/*	Sum squared error temporaneo	*/
	Diff(mxTErr,mxTarget,mxTOut[LAYERS]) ;
	err_tss=SumSqr(mxTErr) ;                                          
		
	/*	Controllo sul valore temporaneo	*/
	if(err_tss>(pBackSet->bparm.err_ratio*err_ss)) {
		/* 	Diminuisce il learning rate	*/
		pBackSet->bparm.learn_rate=pBackSet->bparm.learn_rate*pBackSet->bparm.lr_dec ;
		/*	Annulla il momento	*/
		MOMENTUM=0 ;
		}
	else {
		/*	Aumenta il learning rate	*/
		if (err_tss<err_ss)
			pBackSet->bparm.learn_rate=pBackSet->bparm.learn_rate*pBackSet->bparm.lr_inc ;	
        /*	Copia le matrici di presentazione	*/
        pLayer[0]->loadwb(pPresent[0]->exportwb(mxV)) ;    
		if(LAYERS>=1)
            pLayer[1]->loadwb(pPresent[1]->exportwb(mxV)) ;
		if(LAYERS==2)
            pLayer[2]->loadwb(pPresent[2]->exportwb(mxV)) ;
		Copy(mxErr,mxTErr) ;
		/* Copia le matrici di uscita	*/		
		Copy(mxOut[0],mxTOut[0]) ;
		if(LAYERS>=1)
			Copy(mxOut[1],mxTOut[1]) ;
		if(LAYERS==2)
			Copy(mxOut[2],mxTOut[2]) ;
		err_ss=err_tss ;
		/*	Propagazione inversa	*/
		if(LAYERS==2) {
            pLayer[2]->deltatrans(mxOut[2],mxErr) ;        
            pLayer[1]->deltatrans(mxOut[1],pLayer[2]->deltaerr()) ;
            pLayer[0]->deltatrans(mxOut[0],pLayer[1]->deltaerr()) ; }
		if(LAYERS==1) {
            pLayer[1]->deltatrans(mxOut[1],mxErr) ;        
            pLayer[0]->deltatrans(mxOut[0],pLayer[1]->deltaerr()) ; }
		if(LAYERS==0) {
            pLayer[0]->deltatrans(mxOut[0],mxErr) ; }
		}		
	/*	Calcola il massimo dell'errore	*/
	err_mm=MinMax(mxErr) ;                  
	/*	Salva l'errore minimo */
	pBackSet->cstat.mini_sserr=(float)min(pBackSet->cstat.mini_sserr,err_ss) ;
	
	return 0 ;
} ;                  

/*	Inizializzazione	*/
int BackPropInit(HWND hwnd, PTRSET pSet)
{                   
PMATRIX mxV[6] ;    

	/*	Costanti	*/
	hCaller=hwnd ;
	pBackSet=pSet ;           
	/*	Lunghezza del record dell'errore	*/
	reclen=(int)ceil(1.*pSet->bparm.max_epoch/pSet->bparm.disp_freq) ;
	/*	Allocazione del record	*/
	if(pBackSet->record!=NULL) GFP(pBackSet->record) ;
	pBackSet->record=(float *)GlobalAllocPtr(GHND,reclen*sizeof(float)) ;
	if(pBackSet->record==NULL) return 0 ; 
	/*	Matrici di input ed output	*/
	mxInput=MakeNetworkInput(pBackSet) ;
	mxTarget=MakeNetworkTarget(mxInput) ;               
	/*	Controllo sul numero dei neuroni dello strato interno	*/
	if(pBackSet->bparm.hidden_nodes==0)
		pBackSet->bparm.hidden_nodes=(BYTE)pBackSet->images ;	
	/*	Caricamento e inizializzazione	*/
	if(!pBackSet->isWBMatrix) {
		epoch=0 ;
		pBackSet->start_disp=0L ;
		pBackSet->isWBMatrix=NewWeightBias(mxV) ;
		}
	else {                   
		if(!pBackSet->isGoal) {         
			if(IDYES==MessageBox(hCaller,
				"Reinizializzare pesi e bias?","Network",
				MB_ICONQUESTION | MB_YESNO )) {
					epoch=0 ;                                          
					NewWeightBias(mxV) ;
					pBackSet->start_disp=0L ;
					pBackSet->cstat.disp_trained=0L ;
					pBackSet->cstat.mini_sserr=FLT_MAX ;
				}
			else {
				LoadWeightBias(mxV) ;
				epoch=pBackSet->cstat.disp_trained*pBackSet->bparm.disp_freq ;
				pBackSet->start_disp=pBackSet->cstat.disp_trained ;
				}
			}
		else
			return 0 ;
		}    
	pBackSet->isModif=TRUE ;
	MOMENTUM=0 ;
	BackPresent(mxV) ;       
	BackDisp() ;                                     
	SetWaitCur(hCaller) ;
	
	/* 	Valore oltre il quale vi è il rischio
		di un aumento abnorme dell'errore		*/
	err_max=err_ss*10. ;
	BackLog(TRUE) ;
	
	return 1 ;
} ;          

/*	Passo di calcolo;
	il valore di ritorno
		0 sospende il calcolo
		1 continua il calcolo	*/
BOOL BackPropEpoch(BOOL bSuspend)
{
int 	rv ;
static PROC	lpfnPauseProc ;

	/*	Controllo sul flag di pausa	*/
	if(!bSuspend) {                     
		/*	Controllo sull'errore	*/
		if(err_mm>pBackSet->bparm.err_goal) {
			/*	Controllo sulle epoche	*/
			if(epoch<pBackSet->bparm.max_epoch) {
				epoch++ ; 
				/*	Calcolo	*/
				BackCalculus() ;      
				/*	Errore massimo	*/          
				if (err_ss>err_max)
					MOMENTUM=0. ;     
				/*	Aggiornamento video	*/
				if (!(epoch%pBackSet->bparm.disp_freq))
					BackDisp() ;          
				/*	Salvataggio temporaneo	*/
				if (!(epoch%pBackSet->bparm.save_freq))
					SaveTempSet() ;
				return 1 ;
				}
			else {
				/*	Richiesta di raddoppio	*/
				if(pBackSet->bparm.ask_double==TRUE) {
					if(IDYES==MessageBox(hCaller,
							"L'errore non è stato raggiunto.\nRaddoppiare il massimo numero di epoche?",
							"Network",MB_ICONQUESTION | MB_YESNO)) {
						pBackSet->bparm.max_epoch=2*pBackSet->bparm.max_epoch ;
						return 1 ; 
						}
					else {
						return 0 ;                   
						SetArrowCur(hCaller) ;
						}
					}
				else {
					pBackSet->bparm.max_epoch=2*pBackSet->bparm.max_epoch ;					
					return 1 ;
					}
				}       
			}
		else {          
			/*	Raggiungimento dell'obiettivo	*/
			MessageBeep(0XFFFFFFFF) ;             
			BackDisp() ;
			MessageBox(hCaller, "L'obiettivo è stato raggiunto.",
					"Network", MB_ICONINFORMATION | MB_OK ) ;
			pBackSet->isGoal = TRUE ;
			BackStore() ;                   
			WriteCurrentErrorWMF(pBackSet) ;
			BackFree() ;
			BackLog(FALSE) ;
			SetArrowCur(hCaller) ;
			return 0 ;
			}
		}
	else {                        
		/*  DialogBox di pausa	*/
		SetArrowCur(hCaller) ;
		lpfnPauseProc=MakeProcInstance((PROC)PauseProc, hInst) ;
		rv=DialogBoxParam(hInst, "BACKPAUSEBOX", hCaller,
			(DLGPROC)lpfnPauseProc, (LPARAM)pBackSet) ;
		FreeProcInstance(lpfnPauseProc ) ;
		PaintStatusMsg(hCaller,rv) ;
		switch(rv) {
			case ID_QUIT:		// Esci senza registrare
				BackFree() ;
				BackLog(FALSE) ;
				return 0 ;
			case ID_STOREXIT:	// Registra ed esci
				BackStore() ;
				BackFree() ;
				WriteCurrentErrorWMF(pBackSet) ;
				BackLog(FALSE) ;
				return 0 ;
			case ID_STORE:		// Registra e continua
				BackStore() ;
				SetWaitCur(hCaller) ;
				return 1 ;
			case ID_CONTINUE:	// Continua
				SetWaitCur(hCaller) ;
				return 1 ;
			}
		}
	return 0 ;
} ;

/*//////////////////////////////////*/
/*			Classificazione			*/
/*//////////////////////////////////*/

int Classify(PTRSET pSet, double *input, double *output) 
{
int 	i, j, item = -1 ;
double  val = -DBL_MAX;
TLayer	**pLayer ; 
PTRSET	pBackSet ;
PMATRIX	mxInput, mxOut[3] ;

	/*	Globale	*/	
	pBackSet=pSet ;
	/*	Matrice di input	*/
	mxInput=MakeNetworkInput(pBackSet) ;
	/*	Alloca	gli strati	*/
	pLayer=(TLayer **)GAP(pBackSet->bparm.layers*sizeof(void  *)) ;
	switch(LAYERS) {
		case 0:
			pLayer[0] = new TLayer(VECTS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 1:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(VECTS,mxOut[0],LAY2) ;	
			pLayer[1]->loadwb(&(pBackSet->pm[2])) ;
			mxOut[1]=AllocMat(VECTS,VECTS) ;
		  break ;
		case 2:
			pLayer[0] = new TLayer(COMPS,mxInput,LAY1) ;  
			pLayer[0]->loadwb(&(pBackSet->pm[0])) ;
			mxOut[0]=AllocMat(COMPS,VECTS) ;
			pLayer[1] = new TLayer(HIDS,mxOut[0],LAY2) ;	
			pLayer[1]->loadwb(&(pBackSet->pm[2])) ;
			mxOut[1]=AllocMat(HIDS,VECTS) ;
			pLayer[2] = new TLayer(VECTS,mxOut[1],LAY3) ;	
			pLayer[2]->loadwb(&(pBackSet->pm[4])) ;
			mxOut[2]=AllocMat(VECTS,VECTS) ;
		  break ;
		}		

    /*	Matrice di input	*/
	for(j=0;j<pBackSet->images;j++)
		for(i=0;i<pBackSet->bparm.input_nodes;i++)		
			Set(mxInput,i,j,input[i]) ;

	/*	Feed Forward	*/
	pLayer[0]->transfer(mxOut[0],mxInput) ;
	if(LAYERS>=1) 
		pLayer[1]->transfer(mxOut[1],mxOut[0]) ;
	if(LAYERS==2) 
		pLayer[2]->transfer(mxOut[2],mxOut[1]) ;

	/*	Vettore d'uscita	*/
	for(i=0;i<pBackSet->images;i++)		
			output[i]=Get(mxOut[LAYERS],i,1) ;

	/* Estrae dal vettore l'indice dell'array	*/
	for(i=0;i<mxOut[LAYERS]->nr;i++)
		if(val<output[i]) {
			item=i ;
			val=output[i] ; }
	item++ ;

    /*	Libera la memoria	*/
	FreeMat(mxInput) ;
	for(i=0;i<pBackSet->bparm.layers;i++) {
		delete pLayer[i] ;
		FreeMat(mxOut[i]) ;
		}
	GFP(pLayer) ;

	return item ;
} ;
	
