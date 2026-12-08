
int ViewBitmap(HDC hdc,PMBINFO pMBI)
{
POINT size ;

	size = GBDIM(pMBI) ; 
	return SetDIBitsToDevice (hdc,
			   0, 0, size.x, size.y,
			   0, 0, 0, size.y,
		   	   GPBITS(pMBI), (LPBITMAPINFO) LpDibs(pMBI), DIB_RGB_COLORS) ;
} ;

void PaintMBitmap(HWND hwnd, PMBINFO pMBInfo) {
HDC			hdc ;
PAINTSTRUCT ps ;
RECT		cr, wr ;     
POINT		size ;

	hdc=BeginPaint (hwnd, &ps) ;
	GetWindowRect(hwnd,&wr) ;
	GetClientRect(hwnd,&cr) ;
	size=GBDIM(pMBInfo) ;
	MoveWindow(hwnd,wr.left,wr.top,
		wr.right-wr.left-(cr.right-cr.left)+size.x,
		wr.bottom-wr.top-(cr.bottom-cr.top)+size.y,
		TRUE) ; 
	ViewBitmap(hdc, pMBInfo) ;       
	EndPaint(hwnd,&ps) ; 
} ;     

void DrawMatrix(HDC hdc, PARRINFO pAi, POINT *ptOS) 
{
PHBYTE pLum=pAi->arPointer ;
TEXTMETRIC tm ;
static short cx, cy ;                      
POINT size ;
int x, y ;     

	GetTextMetrics(hdc,&tm) ;
	cx = tm.tmAveCharWidth ;
	cy = tm.tmInternalLeading+tm.tmHeight ;
	size.x = (int)pAi->arWidth ;
	size.y = (int)pAi->arHeight ;
		for( y=size.y ; y>0 ; y-- ) {
			for( x=0 ; x<size.y ; x++ ) {
				SetPixel(hdc, (int)(x+(10*ptOS->x)*cx), (int)(y+(10*ptOS->y)*cy),
					 RGB(pLum[0],pLum[0],pLum[0])) ;
				pLum++ ;
			}
		}                                   
	MoveToEx(hdc,0,size.y+1);
	LineTo(hdc,size.x+1,size.y+1);
	LineTo(hdc,size.x+1,-1);
} ;

void DrawImage(HDC hdc,PMBINFO pMBI, POINT *ptOS)
{
TEXTMETRIC tm ;
static short cx, cy ;       
POINT size ;

	GetTextMetrics(hdc,&tm) ;
	cx = tm.tmAveCharWidth ;
	cy = tm.tmInternalLeading+tm.tmHeight ;
	size = GBDIM(pMBI) ; 
	SetDIBitsToDevice (hdc,
			   0+ptOS->x*cx, 0+ptOS->y*cy,
			   size.x+ptOS->x*cx, size.y+ptOS->y*cy,
	        	   0, 0,                   0, size.y,
		   	   GPBITS(pMBI), (LPBITMAPINFO) LpDibs(pMBI), DIB_RGB_COLORS) ;
} ;                                     

void DrawMoments(HDC hdc, PARRINFO pAi, POINT *ptOS)
{
char 			szBuf[64]="" ;
TEXTMETRIC 		tm ;
static short 	cx, cy ;
int				i, len ;                                    
static double 	outMat[8] ;

      GetTextMetrics(hdc,&tm) ;
      cx = tm.tmAveCharWidth ;
      cy = tm.tmInternalLeading+tm.tmHeight ; 
      
      CalculateMoments(outMat,pAi) ;

		for (i=0;i<7;i++) {	                                    
		   len=sprintf(szBuf,"phi(%d) = %12.11g",i+1,outMat[i]) ;	
           TextOut(hdc,(1+ptOS->x)*cx,(i+ptOS->y)*cy,szBuf,len)  ;
           }

} ;                                             

long  PASCAL _export ArrMultiProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
HDC	hLB, hdcLB ;
char *cwd, path[PATHMAX] ;             
TEXTMETRIC tm ;
int c, i ;
              
	switch(message)
		{
		case WM_INITDIALOG:   
			cwd=_getcwd(NULL,0) ;
			sprintf(path,"%s\\*.arr",cwd) ;
			free(cwd) ;
		    SendDlgItemMessage(hDialog, ID_BUTTON, WM_SETTEXT, 0, (LPARAM)(LPCSTR)"Info");
		    hLB=GetDlgItem(hDialog,ID_BOXLIST) ;
		    hdcLB=GetDC(hLB) ;
		    GetTextMetrics(hdcLB, &tm) ;     
		    ReleaseDC(hLB, hdcLB) ;
		    SendDlgItemMessage(hDialog, ID_BOXLIST, LB_SETCOLUMNWIDTH,
		    		tm.tmAveCharWidth*14, 0L);
		    DlgDirList(hDialog, path, ID_BOXLIST, ID_STATICPATH, 
		    		DDL_DRIVES | DDL_DIRECTORY | DDL_READWRITE ) ;
		  return TRUE ;

		case WM_COMMAND:
			switch (wParam)
				{                     
				case LBN_DBLCLK:
			    	c=SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCARETINDEX, 0, 0L);
			    	SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETTEXT,
			    		(WPARAM) c, (LPARAM) (LPCSTR)path);
					if(bInfo && 
						(LB_ERR!=SendDlgItemMessage(hDialog, IDC_BITLIST, LB_GETCURSEL, 0, 0L))) 
					if (!DrawInfo(hDialog, szBitName)) 
							MessageBox(hDialog, "Impossibile decodificare il bitmap",
										"Errore", MB_ICONSTOP) ;
					_makepath
					_chdir(path) ;
					cwd=_getcwd(NULL,0) ;
					sprintf(path,"%s\\*.arr",cwd) ;
					free(cwd) ;
				    DlgDirList(hDialog, path, ID_BOXLIST, ID_STATICPATH, 
						   	DDL_DRIVES | DDL_DIRECTORY | DDL_READWRITE ) ;
			  	  break ;
				case ID_SELALL:
					c=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0 ,0L ) ;                                   
					for(i=0; i<c; i++) 
						SendDlgItemMessage(hDialog, ID_BOXLIST, LB_SETSEL,
							(WPARAM)(BOOL)TRUE, MAKELPARAM(i,0) ) ;
			  	  break ;
				case ID_UNSELALL:
					c=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0 ,0L ) ;                                   
					for(i=0; i<c+1; i++) 
						SendDlgItemMessage(hDialog, ID_BOXLIST, LB_SETSEL,
							(WPARAM)(BOOL)FALSE, MAKELPARAM(i,0) ) ;
				  break ;
				case ID_BUTTON: 
			  	  break ;		

				case ID_HELP:
					MessageBeep(-1) ;
				  break ;
				case IDOK:
					EndDialog (hDialog, 0) ;
				  break ;
				}
			  break ;
		}
	  return FALSE ;
}

