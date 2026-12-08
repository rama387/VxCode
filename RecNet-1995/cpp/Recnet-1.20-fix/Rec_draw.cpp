/*********************/
/*    rec_draw.cpp	 */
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
#include <float.h>

#include "resource.h"
#include "rec_arbm.h"
#include "rec_math.h"
#include "rec_mtrx.h"

extern ULONG reclen ;
extern HINSTANCE hInst ;

#define K 12.		/*  dimensione frecce  */
#define STEP 10		/*  passo tacche (nicks) */		
#define NICK 6		/*  larghezza tacche */

const double PI = acos(-1) ;

/*************************************/
/* Funzioni per il disegno di simboli*/
/*************************************/

BOOL Arrow(HDC hdc, int x, int y, int a)
{
POINT pt[3] ;            
	
	pt[0].x=x ;
	pt[0].y=y ;            
	pt[1].x=x+(int)floor(K*cos((a+15)/180.*PI)) ;
	pt[1].y=y-(int)floor(K*sin((a+15)/180.*PI)) ;
	pt[2].x=x+(int)floor(K*cos((a-15)/180.*PI)) ;
	pt[2].y=y-(int)floor(K*sin((a-15)/180.*PI)) ;
	return Polygon(hdc,(LPPOINT)&pt,3) ;
} ;

BOOL DemiArrow(HDC hdc, int x, int y, double a)
{
double da ;
POINT pt[3] ;            
	
	da=PI/8. ;
	pt[0].x=x ;
	pt[0].y=y ;            
	pt[1].x=x+(int)floor(K/2.*cos(a-da+PI)) ;
	pt[1].y=y+(int)floor(K/2.*sin(a-da+PI)) ;
	pt[2].x=x+(int)floor(K/2.*cos(a+da+PI)) ;
	pt[2].y=y+(int)floor(K/2.*sin(a+da+PI)) ;
	return Polygon(hdc,(LPPOINT)&pt,3) ;
} ;

void CatchPie(HDC hdc, RECT *pr, BOOL catchdir)
{                         
double 	angle, dir ;

	if (catchdir==1) dir=PI ;
	else dir=0. ; 

	if (pr->left!=pr->right) {
		angle = atan2(pr->bottom-pr->top,pr->right-pr->left) ;
		DemiArrow(hdc,pr->right,pr->bottom,angle+dir) ; }
	else {
		if (pr->bottom>pr->top)
			DemiArrow(hdc,pr->right,pr->bottom,PI/2.+dir) ; 
		else                                  
			DemiArrow(hdc,pr->right,pr->bottom,1.5*PI-dir) ; }
	
} ;

// Consente di disegnare un rettangolo
// pieno senza impostare il pennello.
void FillBoundedRect(HDC hdc, RECT *pr, HBRUSH hbr)
{
	Rectangle(hdc,pr->left-1,
		pr->top-1,pr->right+1,pr->bottom+1) ;
	FillRect(hdc,pr,hbr) ;
} ;

/***************************************/
/* 		Funzioni non parametriche      */
/*      per il disegno di immagini     */
/***************************************/

void PaintImage(HDC hdc, RECT *rc1, PMBINFO pmbi)
{
float	wrate, hrate, rate ;
POINT	size ;
RECT	rc2 ;

	size = GBDIM(pmbi) ;   
	wrate=(float)(1.*size.x/(rc1->right-rc1->left)) ;
	hrate=(float)(1.*size.y/(rc1->bottom-rc1->top)) ;
	rate=max(wrate,hrate) ;
	rc2.left=(int)(rc1->left+ceil(((rc1->right-rc1->left)-size.x/rate)/2.)+1) ;
	rc2.top=(int)(rc1->top+ceil(((rc1->bottom-rc1->top)-size.y/rate)/2.)+1) ;
	rc2.right=(int)floor(1.*size.x/rate)-1 ;
	rc2.bottom=(int)floor(1.*size.y/rate)-1 ;
	StretchDIBits (hdc,
		   rc2.left,rc2.top,
		   rc2.right,rc2.bottom,
		   0, 0, size.x, size.y,
	   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi),
	   	   DIB_RGB_COLORS, SRCCOPY ) ;                      

} ;

void PaintDirect(HWND hwnd, PMBINFO pmbi, BOOL resize)
{
HDC			hdc ;
PAINTSTRUCT ps ;
RECT		cr, wr ;     
POINT		size ;

	hdc=BeginPaint (hwnd, &ps) ;
	GetClientRect(hwnd,&cr) ;
	if(resize) {
		GetWindowRect(hwnd,&wr) ;
		size=GBDIM(pmbi) ;
		MoveWindow(hwnd,wr.left,wr.top,
			wr.right-wr.left-(cr.right-cr.left)+size.x,
			wr.bottom-wr.top-(cr.bottom-cr.top)+size.y,
			TRUE) ; 
		cr.right=size.x ; 
		cr.bottom=size.y ;}
	PaintImage(hdc, &cr, pmbi) ;
	EndPaint(hwnd,&ps) ; 
} ;

