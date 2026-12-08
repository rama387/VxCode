/*********************/
/*    rec_sub.cpp	 */
/* funzioni chiamate */
/*   da rec_main     */
/*********************/

#include "rec_defs.h"
#include "rec_olds.h"

#include <commdlg.h>        
#include <shellapi.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
#include <direct.h>
#include <ctype.h>
#include <math.h>
#include <float.h>

#include "resource.h"
#include "rec_arbm.h"
#include "rec_math.h"
#include "rec_mtrx.h"
#include "rec_draw.h"

extern HINSTANCE hInst ;

/**********************/
/* Selezione multipla */
/**********************/

void FreeMultiSelVect(char far **ppVect, int num)
{
int i ;
	
	for (i=0;i<num;i++) 
		GlobalFreePtr(ppVect[i]) ;
	GlobalFreePtr(*ppVect) ;

} ;

char far **ParseMultiSelString(LPSTR lpFiles, int *num)
{   
LPSTR c, *names,  *pathnames;                      
char path[PATHMAX] ;
int  d, e, i ;

    // alloca il vettore dei puntatori
	c = lpFiles; d = 0;
	while (*c!='\0') {
		if (isspace(*c)) d++ ;
		c++ ; }
	names=(LPSTR *)GlobalAllocPtr(GHND,(d+1)*sizeof(LPSTR)) ;

	if (d>0) {
		// alloca i vettori 	
		c = lpFiles; d = 0;
		do {       
			e = 0 ;
			while((!isspace(*c))&&(*c!='\0')) {
				c++ ;
				e++ ; }
			names[d]=(LPSTR)GlobalAllocPtr(GHND,(e+1)*sizeof(char)) ;
			d++ ;
			if(*c!='\0') c++ ; 
		} while (*c!='\0') ;

		// copia i vettori	
		c = lpFiles;
		for (i=0;i<d,*c!='\0';i++) {
			e = 0 ;
			do {		
				*(names[i]+e)=*c ;
				c++ ;
				e++ ; 
			} while((!isspace(*c))&&(*c!='\0')) ;
			*(names[i]+e+1)='\0';
			if(*c!='\0') 
				c++ ; 
			} ;
		
		pathnames=(LPSTR *)GlobalAllocPtr(GHND,d*sizeof(LPSTR)) ;
		for(i=0;i<d-1;i++) {                                    
			sprintf(path,"%s\\%s",names[0],names[i+1]) ;
			e=_fstrlen(path) ;
			pathnames[i]=(LPSTR)GlobalAllocPtr(GHND,(e+1)*sizeof(char)) ;
			_fstrcpy(pathnames[i],path) ; }
	
		FreeMultiSelVect(names,d) ;		
		*num=d-1 ;
	}
	else {
		pathnames=(LPSTR *)GlobalAllocPtr(GHND,sizeof(LPSTR)) ;        
		e=_fstrlen(lpFiles) ;
		pathnames[0]=(LPSTR)GlobalAllocPtr(GHND,(e+1)*sizeof(char)) ;
		_fstrcpy(pathnames[0],lpFiles) ; 
		*num=1 ;
	}		

	return pathnames ;	
	
} ;		            

char far **LBRetMSelVect(HWND hDialog, int ID, int *num)
{
int i, j, k ;                                       
char far **names ;
char szBuf[80] ;
                                                   
	i=(int)SendDlgItemMessage(hDialog, ID, LB_GETCOUNT, 0, 0L) ;
	names=(LPSTR *)GlobalAllocPtr(GHND,i*sizeof(LPSTR *)) ;
	for(j=0;j<i;j++) {
		SendDlgItemMessage(hDialog, ID, LB_GETTEXT,
			(WPARAM)j, (LPARAM)(LPSTR)szBuf ) ;
		k=_fstrlen(szBuf)+1 ;
		names[j]=(LPSTR)GAP(k) ;
		_fstrcpy(names[j],szBuf) ; }          
	*num=i ;
	return names ;
}

BOOL LBAddMSel(HWND hDialog, int ID)
{
static 	OPENFILENAME ofn ;                               
static 	char * szFilter[] = {"Array estesi (*.arx)", "*.arx",
							 "Array di grigi (*.arr)", "*.arr", 
							 "Array (*.arx,*.arr)","*.arx;*.arr", "" } ;
char far ** names ;
char   	szNameBuf[PATHMAX]="\0";	
DWORD  	cderr ;       
int		num, i ;    

	ofn.lStructSize	= sizeof(OPENFILENAME) ;
	ofn.hInstance	= hInst ;
	ofn.hwndOwner   = hDialog ;
	ofn.lpstrFilter = szFilter[0] ;
	ofn.lpstrFile	= szNameBuf ;
	ofn.nMaxFile    = PATHMAX ;
	ofn.lpstrTitle  = "Selezione multipla array" ;
	ofn.Flags		= OFN_ALLOWMULTISELECT ;
	ofn.lpstrDefExt = "arx" ;
	if(GetOpenFileName(&ofn)) {
		cderr=CommDlgExtendedError() ;
		if (cderr) {
			wsprintf(szNameBuf,"Codice %lx",cderr) ;
			MessageBox(NULL,szNameBuf,"Errore COMMDLG",MB_OK | MB_ICONSTOP) ;
			return 0 ; }
		names=ParseMultiSelString(szNameBuf, &num) ;
	  	for(i=0;i<num;i++) {
			if(LB_ERR==SendDlgItemMessage(hDialog, ID,
    				LB_FINDSTRING, 0, (LPARAM)(LPCSTR)AnsiLower(names[i])))
	  			SendDlgItemMessage(hDialog,ID,
	  				LB_ADDSTRING,0,(LPARAM)(LPCSTR)AnsiLower(names[i])) ;
	  		}
			FreeMultiSelVect(names,num) ;					  		
			}		
	return 1 ;			
} ;                     

/***************************/
/* Catena delle immagini:  */
/* controllo e allocazione */
/***************************/