void ErrorBox(HWND hwnd, int code) 
{
char   szMsgText[TABLEMAX], szTitleText[TABLEMAX] ;

	switch(code) {
		// id_openarr
		case 1:
			LoadString(hInst,10,szMsgText,TABLEMAX) ;
			LoadString(hInst,12,szTitleText,TABLEMAX) ;
		  break ;
		// arr2bit
		case 2:
			LoadString(hInst,10,szMsgText,TABLEMAX) ;
			LoadString(hInst,13,szTitleText,TABLEMAX) ;
		  break ;
	}                     
	MessageBox(hwnd,szTitleText,szMsgText,MB_ICONEXCLAMATION) ;
} ;

/* Rect Surrounding */
{
	// non modificare //
	tg = tan(fabs(pIm->teta)) ;   
	XG = pIm->g.x ;
	YG = pIm->g.y ;
	Width = (int)pIm->pai->arWidth ;
	Height = (int)pIm->pai->arHeight ;
	wid = (Width-1)/2 ;
	hei = (Height-1)/2 ;
	head = pAI->arPointer ;        
	// fine
	
	if ((teta>0.)&&(teta<(.25*PI))) {
    
		y=0 ;
		do { Y = -y+hei ;
			 X = (int)floor(XG+((Y-YG)/tg)) ;
			 x = X+wid ; 
			 y++ ; 								
			 ptr=head+y*Width+x ;
	    } while ((y<Height)||(*ptr!=0)) ;
	    pIm->rose.N=fabs(Y-YG)/sin(pIm->teta) ;

		y=Height-1 ;
		do { Y = -y+hei ;
			 X = (int)floor(XG+((Y-YG)/tg)) ;
			 x = X+wid ; 
			 y-- ; 			
			 ptr=head+y*Width+x ;
	    } while ((y>-1)||(*ptr!=0)) ;
	    pIm->rose.S=fabs(Y-YG)/sin(pIm->teta) ;
                
		x=0 ;
		do { X = x-wid ;
			 Y = (int)floor(YG+((X-XG)*tg)) ;
			 y = -Y+hei ; 
			 x++ ; 			
			 ptr=head+y*Width+x ;
	    } while ((x<Width)||(*ptr!=0)) ;
	    pIm->rose.W=fabs(X-XG)/cos(pIm->teta+.25*PI) ;

		x=Width-1 ;
		do { X = x-wid ;
			 Y = (int)floor(YG+((X-XG)*tg)) ;
			 y = -Y+hei ; 
			 x-- ; 			
			 ptr=head+y*Width+x ;
	    } while ((x>-1)||(*ptr!=0)) ;
	    pIm->rose.E=fabs(X-XG)/cos(pIm->teta+.25*PI) ;
	}                                         
	// ABS => FABS
	if( ((teta>0.)&&(teta<(.25*PI))) || ((pIm->teta>(.75*PI))&&(pIm->teta<PI)) ) {

		x=Width-1 ;
		do { X = x-wid ;
			 Y = (int)floor(YG+((X-XG)*tg)) ;
			 y = -Y+hei ; 
			 x-- ; 			
			 ptr=head+y*Width+x ;
	    } while ((x>-1)||(*ptr!=0)) ;
	    pIm->rose.N=abs(X-XG)/cos(pIm->teta) ;
		 
		x=0 ;
		do { X = x-wid ;
			 Y = (int)floor(YG+((X-XG)*tg)) ;
			 y = -Y+hei ; 
			 x++ ; 			
			 ptr=head+y*Width+x ;
	    } while ((x<Width)||(*ptr!=0)) ;
	    pIm->rose.S=abs(X-XG)/cos(pIm->teta) ;

		y=0 ;
		do { Y = -y+hei ;
			 X = (int)floor(XG+((Y-YG)/tg)) ;
			 x = X+wid ; 
			 y++ ; 			
			 ptr=head+y*Width+x ;
	    } while ((y<Height)||(*ptr!=0)) ;
	    pIm->rose.W=abs(Y-YG)/sin(pIm->teta+.25*PI) ;

		y=Height-1 ;
		do { Y = -y+hei ;
			 X = (int)floor(XG+((Y-YG)/tg)) ;
			 x = X+wid ; 
			 y-- ; 			
			 ptr=head+y*Width+x ;
	    } while ((y>-1)||(*ptr!=0)) ;
	    pIm->rose.E=abs(Y-YG)/sin(pIm->teta+.25*PI) ;
		 
	}
	
	if( ((teta>0.)&&(teta<(.25*PI))) || ((pIm->teta>(.75*PI))&&(pIm->teta<PI)) ) {

	UnloadArray(pAI) ;
}                     

/* rotazione */
{
	if ((rc.top<rc.bottom)&&(rc.left<rc.right)) {
		for(k=rc.top;k<rc.bottom;k++) {
			for(l=rc.left;l<rc.right;l++) {
				// debug
				if ((k<0)||(k>hei-1)||(l<0)||(l>wid-1))
					goto error ;
				// end
				lum2=Get(pMat,l,k) ;
				Set(pMat,l,k,lum+lum2) ;
			}
		} 
	}

	if ((rc.top<rc.bottom)&&(rc.left==rc.right)) {
		for(k=rc.top;k<rc.bottom;k++) {
			l=rc.right ;
				// debug
				if ((k<0)||(k>hei-1)||(l<0)||(l>wid-1))
					goto error ;
				// end
				lum2=Get(pMat,l,k) ;
				Set(pMat,l,k,lum+lum2) ;
		}
	}

	if ((rc.top==rc.bottom)&&(rc.left<rc.right)) {
		k=rc.bottom ;
		for(l=rc.left;l<rc.right;l++) {
				// debug
				if ((k<0)||(k>hei-1)||(l<0)||(l>wid-1))
					goto error ;
				// end
				lum2=Get(pMat,l,k) ;
				Set(pMat,l,k,lum+lum2) ;
		}
	}
}

BOOL neuron(PMATRIX target, PMATRIX weight, PMATRIX input, PMATRIX bias, int op)
{     
BOOL	res ;          
double	num1, num2 ;   
long 	i, j ;
PMATRIX z1, z2, z3 ;
	
	z1=AllocMat(target->nr,target->nc) ;
	if(z1==NULL) return 0 ;
	z2=AllocMat(target->nr,target->nc) ;
	if(z2==NULL) {
		FreeMat(z1) ;
		return 0 ; }
	z3=AllocMat(1,target->nc) ;
	if(z3==NULL) {
		FreeMat(z1) ;
		FreeMat(z2) ;
		return 0 ; }
	
	res=Prod(z1,weight,input) ;
	if(res==FALSE) goto  error ;
	res=Sum(z2,z1,bias) ;        
	if(res==FALSE) goto  error ;
	Ones(z3,1.) ;
	res=Prod(z1,bias,z3) ;        
	if(res==FALSE) goto  error ;
	
	if(op==TANSIG) {
		for(j=0;j<target->nr;j++) {	        // colonne
			for(i=0;i<target->nc;i++) {		// righe
				num1=Get(z1,i,j) ;
				num2=(2./(1+exp(-2.*num1)))-1. ;
				if (num2==_LHUGE_VAL) num2=(num1/fabs(num1)) ;
				if ((num2==0.)&&(num1!=0.)) num2=(num1/fabs(num1)) ;			
				Set(target,i,j,num2) ; 
				}
			}
		}
	if(op==PURELIN) {
		for(j=0;j<target->nr;j++) {	        // colonne
			for(i=0;i<target->nc;i++) {		// righe
				num1=Get(z1,i,j) ;
				Set(target,i,j,num1) ; 
				}
			}
		}

	FreeMat(z1) ;
	FreeMat(z2) ;
	FreeMat(z3) ;
	return 1 ;
	
	error:
		FreeMat(z1) ;
		FreeMat(z2) ;
		FreeMat(z3) ;
		return 0 ;
}

int PaintArrayInTookBox(HWND hDialog, PIMAGE pim, RECT *pr)
{  
PAINTSTRUCT ps ;
int 	scanlines ;
HWND 	hwndCtrl ;
HDC 	hdcCtrl ;                 
PMBINFO pmbi ;        
RECT 	rc;     
char buf[36] ;
HPEN 	newPen, oldPen ;
HBRUSH	newBr, oldBr ;

		BeginPaint(hDialog,&ps) ;
		pmbi=ArrayToMB(pim->pai) ;
		hwndCtrl=GetDlgItem(hDialog,ID_DRAWBOX) ;
		GetWindowRect(hwndCtrl,&rc) ;
		ScreenToClient(hwndCtrl,(LPPOINT)&rc.right) ;
		hdcCtrl=GetDC(hwndCtrl) ;    
		
		// sfondo
		rc.top=rc.left=1 ;
		FillRect(hdcCtrl,&rc,(HBRUSH)GetStockObject(WHITE_BRUSH)) ;
		rc.top=rc.left=0 ;
		// array
		scanlines=SetDIBitsToDevice (hdcCtrl,
			   (int)(rc.right-(pim->pai->arWidth))/2,
			   (int)(rc.bottom-(pim->pai->arHeight))/2,
			   (int)pim->pai->arWidth,
			   (int)pim->pai->arHeight,
			   0, 0, 0, (UINT)pim->pai->arHeight,
		   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi), DIB_RGB_COLORS) ;
		// rosa
		newPen=CreatePen(PS_SOLID,1,RGB(0,0,255)) ;
		newBr=CreateSolidBrush(RGB(0,0,255)) ;
		oldPen=(HPEN)SelectObject(hdcCtrl,newPen) ;
		oldBr=(HBRUSH)SelectObject(hdcCtrl,newBr) ;
		MoveToEx(hdcCtrl, 127, 1) ;
		LineTo(hdcCtrl, 127, 127-(int)pim->rose.N) ;
		Arrow(hdcCtrl, 127, 127-(int)pim->rose.N, 90) ;
		MoveToEx(hdcCtrl, 127, 127+(int)pim->rose.S) ;
		Arrow(hdcCtrl, 127, 127+(int)pim->rose.S,-90) ;
		LineTo(hdcCtrl, 127, 255) ;
		MoveToEx(hdcCtrl, 1, 127) ;
		LineTo(hdcCtrl, 127-(int)pim->rose.W, 127) ;
		Arrow(hdcCtrl, 127-(int)pim->rose.W, 127, 180) ;
		MoveToEx(hdcCtrl, 127+(int)pim->rose.E, 127) ;
		Arrow(hdcCtrl, 127+(int)pim->rose.E, 127, 0) ;
		LineTo(hdcCtrl, 255, 127) ;
		SelectObject(hdcCtrl,oldPen) ;
		SelectObject(hdcCtrl,oldBr) ;
		DeleteObject(newPen) ;
		DeleteObject(newBr) ;
		// presa
		newPen=CreatePen(PS_SOLID,1,RGB(255,0,0)) ;
		newBr=CreateSolidBrush(RGB(255,0,0)) ;
		oldPen=(HPEN)SelectObject(hdcCtrl,newPen) ;
		oldBr=(HBRUSH)SelectObject(hdcCtrl,newBr) ;
		ScreenToClient(hwndCtrl,(LPPOINT)&(pr->left)) ;
		ScreenToClient(hwndCtrl,(LPPOINT)&(pr->right)) ;         
		if ((hwndCtrl==ChildWindowFromPoint(hDialog,*(LPPOINT)&(pr->left)))&&
				(hwndCtrl==ChildWindowFromPoint(hDialog,*(LPPOINT)&(pr->right)))) {
			TookPoint(pim, pr) ;
			TookPies(hdcCtrl, pr) ;
			sprintf(buf,"%7.5g",pim->axe.axOffset) ;
			SetDlgItemText(hDialog,ID_TOOKDIST,buf) ; 
			sprintf(buf,"%7.5g",pim->axe.axOffset) ;
			SetDlgItemText(hDialog,ID_TOOKANGLE,buf) ; 
			sprintf(buf,"%7.5g",pim->axe.dx) ;
			SetDlgItemText(hDialog,ID_TOOKDX,buf) ; 
			sprintf(buf,"%7.5g",pim->axe.sx) ;
			SetDlgItemText(hDialog,ID_TOOKSX,buf) ; 
			/*
			MoveToEx(hdcCtrl, pr->left, pr->top) ;  
			LineTo(hdcCtrl, pr->right, pr->bottom) ; 
			*/
			}
		SelectObject(hdcCtrl,oldPen) ;
		SelectObject(hdcCtrl,oldBr) ;
		DeleteObject(newPen) ;
		DeleteObject(newBr) ;

		ReleaseDC(hwndCtrl,hdcCtrl) ;
		UnloadBitmap(pmbi) ;  
		EndPaint(hDialog,&ps) ;
		return scanlines ;
} ;

