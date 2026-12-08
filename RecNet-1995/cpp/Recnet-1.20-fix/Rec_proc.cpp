/*********************/
/*    rec_proc.cpp	 */
/* funzioni chiamate */
/*   da rec_main     */
/*********************/

#include "rec_defs.h"

#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
#include <direct.h>
#include <ctype.h>
#include <math.h>

#include "resource.h"
#include "rec_arbm.h"
#include "rec_math.h"
#include "rec_sub.h"

extern HINSTANCE hInst ;
extern PARRINFO pArrPaint ;

long  PASCAL  AboutProc (HWND hAboutDlg, unsigned message, unsigned wParam, LONG lParam)
{                                                 
HWND hBtn ;
char szBuf[24] ;
MEMORYSTATUS ms ; 

	switch(message) {
		case WM_INITDIALOG:
			ms.dwLength=sizeof(MEMORYSTATUS) ;
			GlobalMemoryStatus(&ms);
			wsprintf(szBuf,"%li Kb",ms.dwAvailVirtual/1024) ;
			SetDlgItemText(hAboutDlg,2,szBuf) ;              
			wsprintf(szBuf,"%d%%",ms.dwMemoryLoad) ;
			SetDlgItemText(hAboutDlg,3,szBuf) ;
			hBtn=GetDlgItem(hAboutDlg,IDOK) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			if (wParam==IDOK) EndDialog( hAboutDlg, 0 ) ;
	            return TRUE ; }
	  return FALSE ;
}
                        