/***************************************/
/* 		  Funzioni parametriche        */
/*      per il disegno di immagini     */
/***************************************/

void Nick(HDC hdc, RECT * pr, float rate) 
{
int	i, a, b, step ; ;                          

	step=(int)(1.*STEP/rate) ;
	if(pr->right==pr->left) {
		a=(pr->top+pr->bottom)/2 ;
		b=pr->bottom ;
		for(i=a+step;i<b;i+=step) {
			MoveToEx(hdc,pr->left-NICK/2,i,NULL) ;
			LineTo(hdc,pr->left+NICK/2+1,i) ;
			}                   
		b=pr->top ;
		for(i=a-step;i>b;i-=step) {
			MoveToEx(hdc,pr->left-NICK/2,i,NULL) ;
			LineTo(hdc,pr->left+NICK/2+1,i) ;
			}                   
		}           
	if(pr->top==pr->bottom) {
		a=(pr->right+pr->left)/2 ;
		b=pr->right ;
		for(i=a+step;i<b;i+=step) {
			MoveToEx(hdc,i,pr->top-NICK/2,NULL) ;
			LineTo(hdc,i,pr->top+NICK/2+1) ;
			}                   
		b=pr->left ;
		for(i=a-step;i>b;i-=step) {
			MoveToEx(hdc,i,pr->top-NICK/2,NULL) ;
			LineTo(hdc,i,pr->top+NICK/2+1) ;
			}                   
		}           
} ;
			
// disegna direttamente sul device context
// effettuando la scalatura se il caso
// flag: 0 nulla, 1 assi, 2 presa, 3 assi e presa
void PaintImageBetter(HDC hdc, RECT *rc1, PIMAGE pim, int flag)
{
int		i ;
POINT	size ;
PMBINFO pmbi ;
POINT * lppt ;
RECT	rc2, rc3 ;
HBRUSH	hbrNew, hbrOld ;
HPEN 	hNewPen, hOldPen ; 
float	wrate, hrate, rate ;

	// immagine e scalatura
	pmbi=ArrayToMB(pim->pai) ; 
	size=GBDIM(pmbi) ;   
	wrate=(float)(1.*size.x/(rc1->right-rc1->left)) ;
	hrate=(float)(1.*size.y/(rc1->bottom-rc1->top)) ;
	rate=max(wrate,hrate) ;
	rc2.left=(int)(rc1->left+ceil(((rc1->right-rc1->left)-size.x/rate)/2.)) ;
	rc2.top=(int)(rc1->top+ceil(((rc1->bottom-rc1->top)-size.y/rate)/2.)) ;
	rc2.right=rc2.left+(int)floor(1.*size.x/rate) ;
	rc2.bottom=rc2.top+(int)floor(1.*size.y/rate) ;
	StretchDIBits (hdc,
		   rc2.left, rc2.top,
		   rc2.right-rc2.left, rc2.bottom-rc2.top,
		   0, 0, size.x, size.y,
	   	   GPBITS(pmbi), (LPBITMAPINFO)LpDibs(pmbi),
	   	   DIB_RGB_COLORS, SRCCOPY ) ;                      
	UnloadBitmap(pmbi) ;

	// assi
	if((flag==1)||(flag==3)) {
		// crea e seleziona nuova penna
		hNewPen=CreatePen(PS_SOLID, 0, RGB(0,0,255)) ;
		hOldPen=(HPEN)SelectObject(hdc,hNewPen) ;
		// asse y
		rc3.top=rc2.top ;
		rc3.bottom=rc2.bottom ;
		rc3.left=rc3.right=(rc2.left+rc2.right)/2 ;
		MoveToEx(hdc,rc3.left, rc3.top+1,NULL) ;
		LineTo(hdc,rc3.right, rc3.bottom) ;
		Nick(hdc,&rc3,rate) ;
		// asse x              
		rc3.left=rc2.left ;
		rc3.right=rc2.right ;
		rc3.top=rc3.bottom=(rc2.top+rc2.bottom)/2 ;
		MoveToEx(hdc,rc3.left+1, rc3.top,NULL) ;
		LineTo(hdc,rc3.right, rc3.bottom) ;
		Nick(hdc,&rc3,rate) ;
		// riseleziona vecchia penna e cancella nuova
		SelectObject(hdc,hOldPen) ;
		DeleteObject(hNewPen) ;
		}

	// presa
	if(((flag==2)||(flag==3))&&(pim->isCatch)) {
		// crea e seleziona nuovi penna e pennello
		hNewPen=CreatePen(PS_SOLID, 0, RGB(255,0,0)) ;
		hOldPen=(HPEN)SelectObject(hdc,hNewPen) ;
		hbrNew=CreateSolidBrush(RGB(255,0,0)) ;
		hbrOld=(HBRUSH)SelectObject(hdc,hbrNew) ; 
		// imposta rettangolo di base 
		// e trasforma i punti dal riferimento
		// cartesiano in coordinate schermo
		rc3.left=0 ;
		rc3.top=0 ;
		rc3.right=size.x ;
		rc3.bottom=size.y ;
		lppt=(POINT *)GAP((pim->cpnum+1)*sizeof(POINT)) ;
		hmemcpy(lppt,pim->cp,(pim->cpnum+1)*sizeof(POINT)) ;
		CartesianToScreen(&rc3, &rc2, lppt, pim->cpnum+1) ;          
		// punti di presa
		rc3.left=lppt[0].x ;
		rc3.top=lppt[0].y ;
		for(i=1;i<pim->cpnum+1;i++) {
			rc3.right=lppt[i].x ;
			rc3.bottom=lppt[i].y ;
			MoveToEx(hdc,rc3.left,rc3.top,NULL) ;
			LineTo(hdc,rc3.right,rc3.bottom) ;
			CatchPie(hdc,&rc3,pim->catchdir) ;
		}
		// riseleziona vecchi oggetti
		// e distrugge i nuovi
		SelectObject(hdc,hOldPen) ;
		DeleteObject(hNewPen) ;
		SelectObject(hdc,hbrOld) ;
		DeleteObject(hbrNew) ;
		GFP(lppt) ;
		}

} ;
	