void FreeWBMatrix(HGLOBAL hgPatSet) 
{
int 	i ;
PTRSET 	pSet ;

		pSet=(PTRSET)GlobalLock(hgPatSet) ;
		pSet->isGoal=FALSE ;
		pSet->isWBMatrix=FALSE ;
		pSet->isModif=TRUE ;
		_fmemset(&(pSet->cstat),0,sizeof(CSTAT)) ;
		pSet->cstat.mini_sserr=FLT_MAX ;
		for(i=0;i<2*pSet->bparm.layers;i++)
			FreeMat(pSet->pm[i]) ;
		GlobalUnlock(hgPatSet) ;
		
}

void FreeImageChain(PIMAGE pFirst)
{    
PIMAGE prec, succ ;
	
	if (NULL!=pFirst) {
		prec=pFirst ;
		while (prec!=NULL) { 
			succ=prec->lpNext ;
			UnloadArray(prec->pai) ;
			GFP(prec) ;
			prec=succ ;
			}
		}
} ;

int MakeImageChain(HGLOBAL hgPatSet, ARRLIST *plist, int id)
{                
int 	c, i, j ;        
PTRSET  pPatSet ;
HCURSOR hCursor ;
HGLOBAL hgImage ;
PIMAGE  pim, prec, pfirst,
		pimOld, pimNew ; 

	/* patset viene bloccato solo per
	   ricopiare le informazioni di presa */
	pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
	pfirst=NULL ;
	for(i=0;i<plist->num;i++) {                           
		hgImage=GlobalAlloc(GHND,sizeof(IMAGE)) ;
		if (hgImage==NULL) {
			FreeImageChain(pfirst) ;
			return 0 ; } 
		pim=(PIMAGE)GlobalLock(hgImage) ;
		hCursor=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
		/* ricopia la presa di default */
		pim->catchdir=1 ;
		pim->cpnum=pPatSet->tknum ;
		hmemcpy(pim->cpangle,pPatSet->tkangle,AG*sizeof(float)) ;
		/* distinzione arx-arr */
		if(_fstrstr(AnsiLower(plist->names[i]),".arx"))
			pim->pai=LoadARX(plist->names[i], pim) ;			
		else
			pim->pai=LoadArray(plist->names[i]) ;
		SetCursor(hCursor) ;
		/* imposta la prima struttura */
	    if (i==0) {               
	    	pfirst = pim ; 
	    	prec = pim ; }
	    else {
	    	prec->lpNext = pim ;
			prec = prec->lpNext ; }
		}
	prec->lpNext=NULL ;                   

	c=0 ;
	if(id==ID_EDIT) {                 
		pimNew=pfirst ;
    	for(i=0;i<plist->num;i++) {   
			pimOld=pPatSet->pFirstImage ;
    		for(j=0;j<pPatSet->images;j++) {
    			if(0==_fstrcmp(pimNew->pai->arFileName,pimOld->pai->arFileName)) {
    				_fmemcpy(pimNew,pimOld,sizeof(IMAGEINFO)-PATHMAX) ;           
    				if (i==j) c++ ;
    				}
    			pimOld=pimOld->lpNext ;
    			}
    		pimNew=pimNew->lpNext ;
    		}
    	FreeImageChain(pPatSet->pFirstImage) ;
		}
	/*	se gli array sono mutati elimina le matrici
		dei pesi e bias, infine restituisce non-zero */
	pPatSet->images=plist->num ;
	pPatSet->pFirstImage=pfirst ;
	pPatSet->isModif=TRUE ;
	GlobalUnlock(hgPatSet) ;
	
	if ((id==ID_EDIT)
		&&(c!=pPatSet->images)
		&&(pPatSet->isWBMatrix==TRUE))
			FreeWBMatrix(hgPatSet) ;
	
	return c ;	
} ;

/**************************/
/* Funzioni Common Dialog */
/**************************/

PARRINFO OpenArray(HWND hwnd)
{
static char   szFileName[PATHMAX] ;
static char * szFilter[] = {"Array di grigi (*.arr)","*.arr",""} ;
static OPENFILENAME ofn ;
DWORD  cderr ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter[0] ;
	ofn.lpstrFile         = szFileName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "arr" ;
	if(0==GetOpenFileName (&ofn)) {  
		cderr=CommDlgExtendedError() ;
		if(cderr) {
			wsprintf(szFileName, "Codice %lx", cderr) ;
			MessageBox(NULL,szFileName,"Errore COMMDLG",MB_STOP) ; }
		return NULL ; }
	return LoadArray(ofn.lpstrFile) ;
} ;

PARRINFO OpenARX(HWND hwnd)
{
static char   szFileName[PATHMAX] ;
static char * szFilter[] = {"Array esteso (*.arx)","*.arx",""} ;
static OPENFILENAME ofn ;
IMAGE  image ;
DWORD  cderr ;
PARRINFO pai ;
HCURSOR  hCur ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter[0] ;
	ofn.lpstrFile         = szFileName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "arx" ;
	if(0==GetOpenFileName (&ofn)) {  
		cderr=CommDlgExtendedError() ;
		if(cderr) {
			wsprintf(szFileName, "Codice %lx", cderr) ;
			MessageBox(NULL,szFileName,"Errore COMMDLG",MB_STOP) ; }
		return NULL ; }
	hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
	pai=LoadARX(ofn.lpstrFile, &image) ;       
	SetCursor(hCur) ;
	return pai ;
} ;

int SaveAs_Array(HWND hwnd,PARRINFO pai)
{
static char   szNewName[PATHMAX], szOldName[PATHMAX] ;
static char * szFilter[] = {"Array di grigi (*.arr)","*.arr",""} ;
static OPENFILENAME ofn ;
DWORD  err ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter[0] ;
	ofn.lpstrFile         = szNewName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "arr" ;         
	ofn.Flags			  = NULL ;
	if(0==GetSaveFileName (&ofn)) {
		err=CommDlgExtendedError() ;
		if(err) {
			wsprintf(szOldName, "Codice %lx", err) ;
			MessageBox(NULL,szOldName,"Errore COMMDLG",MB_STOP) ; }
		return 0 ; }
	_fstrcpy(szOldName,pai->arFileName) ;	
	_fstrcpy(pai->arFileName,szNewName) ;	
	err=SaveArray(pai) ;
	_fstrcpy(pai->arFileName,szOldName) ;	
	return (int)err ;
} ;