long  PASCAL  OptionProc(HWND hDlg, UINT message, UINT wParam, LONG lParam)
{                
char path[PATHMAX];
char buf[5] ;
BOOL err ;          
int  c ;

	switch(message)
		{
		case WM_INITDIALOG:         
			GetIniPath(path) ;
			GetPrivateProfileString("Global", "AskOverTone", "1\0", buf, 5, path) ;
			CheckDlgButton(hDlg, ID_ASKOVERTONE, (BOOL)atoi(buf)) ; 
			GetPrivateProfileString("Global", "AskOverBound", "1\0", buf, 5, path) ;
			CheckDlgButton(hDlg, ID_ASKOVERBOUND, (BOOL)atoi(buf)) ; 
			GetPrivateProfileString("Global", "DensityRatio", "85\0", buf, 5, path) ;
			SetDlgItemText(hDlg,ID_DENSITYRATIO,buf) ;
			GetPrivateProfileString("Global", "CompNumber", "6\0", buf, 5, path) ;
			SetDlgItemText(hDlg,ID_COMPNUMBER,buf) ;
			GetPrivateProfileString("Global", "MaxTry", "100\0", buf, 5, path) ;
			SetDlgItemText(hDlg,ID_TRYNUMBER,buf) ;
			GetPrivateProfileString("Global", "Threshold", "240\0", buf, 5, path) ;
			SetDlgItemText(hDlg,ID_THRESHOLD2,buf) ;
		  return TRUE ;
		case WM_COMMAND:
			switch (wParam)
				{
				case ID_DENSITYRATIO:                                                             
					c=(int)GetDlgItemInt(hDlg,ID_DENSITYRATIO,&err,FALSE) ;
					if ((!err)||(c<0)||(c>100))
						SetDlgItemText(hDlg,ID_DENSITYRATIO,"85\0") ;
				  break ;
				case ID_COMPNUMBER:
					c=(int)GetDlgItemInt(hDlg,ID_COMPNUMBER,&err,FALSE) ;
					if ((!err)||(c<1)||(c>6))
						SetDlgItemText(hDlg,ID_COMPNUMBER,"6\0") ;
				  break ;
				case ID_THRESHOLD2:
					c=(int)GetDlgItemInt(hDlg,ID_THRESHOLD2,&err,FALSE) ;
					if ((!err)||(c<0)||(c>255))
						SetDlgItemText(hDlg,ID_THRESHOLD2,"240\0") ;
				  break ;
				case ID_NEWINI:                             
					MakeNewIniFile(hDlg) ;
				  break ;
				case IDOK:
					GetIniPath(path) ;
					c=(int)IsDlgButtonChecked(hDlg, ID_ASKOVERTONE) ; 
					sprintf(buf, "%d", c) ;
					WritePrivateProfileString("Global", "AskOverTone", buf, path) ;
					c=(int)IsDlgButtonChecked(hDlg, ID_ASKOVERBOUND) ; 
					sprintf(buf, "%d", c) ;
					WritePrivateProfileString("Global", "AskOverBound", buf, path) ;
					GetDlgItemText(hDlg, ID_DENSITYRATIO, buf, 5) ; 
					WritePrivateProfileString("Global", "DensityRatio", buf, path) ;
					GetDlgItemText(hDlg, ID_COMPNUMBER, buf, 5) ; 
					WritePrivateProfileString("Global", "CompNumber", buf, path) ;
					GetDlgItemText(hDlg, ID_TRYNUMBER, buf, 5) ; 
					WritePrivateProfileString("Global", "MaxTry", buf, path) ;
					GetDlgItemText(hDlg, ID_THRESHOLD2, buf, 5) ; 
					WritePrivateProfileString("Global", "Threshold", buf, path) ;
					EndDialog(hDlg,0) ;
				  break ;
				case IDCANCEL:
					EndDialog(hDlg,255) ;
				  break ;
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  TModeProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
int	i, j ;
HWND   hBtn ;	
char buf[36] ;
double PI=acos(-1) ;
static PTRSET pSet ;
static HGLOBAL hgPatSet ;        

	switch(message)
		{         
		case WM_INITDIALOG:
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
			hgPatSet=(HGLOBAL)LOWORD(lParam) ;
			pSet=(PTRSET)GlobalLock(hgPatSet) ;
			CheckRadioButton(hDialog, ID_CATCHNO, ID_CATCHNO+2*8, ID_CATCHNO+2*(pSet->tknum-2) ) ;
			for(i=0;i<pSet->tknum-1;i++) {
				sprintf(buf,"%.1f",pSet->tkangle[i+1]/PI*180.) ;
				SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
				}
			for(i=pSet->tknum-1;i<9;i++) {
				sprintf(buf,"0") ;
				SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
				}
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case ID_SPACEQ:
					for(i=0;i<9;i++) 
						if(IsDlgButtonChecked(hDialog,ID_CATCHNO+2*i)) 
							j=2+i ;
					for(i=0;i<j-1;i++) {                                   
						sprintf(buf,"%.1f",360./j) ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ; }
					for(i=j-1;i<9;i++) {                                   
						sprintf(buf,"0") ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ; }
				  break ;
				case ID_DEFAULT:
					ReadDefaultEffector(&pSet->tknum, pSet->tkangle) ;
					CheckRadioButton(hDialog, ID_CATCHNO, ID_CATCHNO+2*8,
													ID_CATCHNO+2*(pSet->tknum-2)) ;
					for(i=0;i<pSet->tknum-1;i++) {
						sprintf(buf,"%.1f",pSet->tkangle[i+1]/PI*180.) ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
						}
					for(i=pSet->tknum-1;i<9;i++) {
						sprintf(buf,"0") ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
						}
				  break ;
				case IDOK:
					for(i=0;i<9;i++) 
						if(IsDlgButtonChecked(hDialog,ID_CATCHNO+2*i)) 
							pSet->tknum=i+2 ;
					j=0 ;
					for(i=0;i<pSet->tknum;i++) {
						GetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf,36) ;
						j+=atoi(buf) ; }
					if(j<=360) {
						for(i=0;i<pSet->tknum;i++) {
							GetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf,36) ;
							pSet->tkangle[i+1]=(float)(atof(buf)/180.*PI) ; 
							}
							CompleteRot(pSet->tknum, pSet->tkangle) ;
							WriteDefaultEffector(pSet) ;
						}
					else {
						MessageBox(hDialog,"Ricalcolare le ampiezze",
							"Avviso", MB_ICONEXCLAMATION | MB_OK) ;
						break ;
						}                   
				case IDCANCEL:
					GlobalUnlock(hgPatSet) ;
					EndDialog (hDialog, 0) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  TImageProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
int	i, j ;
HWND   hBtn ;	
char buf[36] ;
double PI=acos(-1) ;
static PIMAGE pim ;

	switch(message)
		{         
		case WM_INITDIALOG:
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
			pim=(PIMAGE)lParam ;
			CheckRadioButton(hDialog, ID_CATCHNO, ID_CATCHNO+2*8, ID_CATCHNO+2*(pim->cpnum-2) ) ;
			for(i=0;i<pim->cpnum-1;i++) {
				sprintf(buf,"%.1f",pim->cpangle[i+1]/PI*180.) ;
				SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
				}
			for(i=pim->cpnum-1;i<9;i++) {
				sprintf(buf,"0") ;
				SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
				}
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case ID_SPACEQ:
					for(i=0;i<9;i++) 
						if(IsDlgButtonChecked(hDialog,ID_CATCHNO+2*i)) 
							j=2+i ;
					for(i=0;i<j-1;i++) {                                   
						sprintf(buf,"%.1f",360./j) ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ; }
					for(i=j-1;i<9;i++) {                                   
						sprintf(buf,"0") ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ; }
				  break ;
				case ID_DEFAULT:
					ReadDefaultEffector(&pim->cpnum, pim->cpangle) ;
					CheckRadioButton(hDialog, ID_CATCHNO, ID_CATCHNO+2*8,
													ID_CATCHNO+2*(pim->cpnum-2)) ;
					for(i=0;i<pim->cpnum-1;i++) {
						sprintf(buf,"%.1f",pim->cpangle[i+1]/PI*180.) ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
						}
					for(i=pim->cpnum-1;i<9;i++) {
						sprintf(buf,"0") ;
						SetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf) ;
						}
				  break ;
				case IDOK:
					for(i=0;i<9;i++) 
						if(IsDlgButtonChecked(hDialog,ID_CATCHNO+2*i)) 
							pim->cpnum=i+2 ;
					j=0 ;
					for(i=0;i<pim->cpnum;i++) {
						GetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf,36) ;
						j+=atoi(buf) ; }
					if(j<=360) {
						for(i=0;i<pim->cpnum;i++) {
							GetDlgItemText(hDialog,ID_CATCHANGLE+2*i,buf,36) ;
							pim->cpangle[i+1]=(float)(atof(buf)/180.*PI) ; 
							}
							CompleteRot(pim->cpnum, pim->cpangle) ;
						}
					else {
						MessageBox(hDialog,"Ricalcolare le ampiezze",
							"Avviso", MB_ICONEXCLAMATION | MB_OK) ;
						break ;
						}                   
				case IDCANCEL:
					EndDialog (hDialog, 0) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  PatternProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
BOOL	err ;
HWND	hBtn ;
PTRSET	pSet ;
PIMAGE	pim ;
ARRLIST arrList ;        
LOGFONT	logfont ;
static int id, compno ;           
static HFONT   hFont ;
static HGLOBAL hgPatSet ;
static PROC lpfnTModeProc ;
int i, c, lpItems[MAXARR] ;

	switch(message)
		{         
		case WM_INITDIALOG:
			/* identifica lo stato: nuovo, edit */
			id=(int)HIWORD(lParam) ;              
			/* blocca il puntatore al pattern set */
			hgPatSet=(HGLOBAL)LOWORD(lParam) ;
			pSet=(PTRSET)GlobalLock(hgPatSet) ; 
			/* numero degli invarianti */
			SetDlgItemInt(hDialog, ID_COMPNUMBER, pSet->bparm.input_nodes, TRUE) ;
			compno=pSet->bparm.input_nodes ;
			/* imposta il font della list box */
			GetObject(GetStockObject(ANSI_VAR_FONT), sizeof (LOGFONT), &logfont) ;
			logfont.lfHeight=16 ;
			logfont.lfWidth=0 ;
			hFont=CreateFontIndirect(&logfont) ;
			SendDlgItemMessage(hDialog,ID_BOXLIST, WM_SETFONT, (WPARAM)hFont, 0L) ;
			/* compila la list box */
			if(pSet->images>0) {
				SetDlgItemInt(hDialog, ID_NUMSEL, pSet->images, FALSE) ;
				pim=pSet->pFirstImage ;
			  	for(i=0;i<pSet->images;i++) {
		  			SendDlgItemMessage(hDialog,ID_BOXLIST,LB_ADDSTRING,0,
		  				(LPARAM)(LPCSTR)AnsiLower(pim->pai->arFileName)) ; 
		  			pim=pim->lpNext ;
		  			}
		  		}                    
		  	/* sblocca il pattern set */
	  		GlobalUnlock(hgPatSet) ;    
	  		/* fissa il fuoco sull'OK */
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case ID_LBCHANGE:                                             
					i=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0, 0L ) ;
					if(i>0)
						SetDlgItemInt(hDialog, ID_NUMSEL, i, FALSE) ;
					else 
						SetDlgItemText(hDialog, ID_NUMSEL, (LPCSTR)"") ;						
				  break ; 					
				case ID_CATCHMODE:          
						lpfnTModeProc=MakeProcInstance((PROC)TModeProc, hInst) ;
						DialogBoxParam(hInst, "CATCHANGLEBOX", hDialog,
							(DLGPROC)lpfnTModeProc,MAKELPARAM(hgPatSet,TRUE)) ;
						FreeProcInstance(lpfnTModeProc ) ;
				  break ;
				case ID_ADDARR:
					LBAddMSel(hDialog,ID_BOXLIST) ;
					SendMessage(hDialog,WM_COMMAND,(WPARAM)ID_LBCHANGE,0L) ;
			  	  break ;
				case ID_DELARR:
					if(IDYES==MessageBox(hDialog,"Rimuovere gli array selezionati?", 
						"Avviso", MB_YESNO | MB_ICONEXCLAMATION) ) {
						c=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETSELITEMS,
							(WPARAM) MAXARR, (LPARAM) (int *) lpItems ) ;
						for(i=c-1; i>-1; i--) 
							SendDlgItemMessage(hDialog, ID_BOXLIST, LB_DELETESTRING,
								(WPARAM)lpItems[i], 0L ) ;
						SendMessage(hDialog,WM_COMMAND,(WPARAM)ID_LBCHANGE,0L) ; }
					else {
						i=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0, 0L ) ;
						SendDlgItemMessage(hDialog, ID_BOXLIST, LB_SELITEMRANGE,
							(WPARAM) FALSE, MAKELPARAM(0,i-1) ) ; }
				  break ;
				case IDOK:
					/* crea la lista delle immagini */
					i=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0, 0L ) ;
					if (i>0) {                                                            
						arrList.names=LBRetMSelVect(hDialog,ID_BOXLIST,&(arrList.num)) ;
						MakeImageChain(hgPatSet, &arrList, id) ;
						FreeMultiSelVect(arrList.names,arrList.num) ;
						err=TRUE ;
						}
					else 
						err=FALSE ;   
					/* chiude */
					DeleteObject(hFont) ;
					EndDialog(hDialog,err) ;
				  break ;
				case IDCANCEL:                                                               
					DeleteObject(hFont) ;
					EndDialog (hDialog, 0) ;
				  break ;
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  DlgEditProc(HWND hEditDlg, UINT message, UINT wParam, LONG lParam)
{                
HWND		hWndParent ;
HCURSOR		hCursor ;
char 		buf[24] ;       
BOOL		err ;
static PARRINFO pNewAI,	pArrInfo ; 
static ARREDIT ad = { ID_THRESHOLD, 128, 100, 0, 0, 0 } ;                        

	switch(message)
		{
		case WM_INITDIALOG:         
			pArrInfo = (PARRINFO)lParam ;
			pNewAI = AllocArray(pArrInfo) ;
	    	CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,ID_NULL) ;
	    	wsprintf(buf,"%u",ad.grayThr) ;
			SetDlgItemText(hEditDlg,ID_THRBOX,buf) ;
			sprintf(buf,"%3.f",ad.zoom) ;
			SetDlgItemText(hEditDlg,ID_ZOOMBOX,buf) ;
			sprintf(buf,"%3.f",ad.angle) ;
			SetDlgItemText(hEditDlg,ID_ROTBOX,buf) ;
			sprintf(buf,"%3.f",ad.xOff) ;
			SetDlgItemText(hEditDlg,ID_XOFFSET,buf) ;
			sprintf(buf,"%3.f",ad.yOff) ;
			SetDlgItemText(hEditDlg,ID_YOFFSET,buf) ;
		  return TRUE ;

		case WM_COMMAND:
			switch (wParam)
				{
				case ID_NULL:
					CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,wParam) ;
				  break ;
				case ID_THRESHOLD:                                                             
					CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,wParam) ;
					ad.grayThr=(UINT)GetDlgItemInt(hEditDlg,ID_THRBOX,&err,FALSE) ;
					if ((!err)||(ad.grayThr>256)) {
						ad.grayThr = 128 ;
						wsprintf(buf,"%u",ad.grayThr) ;
						SetDlgItemText(hEditDlg,ID_THRBOX,buf) ; }
				  break ;
				case ID_BLACKWHITE:                                                         
					CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,wParam) ;
				  break ;
				case ID_CLEARHALFTONE:
					CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,wParam) ;
				  break ;
				case ID_DARKHALFTONE:                                                          
					CheckRadioButton(hEditDlg,ID_NULL,ID_DARKHALFTONE,wParam) ;
				  break ;
				case ID_THRBOX:
					ad.grayThr=(UINT)GetDlgItemInt(hEditDlg,wParam,&err,FALSE) ;
					if ((!err)||(ad.grayThr>256)) {
						ad.grayThr = 128 ;
						wsprintf(buf,"%u",ad.grayThr) ;
						SetDlgItemText(hEditDlg,wParam,buf) ; }
				  break ;
				case ID_ZOOMBOX:
					ad.zoom=(UINT)GetDlgItemInt(hEditDlg,wParam,&err,FALSE) ;
					if (!err) {
						ad.zoom = 100 ;
						wsprintf(buf,"%u",ad.zoom) ;
						SetDlgItemText(hEditDlg,wParam,buf) ; }
				  break ;
				case ID_ROTBOX:
					ad.angle=(int)GetDlgItemInt(hEditDlg,wParam,&err,TRUE) ;
					if (!err) {
						ad.angle = 0 ;
						wsprintf(buf,"%u",ad.angle) ;
						SetDlgItemText(hEditDlg,wParam,buf) ; }
				  break ;
				case ID_XOFFSET:                                                             
					ad.xOff=(int)GetDlgItemInt(hEditDlg,wParam,&err,TRUE) ;
					if (!err) {
						ad.xOff = 0 ;
						wsprintf(buf,"%i",ad.xOff) ;
						SetDlgItemText(hEditDlg,wParam,buf) ; }
				  break ;
				case ID_YOFFSET:                                                             
					ad.yOff=(int)GetDlgItemInt(hEditDlg,wParam,&err,TRUE) ;
					if (!err) {
						ad.yOff = 0 ;
						wsprintf(buf,"%i",ad.yOff) ;
						SetDlgItemText(hEditDlg,wParam,buf) ; }
				  break ;
				case ID_XNORM:
					hCursor=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					CopyArray(pNewAI,pArrInfo) ;     
					pArrPaint = ModifyArray(pNewAI,&ad) ;
					SaveARX(hEditDlg, pNewAI) ;
					SetCursor(hCursor) ;
				  break ;
				case IDOK:
					if (IsDlgButtonChecked(hEditDlg,ID_CLEARHALFTONE)) ad.wOp=ID_CLEARHALFTONE ;
					if (IsDlgButtonChecked(hEditDlg,ID_DARKHALFTONE)) ad.wOp=ID_DARKHALFTONE ;
					if (IsDlgButtonChecked(hEditDlg,ID_BLACKWHITE)) ad.wOp=ID_BLACKWHITE ;
					if (IsDlgButtonChecked(hEditDlg,ID_THRESHOLD)) ad.wOp=ID_THRESHOLD ;
					if (IsDlgButtonChecked(hEditDlg,ID_NULL)) ad.wOp=ID_NULL ;
					CopyArray(pNewAI,pArrInfo) ;     
					hCursor=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					pArrPaint = ModifyArray(pNewAI,&ad) ;
					SetCursor(hCursor) ;
					hWndParent=GetParent(hEditDlg) ;
					InvalidateRect(hWndParent,NULL,TRUE) ;
					SaveAs_Array(hEditDlg, pNewAI) ;
				  break ;
				case ID_PREVIEW:                                                        
					if (IsDlgButtonChecked(hEditDlg,ID_CLEARHALFTONE)) ad.wOp=ID_CLEARHALFTONE ;
					if (IsDlgButtonChecked(hEditDlg,ID_DARKHALFTONE)) ad.wOp=ID_DARKHALFTONE ;
					if (IsDlgButtonChecked(hEditDlg,ID_BLACKWHITE)) ad.wOp=ID_BLACKWHITE ;
					if (IsDlgButtonChecked(hEditDlg,ID_THRESHOLD)) ad.wOp=ID_THRESHOLD ;
					if (IsDlgButtonChecked(hEditDlg,ID_NULL)) ad.wOp=ID_NULL ;
					CopyArray(pNewAI,pArrInfo) ;     
					hCursor=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					pArrPaint = ModifyArray(pNewAI,&ad) ;
					SetCursor(hCursor) ;
					hWndParent=GetParent(hEditDlg) ;
					InvalidateRect(hWndParent,NULL,TRUE) ;
				  break ;     
				case ID_CLOSEARRBOX:
					pArrPaint=pArrInfo ;
					hWndParent=GetParent(hEditDlg) ;
					InvalidateRect(hWndParent,NULL,FALSE) ;
					UnloadArray(pNewAI) ;
					EndDialog (hEditDlg, 0) ;
				  return TRUE ;
			
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  MBInfoProc(HWND hDlg, UINT message, UINT wParam, LONG lParam)
{                
char buf[8] ;	
static PMBINFO pMBInfo ; 
BITMAPINFOHEADER bmih ;

	switch(message)
		{
		case WM_INITDIALOG:   
			pMBInfo=(PMBINFO)lParam ;
	       	hmemcpy(&bmih,LpDibs(pMBInfo),sizeof(BITMAPINFOHEADER)) ;
			SetDlgItemText(hDlg,ID_MBNAME,AnsiLower(pMBInfo->mbFileName)) ;
			wsprintf(buf,"%lu",bmih.biSizeImage) ;
			SetDlgItemText(hDlg,ID_MBSIZE,buf) ;      
			SetDlgItemInt(hDlg,ID_MBWID,(UINT)bmih.biWidth,FALSE) ;      
			SetDlgItemInt(hDlg,ID_MBHEI,(UINT)bmih.biHeight,FALSE) ;      
			SetDlgItemInt(hDlg,ID_MBCOL,(UINT)bmih.biBitCount,FALSE) ;      
		  return TRUE ;

		case WM_COMMAND:
			switch (wParam)
				{
				case IDOK:
					EndDialog (hDlg, 0) ;
				  return TRUE ;
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  CatchInfoProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{           
int 	i ;
char 	buf[36] ;
static PIMAGE  pim ;           

	switch(message)
		{                
		case WM_INITDIALOG:
			// puntatore ad image
			pim=(PIMAGE)lParam ;
			// baricentro                           
			sprintf(buf,"%7.5g",pim->g.x) ;
			SetDlgItemText(hDialog,ID_BX,buf) ; 
			sprintf(buf,"%7.5g",pim->g.y) ;
			SetDlgItemText(hDialog,ID_BY,buf) ; 
			sprintf(buf,"%5.2f",(180.*pim->teta)/3.1415) ;
			SetDlgItemText(hDialog,ID_TETA,buf) ; 
			// invarianti
			for (i=0;i<7;i++) {
				sprintf(buf,"%7.5g",pim->phi[i]) ;
				SetDlgItemText(hDialog,ID_F1+i,buf) ; }
			// presa
			for(i=0;i<pim->cpnum+1;i++) {
				sprintf(buf,"%d",i) ;
				SendDlgItemMessage(hDialog,ID_SELCP,CB_ADDSTRING,0,(LPARAM)buf) ;
				} ;
			// primo item
			SendDlgItemMessage(hDialog,ID_SELCP,CB_SETCURSEL,0,0L) ;
			sprintf(buf,"%d",pim->cp[0].x) ;
			SetDlgItemText(hDialog,ID_0X,buf) ; 
			sprintf(buf,"%d",pim->cp[0].y) ;
			SetDlgItemText(hDialog,ID_0Y,buf) ;
			// direzione di presa
			if (pim->catchdir)
				sprintf(buf,"Presa esterna in %d punti",pim->cpnum) ;
			else
				sprintf(buf,"Presa interna in %d punti",pim->cpnum) ;
			SetDlgItemText(hDialog,ID_CATCHDIR,buf) ; 
		  return TRUE ;
		case WM_COMMAND:
			switch (wParam)
			{	
				case IDOK:                             
					SendMessage(hDialog,WM_CLOSE,0,0L) ;                                            
				  return TRUE ;			
				case ID_SELCP:
					i=(int)SendDlgItemMessage(hDialog,ID_SELCP,CB_GETCURSEL,0,0L) ;
					sprintf(buf,"%d",pim->cp[i].x) ;
					SetDlgItemText(hDialog,ID_0X,buf) ; 
					sprintf(buf,"%d",pim->cp[i].y) ;
					SetDlgItemText(hDialog,ID_0Y,buf) ;
				  break ;
				}
		  break ;
		case WM_CLOSE:
	  		EndDialog(hDialog,0) ;
	      return TRUE ;
	}
    return FALSE ;    

} ;

void SetStructDialog(HWND hDialog, BPPARAM bpTemp) 
{
int		i ;
HWND	hCt ;
char   	buf[36] ;	

	CheckRadioButton(hDialog, ID_LAY1, ID_LAY3, ID_LAY1+bpTemp.layers-1) ;
	CheckRadioButton(hDialog, ID_LAYLIN1, ID_LAYTAN1, ID_LAYLIN1+bpTemp.lay1) ;
	CheckRadioButton(hDialog, ID_LAYLIN2, ID_LAYTAN2, ID_LAYLIN2+bpTemp.lay2) ;
	CheckRadioButton(hDialog, ID_LAYLIN3, ID_LAYTAN3, ID_LAYLIN3+bpTemp.lay3) ;
	for(i=ID_LAYTAN3-ID_LAYLIN1; i>(bpTemp.layers*2)-1; i--) {
		hCt=GetDlgItem(hDialog,ID_LAYLIN1+i) ;		
		EnableWindow(hCt,FALSE) ; }
	for(i=0; i<(bpTemp.layers*2); i++) {
		hCt=GetDlgItem(hDialog,ID_LAYLIN1+i) ;		
		EnableWindow(hCt,TRUE) ; }

	sprintf(buf,"%f",bpTemp.learn_rate) ;
	SetDlgItemText(hDialog,ID_LEARNRATE,buf) ;
	sprintf(buf,"%f",bpTemp.lr_inc) ;
	SetDlgItemText(hDialog,ID_LRINC,buf) ;
	sprintf(buf,"%f",bpTemp.lr_dec) ;
	SetDlgItemText(hDialog,ID_LRDEC,buf) ;
	sprintf(buf,"%d",bpTemp.input_nodes) ;
	SetDlgItemText(hDialog,ID_COMPNUMBER,buf) ;
	sprintf(buf,"%d",bpTemp.hidden_nodes) ;
	SetDlgItemText(hDialog,ID_HIDDENS,buf) ;
	sprintf(buf,"%f",bpTemp.momentum) ;
	SetDlgItemText(hDialog,ID_MOMENTUM,buf) ;
	sprintf(buf,"%f",bpTemp.err_ratio) ;
	SetDlgItemText(hDialog,ID_ERRATIO,buf) ;
} ;

void GetStructDialog(HWND hDialog, BPPARAM *bparm) 
{
char buf[36] ;

	if(IsDlgButtonChecked(hDialog, ID_LAY1)==1)
		bparm->layers=1 ;
	if(IsDlgButtonChecked(hDialog, ID_LAY2)==1)
		bparm->layers=2 ;
	if(IsDlgButtonChecked(hDialog, ID_LAY3)==1)
		bparm->layers=3 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYLIN1)==1)
		bparm->lay1=0 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYTAN1)==1)
		bparm->lay1=1 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYLIN2)==1)
		bparm->lay2=0 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYTAN2)==1)
		bparm->lay2=1 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYLIN3)==1)
		bparm->lay3=0 ;
	if(IsDlgButtonChecked(hDialog, ID_LAYTAN3)==1)
		bparm->lay3=1 ;
		
	GetDlgItemText(hDialog,ID_LEARNRATE,buf,36) ; 
	bparm->learn_rate=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_LRINC,buf,36) ; 
	bparm->lr_inc=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_LRDEC,buf,36) ; 
	bparm->lr_dec=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_COMPNUMBER,buf,36) ; 
	bparm->input_nodes=(int)atoi(buf) ; 
	GetDlgItemText(hDialog,ID_HIDDENS,buf,36) ; 
	bparm->hidden_nodes=(BYTE)atoi(buf) ; 
	GetDlgItemText(hDialog,ID_MOMENTUM,buf,36) ; 
	bparm->momentum=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_ERRATIO,buf,36) ; 
	bparm->err_ratio=(float)atof(buf) ; 
} ;