void PaintDirectBetter(HWND hwnd, PIMAGE pim)
{
HDC			hdc ;
PAINTSTRUCT ps ;
RECT		cr, wr ;     
POINT		size ;

	hdc=BeginPaint (hwnd, &ps) ;
	GetClientRect(hwnd,&cr) ;
	GetWindowRect(hwnd,&wr) ;
	size.x=(int)pim->pai->arWidth ;
	size.y=(int)pim->pai->arHeight ;
	MoveWindow(hwnd,wr.left,wr.top,
		wr.right-wr.left-(cr.right-cr.left)+size.x,
		wr.bottom-wr.top-(cr.bottom-cr.top)+size.y,
		TRUE) ; 
	cr.right=size.x ; 
	cr.bottom=size.y ;
	PaintImageBetter(hdc, &cr, pim, 3) ;
	EndPaint(hwnd,&ps) ; 
} ;

/***************************************/
/* Funzioni per il disegno di finestre */
/***************************************/

int DrawStatusBar(HDC hdc, RECT *pRect)
{
RECT	cr ;
HDC		hdcMem ;
HBITMAP hbmpOld ;
HBITMAP hBitmap ;

		hmemcpy(&cr,pRect,sizeof(RECT)) ;
		hBitmap=LoadBitmap(hInst,"BMP_STATCALC") ;
		DPtoLP(hdc,(LPPOINT)&cr,2) ;
  		hdcMem=CreateCompatibleDC(hdc) ;
  		hbmpOld=(HBITMAP)SelectObject(hdcMem,hBitmap) ;
  		StretchBlt(	hdc, cr.left, cr.bottom-25, 15, 25, 
  					hdcMem, 0, 0, 15, 25, SRCCOPY) ; 
  		StretchBlt(	hdc, cr.left+15, cr.bottom-25, cr.right-cr.left-30, 25, 
  					hdcMem, 15, 0, 30, 25, SRCCOPY) ; 
  		StretchBlt(	hdc, cr.right-15, cr.bottom-25, 15, 25, 
  					hdcMem, 55, 0, 15, 25, SRCCOPY) ; 
  		SelectObject(hdcMem,hbmpOld) ;
  		DeleteObject(hBitmap) ;
  		DeleteDC(hdcMem) ;
  		return 25 ;
} ;