PMBINFO OpenBitmap(HWND hwnd)
{
static char   szFileName[PATHMAX] ;
static char * szFilter[] = {"DIB (*.bmp,*.dib)","*.bmp;*.dib",""} ;
static OPENFILENAME ofn ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter [0] ;
	ofn.lpstrFile         = szFileName ;
    ofn.nMaxFile          = PATHMAX ;
    ofn.nMaxFileTitle     = PATHMAX ;
	ofn.lpstrDefExt       = "bmp" ;
	if(0==GetOpenFileName (&ofn)) return NULL ;
	return LoadBitmap(ofn.lpstrFile) ;
} ;

BOOL ConvertMultiBitmap(HWND hwnd)
{
static 	OPENFILENAME ofn ;                               
static 	char * szFilter[] = {"DIB (*.dib,*.bmp)","*.bmp;*.dib",""} ;
char   	szNameBuf[PATHMAX]="\0" ;	
int 	i, num ;
PARRINFO	pAI ;  
PMBINFO		pMBI ;
LPSTR  	   *names ;
DWORD  		cderr ; 
HCURSOR		hCur ;          

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize	= sizeof(OPENFILENAME) ;
	ofn.hInstance	= hInst ;
	ofn.hwndOwner   = hwnd ;
	ofn.lpstrFilter = szFilter[0] ;
	ofn.lpstrFile	= szNameBuf ;
    ofn.nMaxFile    = PATHMAX ;
	ofn.lpstrTitle  = "Selezione multipla bitmap" ;
    ofn.Flags		= OFN_ALLOWMULTISELECT ;
 	ofn.lpstrDefExt = "bmp" ;
 	GetOpenFileName(&ofn) ;
 	cderr=CommDlgExtendedError() ;
 	if (cderr) {
 		sprintf(szNameBuf,"Codice %x",cderr) ;
 		MessageBox(NULL,szNameBuf,"Errore COMMDLG",MB_OK | MB_ICONSTOP) ;
 		return FALSE ; }
 	names=ParseMultiSelString(szNameBuf, &num) ;
 	if(num>0) {
	 	for(i=0;i<num;i++) {
	 		pMBI=LoadBitmap(names[i]) ;
	 		if(pMBI!=NULL) {
 				hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
	 			pAI=MBToArray(pMBI) ;
	 			SetCursor(hCur) ;
	 			if(pAI!=NULL) {
	 				SaveArray(pAI) ;   
	 				UnloadArray(pAI) ; 
	 			}
	 			else 
	 				MessageBox(hwnd,"Conversione non eseguita.",NULL, MB_STOP) ;
	 			UnloadBitmap(pMBI) ; 
	 		}                                                            
	 		else
				MessageBox(hwnd,"Operazioni sui bitmap non eseguite.",NULL, MB_STOP) ;
	 	}
	 	FreeMultiSelVect(names,num) ;
	}
	return TRUE ;
} ;

BOOL ConvertMultiArray(HWND hwnd)
{
static 	char * szFilter[] = {"Array di grigi (*.arr)","*.arr",""} ;
char   	szNameBuf[PATHMAX]="\0" ;	
static 	OPENFILENAME ofn ;                               
int 		i, num ;
PMBINFO		pMBI ;
HCURSOR 	hCur ;
PARRINFO	pAI ;  
LPSTR		*names ;
DWORD  		err ;           

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize	= sizeof(OPENFILENAME) ;
	ofn.hInstance	= hInst ;
	ofn.hwndOwner   = hwnd ;
	ofn.lpstrFilter = szFilter[0] ;
	ofn.lpstrFile	= szNameBuf ;
    ofn.nMaxFile    = PATHMAX ;
	ofn.lpstrTitle  = "Selezione multipla array" ;
    ofn.Flags		= OFN_ALLOWMULTISELECT ;
 	ofn.lpstrDefExt = "arr" ;
 	GetOpenFileName(&ofn) ;
	err=CommDlgExtendedError() ; 	
 	if (err) {
 		sprintf(szNameBuf,"Codice %x",err) ;
 		MessageBox(NULL,szNameBuf,"Errore COMMDLG",MB_OK | MB_ICONSTOP) ;
 		return FALSE ; }
 	names=ParseMultiSelString(szNameBuf, &num) ;
 	if(num>0) {
	 	for(i=0;i<num;i++) {
	 		pAI=LoadArray(names[i]) ;
	 		if(pAI!=NULL) {
 				hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
	 			pMBI=ArrayToMB(pAI) ;
	 			SetCursor(hCur) ;
	 			if(pMBI!=NULL) {
	 				SaveBitmap(pMBI) ;   
	 				UnloadBitmap(pMBI) ; 
	 			}
	 			else 
	 				MessageBox(hwnd,"Conversione non eseguita.",NULL, MB_STOP) ;
	 			UnloadArray(pAI) ; 
	 		}                                                            
	 		else
				MessageBox(hwnd,"Operazioni sugli array non eseguite.",NULL, MB_STOP) ;
	 	}
	 	FreeMultiSelVect(names,num) ;
	}
 	return TRUE ;
} ; 

/******************/
/* Funzioni varie */
/******************/

PIMAGE GetImagePointer(PTRSET pSet, int c) 
{
int		i ;
PIMAGE 	pim ;

	pim=pSet->pFirstImage ;
	for(i=0;i<c-1;i++)
		pim=pim->lpNext ;
	return pim ;
} ;