long  PASCAL  StructProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
UINT	   c ;
BOOL   err ;
HWND   hBtn ;   
static PTRSET pSet ;
static HGLOBAL hgPatSet ;                       
static BPPARAM bpTemp ;			

	switch(message)
		{         
		case WM_INITDIALOG:
			hgPatSet=(HGLOBAL)LOWORD(lParam) ;
			pSet=(PTRSET)GlobalLock(hgPatSet) ;
			
			if(pSet->bparm.hidden_nodes==0)
				pSet->bparm.hidden_nodes=(BYTE)pSet->images ;

			_fmemcpy(&bpTemp,&(pSet->bparm),sizeof(BPPARAM)) ;
			SetStructDialog(hDialog,bpTemp) ;

			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case ID_LAY1:     
				case ID_LAY2:     
				case ID_LAY3:     
					for(c=0;c<(wParam-ID_LAY1+1)*2;c++) {
						hBtn=GetDlgItem(hDialog,ID_LAYLIN1+c) ;		
						EnableWindow(hBtn,TRUE) ; }
					for(c=(wParam-ID_LAY1+1)*2;c<ID_LAYTAN3+1;c++) {
						hBtn=GetDlgItem(hDialog,ID_LAYLIN1+c) ;		
						EnableWindow(hBtn,FALSE) ; }
				  break ;
				case ID_COMPNUMBER:     
					/* controllo run-time del numero degli invar. */
					c=GetDlgItemInt(hDialog,ID_COMPNUMBER,&err,FALSE) ;
					if ((!err)||(c<1)||(c>7))
						SetDlgItemText(hDialog,ID_COMPNUMBER,"6\0") ;
				  break ;
				case ID_DEFPARM:                                 
					/* carica la struttura di default */
					if(GetDefStruct(&bpTemp)) 
						SetStructDialog(hDialog,bpTemp) ;
				  break ;					
				case IDOK:                              
					/*	se l'err non è stato raggiunto e vi sono le 
					    matrici dei pesi, queste vengono eliminate	*/
					if(!pSet->isGoal) {
						if(pSet->isWBMatrix) {
							if(IDYES==MessageBox(hDialog,
								"La conferma provoca la cancellazione delle matrici.\nProseguire comunque?",
								"Avviso", MB_ICONEXCLAMATION | MB_YESNO)) 
									FreeWBMatrix(hgPatSet) ;
							else
								break ;      
							}
						GetStructDialog(hDialog,&(pSet->bparm)) ;
						}
					GlobalUnlock(hgPatSet) ;
					EndDialog (hDialog, 255) ;	
					break ; 
				case IDCANCEL:
					GlobalUnlock(hgPatSet) ;
					EndDialog (hDialog, 0) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;

void SetParamDialog(HWND hDialog, BPPARAM bpTemp) 
{
char   buf[36] ;	

	sprintf(buf,"%u",bpTemp.disp_freq) ;
	SetDlgItemText(hDialog,ID_DISPFREQ,buf) ;
	sprintf(buf,"%lu",bpTemp.max_epoch) ;
	SetDlgItemText(hDialog,ID_MAXEPOCH,buf) ;
	sprintf(buf,"%lu",bpTemp.save_freq) ;
	SetDlgItemText(hDialog,ID_SAVEFREQ,buf) ;
	sprintf(buf,"%f",bpTemp.err_goal) ;
	SetDlgItemText(hDialog,ID_ERRGOAL,buf) ;
	CheckDlgButton(hDialog,
		ID_ASKDOUBLE, bpTemp.ask_double) ;
} ;

void GetParamDialog(HWND hDialog, PTRSET pSet) 
{
char buf[36] ;

	GetDlgItemText(hDialog,ID_ERRGOAL,buf,36) ; 
	pSet->bparm.err_goal=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_DISPFREQ,buf,36) ; 
	pSet->bparm.disp_freq=(UINT)atof(buf) ; 
	GetDlgItemText(hDialog,ID_MAXEPOCH,buf,36) ; 
	pSet->bparm.max_epoch=(ULONG)atof(buf) ; 
	GetDlgItemText(hDialog,ID_SAVEFREQ,buf,36) ; 
	pSet->bparm.save_freq=(ULONG)atof(buf) ; 
	pSet->bparm.ask_double=
		IsDlgButtonChecked(hDialog, ID_ASKDOUBLE) ;
} ;