/* Funzione per la presa in due punti */
RECT TookPoint(PIMAGE pim, RECT *pr) 
{                                
long    wid, hei, Width, Height ;
long	x, y ;
double 	angle, tg;                                          
PHBYTE  head ;
PHBYTE 	ptr ;
RECT	rc ;

	if (pr->right<pr->left) {
		x = pr->left ;
		y = pr->bottom ;
		pr->left   = pr->right ;
		pr->bottom = pr->top ;
		pr->right = (int)x ;
		pr->top   = (int)y ; }

	tg = (pr->bottom-pr->top)/(double)(pr->right-pr->left) ;

	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;
	wid = (Width-1)/2 ;
	hei = (Height-1)/2 ;

	pim->axe.gamma = atan(tg) ;
	pim->axe.axOffset = (pr->top-hei)+(wid-pr->left)*tg ;

	head = pim->pai->arPointer ;       
	angle = pim->axe.gamma ;   

	x=pr->left ;
	do { y=(long)(pr->top+(x-pr->left)*tg) ;
		 ptr = head+(long)(y*Width+x) ;
		 x++ ;
	} while ((x<pr->right)&&(*ptr==255)) ;
	pim->axe.sx=pow((pow(wid-(x-1),2.)+pow(hei-y,2.)),.5) ;
	rc.top=(int)y ;
	rc.left=(int)x-- ;
	
	x=pr->right ;
	do { y=(long)(pr->bottom+(x-pr->right)*tg) ;
		 ptr = head+(long)(y*Width+x) ;
		 x-- ;
	} while ((x>pr->left)&&(*ptr==255)) ;
	pim->axe.dx=pow((pow(wid-(x+1),2.)+pow(hei-y,2.)),.5) ;
	rc.bottom=(int)y ;
	rc.right=(int)x++ ;
	
	return rc ;
}