void DrawStatusText(HDC hdc, PTRSET pSet, RECT *pRect) 
{
RECT	cr, rect[5] ;
char 	buf[36] ;    
int		i ;
LOGFONT logfont ; 
HFONT	hFont, hOldFont ; 

		hmemcpy(&cr,pRect,sizeof(RECT)) ;
		DPtoLP(hdc,(LPPOINT)&cr,2) ;
		GetObject(GetStockObject(ANSI_VAR_FONT), sizeof (LOGFONT), &logfont) ;
		hFont=CreateFontIndirect(&logfont) ;
		hOldFont=(HFONT)SelectObject(hdc,hFont) ;
		SetBkColor(hdc,RGB(192,192,192)) ;
		cr.left+=6 ;
		cr.right-=6 ;
		for(i=0;i<5;i++) {
			rect[i].top=cr.bottom-21 ;
			rect[i].bottom=cr.bottom-3 ;
			rect[i].left=cr.left+(int)(((cr.right-cr.left)/5.*i)+(cr.right-cr.left)*.01) ;
			rect[i].right=cr.left+(int)(((cr.right-cr.left)/5.*(i+1))-(cr.right-cr.left)*.01) ; }
		i=sprintf(buf,"Epoche: %lu",(pSet->cstat.disp_trained-1)*pSet->bparm.disp_freq) ;
		DrawText(hdc,buf,i,&rect[0],DT_VCENTER | DT_SINGLELINE) ; 
		i=sprintf(buf,"L.rate: %f",pSet->bparm.learn_rate) ;
		DrawText(hdc,buf,i,&rect[1],DT_VCENTER | DT_SINGLELINE) ; 
		i=sprintf(buf,"SSE: %f",pSet->cstat.reached_sserr) ;
		DrawText(hdc,buf,i,&rect[2],DT_VCENTER | DT_SINGLELINE) ; 
		if(pSet->cstat.mini_sserr<FLT_MAX)
			i=sprintf(buf,"Min: %f",pSet->cstat.mini_sserr) ;
		else
			i=sprintf(buf,"Min: %f",0.) ;
		DrawText(hdc,buf,i,&rect[3],DT_VCENTER | DT_SINGLELINE) ; 
		i=sprintf(buf,"MME: %f",pSet->cstat.reached_mmerr) ;
		DrawText(hdc,buf,i,&rect[4],DT_VCENTER | DT_SINGLELINE) ; 
		SelectObject(hdc,hOldFont) ;
		DeleteObject(hFont) ;
} ;

int ErrorPlot(HDC hdc ,int X, int Y, PTRSET pSet)
{
RECT	rc ;
POINT	p ;
LOGFONT	lf ;           
char	buf[10] ;
int		i, j, curitem ;
float	maxrec, minrec,
		diff, val ;                          
HPEN	hPen, hOldPen ;      
HFONT	hfNew, hfOld ;
int		xbase = (int)(.1*X),
		ybase = (int)(.1*Y),
		xext  = (int)(.85*X),
		yext  = (int)(.85*Y); 

  		curitem = (int)((pSet->cstat.disp_trained-pSet->start_disp)%reclen) ;
  		if (curitem) {
	  		// max min error
	  		minrec = FLT_MAX ;
	  		maxrec = -FLT_MAX ;
			for (i=1; i<curitem+1 ; i++) {
				if ((val=pSet->record[i])!=0) 
					val=(float)log10(val) ;
				else val=0. ;
				minrec=min(minrec,val) ;
				maxrec=max(maxrec,val) ;
				}                                        
			minrec=(float)floor(minrec) ;
			maxrec=(float)ceil(maxrec) ;
			diff=maxrec-minrec ;
			// axes & labels
			SetBkColor(hdc,GetSysColor(COLOR_WINDOW)) ;
			GetObject(GetStockObject(ANSI_VAR_FONT), sizeof(LOGFONT), (LPSTR)&lf) ;
			hfNew=CreateFontIndirect(&lf) ;
			hfOld=(HFONT)SelectObject(hdc,hfNew) ;
			hPen=CreatePen(PS_SOLID, 1, RGB(0,0,0) ) ;
			hOldPen=(HPEN)SelectObject(hdc,hPen) ;
			MoveToEx(hdc, xbase, ybase+yext,NULL) ;
			LineTo(hdc, xbase, ybase) ;
			LineTo(hdc, xbase+xext, ybase) ;              
			LineTo(hdc, xbase+xext, ybase+yext) ;              
			// logaritmiche ;
			rc.left  =(int)(.1*xbase) ;
			rc.right =(int)(.9*xbase) ;
			for(i=(int)minrec;i<(int)maxrec;i++) {          
				j=sprintf(buf,"%f",pow(10,i)) ;
				rc.bottom=ybase+(int)(yext/diff*(i-minrec)) ;
				rc.top   =rc.bottom+(int)(1.1*lf.lfHeight) ;
				DrawText(hdc,buf,j,&rc,DT_RIGHT) ;
				for(j=1;j<11;j++) {               
					val=(float)(yext/diff*(log10(j*pow(10,i))-minrec)) ;
					MoveToEx(hdc, xbase, ybase+(int)floor(val),NULL) ;
					LineTo(hdc, xbase+xext, ybase+(int)floor(val)) ;
				}
			}				
			// asse x
			rc.top=(int)(.9*ybase) ;
			rc.bottom=rc.top-(int)(1.1*lf.lfHeight) ;
			for(i=1;i<5;i++) {
				MoveToEx(hdc,xbase+(int)(xext/4.*i),ybase,NULL) ;
				LineTo(hdc,xbase+(int)(xext/4.*i),ybase+(int)(yext*.025)) ;
				j=sprintf(buf,"%.f",
					((floor(1.*(pSet->cstat.disp_trained-pSet->start_disp)/reclen)+i/4.)
					*reclen+pSet->start_disp)*pSet->bparm.disp_freq) ;
				rc.left=xbase+(int)(xext/4.*i-j/2.*lf.lfWidth) ;
				rc.right=xbase+(int)(xext/4.*i+j/2.*lf.lfWidth) ; 
				DrawText(hdc,buf,j,&rc,DT_CENTER) ; }
			SelectObject(hdc,hOldPen) ;
			DeletePen(hPen) ;              
			SelectObject(hdc,hfOld) ;
			DeleteObject(hfNew) ;
	  		// error plot
			hPen=CreatePen(PS_SOLID, 1, RGB(255,0,0) ) ;
			hOldPen=(HPEN)SelectObject(hdc,hPen) ;
			p.x=xbase ;
			if ((val=pSet->record[1])!=0) 
				val=(float)log10(val) ;
			else val=0. ;
			p.y=(int)((val-minrec)/diff*yext+ybase) ;
			MoveToEx(hdc,p.x,p.y,NULL) ;
			for(i=2;i<curitem+1;i++) {
				p.x=(int)(1.*xext/reclen*i+xbase) ;
				if ((val=pSet->record[i])!=0) 
					val=(float)log10(val) ;
				else val=0. ;
				p.y=(int)((val-minrec)/diff*yext+ybase) ;
				LineTo(hdc,p.x,p.y) ; }
			SelectObject(hdc,hOldPen) ;
			DeletePen(hPen) ;
			}   
		return curitem ;
} ;