long  PASCAL  ParamProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
HWND   hBtn, hwndParent ;	
static PTRSET pSet ;
static HGLOBAL hgPatSet ;        
static PROC lpfnStructProc ;        
static BPPARAM bpTemp ;			

	switch(message)
		{         
		case WM_INITDIALOG:
			hgPatSet=(HGLOBAL)LOWORD(lParam) ;
			pSet=(PTRSET)GlobalLock(hgPatSet) ;
			_fmemcpy(&bpTemp,&(pSet->bparm),sizeof(BPPARAM)) ;
			SetParamDialog(hDialog,bpTemp) ;
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
			if(pSet->isGoal) {
				hBtn=GetDlgItem(hDialog,ID_CALCFROMPARAM) ;
				EnableWindow(hBtn,FALSE) ; }
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case ID_ADVPARM:
					lpfnStructProc=MakeProcInstance((PROC)StructProc, hInst) ;
					DialogBoxParam(hInst, "BACKSTRUCTBOX", hDialog,
						(DLGPROC)lpfnStructProc,MAKELPARAM(hgPatSet,0)) ;
					FreeProcInstance(lpfnStructProc ) ;
				  break ;
				case ID_DEFPARM:
					if(GetDefParam(&bpTemp)) 
						SetParamDialog(hDialog,bpTemp) ;
				  break ;					
				case IDOK:
					if(!pSet->isGoal)
						GetParamDialog(hDialog,pSet) ;
					GlobalUnlock(hgPatSet) ;
					EndDialog (hDialog, 255) ;                            
				  break ;                
				case IDCANCEL:
					GlobalUnlock(hgPatSet) ;
					EndDialog (hDialog, 0) ;                                            
				  break ;     
				case ID_CALCFROMPARAM:       
					GetParamDialog(hDialog,pSet) ;
					GlobalUnlock(hgPatSet) ;
					hwndParent=GetParent(hDialog) ;
					EndDialog (hDialog, 0) ;
					SendMessage(hwndParent,WM_COMMAND,ID_CALCBP,0L) ;
				  break ;
				}
			  break ;
		}
	  return FALSE ;
} ;