BOOL TookPies(HDC hdc, RECT *pr)
{                         
double 	tg1, tg2 ;

	if ((pr->left!=pr->right)&&(pr->top!=pr->bottom)) {
		tg1 = atan2(-pr->top+pr->bottom,pr->left-pr->right) ;
		tg2 = PI+tg1 ;
		Arrow(hdc,pr->left,pr->top,(int)(tg1/PI*180)) ;
		Arrow(hdc,pr->right,pr->bottom,(int)(tg2/PI*180)) ;
		return TRUE ; }
	return FALSE ;
} ;

void PaintRosePoints(HWND hwnd, PIMAGE pim)
{  
PAINTSTRUCT ps ;
RECT	rc ;
HDC 	hdc ;                 
HPEN 	newPen, oldPen ;
HBRUSH	newBr, oldBr ;

		BeginPaint(hwnd,&ps) ;
		hdc=GetDC(hwnd) ;    
		GetClientRect(hwnd,&rc) ;
		rc.top=rc.bottom/2 ;
		rc.left=rc.right/2 ;
		newPen=CreatePen(PS_SOLID,1,RGB(0,0,255)) ;
		newBr=CreateSolidBrush(RGB(0,0,255)) ;
		oldPen=(HPEN)SelectObject(hdc,newPen) ;
		oldBr=(HBRUSH)SelectObject(hdc,newBr) ;
		
		MoveToEx(hdc, rc.left+(int)pim->rose.E, rc.top) ;
		Arrow(hdc, rc.left+(int)pim->rose.E, rc.top, 0) ;
		LineTo(hdc, rc.right, rc.top) ;              
		
		MoveToEx(hdc, rc.left, 1) ;
		LineTo(hdc, rc.left, rc.top-(int)pim->rose.N) ;
		Arrow(hdc, rc.left, rc.top-(int)pim->rose.N, 90) ;
		
		MoveToEx(hdc, 1, rc.top) ;
		LineTo(hdc, rc.left-(int)pim->rose.W, rc.top) ;
		Arrow(hdc, rc.left-(int)pim->rose.W, rc.top, 180) ;

		MoveToEx(hdc, rc.left, rc.top+(int)pim->rose.S) ;
		Arrow(hdc, rc.left, rc.top+(int)pim->rose.S,-90) ;
		LineTo(hdc, rc.left, rc.bottom) ;
		
		SelectObject(hdc,oldPen) ;
		SelectObject(hdc,oldBr) ;
		DeleteObject(newPen) ;
		DeleteObject(newBr) ;
		ReleaseDC(hwnd,hdc) ;
		EndPaint(hwnd,&ps) ;
} ;

void PaintTookPoints(HWND hwnd, PIMAGE pim)
{  
HDC 	hdc ;                 
PAINTSTRUCT ps ;
int 	i ;
POINT	p[4] ;
long    Width, Height ;

		// cartesian -> screen 
		Width = (int)pim->pai->arWidth ;
		Height = (int)pim->pai->arHeight ;
		for(i=0;i<4;i++) {
			p[i].x=pim->cp[i].x+(int)(Width-1)/2 ;
			p[i].y=(int)(Height-1)/2-pim->cp[i].y ; }
			
		BeginPaint(hwnd,&ps) ;
		hdc=GetDC(hwnd) ;    
		DrawTookTriangle(hdc, p, pim->takedir) ;
		ReleaseDC(hwnd,hdc) ;
		EndPaint(hwnd,&ps) ;
} ;