void PaintCalc(HWND hwnd, PTRSET pSet)
{
RECT	cr ; 
int 	X, Y, logbar ;
HDC		hdc ;
PAINTSTRUCT 	ps ;   

  		hdc=BeginPaint(hwnd,&ps) ;
		GetClientRect(hwnd,&cr) ;
		// status bar
		logbar=DrawStatusBar(hdc,&cr) ;
  		// status text
		DrawStatusText(hdc,pSet,&cr) ;
  		// viewport   
  		SetMapMode(hdc,MM_ANISOTROPIC) ;
  		X=cr.right-cr.left ;
  		Y=cr.bottom-cr.top ;
		SetWindowExtEx(hdc, X, Y,NULL) ;	  		
  		SetViewportOrgEx(hdc, 0, Y-logbar,NULL ) ;
  		SetViewportExtEx(hdc, X, -Y,NULL) ;
		Y-=logbar ;
  		// err_plot
  		if(reclen==(ULONG)ErrorPlot(hdc,X,Y,pSet)) 
  			InvalidateRect(hwnd,NULL,TRUE) ;
  		// end
    	EndPaint(hwnd,&ps) ;
} ;                    

void PaintStatusMsg(HWND hwnd, int id)
{
int		i ;
RECT	cr ; 
HDC		hdc ;
char 	buf[60] ;    
LOGFONT logfont ; 
HFONT	hFont, hOldFont ; 
HDC		hdcMem ;
HBITMAP hbmpOld ;
HBITMAP hBitmap ;

  		hdc=GetDC(hwnd) ;
		GetClientRect(hwnd,&cr) ;
		DPtoLP(hdc,(LPPOINT)&cr,2) ;                    

		GetObject(GetStockObject(ANSI_VAR_FONT), sizeof (LOGFONT), &logfont) ;
		hFont=CreateFontIndirect(&logfont) ;
		hOldFont=(HFONT)SelectObject(hdc,hFont) ;
		SetBkColor(hdc,RGB(192,192,192)) ;

		// status bar
		hBitmap=LoadBitmap(hInst,"BMP_STATCALC") ;
  		hdcMem=CreateCompatibleDC(hdc) ;
  		hbmpOld=(HBITMAP)SelectObject(hdcMem,hBitmap) ;
  		StretchBlt(	hdc, cr.left, cr.bottom-25, 15, 25, 
  					hdcMem, 0, 0, 15, 25, SRCCOPY) ; 
  		StretchBlt(	hdc, cr.left+15, cr.bottom-25, cr.right-cr.left-30, 25, 
  					hdcMem, 15, 0, 30, 25, SRCCOPY) ; 
  		StretchBlt(	hdc, cr.right-15, cr.bottom-25, 15, 25, 
  					hdcMem, 55, 0, 15, 25, SRCCOPY) ; 
  		SelectObject(hdcMem,hbmpOld) ;
  		DeleteObject(hBitmap) ;
  		DeleteDC(hdcMem) ;

  		// status message
		cr.left+=8 ;
		cr.right-=8 ;
		cr.top=cr.bottom-21;
		cr.bottom-=3 ;
		switch (id) {            
			case ID_QUIT:
				i=sprintf(buf,"Esecuzione terminata, avanzamento non registrato.") ;
			  break ;		
			case ID_STOREXIT:
				i=sprintf(buf,"Esecuzione terminata, stato d'avanzamento registrato.") ;
			  break ;		
			case ID_STORE:
				i=sprintf(buf,"L'esecuzione continua, stato d'avanzamento registrato.") ;
			  break ;		
			case ID_CONTINUE:
				i=sprintf(buf,"L'esecuzione continua, avanzamento non registrato.") ;
			  break ;		
			}
		DrawText(hdc,buf,i,&cr,DT_VCENTER | DT_SINGLELINE) ; 

		SelectObject(hdc,hOldFont) ;
		DeleteObject(hFont) ;
    	ReleaseDC(hwnd,hdc) ;
} ;                    