void SetRTParamDialog(HWND hDialog, BPPARAM bp) 
{
char   	buf[36] ;	

	sprintf(buf,"%f",bp.learn_rate) ;
	SetDlgItemText(hDialog,ID_LEARNRATE,buf) ;
	sprintf(buf,"%f",bp.lr_inc) ;
	SetDlgItemText(hDialog,ID_LRINC,buf) ;
	sprintf(buf,"%f",bp.lr_dec) ;
	SetDlgItemText(hDialog,ID_LRDEC,buf) ;
	sprintf(buf,"%f",bp.momentum) ;
	SetDlgItemText(hDialog,ID_MOMENTUM,buf) ;
	sprintf(buf,"%f",bp.err_ratio) ;
	SetDlgItemText(hDialog,ID_ERRATIO,buf) ;
	sprintf(buf,"%f",bp.err_goal) ;
	SetDlgItemText(hDialog,ID_ERRGOAL,buf) ;
} ;

void GetRTParamDialog(HWND hDialog, PTRSET pSet) 
{
char buf[36] ;

	GetDlgItemText(hDialog,ID_LEARNRATE,buf,36) ; 
	pSet->bparm.learn_rate=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_LRINC,buf,36) ; 
	pSet->bparm.lr_inc=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_LRDEC,buf,36) ; 
	pSet->bparm.lr_dec=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_MOMENTUM,buf,36) ; 
	pSet->bparm.momentum=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_ERRATIO,buf,36) ; 
	pSet->bparm.err_ratio=(float)atof(buf) ; 
	GetDlgItemText(hDialog,ID_ERRGOAL,buf,36) ; 
	pSet->bparm.err_goal=(float)atof(buf) ; 
} ;