void RotateThird(PIMAGE pim, RECT *pr)
{
double 	angle, tg;                                          
int     x, y, Width, Height ;

	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;
	x=pr->left ;
	y=pr->top ;
	angle=PI/1.5+atan2(pr->bottom-pr->top,pr->right-pr->left) ;
	if (fabs(angle-PI/2.)<.001) {
		pr->right=pr->left ;
		pr->bottom=Height ; }
	else {
		if (fabs(angle+PI/2.)<.001) {
			pr->right=pr->left ;
			pr->bottom=0 ; }
		else {
			tg=tan(angle) ;
			if ((angle<PI/2.)||(angle>1.5*PI)) {
				do { x++ ;
					 y=(int)(tg*(x-pr->left)+pr->top) ; }
				while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
				}
			else {
				do { x-- ;
					 y=(int)(tg*(x-pr->left)+pr->top) ; }
				while ((y>0)&&(y<Height)&&(x>0)&&(x<Width)) ;
				}					                     
			if (y<0) { 
				y=0 ;
				x=(int)((y-pr->top)/tg+pr->left) ; }
			if (y>=Height) { 
				y=Height-1 ;
				x=(int)((y-pr->top)/tg+pr->left) ; }
			pr->right=x ;
			pr->bottom=y ;
			}
		}
} ;

void Took3Point(PIMAGE pim, RECT *pr) 
{                                
int 	i ;
PHBYTE  head ;
long    Width, Height ;

	head = pim->pai->arPointer ;       
	Width = (int)pim->pai->arWidth ;
	Height = (int)pim->pai->arHeight ;

	if (head[(long)(pr->bottom*Width+pr->right)]==255) {
	 	pim->takedir=1 ;
	 	pim->cp[0].x=pr->left ;
	 	pim->cp[0].y=pr->top ;
	 	ChangeWay(pr) ;
	 	TookPoint(pim,pr,1) ;
	 	ChangeWay(pr) ;
	 	RotateThird(pim,pr) ;
	 	ChangeWay(pr) ;
	 	TookPoint(pim,pr,2) ;
	 	ChangeWay(pr) ;
	 	RotateThird(pim,pr) ;
	 	ChangeWay(pr) ;
	 	TookPoint(pim,pr,3) ; }
	else {
	 	pim->takedir=0 ;
	 	pim->cp[0].x=pr->left ;
	 	pim->cp[0].y=pr->top ;
	 	TookPoint(pim,pr,1) ;
	 	RotateThird(pim,pr) ;
	 	TookPoint(pim,pr,2) ;
	 	RotateThird(pim,pr) ;
	 	TookPoint(pim,pr,3) ; }
	
	// screen -> cartesian	 	
	for(i=0;i<4;i++) {
		pim->cp[i].x=pim->cp[i].x-(int)(Width-1)/2 ;
		pim->cp[i].y=(int)(Height-1)/2-pim->cp[i].y ; }
	
	pim->isTook=TRUE ;
			
} ;

void DrawRosePoints(HDC hdc, POINT size, REALWIND *rose )
{
RECT	rc ;
HPEN 	newPen, oldPen ;
HBRUSH	newBr, oldBr ;
	
	rc.right=size.x ;
	rc.bottom=size.y ;
	rc.top=rc.bottom/2 ;
	rc.left=rc.right/2 ;

	newPen=CreatePen(PS_SOLID,1,RGB(0,0,255)) ;
	newBr=CreateSolidBrush(RGB(0,0,255)) ;
	oldPen=(HPEN)SelectObject(hdc,newPen) ;
	oldBr=(HBRUSH)SelectObject(hdc,newBr) ;
		
	MoveToEx(hdc, rc.left+(int)rose->E, rc.top) ;
	Arrow(hdc, rc.left+(int)rose->E, rc.top, 0) ;
	LineTo(hdc, rc.right, rc.top) ;              
		
	MoveToEx(hdc, rc.left, 1) ;
	LineTo(hdc, rc.left, rc.top-(int)rose->N) ;
	Arrow(hdc, rc.left, rc.top-(int)rose->N, 90) ;
		
	MoveToEx(hdc, 1, rc.top) ;
	LineTo(hdc, rc.left-(int)rose->W, rc.top) ;
	Arrow(hdc, rc.left-(int)rose->W, rc.top, 180) ;

	MoveToEx(hdc, rc.left, rc.top+(int)rose->S) ;
	Arrow(hdc, rc.left, rc.top+(int)rose->S,-90) ;
	LineTo(hdc, rc.left, rc.bottom) ;
		
	SelectObject(hdc,oldPen) ;
	SelectObject(hdc,oldBr) ;
	DeleteObject(newPen) ;
	DeleteObject(newBr) ;

} ;

void DrawTookTriangle(HDC hdc, POINT *p, BOOL td) 
{
RECT	rc ;
HPEN 	newPen, oldPen ;
HBRUSH	newBr, oldBr ;

		newPen=CreatePen(PS_SOLID,1,RGB(255,0,0)) ;
		newBr=CreateSolidBrush(RGB(255,0,0)) ;
		oldPen=(HPEN)SelectObject(hdc,newPen) ;
		oldBr=(HBRUSH)SelectObject(hdc,newBr) ;
		rc.left=p[0].x ;
		rc.top=p[0].y ;
		rc.right=p[1].x ;
		rc.bottom=p[1].y ;
		MoveToE(hdc,rc.left,rc.top) ;
		LineTo(hdc,rc.right,rc.bottom) ;
		TookPie(hdc,&rc,td) ;
		rc.right=p[2].x ;
		rc.bottom=p[2].y ;
		MoveToEx(hdc,rc.left,rc.top) ;
		LineTo(hdc,rc.right,rc.bottom) ;
		TookPie(hdc,&rc,td) ;
		rc.right=p[3].x ;
		rc.bottom=p[3].y ;
		MoveToEx(hdc,rc.left,rc.top) ;
		LineTo(hdc,rc.right,rc.bottom) ;
		TookPie(hdc,&rc,td) ; 
		SelectObject(hdc,oldPen) ;
		SelectObject(hdc,oldBr) ;
		DeleteObject(newPen) ;
		DeleteObject(newBr) ;

} ; 