void PaintEmptyBoxes(HWND hwnd) 
{
HDC		hdc ;                             
PAINTSTRUCT ps ;                                  
RECT	rcClient,
		rcRect ;
double	a=.035,	f=1.-a,
		b=.65-a/2., c=.65+a/2.,
		d=.5-a/2., e=.5+a/2.;
HBRUSH	hBrush ;

	hdc=BeginPaint(hwnd,&ps) ;
	GetClientRect(hwnd,&rcClient) ;
	hBrush=(HBRUSH)GetStockObject(WHITE_BRUSH) ;
	
	rcRect.left=(int)(a*rcClient.right) ;
	rcRect.top=(int)(a*rcClient.bottom) ;
	rcRect.right=(int)(d*rcClient.right) ;
	rcRect.bottom=(int)(b*rcClient.bottom) ;
	FillBoundedRect(hdc,&rcRect,hBrush) ;

	rcRect.left=(int)(e*rcClient.right) ;
	rcRect.top=(int)(a*rcClient.bottom) ;
	rcRect.right=(int)(f*rcClient.right) ;
	rcRect.bottom=(int)(b*rcClient.bottom) ;
	FillBoundedRect(hdc,&rcRect,hBrush) ;

	rcRect.left=(int)(a*rcClient.right) ;
	rcRect.top=(int)(c*rcClient.bottom) ;
	rcRect.right=(int)(d*rcClient.right) ;
	rcRect.bottom=(int)(f*rcClient.bottom) ;
	FillBoundedRect(hdc,&rcRect,hBrush) ;

	rcRect.left=(int)(e*rcClient.right) ;
	rcRect.top=(int)(c*rcClient.bottom) ;
	rcRect.right=(int)(f*rcClient.right) ;
	rcRect.bottom=(int)(f*rcClient.bottom) ;
	FillBoundedRect(hdc,&rcRect,hBrush) ;
	
	EndPaint(hwnd,&ps) ;
} ;