void SetRegistry(HINSTANCE hinst)
{
size_t len ;
char path[PATHMAX] ;	
HKEY hkCommand;

	GetModuleFileName(hinst, path, PATHMAX) ;
	_fstrcat(path," %1\0") ;
	len=_fstrlen(path) ;                                                         
	
	RegCreateKey(HKEY_CLASSES_ROOT,"RecNet\\shell\\open",&hkCommand) ;
	RegSetValue(hkCommand,"command",REG_SZ,path,len) ;
	RegCloseKey(hkCommand) ;
	RegSetValue(HKEY_CLASSES_ROOT,".pst",REG_SZ,"RecNet",6);                     
	RegSetValue(HKEY_CLASSES_ROOT,"RecNet",REG_SZ,"Pattern Set",11);                     
} ;

int AppTaskPath(LPSTR path, LPSTR fext)
{
char drive[_MAX_DRIVE],
	 dir[_MAX_DIR],
	 fname[_MAX_FNAME],
	 ext[_MAX_EXT];
int	 len ;

	len=GetModuleFileName(hInst, path, PATHMAX) ;
	if(len) {
	    _splitpath( path, drive, dir, fname, ext ) ;
	    _makepath( path, drive, dir, fname, fext ) ;
	    }
	return len ;
} ;                        

/************************/
/* Parametri di default */
/************************/

#define wsi(a,b,c) WritePrivateProfileString((a),(b),itoa((c),buf,10),path)
#define wsf(a,b,c) WritePrivateProfileString((a),(b),_gcvt((c),10,buf),path)

BOOL MakeNewIniFile(HWND hwnd)
{
char path[PATHMAX], buf[256];

	AppTaskPath(path, "ini") ;
	if(IDYES==MessageBox(hwnd, "Sovrascrivere il file RECNET.INI esistente o crearne uno nuovo?",
		"Richiesta", MB_YESNO)) {
			wsi("Global","AskOverTone"	,0) ;
			wsi("Global","AskOverBound"	,1) ;
			wsi("Global","DensityRatio"	,85) ;
			wsi("Global","MaxTry"		,100) ;
			wsi("Global","Threshold"	,240) ;
		
			wsi("Params","Layers"		,2) ;
			wsi("Params","Comps"		,6) ;
			wsi("Params","Lay1"			,1) ;
			wsi("Params","Lay2"			,1) ;
			wsi("Params","Lay3"			,0) ;
			wsi("Params","DispFreq"		,200) ;
			wsi("Params","MaxEpoch"		,10000) ;
			wsi("Params","SaveEpoch"	,5000) ;
			wsf("Params","ErrGoal"		,.002) ;
			wsf("Params","LearnRate"	,.01) ;
			wsf("Params","LearnInc"		,1.05) ;
			wsf("Params","LearnDec"		,.7) ;
			wsf("Params","Momentum"		,.95) ;
			wsf("Params","ErrRatio"		,1.04) ;
			wsi("Params","AskDouble"	,0) ;
			
			wsi("EndEffector","Fingers"	,3) ;
			wsi("EndEffector","angle1"	,120) ;
			wsi("EndEffector","angle2"	,120) ;
			wsi("EndEffector","angle3"	,0) ;
			wsi("EndEffector","angle4"	,0) ;
			wsi("EndEffector","angle5"	,0) ;
			wsi("EndEffector","angle6"	,0) ;
			wsi("EndEffector","angle7"	,0) ;
			wsi("EndEffector","angle8"	,0) ;
			wsi("EndEffector","angle9"	,0) ;
			
			wsf("Calibration","Xpos"	,0) ;
			wsf("Calibration","Ypos"	,0) ;
			wsf("Calibration","Xlen"	,100) ;
			wsf("Calibration","Ylen"	,100) ;
			wsf("Calibration","Gamma"	,0) ;
		}      
	return TRUE ;
} ;

int GetDefCalibration(IMETRIC *im) 
{
	im->xorg=0. ;
	im->yorg=0. ;
	im->xscale=1. ;
	im->yscale=1. ;
	im->angle=0. ;
	return 1 ;
} ;

int GetDefParam(BPPARAM *bpp) 
{
int  c ;
char buf[36], path[PATHMAX] ;
	
    AppTaskPath(path,"ini") ;
	c=GetPrivateProfileString("Params", "DispFreq", "200\0", buf, 36, path) ;
	bpp->disp_freq=(UINT)atof(buf) ;
	c+=GetPrivateProfileString("Params", "MaxEpoch", "10000\0", buf, 36, path) ;
	bpp->max_epoch=(ULONG)atof(buf) ;
	c+=GetPrivateProfileString("Params", "SaveFreq", "5000\0", buf, 36, path) ;
	bpp->save_freq=(ULONG)atof(buf) ;
	c+=GetPrivateProfileString("Params", "ErrGoal", ".002\0", buf, 36, path) ;
	bpp->err_goal=(float)atof(buf) ;
	c+=GetPrivateProfileString("Params", "AskDouble", "0\0", buf, 36, path) ;
	bpp->ask_double=(BOOL)atoi(buf) ;
	return c ;
} ;

int GetDefStruct(BPPARAM *bpp) 
{
int  c ;
char buf[36], path[PATHMAX] ;
	
    AppTaskPath(path,"ini") ;
	c=GetPrivateProfileString("Params", "Comps", "6\0", buf, 36, path) ;
	bpp->input_nodes=(int)atoi(buf) ;
	c+=GetPrivateProfileString("Params", "Layers", "2\0", buf, 36, path) ;
	bpp->layers=(int)atoi(buf) ;
	c+=GetPrivateProfileString("Params", "Lay1", "1\0", buf, 36, path) ;
	bpp->lay1=(BYTE)atoi(buf) ;
	c+=GetPrivateProfileString("Params", "Lay2", "1\0", buf, 36, path) ;
	bpp->lay2=(BYTE)atoi(buf) ;
	c+=GetPrivateProfileString("Params", "Lay3", "0\0", buf, 36, path) ;
	bpp->lay3=(BYTE)atoi(buf) ;
	c+=GetPrivateProfileString("Params", "LearnRate", ".01\0", buf, 36, path) ;
	bpp->learn_rate=(float)atof(buf) ;
	c+=GetPrivateProfileString("Params", "LearnInc", "1.05\0", buf, 36, path) ;
	bpp->lr_inc=(float)atof(buf) ;
	c+=GetPrivateProfileString("Params", "LearnDec", ".7\0", buf, 36, path) ;
	bpp->lr_dec=(float)atof(buf) ;
	c+=GetPrivateProfileString("Params", "Momentum", ".95\0", buf, 36, path) ;
	bpp->momentum=(float)atof(buf) ;
	c+=GetPrivateProfileString("Params", "ErrRatio", "1.04\0", buf, 36, path) ;
	bpp->err_ratio=(float)atof(buf) ;
	return c ;
} ;