PMBINFO DrawImage(PIMAGE pim, BOOL dr, BOOL dt) 
{
HDC		hdc ;
PMBINFO pmbi ;
int 	i ;
POINT	size, p[4] ;
HBITMAP hbmpNew, hbmpOld ;                                                
                                                
	pmbi=ArrayToMB(pim->pai) ;
    size = GBDIM(pmbi) ;
    hdc=CreateDC("DIB",NULL,NULL,(LPBITMAPINFO) LpDibs(pmbi)) ;
    hbmpNew=CreateDIBitmap(hdc, (LPBITMAPINFOHEADER) LpDibs(pmbi), CBM_INIT,
	   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi), DIB_RGB_COLORS ) ;
	hbmpOld=(HBITMAP)SelectObject(hdc,hbmpNew) ;
	
	if(dr==1) 
		DrawRosePoints(hdc, size, &(pim->rose)) ; 
	
	if(dt==1) {
		for(i=0;i<4;i++) {
			p[i].x=pim->cp[i].x+(size.x-1)/2 ;
			p[i].y=(size.y-1)/2-pim->cp[i].y ; }
		DrawTookTriangle(hdc, p, pim->takedir) ; }
	
	hbmpNew=(HBITMAP)SelectObject(hdc,hbmpOld) ;
	GetDIBits(hdc, hbmpNew, 0, size.y,
	   	   GPBITS(pmbi), (LPBITMAPINFO) LpDibs(pmbi), DIB_RGB_COLORS ) ;
	DeleteObject(hbmpNew) ;
	DeleteDC(hdc) ;
	return pmbi ;    
} ;

PMBINFO _sarraytomb(PARRINFO pArrInfo)
{
PHBYTE				pAdr=pArrInfo->arPointer ;
PHBYTE	 			pPar  ;
BITMAPINFOHEADER 	bmih ;
RGBQUAD				quad ;
int 				i;                                  
ldiv_t				ld ;               
BYTE 				a[]={ 0, 0, 0 } ;
long				size, wid ;			
PMBINFO             pMBI ;             

		pMBI=(PMBINFO)GlobalAllocPtr(GHND,sizeof(MBINFO)) ;
		if (!pMBI) return NULL ;

        i = _fstrcspn(pArrInfo->arFileName,"\0")-3 ;
        _fstrncpy(pMBI->mbFileName,pArrInfo->arFileName,i);
        _fstrcpy(pMBI->mbFileName+i,"bmp\0");

   		ld=ldiv(pArrInfo->arWidth,4) ;
   		if (ld.rem!=0) wid=(ld.quot+1)*4 ;
   		else wid=pArrInfo->arWidth ;
		
        bmih.biSize			= sizeof(BITMAPINFOHEADER) ;
        bmih.biSizeImage    = wid*(pArrInfo->arHeight) ;
        bmih.biWidth        = pArrInfo->arWidth ;
        bmih.biHeight       = pArrInfo->arHeight ;
        bmih.biPlanes		= 1 ;
        bmih.biBitCount     = 8 ;
    	bmih.biCompression  = BI_RGB ;
    	bmih.biXPelsPerMeter= 1 ;
    	bmih.biYPelsPerMeter= 1 ;
        bmih.biClrUsed      = 256 ;
        bmih.biClrImportant = 256 ;

        size = sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD)+(long)(wid*(pArrInfo->arHeight)) ;
    	
        pMBI->lpDibs=(PHBYTE)GlobalAllocPtr(GHND,size);
     	if(!pMBI) return NULL ;

     	_fmemcpy(LpDibs(pMBI),&bmih,sizeof(BITMAPINFOHEADER)) ;        

   		for (i=0;i<256;i++) {
    		quad.rgbBlue  = (BYTE)i ;
    		quad.rgbGreen = (BYTE)i ;
    		quad.rgbRed   = (BYTE)i ;
    		quad.rgbReserved  = 0 ; 
			_fmemcpy(pMBI->lpDibs+sizeof(BITMAPINFOHEADER)+i*sizeof(RGBQUAD),
						&quad,sizeof(RGBQUAD)) ;
			}
     	
     	pPar=LpBits(pMBI,256) ;
    	for (i=(int)pArrInfo->arHeight;i>0;i--) {
        	pAdr=(pArrInfo->arPointer)+(i-1)*pArrInfo->arWidth ;
    		_fmemcpy(pPar,pAdr,(size_t)pArrInfo->arWidth) ;
    		pPar+=wid ;
    		}
 		
		return pMBI ;
} ;

PARRINFO _sloadarray(LPSTR szInFile)
{
HFILE 	 hFile ;
PHBYTE 	 pTemp ;                         
PARRINFO pArrInfo ;
long 	 c ;         
                     
		if(HFILE_ERROR==(hFile=_lopen(szInFile,OF_READ)))
				return NULL ;                         
				
		if(_llseek(hFile,0L,2)>ARRAYMAXDIM) return NULL ;
		_llseek(hFile,0L,0) ;
            
        if(NULL==(pArrInfo=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)))) {
				_lclose(hFile) ;
				return NULL ; }
		
		_fstrcpy(pArrInfo->arFileName,szInFile) ;
        
		// alloca un blocco da 64K
		if(NULL==(pTemp=(PHBYTE)GlobalAllocPtr(GHND,ARRAYMAXDIM))) {
				_lclose(hFile) ;
				return NULL ; }

		// lettura del file array
		if(-1L==(c=_hread(hFile,pTemp,ARRAYMAXDIM))) {
				_lclose(hFile) ;
				GlobalFreePtr(pTemp) ;
				return NULL ; }			

		// alloca un blocco da c byte
		if(NULL==(pArrInfo->arPointer=(PHBYTE)GlobalAllocPtr(GHND,c))) {
				_lclose(hFile) ;
				GlobalFreePtr(pTemp) ;
				return NULL ; }

		hmemcpy(pArrInfo->arPointer,pTemp,c) ;
		pArrInfo->arWidth=(long)floor(sqrt(c)) ;
        pArrInfo->arHeight=pArrInfo->arWidth ;
		GlobalFreePtr(pTemp) ;
		_lclose(hFile) ;
                                                               
        return pArrInfo ;
} ;