void PaintReckBox(	HWND hwnd,
					PMBINFO pmbi,
					PIMAGE pim,
					COMPINFO *cInfo,
					int images,
					double *output ) 
{
HDC		hdc ;                             
PAINTSTRUCT ps ;                                  
HPEN	hpNew, hpOld ;
HFONT	hfNew, hfOld ;
HBRUSH	hBrush ;
LOGFONT lf ;
RECT	rcClient,
		rcComp, rcImage, rcIst, rcInfo,
		rcAIst, rcAInfo, rcBar, rcText ;                   
int		i, j, len,
		x, y, h, w ;
double	a=.035,	f=1.-a,
		b=.65-a/2., c=.65+a/2.,
		d=.5-a/2., e=.5+a/2.,
		maxval, minval, diff ;
char	buf[36] ;

	hdc=BeginPaint(hwnd,&ps) ;
	
	GetClientRect(hwnd,&rcClient) ;
	
	rcComp.left=(int)(a*rcClient.right) ;
	rcComp.top=(int)(a*rcClient.bottom) ;
	rcComp.right=(int)(d*rcClient.right) ;
	rcComp.bottom=(int)(b*rcClient.bottom) ;

	rcImage.left=(int)(e*rcClient.right) ;
	rcImage.top=(int)(a*rcClient.bottom) ;
	rcImage.right=(int)(f*rcClient.right) ;
	rcImage.bottom=(int)(b*rcClient.bottom) ;

	rcIst.left=(int)(a*rcClient.right) ;
	rcIst.top=(int)(c*rcClient.bottom) ;
	rcIst.right=(int)(d*rcClient.right) ;
	rcIst.bottom=(int)(f*rcClient.bottom) ;

	rcInfo.left=(int)(e*rcClient.right) ;
	rcInfo.top=(int)(c*rcClient.bottom) ;
	rcInfo.right=(int)(f*rcClient.right) ;
	rcInfo.bottom=(int)(f*rcClient.bottom) ;
	
	hBrush=(HBRUSH)GetStockObject(WHITE_BRUSH) ;
	
	FillBoundedRect(hdc,&rcImage,hBrush) ;
	FillBoundedRect(hdc,&rcComp,hBrush) ;
	FillBoundedRect(hdc,&rcIst,hBrush) ;
	FillBoundedRect(hdc,&rcInfo,hBrush) ;
	
	// compare image
	PaintImage(hdc,&rcComp,pmbi) ;
	
	// new image
	PaintImageBetter(hdc,&rcImage,pim,3) ;

	GetObject(GetStockObject(ANSI_VAR_FONT), sizeof(LOGFONT), (LPSTR)&lf) ;
	hfNew=CreateFontIndirect(&lf) ;
	hfOld=(HFONT)SelectObject(hdc,hfNew) ;
	
	rcAIst.left=(int)(rcIst.left+.15*(rcIst.right-rcIst.left)) ;
	rcAIst.right=(int)(rcIst.left+.95*(rcIst.right-rcIst.left)) ;		
	rcAIst.top=(int)(rcIst.top+.1*(rcIst.bottom-rcIst.top)) ;
	rcAIst.bottom=(int)(rcIst.top+.85*(rcIst.bottom-rcIst.top)) ;
	hpNew=(HPEN)GetStockObject(BLACK_PEN) ;
	hpOld=(HPEN)SelectObject(hdc,hpNew) ;
	maxval=-DBL_MAX ;
	minval=DBL_MAX ;
	for(i=0;i<images;i++) {
		maxval=max(maxval,output[i]) ;
		minval=min(minval,output[i]) ; }
	minval=min(minval,0) ; 
	diff=maxval-minval ; 
	if(diff>1e-3) {
		rcText.left=rcIst.left ;		
		rcText.right=rcAIst.left ;		
		rcText.top=rcAIst.top-lf.lfHeight/2 ;
		rcText.bottom=rcAIst.top+lf.lfHeight/2 ;
		len=sprintf(buf,"%.2f",maxval) ;
		DrawText(hdc,buf,len,&rcText,DT_CENTER | DT_VCENTER | DT_NOCLIP ) ;
		rcText.top=rcAIst.bottom-lf.lfHeight/2 ;
		rcText.bottom=rcAIst.bottom+lf.lfHeight/2 ;
		len=sprintf(buf,"%.2f",minval) ;
		DrawText(hdc,buf,len,&rcText,DT_CENTER | DT_VCENTER | DT_NOCLIP ) ;
		for(i=0;i<images;i++) {
			rcBar.left=rcAIst.left+(int)((rcAIst.right-rcAIst.left)*(1./images*i)+1) ;
			rcBar.right=rcAIst.left+(int)((rcAIst.right-rcAIst.left)*(1./images*(i+1))-1) ;
			rcBar.top=rcAIst.bottom-(int)((rcAIst.bottom-rcAIst.top)/diff*(output[i]-minval)) ;
			rcBar.bottom=rcAIst.bottom+(int)((rcAIst.bottom-rcAIst.top)/diff*minval) ;
			hBrush=CreateSolidBrush(RGB(255, 0, 0)) ;
			FillBoundedRect(hdc,&rcBar,hBrush) ;
			DeleteObject(hBrush) ;				
			rcText.left=rcBar.left ;		
			rcText.right=rcBar.right ;		
			rcText.top=rcAIst.bottom+(rcIst.bottom-rcAIst.bottom)/10 ;
			rcText.bottom=rcIst.bottom ;
			len=sprintf(buf,"%d",i+1) ;
			DrawText(hdc,buf,len,&rcText,DT_CENTER | DT_BOTTOM) ;
			}
		}
	SelectObject(hdc,hpOld) ;
	DeleteObject(hpNew) ;                    

	rcAInfo.left=(int)(rcInfo.left+.05*(rcInfo.right-rcInfo.left)) ;
	rcAInfo.right=(int)(rcInfo.left+.95*(rcInfo.right-rcInfo.left)) ;		
	rcAInfo.top=(int)(rcInfo.top+.1*(rcInfo.bottom-rcInfo.top)) ;
	rcAInfo.bottom=(int)(rcInfo.top+.95*(rcInfo.bottom-rcInfo.top)) ;
	
	h=(int)(.95*(rcInfo.bottom-rcInfo.top)/5.) ;
	w=(int)(.95*(rcInfo.right-rcInfo.left)/2.) ;
	for(i=0;i<1;i++) {               
		for(j=0;j<5;j++) {
			x=rcAInfo.left+w*i ;
			y=rcAInfo.top+h*j ;
			switch(i*10+j) {
				case 0:
				len=sprintf(buf,"Densità immagine n°1: %.4f",cInfo->dens1) ;
				break ;
				case 1:
				len=sprintf(buf,"Densità immagine n°2: %.4f",cInfo->dens2) ;
				break ;
				case 2:
				len=sprintf(buf,"Area immagine n°1: %6.1f",cInfo->area1) ;
				break ;
				case 3:
				len=sprintf(buf,"Area immagine n°2: %6.1f",cInfo->area2) ;
				break ;
				case 4:
				len=sprintf(buf,"Densità confronto: %.4f",cInfo->density) ;
				break ;
				}
			TextOut(hdc,x,y,buf,len) ;
			}
		}
	
	SelectObject(hdc,hfOld) ;
	DeleteObject(hfNew) ;
			
	EndPaint(hwnd,&ps) ;
	
} ;