int ReadDefaultEffector(int *num, float *angle)
{
int  c, d ;
char auf[10], buf[36], path[PATHMAX] ;
double PI=acos(-1) ;

	AppTaskPath(path,"ini") ;
	c=GetPrivateProfileString("EndEffector", "Fingers", "3\0", buf, 36, path) ;
	*num=(UINT)atoi(buf) ;
	for(d=1;d<*num+1;d++) {
            sprintf(auf,"angle%d",d) ;
			c+=GetPrivateProfileString("EndEffector", auf, "120\0", buf, 36, path) ;
			angle[d]=(float)(atof(buf)/180.*PI) ;
			}
	angle[0]=CompleteRot(*num, angle) ;
	return c ;
} ;

int DefaultParameters(PTRSET pSet)
{
int  c;
char path[PATHMAX] ;

	/*	Flag sui cambiamenti	*/
	pSet->isModif=TRUE ;
	/*	Imposta l'errore minimo a maxfloat */
	pSet->cstat.mini_sserr=FLT_MAX ;           
	/*	Legge il file "ini"	*/	
	AppTaskPath(path,"ini") ; 
	/*	Legge le caratteristiche del manipolatore	*/
	c=ReadDefaultEffector(&(pSet->tknum),pSet->tkangle) ;
	/*	Legge i parametri della rete	*/
	c+=GetDefParam(&(pSet->bparm)) ;
	/*	Legge la struttura della rete	*/
	c+=GetDefStruct(&(pSet->bparm)) ;
	/*	Legge le caratteristiche di calibrazione	*/
	c+=GetDefCalibration(&(pSet->infometric)) ;
	return c ;
} ;

void WriteDefaultEffector(PTRSET pSet)
{
int  d ;
char auf[10], buf[36], path[PATHMAX] ;
double PI=acos(-1) ;

	AppTaskPath(path,"ini") ;
    sprintf(buf,"%d",pSet->tknum) ;
	WritePrivateProfileString("EndEffector", "Fingers", buf, path) ;
	for(d=1;d<pSet->tknum;d++) {
            sprintf(auf,"angle%d",d) ;
            sprintf(buf,"%4.1f\0",pSet->tkangle[d]/PI*180.) ;
			WritePrivateProfileString("EndEffector", auf, buf, path) ;
			}
} ;

UINT ThresholdValue()
{
char path[PATHMAX] ;
	AppTaskPath(path,"ini") ;
	return GetPrivateProfileInt("Global", "Threshold", 240, path) ;
}

/****************************/
/* Funzioni per Pattern Set */
/****************************/

HGLOBAL AllocPatSet()
{
PTRSET	pPatSet ;
HGLOBAL hgPatSet ;
	
	hgPatSet=GlobalAlloc(GHND,sizeof(PATSET)) ;
	pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
	wsprintf(pPatSet->psFileName,"%s",DEFPSNAME) ;
	DefaultParameters(pPatSet) ;
	GlobalUnlock(hgPatSet) ;
	return hgPatSet ;
}

void FreePatternSet(HGLOBAL hSet) 
{
int	   i ;                       
PTRSET pSet ;

	pSet=(PTRSET)GlobalLock(hSet) ;
	
	if(pSet->images>0)
		FreeImageChain(pSet->pFirstImage) ;
	
	if(pSet->isWBMatrix) {
		for(i=0;i<2*pSet->bparm.layers;i++)
			FreeMat(pSet->pm[i]) ;
		}
		
	GlobalUnlock(hSet) ;
	while(hSet==GlobalFree(hSet)) ;

} ;                 

/*	ritorna 0 con errore, 1 senza errore	*/
int SaveSet(PTRSET pSet) 
{
int			i ;
long		r, c ;
HFILE		hFile ;
PIMAGE		pim ;        
IMAGEINFO   infage ;             
UINT		type ;
PATSETHDR   pstHdr ;

		hFile=_lcreat(pSet->psFileName,0) ;
		if(hFile==HFILE_ERROR)
			return 0 ;

        hmemcpy(&type,PSTTYPE,sizeof(UINT)) ;
        _lwrite(hFile,(LPCSTR)&type,sizeof(UINT)) ;
        hmemcpy(&pstHdr,pSet,sizeof(PATSETHDR)) ;
        _lwrite(hFile,(LPCSTR)&pstHdr,sizeof(PATSETHDR)) ;

		pim=pSet->pFirstImage ;
		for(i=0;i<pSet->images;i++) {
			hmemcpy(&infage,pim,sizeof(IMAGEINFO)-PATHMAX) ;
			_fstrncpy(infage.arrpath,pim->pai->arFileName,PATHMAX) ;
			_lwrite(hFile,(LPCSTR)&infage,sizeof(IMAGEINFO)) ; 
			pim=pim->lpNext ; }
		if(pSet->isWBMatrix) 
			for(i=0;i<2*pSet->bparm.layers;i++) {
				r=pSet->pm[i]->nr ;
				c=pSet->pm[i]->nc ;
				_lwrite(hFile,(LPCSTR)pSet->pm[i],2*sizeof(long)) ;
				_hwrite(hFile,(LPCSTR)pSet->pm[i]->mat,r*c*sizeof(double)) ; }
		_lclose(hFile) ;
		pSet->isModif=FALSE ;
		return 1 ;	
} ;