ARRLIST *CheckArrList(ARRLIST *pOldList)
{
int 	i, c, d;
HFILE 	hFile ; 
char 	buf[PATHMAX] ;
ARRLIST *pNewList ;

	c=0 ;
	for(i=0;i<pOldList->num;i++) {
		if(HFILE_ERROR!=(hFile=_lopen(pOldList->names[i],OF_READ))) {
			c++ ; 
			_lclose(hFile) ;
			}
		else {        
			wsprintf(buf,"Impossibile aprire %s.\nEliminato dalla lista.",pOldList->names[i]) ;
			MessageBox(NULL,buf,"Avviso",MB_ICONEXCLAMATION | MB_OK) ;
			}
		}

	if(c>0) {
		pNewList=(ARRLIST *)GAP(sizeof(ARRLIST)) ;
		if(pNewList==NULL) {
			FreeMultiSelVect(pOldList->names,pOldList->num) ;
			return NULL ; 
			}
		pNewList->names=(LPSTR *)GlobalAllocPtr(GHND,c*sizeof(LPSTR *)) ;
		if(pNewList->names==NULL) {
			GFP(pNewList) ;
			FreeMultiSelVect(pOldList->names,pOldList->num) ;
			return NULL ; 
			}
		d=-1 ;
		for(i=0;i<c;i++) {             
			do d++ ;
			while((HFILE_ERROR==(hFile=_lopen(pOldList->names[d],OF_READ)))&&(d<pOldList->num)) ;
			if(hFile!=HFILE_ERROR) {
				pNewList->names[i]=(LPSTR)GAP(_fstrlen(pOldList->names[d])+1) ;
				_fstrcpy(pNewList->names[i],pOldList->names[d]) ; 
				}          
			}
			pNewList->num=c ;
		}
	else 
		pNewList=NULL ;

	FreeMultiSelVect(pOldList->names,pOldList->num) ;
	return pNewList ;
	 
} ;			

void OldTTP(PIMAGE pNew, PIMAGE pOld)
{
int i ;

	for(i=0;i<pOld->cpnum+1;i++) {
		pNew->cp[i].x = (int)(pOld->cp[i].x*cos(pNew->teta)
							 -pOld->cp[i].y*sin(pNew->teta)
							 +pNew->g.x) ;
		pNew->cp[i].y = (int)(pOld->cp[i].x*sin(pNew->teta)
							 +pOld->cp[i].y*cos(pNew->teta)
							 +pNew->g.y) ;
		} ;
    pNew->isTook=TRUE ;
}

long  PASCAL _export NewPatProc(HWND hDialog, UINT message, UINT wParam, LONG lParam)
{                
HWND	hBtn ;
PTRSET	pSet ;
PIMAGE	pim ;
ARRLIST arrList ;        
static HGLOBAL hgPatSet ;
static PROC lpfnTModeProc ;
int i, c, lpItems[MAXARR] ;

	switch(message)
		{         
		case WM_INITDIALOG:
			hgPatSet=(HGLOBAL)LOWORD(lParam) ;
			pSet=(PTRSET)GlobalLock(hgPatSet) ;
			if(pSet->images>0) {
				pim=pSet->pFirstImage ;
			  	for(i=0;i<pSet->images;i++) {
		  			SendDlgItemMessage(hDialog,ID_BOXLIST,LB_ADDSTRING,0,
		  				(LPARAM)(LPCSTR)AnsiLower(pim->pai->arFileName)) ; 
		  			pim=pim->lpNext ;
		  			}
		  		}
	  		GlobalUnlock(hgPatSet) ;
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
				case ID_TOOKMODE:          
						lpfnTModeProc=MakeProcInstance((PROC)TModeProc, hInst) ;
						DialogBoxParam(hInst, "TOOKANGLEBOX", hDialog,
							(DLGPROC)lpfnTModeProc,MAKELPARAM(hgPatSet,TRUE)) ;
						FreeProcInstance(lpfnTModeProc ) ;
				  break ;
				case ID_ADDARR:
					LBAddMSel(hDialog,ID_BOXLIST) ;
					SendMessage(hDialog,WM_COMMAND,(WPARAM)ID_LBCHANGE,0L) ;
			  	  break ;
				/* VERIFICARE */
				case ID_DELARR:
					if(IDYES==MessageBox(hDialog,"Rimuovere gli array selezionati?", 
						"Avviso", MB_YESNO | MB_ICONEXCLAMATION) ) {
						c=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETSELITEMS,
							(WPARAM) MAXARR, (LPARAM) (int *) lpItems ) ;
						for(i=0; i<c; i++) 
							SendDlgItemMessage(hDialog, ID_BOXLIST, LB_DELETESTRING,
								(WPARAM)lpItems[i], 0L ) ;
						SendMessage(hDialog,WM_COMMAND,(WPARAM)ID_LBCHANGE,0L) ; }
					else {
						i=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0, 0L ) ;
						SendDlgItemMessage(hDialog, ID_BOXLIST, LB_SELITEMRANGE,
							(WPARAM) FALSE, MAKELPARAM(0,i-1) ) ; }
				  break ;
				case IDOK:
					i=(int)SendDlgItemMessage(hDialog, ID_BOXLIST, LB_GETCOUNT, 0, 0L ) ;
					if (i>0) {                                                            
						arrList.names=LBRetMSelVect(hDialog,ID_BOXLIST,&(arrList.num)) ;
						c=(int)MakeImageChain(hgPatSet, &arrList) ;
						FreeMultiSelVect(arrList.names,arrList.num) ;
						EndDialog (hDialog, arrList.num) ;
						}						     
					else EndDialog (hDialog, 0) ;                                            
				  break ;
				case IDCANCEL:                                                               
					EndDialog (hDialog, 0) ;
				  break ;
				}
			  break ;
		}
	  return FALSE ;
} ;

BOOL MakeImageChain(HGLOBAL hgPatSet, ARRLIST *pSrcList)
{                
int i ;        
PTRSET  pPatSet ;
HCURSOR hCursor ;
HGLOBAL hgImage ;
PIMAGE  pim, prec ; 
ARRLIST	*plist ;

	if(NULL!=(plist=CheckArrList(pSrcList))) {
		pSrcList=plist ;
		pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
	    if(pPatSet->pFirstImage==NULL) {
	    	pPatSet->images=plist->num ;
			for(i=0;i<plist->num;i++) {                           
				hgImage=GlobalAlloc(GHND,sizeof(IMAGE)) ;
				if (hgImage==NULL) {
					FreeImageChain(pPatSet->pFirstImage) ;
					return FALSE ; } 
				pim=(PIMAGE)GlobalLock(hgImage) ;
				hCursor=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
				pim->cpnum=pPatSet->tknum ;
				hmemcpy(pim->cpangle,pPatSet->tkangle,TKAG*sizeof(float)) ;
				pim->pai=LoadArray(plist->names[i]) ;
				pim->pai=NormArray(pim->pai) ;		
				SetCursor(hCursor) ;
			    if (i==0) {               
			    	pPatSet->pFirstImage = pim ; 
			    	prec = pim ; }
			    else {
			    	prec->lpNext = pim ;
					prec = prec->lpNext ; }
				}
			prec->lpNext=NULL ;                   
			}
		else {
			/* 
			confrontare il contenuto della listbox
			con la lista delle immagini, impostare
			isCalc=0 per le nuove immagini da 
			allocare e conservare i parametri
			per quelle in cui isCalc=1: per queste
			ultime non si effettuerà il calcolo in
			TookProc
			*/
			}
		GlobalUnlock(hgPatSet) ;
		return TRUE ;
		}
	else 
		return FALSE ;
		
} ;