long  PASCAL  RTParamProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
HWND   hBtn ;   
static PTRSET pSet ;

	switch(message)
		{         
		case WM_INITDIALOG:
			pSet=(PTRSET)(lParam) ;
			SetRTParamDialog(hDialog,pSet->bparm) ;
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case IDOK:                              
					GetRTParamDialog(hDialog,pSet) ;
				case IDCANCEL:
					EndDialog (hDialog, 1) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  PauseProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
HWND   hBtn ;
static int rv ;
static PTRSET pSet ;

	switch(message)
		{         
		case WM_INITDIALOG:
			rv=ID_STORE ;
			pSet=(PTRSET)(lParam) ;			
			CheckDlgButton(hDialog,ID_STORE,1) ;
			hBtn=GetDlgItem(hDialog,ID_STORE) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{    
				case ID_SAVEMETA:
					CopyErrorWMF(hDialog,pSet) ;
				  break ;
				case ID_QUIT:
				case ID_STOREXIT:
				case ID_STORE:
					rv=wParam ;
				  break ;                
				case IDCANCEL:
					EndDialog (hDialog, ID_CONTINUE) ;
				  break ;
				case IDOK:
					EndDialog (hDialog, rv) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;

long  PASCAL  GetMetricProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{           
int 	i ;
char 	buf[36] ;
static  PIMAGE  pim ;           

	switch(message)
		{                
		case WM_INITDIALOG:
			// puntatore ad image
			pim=(PIMAGE)lParam ;
			// baricentro                           
			sprintf(buf,"%.1f mm",pim->rInfo.baric.x) ;
			SetDlgItemText(hDialog,ID_METBX,buf) ; 
			sprintf(buf,"%.1f mm",pim->rInfo.baric.y) ;
			SetDlgItemText(hDialog,ID_METBY,buf) ; 
			sprintf(buf,"%.2f°",(180.*pim->rInfo.gamma)/3.1415) ;
			SetDlgItemText(hDialog,ID_TETA,buf) ; 
			// presa
			for(i=0;i<pim->cpnum+1;i++) {
				sprintf(buf,"%d",i) ;
				SendDlgItemMessage(hDialog,ID_SELCP,CB_ADDSTRING,0,(LPARAM)buf) ;
				} ;
			// primo item
			SendDlgItemMessage(hDialog,ID_SELCP,CB_SETCURSEL,0,0L) ;
			sprintf(buf,"%d",pim->rInfo.rcp[0].x) ;
			SetDlgItemText(hDialog,ID_REALX,buf) ; 
			sprintf(buf,"%d",pim->rInfo.rcp[0].y) ;
			SetDlgItemText(hDialog,ID_REALY,buf) ;
			// direzione di presa
			if (pim->catchdir)
				sprintf(buf,"Presa esterna in %d punti",pim->cpnum) ;
			else
				sprintf(buf,"Presa interna in %d punti",pim->cpnum) ;
			SetDlgItemText(hDialog,ID_CATCHDIR,buf) ; 
		  return TRUE ;
		case WM_COMMAND:
			switch (wParam)
			{	
				case IDOK:                             
					SendMessage(hDialog,WM_CLOSE,0,0L) ;                                            
				  return TRUE ;			
				case ID_SELCP:
					i=(int)SendDlgItemMessage(hDialog,ID_SELCP,CB_GETCURSEL,0,0L) ;
					sprintf(buf,"%.1f",pim->rInfo.rcp[i].x) ;
					SetDlgItemText(hDialog,ID_REALX,buf) ; 
					sprintf(buf,"%.1f",pim->rInfo.rcp[i].y) ;
					SetDlgItemText(hDialog,ID_REALY,buf) ;
				  break ;
				}
		  break ;
		case WM_CLOSE:
	  		EndDialog(hDialog,0) ;
	      return TRUE ;
	}
    return FALSE ;    

} ;


long  PASCAL  SetMetricProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
char   buf[36] ;
HWND   hBtn ;   
static PTRSET pSet ;
static char path[PATHMAX] ;	                                   
static double PI = acos(-1) ;


	switch(message)
		{         
		case WM_INITDIALOG:
			pSet=(PTRSET)lParam ;
			GetIniPath(path) ;
			GetPrivateProfileString("Calibration", "Xpos", "0\0", buf, 36, path) ;
			SetDlgItemText(hDialog,ID_XORG,buf) ;
			GetPrivateProfileString("Calibration", "Ypos", "0\0", buf, 36, path) ;
			SetDlgItemText(hDialog,ID_YORG,buf) ;
			GetPrivateProfileString("Calibration", "Xlen", "100\0", buf, 36, path) ;
			SetDlgItemText(hDialog,ID_XLEN,buf) ;
			GetPrivateProfileString("Calibration", "Ylen", "100\0", buf, 36, path) ;
			SetDlgItemText(hDialog,ID_YLEN,buf) ;
			GetPrivateProfileString("Calibration", "Gamma", "0\0", buf, 36, path) ;
			sprintf(buf,"%.2f",(180./PI)*atof(buf)) ;
			SetDlgItemText(hDialog,ID_GAMMA,buf) ;
			hBtn=GetDlgItem(hDialog,IDOK) ;
			SetFocus(hBtn) ;
		  break ;
		case WM_COMMAND:
			switch (wParam)
				{                                                              
				case IDOK:                              
					GetDlgItemText(hDialog,ID_XORG,buf,36) ;
					WritePrivateProfileString("Calibration", "Xpos", buf, path) ;
					GetDlgItemText(hDialog,ID_YORG,buf,36) ;
					WritePrivateProfileString("Calibration", "Ypos", buf, path) ;
					GetDlgItemText(hDialog,ID_XLEN,buf,36) ;
					WritePrivateProfileString("Calibration", "Xlen", buf, path) ;
					GetDlgItemText(hDialog,ID_YLEN,buf,36) ;
					WritePrivateProfileString("Calibration", "Ylen", buf, path) ;
					GetDlgItemText(hDialog,ID_GAMMA,buf,36) ;
					sprintf(buf,"%.2f",(PI/180.)*atof(buf)) ;
					WritePrivateProfileString("Calibration", "Gamma", buf, path) ;
				case IDCANCEL:
					EndDialog (hDialog, 1) ;                                            
				  break ;     
				}
			  break ;
		}
	  return FALSE ;
} ;