/*	ritorna 0 con errore, 1 senza errore	*/
int SavePatternSet(HWND hwnd ,HGLOBAL hSet)
{
DWORD  err ;
PTRSET pSet ;
static OPENFILENAME ofn ;
static char   szNewName[PATHMAX], szOldName[PATHMAX] ;
static char * szFilter[] = {"Pattern Set","*.pst",""} ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter [0] ;
	ofn.lpstrFile         = szNewName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "pst" ;         
	ofn.Flags			  = OFN_OVERWRITEPROMPT ;
	if(0==GetSaveFileName (&ofn)) {
		err=CommDlgExtendedError() ;
		if(err) {
			wsprintf(szOldName, "Codice %lx", err) ;
			MessageBox(NULL,szOldName,"Errore COMMDLG",MB_STOP) ; }
			return 0 ; }
	
	pSet=(PTRSET)GlobalLock(hSet) ;
	_fstrcpy(szOldName,pSet->psFileName) ;	
	_fstrcpy(pSet->psFileName,szNewName) ;	
	err=SaveSet(pSet) ;
	if(err==0)
		_fstrcpy(pSet->psFileName,szOldName) ;	
	GlobalUnlock(hSet) ;
	return (int)err ;
} ;

HGLOBAL LoadSet(HWND hwnd, LPSTR szFileName) 
{
int			i, c ;             
long		rc[2] ;
BOOL		isErr ;
HFILE		hFile ;
HGLOBAL		hgSet ;
HCURSOR 	hCur ;
PIMAGE		pim ;
PARRINFO	pTempAi ;  
IMAGE		image ;
IMAGEINFO   imageinfo ;
char		buf[PATHMAX] ;
UINT        type[5] ;    
BOOL		isFileValid ;
PATSETHDR_VX	pstvx ;
PATSETHDR_VY	pstvy ;
static PTRSET	pSet ;

		hFile=_lopen(szFileName,0) ;
		if(hFile==HFILE_ERROR) {
			wsprintf(buf,"Impossibile aprire il file %s.",szFileName) ;
			MessageBox(hwnd,buf,NULL,MB_ICONSTOP | MB_OK) ;
			return NULL ;
			}

		hgSet=GlobalAlloc(GHND,sizeof(PATSET)) ;
		pSet=(PTRSET)GlobalLock(hgSet) ;   
		if(pSet==NULL) {
			MessageBox(hwnd,"Allocazione di memoria fallita.",
				NULL, MB_ICONSTOP | MB_OK) ;
			_lclose(hFile) ;
			return NULL; }
		
        _lread(hFile,&type[0],sizeof(UINT)) ;
        memcpy(&type[1],FIRSTPSTTYPE,sizeof(UINT)) ;
        memcpy(&type[2],SECONDPSTTYPE,sizeof(UINT)) ;
        memcpy(&type[3],THIRDPSTTYPE,sizeof(UINT)) ;
        memcpy(&type[4],PSTTYPE,sizeof(UINT)) ;
        
        isFileValid=FALSE ;
        if((type[0]==type[1])&&(HFILE_ERROR!=_lread(hFile,&pstvx,sizeof(PATSETHDR_VX)))) {
        		isFileValid=TRUE ;  
				pSet->images        	= pstvx.images ;
				pSet->tknum	        	= pstvx.tknum ;
				memcpy(&(pSet->tkangle[0]),&(pstvx.tkangle[0]),AG*sizeof(float)) ;
				//	Impedisce il caricamento delle matrici	
				pSet->isWBMatrix    	= FALSE ;
				//	Consegue dal precedente
				pSet->isGoal        	= FALSE ;
				//	Controllo sul numero dei neuroni
				pSet->bparm.input_nodes = ( pstvx.compno>6 ? 6 : pstvx.compno ) ;
				pSet->bparm.layers  	= 2 ;
			    pSet->bparm.hidden_nodes= pstvx.images ;
			    pSet->bparm.lay1    	= 1 ;
			    pSet->bparm.lay2    	= 0 ;
			    pSet->bparm.lay3		= 0 ;
				pSet->bparm.err_goal 	= pstvx.bparm.err_goal ;
				pSet->bparm.learn_rate	= pstvx.bparm.learn_rate ;
				pSet->bparm.lr_inc      = pstvx.bparm.lr_inc ;
				pSet->bparm.lr_dec      = pstvx.bparm.lr_dec ;
				pSet->bparm.momentum    = pstvx.bparm.momentum ;
				pSet->bparm.err_ratio   = pstvx.bparm.err_ratio ;
				pSet->bparm.disp_freq   = pstvx.bparm.disp_freq ;
				pSet->bparm.max_epoch   = pstvx.bparm.max_epoch ;
				pSet->bparm.save_freq   = pstvx.bparm.save_freq ;
				pSet->bparm.ask_double  = pstvx.bparm.ask_double ;
				pSet->cstat.disp_trained= pstvx.cstat.disp_trained ;
				pSet->cstat.mini_sserr  = FLT_MAX ;
				pSet->cstat.reached_sserr	= pstvx.cstat.reached_sserr ;
				pSet->cstat.reached_mmerr	= pstvx.cstat.reached_mmerr ;
        		pSet->infometric.xorg   = 0 ;
        		pSet->infometric.yorg   = 0 ;
        		pSet->infometric.angle  = 0 ;
        		pSet->infometric.xscale = 1 ;
        		pSet->infometric.yscale = 1 ;
				MessageBox(hwnd,
				"La struttura delle matrici è obsoleta.\nSolo le immagini saranno rese disponibili.",
				"Avviso", MB_OK | MB_ICONEXCLAMATION) ;
			  }
        if((type[0]==type[2])&&(HFILE_ERROR!=_lread(hFile,&pstvy,sizeof(PATSETHDR_VY)))) {
        		isFileValid=TRUE ;  
				pSet->images        	= pstvy.images ;
				pSet->tknum	        	= pstvy.tknum ;
				memcpy(&(pSet->tkangle[0]),&(pstvy.tkangle[0]),AG*sizeof(float)) ;			/*	[fix 2026-12-08]	was pstvx	*/
				//	Impedisce il caricamento delle matrici	
				pSet->isWBMatrix    	= FALSE ;
				//	Consegue dal precedente
				pSet->isGoal        	= FALSE ;
				//	Controllo sul numero dei neuroni
				pSet->bparm.input_nodes = ( pstvy.bparm.compno>6 ? 6 : pstvy.bparm.compno ) ;
				pSet->bparm.layers  	= pstvy.bparm.layers ;
			    pSet->bparm.hidden_nodes= pstvy.images ;
			    pSet->bparm.lay1    	= (int)pstvy.bparm.lay1 ;
			    pSet->bparm.lay2    	= (int)pstvy.bparm.lay2 ;
			    pSet->bparm.lay3		= (int)pstvy.bparm.lay3 ;
				pSet->bparm.err_goal 	= pstvy.bparm.err_goal ;
				pSet->bparm.learn_rate	= pstvy.bparm.learn_rate ;
				pSet->bparm.lr_inc      = pstvy.bparm.lr_inc ;
				pSet->bparm.lr_dec      = pstvy.bparm.lr_dec ;
				pSet->bparm.momentum    = pstvy.bparm.momentum ;
				pSet->bparm.err_ratio   = pstvy.bparm.err_ratio ;
				pSet->bparm.disp_freq   = pstvy.bparm.disp_freq ;
				pSet->bparm.max_epoch   = pstvy.bparm.max_epoch ;
				pSet->bparm.save_freq   = pstvy.bparm.save_freq ;
				pSet->bparm.ask_double  = pstvy.bparm.ask_double ;
				pSet->cstat.disp_trained= pstvy.cstat.disp_trained ;
				pSet->cstat.mini_sserr  = pstvy.cstat.mini_sserr ;
				pSet->cstat.reached_sserr	= pstvy.cstat.reached_sserr ;
				pSet->cstat.reached_mmerr	= pstvy.cstat.reached_mmerr ;
        		pSet->infometric.xorg   = 0 ;
        		pSet->infometric.yorg   = 0 ;
        		pSet->infometric.angle  = 0 ;
        		pSet->infometric.xscale = 1 ;
        		pSet->infometric.yscale = 1 ;
				MessageBox(hwnd,
				"La struttura delle matrici è obsoleta.\nSolo le immagini saranno rese disponibili.",
				"Avviso", MB_OK | MB_ICONEXCLAMATION) ;
			  }
        if((type[0]==type[3])&&(HFILE_ERROR!=_lread(hFile,pSet,sizeof(PATSETHDR_VZ)))) {
        		isFileValid=TRUE ;  
        		pSet->infometric.xorg   = 0 ;
        		pSet->infometric.yorg   = 0 ;
        		pSet->infometric.angle  = 0 ;
        		pSet->infometric.xscale = 1 ;
        		pSet->infometric.yscale = 1 ;
        	  }
        if((type[0]==type[4])&&(HFILE_ERROR!=_lread(hFile,pSet,sizeof(PATSETHDR))))
        		isFileValid=TRUE ;  

		if(isFileValid==FALSE) {
			MessageBox(hwnd,"Formato del file non riconosciuto.",
					NULL, MB_ICONSTOP | MB_OK) ;
					_lclose(hFile) ;
					return NULL; 
			}

		_fstrcpy(pSet->psFileName,szFileName) ;
		
		c=-1 ;
		for(i=0;i<pSet->images;i++) {
			_lread(hFile,&imageinfo,sizeof(IMAGEINFO)) ;	
			/* distinzione fra arx e arr */				
			if(_fstrstr(AnsiLower(imageinfo.arrpath),"arx")) {
				_fmemcpy(&image,&imageinfo,sizeof(IMAGEINFO)) ;
				hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
				pTempAi=LoadARX(imageinfo.arrpath, &image) ;
				SetCursor(hCur) ;
				if (NULL!=pTempAi) {
					isErr=FALSE ;
					c++ ;
					if(c==0) {
						pSet->pFirstImage=(PIMAGE)GAP(sizeof(IMAGE)) ;
						pim=pSet->pFirstImage ; }
					else {
						pim->lpNext=(PIMAGE)GAP(sizeof(IMAGE)) ; 
						pim=pim->lpNext ; }
					hmemcpy(pim,&image,sizeof(IMAGE)) ;
					pim->pai=pTempAi ;
					}       
				else {           
					isErr=TRUE ;
					wsprintf(buf,"Impossibile accedere a %s.\nEliminato dalla lista.",
							imageinfo.arrpath) ;
					MessageBox(hwnd,buf,"Avviso",MB_ICONEXCLAMATION | MB_OK) ;
					}
				}   
			else {
				pTempAi=LoadArray(imageinfo.arrpath) ;
				if (NULL!=pTempAi) {
					isErr=FALSE ;
					c++ ;
					if(c==0) {
						pSet->pFirstImage=(PIMAGE)GAP(sizeof(IMAGE)) ;
						pim=pSet->pFirstImage ; }
					else {
						pim->lpNext=(PIMAGE)GAP(sizeof(IMAGE)) ; 
						pim=pim->lpNext ; }
					hmemcpy(pim,&imageinfo,sizeof(IMAGEINFO)-PATHMAX) ;
					pim->pai=pTempAi ;
					}       
				else {           
					isErr=TRUE ;
					wsprintf(buf,"Impossibile accedere a %s.\nEliminato dalla lista.",
							imageinfo.arrpath) ;
					MessageBox(hwnd,buf,"Avviso",MB_ICONEXCLAMATION | MB_OK) ;
					}
				}   
			}                           
		if(c!=-1) {
			pim->lpNext=NULL ;
			pSet->images=c+1 ; }
		else {
			pSet->pFirstImage=NULL ;
			pSet->images=0 ; }

		if(isErr==FALSE) {
			if(pSet->isWBMatrix) 
				for(i=0;i<2*pSet->bparm.layers;i++) {
					_lread(hFile,rc,2*sizeof(long)) ;
					pSet->pm[i]=AllocMat(rc[0],rc[1]) ;
					_hread(hFile,pSet->pm[i]->mat,
						(pSet->pm[i]->nr)*(pSet->pm[i]->nc)*sizeof(double)) ;
					}
			}
		else {
			pSet->isGoal=FALSE ;
			pSet->isWBMatrix=FALSE ;
			_fmemset(&(pSet->cstat),0,sizeof(CSTAT)) ;
			pSet->cstat.mini_sserr=FLT_MAX ;
			}
		
		pSet->isModif=FALSE ;
		
		GlobalUnlock(hgSet) ;
		_lclose(hFile) ;
		return hgSet ;	
} ;