HGLOBAL LoadSet(LPSTR szFileName) 
{
int			i ;             
long		rc[2] ;
HFILE		hFile ;
HGLOBAL		hgSet ;
PTRSET		pSet ;
PIMAGE		pim ;  
IMAGEINFO   infage ;

		hFile=_lopen(szFileName,0) ;
		if(hFile==HFILE_ERROR)
			return NULL ;
		
		hgSet=GlobalAlloc(GHND,sizeof(PATSET)) ;
		pSet=(PTRSET)GlobalLock(hgSet) ;
		
		_lread(hFile,pSet,sizeof(PATSETHDR)) ;  
		_fstrcpy(pSet->psFileName,szFileName) ;
		
		pSet->pFirstImage=(PIMAGE)GAP(sizeof(IMAGE)) ;
		pim=pSet->pFirstImage ;
		for(i=0;i<pSet->images;i++) {
			_lread(hFile,&infage,sizeof(IMAGEINFO)) ;
			hmemcpy(pim,&infage,sizeof(IMAGEINFO)-PATHMAX) ;
			pim->pai=LoadArray(infage.arrpath) ;
			if(i<pSet->images-1) {
				pim->lpNext=(PIMAGE)GAP(sizeof(IMAGE)) ; 
				pim=pim->lpNext ; }                      
			}

		if(pSet->isWBMatrix) 
			for(i=0;i<2*pSet->layers;i++) {
				_lread(hFile,rc,2*sizeof(long)) ;
				pSet->pm[i]=AllocMat(rc[0],rc[1]) ;
				_hread(hFile,pSet->pm[i]->mat,(pSet->pm[i]->nr)*(pSet->pm[i]->nc)*sizeof(double)) ; }
		
		GlobalUnlock(hgSet) ;
		return hgSet ;	
} ;

/*	Calcola la direzione
	dell'asse principale d'inerzia 	
	mediante gli autovalori del 
	tensore d'inerzia				*/
double PrincipalAx(double mmt[][4])
{
double 	l1, l2,			// autovalori
		v1[2], v2[2],	// autovettori
		val, angle ;

	/* 	primo autovalore */
	l1=(mmt[0][2]+mmt[2][0]
		-pow(pow(mmt[0][2]+mmt[2][0],2.)
		+4.*(pow(mmt[1][1],2.)-mmt[0][2]*mmt[2][0]),.5))/2. ;
	/* 	primo autovettore */
	v1[0]=1 ;    
	if((fabs(mmt[0][2])<=DBL_MIN)&&(fabs(l1)<=DBL_MIN))
		v1[1]=0. ;
	else {
		val=-l1+mmt[0][2] ;   
		v1[1]=val/mmt[1][1] ;
		}

	/* 	secondo autovalore */
	l2=(mmt[0][2]+mmt[2][0]
		+pow(pow(mmt[0][2]+mmt[2][0],2.)
		+4.*(pow(mmt[1][1],2.)-mmt[0][2]*mmt[2][0]),.5))/2. ;
	/* 	secondo autovettore */
	v2[0]=1 ;           
	if((fabs(mmt[0][2])<=DBL_MIN)&&(fabs(l2)<=DBL_MIN))
		v2[1]=0. ;
	else {
		val=-l2+mmt[0][2] ;
		v2[1]=val/mmt[1][1] ;
		}
		
	// 	l'autovalore minimo corrisponde
	//	all'asse di maggior simmetria
	if(l1<=l2)
		angle=atan2(v1[1],v1[0]) ;
	else
		angle=atan2(v2[1],v2[0]) ;

    /*
	// 	distingue fra '6' e '9'
	if((mmt[0][3]*sign(mmt[1][1]))<0) {
	    if(angle>=0)
	        angle-=PI ;
	    else
	        angle+=PI ;
	    }
	*/
	return angle ;
} ;

//////////////////////////////////////////////////////////////////////////////
//
// String Table
//

STRINGTABLE DISCARDABLE 
BEGIN
    0                       "6"					//	indice delle sezioni
    1                       "Global"			//	nome delle sezioni
    3                       "Params"
    6                       "EndEffector"
    10                      "5"					//	numero delle entries
    11                      "AskOverTone"		//	prima entry
    12                      "0"					//	valore
    13                      "AskOverBound"		//	...
    14                      "1"					//	...
    15                      "DensityRatio"
END

STRINGTABLE DISCARDABLE 
BEGIN
    16                      "85"
    17                      "CompNumber"
    18                      "6"
    19                      "MaxTry"
    20                      "100"
    30                      "10"
    31                      "DispFreq"
END

STRINGTABLE DISCARDABLE 
BEGIN
    32                      "200"
    33                      "MaxEpoch"
    34                      "10000"
    35                      "SaveEpoch"
    36                      "5000"
    37                      "ErrGoal"
    38                      ".002"
    39                      "LearnRate"
    40                      ".01"
    41                      "LearnInc"
    42                      "1.05"
    43                      "LearnDec"
    44                      ".7"
    45                      "Momentum"
    46                      ".95"
    47                      "ErrRatio"
END

STRINGTABLE DISCARDABLE 
BEGIN
    48                      "1.04"
    49                      "AskDouble"
    50                      "0"
    60                      "10"
    61                      "Fingers"
    63                      "3"
END

STRINGTABLE DISCARDABLE 
BEGIN
    64                      "angle1"
    65                      "120.0"
    66                      "angle2"
    67                      "120.0"
    68                      "angle3"
    69                      "72.0"
    70                      "angle4"
    71                      "72.0"
    72                      "angle5"
    73                      "0.0"
    74                      "angle6"
    75                      "0.0"
    76                      "angle7"
    77                      "0.0"
    78                      "angle8"
    79                      "0.0"
END

STRINGTABLE DISCARDABLE 
BEGIN
    80                      "angle9"
    81                      "0.0"
END