/***************************************/
/* Funzioni per il disegno in metafile */
/***************************************/

void WriteErrorWMF(LPSTR szMeta, PTRSET pSet, BOOL bPlace) 
{
HDC	hdc ;                   
HMETAFILE hMeta ;
int	X=640, Y=480 ;

int i ;
HFILE hf ;
LPBYTE lp ;              
HGLOBAL hGlob ;         
METAHEADER mh ;
struct METAFILEHEADER {
    DWORD   key;
    HANDLE  hmf;
    RECT    bbox;
    WORD    inch;
    DWORD   reserved;
    WORD    checksum;
} mfh ;

	if(!bPlace) {
		hdc=CreateMetaFile(szMeta) ;
		SetMapMode(hdc,MM_ANISOTROPIC) ;
		SetWindowExtEx(hdc, X, Y,NULL) ;	  		
		ErrorPlot(hdc,X,-Y,pSet) ;
		hMeta=CloseMetaFile(hdc) ;	
		}
	else {
		/*
		hdc=CreateMetaFile(NULL) ;
		SetMapMode(hdc,MM_ANISOTROPIC) ;
		SetWindowExtEx(hdc, X, Y,NULL) ;	  		
		ErrorPlot(hdc,X,-Y,pSet) ;
		hMeta=CloseMetaFile(hdc) ;	
		hGlob=GetMetaFileBitsEx(hMeta,GetMetaFileBitsEx(hMeta,0,NULL),lp) ;
		lp=(LPBYTE)GlobalLock(hGlob) ;
		hmemcpy(&mh,lp,sizeof(METAHEADER)) ;
		mh.mtType=1 ; 
	    mfh.key=0x9AC6CDD7L ;
	    mfh.hmf=0;
	    mfh.bbox.top=0 ;
	    mfh.bbox.left=0 ;
	    mfh.bbox.right=640 ;
	    mfh.bbox.bottom=480 ;
	    mfh.inch=96 ;
	    mfh.reserved=0;
	    mfh.checksum=0 ;
	    for(i=0;i<10;i++)
	    	mfh.checksum = mfh.checksum ^ *((WORD *)(&mfh+i*sizeof(WORD))) ;
	    hf=_lcreat(szMeta,0) ;
	    _lwrite(hf,&mfh,sizeof(METAFILEHEADER)) ;
	    _lwrite(hf,&mh,sizeof(METAHEADER)) ;
	    _hwrite(hf,lp+sizeof(METAHEADER),2*mh.mtSize-sizeof(METAHEADER)) ;
	    _lclose(hf) ;
	    GlobalUnlock(hGlob) ;
	    GlobalFree(hGlob) ;
		*/
	    }
    DeleteMetaFile(hMeta) ;
} ;

void WriteCurrentErrorWMF(PTRSET pSet) 
{
char 	path[PATHMAX],
		temp[PATHMAX],
		drive[_MAX_DRIVE],
	 	dir[_MAX_DIR],
	 	fname[_MAX_FNAME],
	 	tname[_MAX_FNAME] ;

   	_splitpath(pSet->psFileName, drive, dir, fname, NULL ) ;
   	GetTempFileName(0, fname, 0, temp) ;
   	remove(temp) ;
   	_splitpath(temp, NULL, NULL, tname, NULL ) ;
	_makepath(path, drive, dir, tname, "WMF") ;
	WriteErrorWMF(path, pSet, FALSE) ;

} ;