HGLOBAL LoadPatternSet(HWND hwnd)
{
DWORD  err ;
static OPENFILENAME ofn ;
static char   szFileName[PATHMAX] ;
static char * szFilter[] = {"Pattern Set (*.pst)","*.pst",""} ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter [0] ;
	ofn.lpstrFile         = szFileName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "pst" ;         
	ofn.Flags			  = OFN_OVERWRITEPROMPT ;
	if(0==GetOpenFileName (&ofn)) {
		err=CommDlgExtendedError() ;
		if(err) {
			wsprintf(szFileName, "Codice %lx", err) ;
			MessageBox(hwnd,szFileName,"Errore COMMDLG",MB_STOP) ; }
		return NULL ; }
	
	return LoadSet(hwnd,szFileName) ;
} ;

/************/
/* Metafile */
/************/

int SaveErrorWMF(HWND hwnd, PTRSET pSet)
{
static char   szName[PATHMAX], buf[36] ;
static char * szFilter[] = {"Metafile (*.wmf)","*.wmf",""} ;
static OPENFILENAME ofn ;
DWORD  err ;

	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize       = sizeof (OPENFILENAME) ;
	ofn.hwndOwner         = hwnd ;
    ofn.lpstrFilter       = szFilter [0] ;
	ofn.lpstrFile         = szName ;
    ofn.nMaxFile          = PATHMAX ;
	ofn.lpstrDefExt       = "wmf" ;         
	ofn.Flags			  = OFN_OVERWRITEPROMPT ;
	if(0==GetSaveFileName (&ofn)) {
		err=CommDlgExtendedError() ;
		if(err) {
			wsprintf(buf, "Codice %lx", err) ;
			MessageBox(NULL,buf,"Errore COMMDLG",MB_STOP) ; }
		return FALSE ; }
	WriteErrorWMF(szName, pSet, TRUE) ;
	return TRUE ;
} ;

void CopyErrorWMF(HWND hwnd, PTRSET pSet)
{
HDC	hdc ;                  
HMETAFILE hMeta ;
HGLOBAL hgMetaPict ;
LPMETAFILEPICT lpMFP ;
int	X=640, Y=480 ;

	hdc=CreateMetaFile(NULL) ;                    
	SetMapMode(hdc,MM_ANISOTROPIC) ;
	SetWindowExtEx(hdc, X, Y, NULL) ;	  		
	ErrorPlot(hdc,X,-Y,pSet) ;
	hMeta=CloseMetaFile(hdc) ;	

	hgMetaPict=(HGLOBAL)GlobalAlloc(GHND,sizeof(METAFILEPICT)) ;
	lpMFP=(LPMETAFILEPICT)GlobalLock(hgMetaPict) ;
	lpMFP->mm=MM_ANISOTROPIC ;
	lpMFP->xExt=0 ;
	lpMFP->yExt=0 ;
	lpMFP->hMF=hMeta ;
	
	OpenClipboard(hwnd) ;
	EmptyClipboard() ;
	SetClipboardData(CF_METAFILEPICT, hgMetaPict) ;
	CloseClipboard() ;
	
} ;

/**********/
/* Titoli */
/**********/

LPSTR MakeMainTitle(HGLOBAL hgSet, LPSTR szTitle, LPSTR szBuf)
{                                
int		j ;
char	path[PATHMAX], fname[_MAX_FNAME], ext[_MAX_EXT] ;
PTRSET	pSet ;
				
	pSet=(PTRSET)GlobalLock(hgSet) ;
	_fstrcpy(path,pSet->psFileName) ;
	_splitpath(path,NULL,NULL,fname,ext) ;
	AnsiUpper(fname) ;
	AnsiUpper(ext) ;
	j=sprintf(path,"%s - %s%s",szTitle,fname,ext) ;
	_fmemcpy(szBuf,path,j+1) ;      
	GlobalUnlock(hgSet) ;
	return szBuf ;
} ;

LPSTR MakeCatchTitle(PTRSET pSet, LPSTR szBuf, int i)
{                                
int		j ;
char	path[PATHMAX], fname[_MAX_FNAME], ext[_MAX_EXT] ;
PIMAGE	pim ;
				
	pim=pSet->pFirstImage ;
	for (j=1;j<i;j++) pim=pim->lpNext ;
	_fstrcpy(path,pim->pai->arFileName) ;
	_splitpath(path,NULL,NULL,fname,ext) ;
	j=sprintf(path,"%s%s - %d/%d",fname,ext,i,pSet->images) ;
	_fmemcpy(szBuf,path,j+1) ;
	return AnsiUpper(szBuf) ;
} ;

void SetChildTitle(HWND hwnd,LPSTR szPath,LPSTR szType)
{
char szString[PATHMAX] ;
char szName[_MAX_FNAME], szExt[_MAX_EXT] ;
	
	_splitpath(szPath,NULL,NULL,szName,szExt) ;
	sprintf(szString,"%s - %s%s",szType,szName,szExt) ;
	SetWindowText(hwnd,szString) ;                      
} ;

	



		
	
