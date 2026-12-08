/*********************/
/*   rec_main.cpp    */
/* WinMain & WndProc */
/*  per Recnet.exe   */
/*********************/

#include "rec_defs.h"
#include "resource.h"

#include "string.h"

#include "rec_proc.h"
#include "rec_arbm.h"
#include "rec_math.h"
#include "rec_sub.h"
#include "rec_bkpx.h"
#include "rec_draw.h"

// extern globals
HINSTANCE 	hInst ;
PARRINFO 	pArrPaint ;

// internal global names
char szAppName[]    = "RecNet" ;
char szArrName[]    = "Array" ;
char szBmpName[]    = "Bitmap" ;
char szCalcName[]   = "CalcWnd" ;
char szCalibName[]  = "CalibWnd" ;
char szCatchName[]  = "CatchWnd" ;
char szCursorName[] = "CursorWnd" ;
char szReckName[]   = "ReckWnd" ;
char szWndTitle[]   = "Recognition Network" ;

// internal global flags
BOOL  IsBackProp = FALSE ;	// TRUE se si richiede il calcolo di un'altra epoca

BOOL  IsEscKey=FALSE ;		// TRUE se è stato premuto il tasto ESC

BOOL  Touch = -1 ;			// -1 se non è effettuato alcun calcolo, 0 per il
							// primo punto, 1 per il secondo
short opFlag = 0 ;		    // operazione corrente: array, bitmap, backprop
char  cmdline[PATHMAX] ;

// procedures
long PASCAL  WndProc (HWND, UINT, UINT, LONG) ;                                
long PASCAL  AboutProc (HWND, UINT, UINT, LONG) ;
long PASCAL  ArrProc (HWND, UINT, UINT, LONG) ;
long PASCAL  BmpProc (HWND, UINT, UINT, LONG) ;
long PASCAL  CatchProc(HWND, UINT, UINT, LONG) ;
long PASCAL  CalcProc(HWND, UINT, UINT, LONG) ;
long PASCAL  ReckProc(HWND, UINT, UINT, LONG) ;
long PASCAL  CursorProc(HWND, UINT, UINT, LONG) ;
long PASCAL  CalibProc(HWND, UINT, UINT, LONG) ;

// main function
int PASCAL WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance,
					LPSTR lpszCmdParam, int nCmdShow)
{
HWND        hwnd ;
MSG         msg ;
WNDCLASS    wndclass ;
     
     _fstrcpy(cmdline,lpszCmdParam) ;
     
     SetRegistry(hInstance) ;
     
     if (!hPrevInstance)
          {
          wndclass.style         = CS_HREDRAW | CS_VREDRAW ;
          wndclass.lpfnWndProc   = WndProc ;
          wndclass.cbClsExtra    = 0 ;
          wndclass.cbWndExtra    = 0 ;
          wndclass.hInstance     = hInstance ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"REC_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
          wndclass.hbrBackground = (HBRUSH)(COLOR_APPWORKSPACE+1) ;
          wndclass.lpszMenuName  = "REC_MENU" ;
          wndclass.lpszClassName = szAppName ;
          RegisterClass (&wndclass) ;

          wndclass.lpfnWndProc   = BmpProc ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"BMP_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
          wndclass.hbrBackground = (HBRUSH)GetStockObject (WHITE_BRUSH) ;
          wndclass.lpszMenuName  = "REC_BMP" ;
          wndclass.lpszClassName = szBmpName ;
          RegisterClass (&wndclass) ;

		  wndclass.lpfnWndProc   = ArrProc ;
		  wndclass.hIcon         = LoadIcon(hInstance,"ARR_ICON") ;
		  wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
		  wndclass.hbrBackground = (HBRUSH)GetStockObject (WHITE_BRUSH) ;
		  wndclass.lpszMenuName  = "REC_ARR" ;
		  wndclass.lpszClassName = szArrName ;
		  RegisterClass (&wndclass) ;

          wndclass.lpfnWndProc   = CatchProc ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"CATCH_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_CROSS) ;
          wndclass.hbrBackground = (HBRUSH)GetStockObject (WHITE_BRUSH) ;
          wndclass.lpszMenuName  = "REC_CATCH" ;
          wndclass.lpszClassName = szCatchName ;
          RegisterClass (&wndclass) ;

          wndclass.lpfnWndProc   = CalcProc ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"CALC_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
          wndclass.hbrBackground = (HBRUSH)COLOR_APPWORKSPACE ;
          wndclass.lpszMenuName  = "REC_CALC" ;
          wndclass.lpszClassName = szCalcName ;
          RegisterClass (&wndclass) ;

          wndclass.lpfnWndProc   = ReckProc ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"RECK_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
          wndclass.hbrBackground = (HBRUSH)COLOR_APPWORKSPACE ;
          wndclass.lpszMenuName  = "REC_RECK" ;
          wndclass.lpszClassName = szReckName ;
          RegisterClass (&wndclass) ;

          wndclass.lpfnWndProc   = CalibProc ;
	  	  wndclass.hIcon         = LoadIcon(hInstance,"CALIB_ICON") ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_CROSS) ;
          wndclass.hbrBackground = (HBRUSH)GetStockObject (WHITE_BRUSH) ;
          wndclass.lpszMenuName  = "REC_CALIB" ;
          wndclass.lpszClassName = szCalibName ;
          RegisterClass (&wndclass) ;

          wndclass.style         = NULL ;
          wndclass.lpfnWndProc   = CursorProc ;
	  	  wndclass.hIcon         = NULL ;
          wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
          wndclass.hbrBackground = (HBRUSH)GetStockObject (WHITE_BRUSH) ;
          wndclass.lpszMenuName  = NULL ;
          wndclass.lpszClassName = szCursorName ;
          RegisterClass (&wndclass) ;
	  }
	 else {
	       if(MessageBox( NULL, "Un'istanza di questa applicazione è già in esecuzione.",
				szAppName, MB_TASKMODAL | MB_OK)) 
           		return NULL ;
	       }

     hwnd = CreateWindow (szAppName,        
		    szWndTitle,  
		    WS_OVERLAPPED | WS_SYSMENU
		    | WS_MINIMIZEBOX | WS_MAXIMIZEBOX,     
            CW_USEDEFAULT, CW_USEDEFAULT, 640, 80,
            NULL, NULL, hInstance, NULL) ;		     

     hInst = hInstance ;

     ShowWindow (hwnd, nCmdShow) ;
     UpdateWindow (hwnd) ;

	 for(;;) 
	 	{
	     if (PeekMessage(&msg,NULL,0,0,PM_REMOVE))
	        {
	          if (msg.message == WM_QUIT)
	              return msg.wParam;
	          if ((msg.message == WM_CHAR)&&(msg.wParam == VK_ESCAPE))
	          		IsEscKey=TRUE ;
	
	          TranslateMessage(&msg);
	          DispatchMessage(&msg);
	        }
		  else 
		    { 
	      	  if (IsBackProp) {
	      	  		IsBackProp=BackPropEpoch(IsEscKey) ;
	      	  		IsEscKey=FALSE ;
	      	  		}
	      	  else  {
	      	  		WaitMessage() ;
	      	  		IsEscKey=FALSE ;
	      	  		}
			}
		}
	  return NULL ;

} ;

long PASCAL  WndProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{               
RECT	wr, cr;
int	   	mbx ;              
char   	szTitle[60], szExt[3] ;
HWND   	hChildWnd ;
static int		c ;
static PTRSET   pPatSet ;
static HGLOBAL  hgPatSet ;  
static FARPROC 	lpfnPatternProc,
				lpfnAboutProc,
				lpfnParamProc,
				lpfnOptionProc ;
static BOOL	    isPatSet = FALSE ;	

     switch (message)
	  {
	  case WM_CREATE:  
	  		/* imposta il flag
	  			sulle operazioni in corso */
	  		opFlag=0 ;
	  		/* ridimensiona la finestra
	  			eliminando l'area client */
			GetWindowRect(hwnd,&wr) ;
			GetClientRect(hwnd,&cr) ;
			MoveWindow(hwnd,wr.left,wr.top, 640,
				wr.bottom-wr.top-(cr.bottom-cr.top), TRUE) ; 
			/* processa la linea di comando */
			if(0!=_fstrcmp(cmdline,"\0")) {
				/* estrae l'estensione */
				c=_fstrcspn(cmdline,"\0")-3 ;
				_fmemcpy(szExt, cmdline+c, 3) ;
				/* pattern set */
				if(0==_fstrnicmp(szExt,"PST",3)) {
					hgPatSet=LoadSet(hwnd,cmdline) ;
					if(hgPatSet!=NULL) {
						isPatSet=TRUE ;
						MakeMainTitle(hgPatSet,szWndTitle,szTitle) ;
						SetWindowText(hwnd,szTitle) ;
						}
					}            
				}                          
		return 0 ;                   
	  case WM_SIZE:
	  		/* ridimensiona la finestra
	  			eliminando l'area client */
			GetWindowRect(hwnd,&wr) ;
			GetClientRect(hwnd,&cr) ;   
			if(wParam==SIZE_MAXIMIZED) 
				MoveWindow(hwnd, 0, 0, 640,
					wr.bottom-wr.top-(cr.bottom-cr.top), TRUE) ; 
			else
				MoveWindow(hwnd,wr.left,wr.top, 640,
					wr.bottom-wr.top-(cr.bottom-cr.top), TRUE) ; 
	    return 0 ;		
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_NEWPATSET:
				if (!isPatSet) {
					// titolo provvisorio
					wsprintf(szTitle,"%s - %s",szWndTitle,DEFPSNAME) ;
					SetWindowText(hwnd,szTitle) ;
					// alloca pattern set
					hgPatSet=AllocPatSet() ;
					if(hgPatSet!=NULL)
						isPatSet=TRUE ;
					else
						break ;
					// selezione
					//lpfnPatternProc=MakeProcInstance((FARPROC), hInst) ;
					c=DialogBoxParam(hInst, "PATSETBOX", hwnd,
									(DLGPROC)PatternProc,MAKELPARAM(hgPatSet,ID_NEW)) ;
					//FreeProcInstance(lpfnPatternProc ) ;
					//calcolo e punti di presa  
					if(c==TRUE)
						SendMessage(hwnd,WM_COMMAND,ID_CATCHPROC,0L) ;
					else {
						isPatSet=FALSE ;
						GlobalFree(hgPatSet) ;
						}
					}
				else {
					mbx=MessageBox(hwnd,
						"Salvare il pattern-set corrente?","Avviso!",
						MB_YESNOCANCEL | MB_ICONEXCLAMATION) ; 
 					switch(mbx) {
						case IDYES:
							if(0==SavePatternSet(hwnd,hgPatSet))
								break ;
						case IDNO:
						    FreePatternSet(hgPatSet) ; 
						    isPatSet=FALSE ;
							SendMessage(hwnd,WM_COMMAND,ID_NEWPATSET,0L) ;
						default:
						  	break ;           
						}  
					}
			  break;
			case ID_OPENPATSET:
				if (!isPatSet) {
					hgPatSet=LoadPatternSet(hwnd) ; 
					if(hgPatSet!=NULL) {
						isPatSet=TRUE ;
						MakeMainTitle(hgPatSet,szWndTitle,szTitle) ;
						SetWindowText(hwnd,szTitle) ;
						SendMessage(hwnd,WM_COMMAND,ID_EDITPATSET,0L) ;
    					}
					}
				else {
					mbx=MessageBox(hwnd,
						"Salvare il pattern-set corrente?","Avviso!",
						MB_YESNOCANCEL | MB_ICONEXCLAMATION) ;
 					switch(mbx) {
						case IDYES:
							if(0==SavePatternSet(hwnd,hgPatSet))
								break ;
						case IDNO:
						    FreePatternSet(hgPatSet) ; 
						    isPatSet=FALSE ;
							SendMessage(hwnd,WM_COMMAND,ID_OPENPATSET,0L) ;
						  break ;           
						}  
					}
			  break ;	
			case ID_EDITPATSET:
				if(isPatSet) {
					// selezione
					lpfnPatternProc=MakeProcInstance((FARPROC)PatternProc, hInst) ;
					c=DialogBoxParam(hInst, "PATSETBOX", hwnd,
									(DLGPROC)lpfnPatternProc,MAKELPARAM(hgPatSet,ID_EDIT)) ;
					FreeProcInstance(lpfnPatternProc ) ;
					//calcolo e punti di presa
					if(c>0)
						SendMessage(hwnd,WM_COMMAND,ID_CATCHPROC,0L) ;
			  		}
			  break ;	
			case ID_SAVEPATSET:       
				if(isPatSet) 
					if(1==SavePatternSet(hwnd,hgPatSet)) {
					MakeMainTitle(hgPatSet,szWndTitle,szTitle) ;
					SetWindowText(hwnd,szTitle) ;
					}
			  break ;	
			case ID_OPTIONSET:          
					lpfnOptionProc=MakeProcInstance((FARPROC)OptionProc, hInst) ;
					DialogBox(hInst, "PATOPTBOX", hwnd,(DLGPROC)lpfnOptionProc) ;
					FreeProcInstance(lpfnOptionProc ) ;
			  break ;
			case ID_CATCHPROC:
				if ((!opFlag)&&(c>0)) {
					isPatSet = TRUE ;
					opFlag = OP_CATCH ;
					pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
		    		hChildWnd = CreateWindow( szCatchName, "CatchBox",     
		    			WS_POPUP | WS_OVERLAPPEDWINDOW ,     
            			10, 10, 320, 240,
            			hwnd, NULL, hInst, (void *)pPatSet) ;		     
            		ShowWindow(hChildWnd,SW_SHOW) ;                          
            		GlobalUnlock(hgPatSet) ;
            		}
			  break ;
			case ID_PARAMBP:          
				if(isPatSet) {
					lpfnParamProc=MakeProcInstance((FARPROC)ParamProc, hInst) ;
					DialogBoxParam(hInst, "BACKPARMBOX", hwnd,
						(DLGPROC)lpfnParamProc,MAKELPARAM(hgPatSet,0)) ;
					FreeProcInstance(lpfnParamProc ) ;
					}
			  break ;
			case ID_RECKON:
				if(isPatSet) {
					pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
					if(pPatSet->isWBMatrix) {
						if(!pPatSet->isGoal)
							mbx=MessageBox(hwnd,
							"Le matrici non sono stabilizzate.\nSi desidera continuare?",
							"Avviso", MB_ICONQUESTION | MB_YESNO) ;
						else mbx=IDYES ;
			    		if(mbx==IDYES) {
				    		hChildWnd = CreateWindow( szReckName, "ReckBox",     
				    			WS_POPUP | WS_OVERLAPPEDWINDOW ,     
		            			10, 10, 640, 480,          
		            			hwnd, NULL, hInst, (void *)pPatSet) ;		     
		            		ShowWindow(hChildWnd,SW_SHOW) ;                          
		            		}
	            		}
	           		GlobalUnlock(hgPatSet) ;
			  		}
			  break ;	
			case ID_CALCBP:   
				if(isPatSet) {
					opFlag = OP_CALC ;
					pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
					if(!pPatSet->isGoal) {
			    		hChildWnd = CreateWindow( szCalcName, "Propagazione inversa",     
			    			WS_POPUP | WS_OVERLAPPEDWINDOW,     
	            			10, 10, 640, 480,          
	            			hwnd, NULL, hInst, (void *)pPatSet) ;		     
	            		ShowWindow(hChildWnd,SW_SHOW) ;
	            		}
	            	else 
	            		MessageBox(hwnd,"Obiettivo già raggiunto.","Avviso",
	            			MB_ICONINFORMATION | MB_OK) ;
            		GlobalUnlock(hgPatSet) ;
            		}
			  break;
			case ID_ARRAY:   
				if (!opFlag) {
					opFlag = ID_ARRAY ;
		    		hChildWnd = CreateWindow( szArrName, "Array",     
		    			WS_POPUP | WS_OVERLAPPEDWINDOW,               
            			10, 10, 320, 240,          
            			hwnd, NULL, hInst, NULL) ;		     
            		ShowWindow(hChildWnd,SW_SHOW) ;
            		}
			  break ;
			case ID_BITMAP:   
				if (!opFlag) {
					opFlag = ID_BITMAP ;
		    		hChildWnd = CreateWindow( szBmpName, "Bitmap",     
		    			WS_POPUP | WS_OVERLAPPEDWINDOW,     
            			10, 10, 320, 240,          
            			hwnd, NULL, hInst, NULL) ;		     
            		ShowWindow(hChildWnd,SW_SHOW) ;
            		}
			  break ;
			case ID_ABOUT:
				lpfnAboutProc=MakeProcInstance((FARPROC)AboutProc, hInst) ;
				DialogBox(hInst, "ABOUTBOX", hwnd, (DLGPROC)lpfnAboutProc) ;
				FreeProcInstance(lpfnAboutProc ) ;
			  break;
			case ID_EXIT:
				SendMessage(hwnd, WM_CLOSE, 0, 0L) ;
			  break ;	
		}
        return 0 ;
	  case WM_CLOSE:
			if(isPatSet) {
				if(!IsBackProp) {
					pPatSet=(PTRSET)GlobalLock(hgPatSet) ;
					if(pPatSet->isModif) {
						mbx=MessageBox(hwnd,
							"Salvare il pattern-set corrente?","Avviso!",
							MB_YESNOCANCEL | MB_ICONEXCLAMATION) ; 
						switch(mbx) {
							case IDYES: 
								if(!_fstrcmp(pPatSet->psFileName,DEFPSNAME)) 
									if(0==SavePatternSet(hwnd,hgPatSet)) {
										GlobalUnlock(hgPatSet) ;
									    return 0 ; }            
								else 
									SaveSet(pPatSet) ;           
							case IDNO:
								GlobalUnlock(hgPatSet) ;
								FreePatternSet(hgPatSet) ;
								DestroyWindow(hwnd) ; 
								return 0 ;
							case IDCANCEL:
								GlobalUnlock(hgPatSet) ;
								return 0 ;
							}             
						}
					else {
						GlobalUnlock(hgPatSet) ;
						DestroyWindow(hwnd) ;   
						return 0 ;
						}
					}
				else {
					MessageBox(hwnd,
					"Calcolo ancora in esecuzione.\nTerminarlo prima di chiudere.",
					"Avviso",MB_OK | MB_ICONSTOP) ;
					return 0 ;
					}
				}
			else
				DestroyWindow(hwnd) ; 
        return 0 ;
	  case WM_DESTROY:
	       PostQuitMessage (0) ;
        return 0 ;
      }

     return DefWindowProc (hwnd, message, wParam, lParam) ;
}
     
long PASCAL  ArrProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
HDC 		hdc, hdcMem ;
HCURSOR		hCur ;
HBITMAP 	hBitmap ;
PARRINFO 	pAIT ;
POINT 		size ;
static PMBINFO 	 pMBInfo ;
static HMENU	 hArrMenu ;                   
static FARPROC   lpfnDlgEditProc ;
static PARRINFO  pArrInfo=NULL ;                          
static int       isFile=0 ;              // isFile: 0 nessun file, 1 array, 2 array esteso

     switch (message)
	  {
	  case WM_CREATE:                                       
	  		hArrMenu=GetMenu(hwnd) ;
	  		/* if(!IsClipboardFormatAvailable(CF_BITMAP))
  					DisItem(hArrMenu,ID_PASTEARR) ; 	  */
		return 0 ;                                          
	  case WM_PAINT:      
	  		if (isFile) {
				pMBInfo=ArrayToMB(pArrPaint) ;			
				PaintDirect(hwnd, pMBInfo, FALSE) ;
				UnloadBitmap(pMBInfo) ; }
	    break ;                  
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_OPENARR:
				if (!isFile) {
					pArrInfo=OpenArray(hwnd) ;
					if (pArrInfo) {
						isFile=1 ;
						EnItem(hArrMenu,ID_COPYARR) ;	  		
						EnItem(hArrMenu,ID_CONVARR) ;	  		
						EnItem(hArrMenu,ID_EDITARR) ;	  		
					// 	EnItem(hBmpMenu,ID_PASTEARR) ;          
						}
					else
						break ;
					}
                else { 
                	pAIT=OpenArray(hwnd) ;
					if (pAIT) {
						UnloadArray(pArrInfo) ;
						pArrInfo=pAIT ; 
						}
					}
				SetChildTitle(hwnd,pArrInfo->arFileName,"Array") ;
				pArrPaint = pArrInfo ;
				pMBInfo=ArrayToMB(pArrPaint) ;			
				PaintDirect(hwnd, pMBInfo, TRUE) ;
				UnloadBitmap(pMBInfo) ; 
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ;
			case ID_COPYARR:
				if(isFile==1) {
				   	pMBInfo = ArrayToMB(pArrInfo) ;
				   	if (pMBInfo!=NULL) {
	               		hdc = GetDC (hwnd) ;
	               		hdcMem = CreateCompatibleDC (hdc) ;
		               	size = GBDIM( pMBInfo) ;
	    	           	hBitmap= CreateCompatibleBitmap (hdc, size.x, size.y) ;
	        	       	if (hBitmap) {
	            	        SelectObject (hdcMem, hBitmap) ;                   
	                	    StretchBlt(hdcMem, 0, 0, size.x, size.y, hdc, 0, 0, size.x, size.y, SRCCOPY) ;
	                    	OpenClipboard (hwnd) ;
	                    	EmptyClipboard () ;
	                    	SetClipboardData (CF_BITMAP, hBitmap) ;
	                    	CloseClipboard () ; 
	                    	GlobalFreePtr(pMBInfo) ; }
	               		DeleteDC (hdcMem) ;
	               		ReleaseDC (hwnd, hdc) ; }
	               	}
 		  	  break ;				
			case ID_OPENARX:
				if (!isFile) {
					pArrInfo=OpenARX(hwnd) ;
					if (pArrInfo) {
						isFile=2 ;
						EnItem(hArrMenu,ID_COPYARR) ;	  		
						EnItem(hArrMenu,ID_CONVARR) ;	  		
						EnItem(hArrMenu,ID_EDITARR) ;	  		
					// 	EnItem(hBmpMenu,ID_PASTEARR) ;          
						}
					else
						break ;
					}
                else { 
                	pAIT=OpenARX(hwnd) ;
					if (pAIT) {
						UnloadArray(pArrInfo) ;
						pArrInfo=pAIT ; 
						}
					}
				SetChildTitle(hwnd,pArrInfo->arFileName,"Array") ;
				pArrPaint = pArrInfo ;
				pMBInfo=ArrayToMB(pArrPaint) ;			
				PaintDirect(hwnd, pMBInfo, TRUE) ;
				UnloadBitmap(pMBInfo) ; 
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ;
			case ID_SAVEARX:
				if(isFile) {
		            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					SaveARX(hwnd,pArrInfo) ;
					SetCursor(hCur) ;
					}
			  break ;
			case ID_CONVARR:
				if(isFile) {
		            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					pMBInfo=ArrayToMB(pArrInfo) ;
					SaveBitmap(pMBInfo) ;
					UnloadBitmap(pMBInfo) ;
					SetCursor(hCur) ;
					}
			  break ;
			case ID_EDITARR:
				if(isFile==1) {
					lpfnDlgEditProc=MakeProcInstance((FARPROC)DlgEditProc, hInst) ;
					DialogBoxParam(hInst, "ARRAYEDITBOX", hwnd, (DLGPROC)lpfnDlgEditProc, (LPARAM)pArrInfo) ;
					FreeProcInstance(lpfnDlgEditProc ) ;
					}
			  break ;
			case ID_BATCHARR:
				ConvertMultiArray(hwnd) ;
			  break ;
			case ID_EXIT:
				SendMessage(hwnd,WM_CLOSE, 0, 0L) ;
			  break ;	
		}
        break ;     
      case WM_CLOSE:
			if(isFile)
				UnloadArray(pArrInfo) ;
			opFlag = 0 ;
			isFile = FALSE ;     
			DestroyWindow(hwnd) ;   
        return FALSE ; 
	  }
      return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  BmpProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
HDC			hdc, hdcMem ;
HBITMAP		hBitmap ;            
HCURSOR		hCur ;
PARRINFO 	pArrInfo ;           
PMBINFO		pMBT ;
POINT		size ;
static FARPROC lpfnMBInfoProc ;
static HMENU hBmpMenu ;       
static BOOL isFile=FALSE ;
static PMBINFO pMBInfo=NULL ; 

     switch (message)
	  {
	  case WM_CREATE:                                       
	  		hBmpMenu=GetMenu(hwnd) ;
			/*
			if(!IsClipboardFormatAvailable(CF_BITMAP))
  					DisItem(hArrMenu,ID_PASTEBMP) ;
  			*/
		return 0 ;                                          
	  case WM_PAINT:      
	  		if (isFile) 
				PaintDirect(hwnd, pMBInfo, FALSE) ;
	    break ;                  
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_OPENBMP:   
				if (!isFile) {
					pMBInfo=OpenBitmap(hwnd) ;
					if (pMBInfo) {
						isFile=TRUE ;
						EnItem(hBmpMenu,ID_COPYBMP) ;	  		
						EnItem(hBmpMenu,ID_CONVBMP) ;	  		
						EnItem(hBmpMenu,ID_INFOBMP) ;	  		
						/*
						EnItem(hBmpMenu,ID_PASTEBMP) ;          
						*/
						SetChildTitle(hwnd,(LPSTR)pMBInfo->mbFileName,"Bitmap") ;
						}         
					else
						break ;
					}
                else { 
                	pMBT=OpenBitmap(hwnd) ;
					if (pMBT) {
						UnloadBitmap(pMBInfo) ;
						pMBInfo=pMBT ; 
						SetChildTitle(hwnd,(LPSTR)pMBInfo->mbFileName,"Bitmap") ;
						}
					}
				PaintDirect(hwnd, pMBInfo, TRUE) ; 
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ; 
			case ID_INFOBMP:
				if(isFile) {
					lpfnMBInfoProc=MakeProcInstance((FARPROC)MBInfoProc, hInst) ;
					DialogBoxParam(hInst, "MBINFOBOX", hwnd, (DLGPROC)lpfnMBInfoProc, (LPARAM)pMBInfo) ;
					FreeProcInstance(lpfnMBInfoProc ) ;
					}
			  break ;
			case ID_COPYBMP:                     
				if(isFile) {
	               	hdc = GetDC (hwnd) ;
	               	hdcMem = CreateCompatibleDC (hdc) ;
	               	size = GBDIM( pMBInfo) ;
	               	hBitmap= CreateCompatibleBitmap (hdc, size.x, size.y) ;
	               	if (hBitmap) {
	                    SelectObject (hdcMem, hBitmap) ;                   
	                    StretchBlt(hdcMem, 0, 0, size.x, size.y, hdc, 0, 0, size.x, size.y, SRCCOPY) ;
	                    OpenClipboard (hwnd) ;
	                    EmptyClipboard () ;
	                    SetClipboardData (CF_BITMAP, hBitmap) ;
	                    CloseClipboard () ; }
	               	else MessageBeep (0xFFFFFFFF) ;
	               	DeleteDC (hdcMem) ;
	               	ReleaseDC (hwnd, hdc) ;
	               	}
			  break ;				               
			case ID_CONVBMP:
				if(isFile) {
		            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
					pArrInfo=MBToArray(pMBInfo) ;   
					pArrInfo=NormArray(pArrInfo) ;
					SaveArray(pArrInfo) ;
					UnloadArray(pArrInfo) ;
					SetCursor(hCur) ;
					}
			  break ;
			case ID_BATCHBMP:
				ConvertMultiBitmap(hwnd) ;
			  break ;
			case ID_EXIT:
				SendMessage(hwnd,WM_CLOSE,0,0L) ;
			  break ;	
		}
        break ;
      case WM_CLOSE:
			if (isFile)
				UnloadBitmap(pMBInfo) ;
			opFlag = 0 ;
			isFile = FALSE ;        
			DestroyWindow(hwnd) ;
		return FALSE ;      
	  }
      return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  CatchProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{     
POINT	pt ;
HCURSOR hCur ;
char	buf[36] ;
HWND	hwndParent ;          
static HWND		hwndCur ;
static PIMAGE	pim ;       
static PTRSET	pSet ;
static int 		count ;           
static HMENU 	hMenu ;
static RECT		rc={0,0,0,0} ;
static FARPROC	lpfnCatchProc, lpfnTImageProc ;

     switch (message)
	  {
	  case WM_CREATE:                                       
			count=1 ;
			pSet=(PTRSET)(((CREATESTRUCT *)lParam)->lpCreateParams) ;
			// menu
			hMenu=GetMenu(hwnd) ;
			if (pSet->images==1) {
				if (!pSet->isGoal) 
					ModifyMenu(hMenu, ID_NEXTIMG,
						MF_BYCOMMAND | MF_STRING, ID_CALCFROMIMG, "&Calcolo") ;
				else
					ModifyMenu(hMenu, ID_NEXTIMG,
						MF_BYCOMMAND | MF_STRING, ID_EXIT, "&Chiudi") ;
				DrawMenuBar(hwnd) ; 
				}
			// titolo	    
			MakeCatchTitle(pSet,buf,count) ;
			SetWindowText(hwnd,buf) ;
			// immagine
			pim=pSet->pFirstImage ;
            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
			ImageTrasform(pim) ;
       		SetCursor(hCur) ;
    		// finestra cursore
    		hwndCur = CreateWindow( szCursorName, NULL,     
    			WS_POPUP | WS_SYSMENU | WS_CAPTION,     
    			100, 100, 140, 180,          
    			hwnd, NULL, hInst, 0) ;		        
    		ShowWindow(hwndCur,SW_SHOW) ;
		return 0 ;                                          
	  case WM_LBUTTONDOWN:
			// 1° upper-left 
			Touch=1 ;            
			rc.left=LOWORD(lParam) ;			
			rc.top=HIWORD(lParam) ;
		  return 0 ;
	  case WM_RBUTTONDOWN: 
			// 2° lower-right
			rc.right=LOWORD(lParam) ;			
			rc.bottom=HIWORD(lParam) ;           
			if (Touch) {
				Touch=0 ;
				CatchMorePoints(pim,&rc) ;
				InvalidateRect(hwnd,NULL,TRUE) ; }
		  return 0 ;
	  case WM_MOUSEMOVE:
	  		pt=MAKEPOINT(lParam) ;   
		  	if(Touch==1) {
		  		pt.x=pt.x-rc.left ;
		  		pt.y=-pt.y+rc.top ;
		  		}
	  		else {
		  		pt.x=pt.x-(int)(pim->pai->arWidth/2) ;
		  		pt.y=(int)(pim->pai->arHeight/2)-pt.y ;
		  		}
			SendMessage(hwndCur, WM_COMMAND,
					ID_UPDATE, MAKELPARAM(pt.x,pt.y)) ;			
	  	  return 0 ;
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_PRECIMG:
				count-- ;
				Touch=-1 ;
				// menu
				if (count==1) {
					DisItem(hMenu,ID_PRECIMG) ;
					DrawMenuBar(hwnd) ; }
				if (count<pSet->images) {
					ModifyMenu(hMenu, ID_EXIT, MF_BYCOMMAND | MF_STRING, ID_NEXTIMG, "&>>") ;
					ModifyMenu(hMenu, ID_CALCFROMIMG, MF_BYCOMMAND | MF_STRING, ID_NEXTIMG, "&>>") ;
					DrawMenuBar(hwnd) ; }
				// title
				MakeCatchTitle(pSet,buf,count) ;
				SetWindowText(hwnd,buf) ;
				// immagine
				pim=GetImagePointer(pSet,count) ;
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ;	
			case ID_INFOIMG:
				lpfnCatchProc=MakeProcInstance((FARPROC)CatchInfoProc, hInst) ;
				DialogBoxParam(hInst, "CATCHBOX", hwnd, (DLGPROC)lpfnCatchProc, (LPARAM)pim) ;
				FreeProcInstance(lpfnCatchProc ) ; 
			  break ;	
			case ID_CATCHMODE:          
				lpfnTImageProc=MakeProcInstance((FARPROC)TImageProc, hInst) ;
				DialogBoxParam(hInst, "CATCHANGLEBOX", hwnd,
					(DLGPROC)lpfnTImageProc,(LPARAM)pim) ;
				FreeProcInstance(lpfnTImageProc ) ;
			  break ;
			case ID_NEXTIMG:            
				count++ ;               
				Touch=-1 ;
				// menu 
				if (count>1) {
					EnItem(hMenu,ID_PRECIMG) ;
					DrawMenuBar(hwnd) ; }
				if (count==pSet->images) {
					DisItem(hMenu,ID_NEXTIMG) ;
					DrawMenuBar(hwnd) ; }
				// title
				MakeCatchTitle(pSet,buf,count) ;
				SetWindowText(hwnd,buf) ;
				// immagine
				pim=GetImagePointer(pSet,count) ;
	            // elaborazione
	            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
				ImageTrasform(pim) ;
				SetCursor(hCur) ;
	       		// ultima operazione
				if (count==pSet->images) {
					if (!pSet->isGoal) 
						ModifyMenu(hMenu, ID_NEXTIMG,
							MF_BYCOMMAND | MF_STRING, ID_CALCFROMIMG, "&Calcolo") ;
					else
						ModifyMenu(hMenu, ID_NEXTIMG,
							MF_BYCOMMAND | MF_STRING, ID_EXIT, "&Chiudi") ;
					DrawMenuBar(hwnd) ; 
					}
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ;	
			case ID_CALCFROMIMG:
				hwndParent=GetParent(hwnd) ;
				SendMessage(hwnd,WM_CLOSE,0,0L) ;
				SendMessage(hwndParent,WM_COMMAND,ID_PARAMBP,0L) ;
			  break ;	
			case ID_EXIT:
				SendMessage(hwnd,WM_CLOSE,0,0L) ;
			  break ;	
		}
      break ;
	  case WM_PAINT:      
			PaintDirectBetter(hwnd,pim) ;
	    break ; ;                         
    case WM_CLOSE:
		opFlag = 0 ;
		DestroyWindow(hwnd) ;
      return FALSE ;
	}
    return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  CalibProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{     
LPSTR	lpbBuf ;
POINT	pt ;
static POINT 	points[3] ;
static BOOL		isFile ;
static PTRSET	pSet ;
static HWND		hwndCur ;
static PMBINFO	pmbi ;                       
static PARRINFO	pai ;                       
static int 		count ;           
static FARPROC	lpfnSetMetricProc ;
static char   strings[4][64]= {
				"Dopo il caricamento dell'immagine, con il tasto sinistro,\n",
				"inserire, in sequenza, la posizione del baricentro,\n",
				"l'estremo del segmento di riferimento lungo l'asse X e\n",
				"l'estremo del segmento di riferimento lungo l'asse Y.\n" } ;

     switch (message)
	  {
	  case WM_CREATE:                                       
	  		/* Puntatore al patset */
			pSet=(PTRSET)(((CREATESTRUCT *)lParam)->lpCreateParams) ;
			/* Flags */
			isFile=FALSE ;
			count=-1 ;
			Touch= 0 ;                 
		return 0 ;                                          
	  case WM_PAINT:                                    
	  		if(isFile) {
				pmbi=ArrayToMB(pai) ;			
				PaintDirect(hwnd, pmbi, TRUE) ;
				UnloadBitmap(pmbi) ; }
	    	break ;
	  case WM_LBUTTONDOWN:
			count++ ;
			points[count].x=LOWORD(lParam) ;			
			points[count].y=HIWORD(lParam) ;
	  		if(isFile) {
		  		points[count].x=points[count].x-(int)(pai->arWidth/2) ;
		  		points[count].y=(int)(pai->arHeight/2)-points[count].y ; }
			if (count==2) {
				count=-1 ;
				lpbBuf=(LPSTR)GAP(256) ;
				wsprintf(lpbBuf,
					"Centro=\t ( %d, %d)\nAsse X=\t ( %d, %d)\nAsse Y=\t ( %d, %d)",
					points[0].x,points[0].y,
					points[1].x,points[1].y,
					points[2].x,points[2].y) ;
				MessageBox(hwnd, lpbBuf, "Punti di riferimento", MB_OK | MB_ICONINFORMATION ) ;
				GFP(lpbBuf) ;                                        
				MetricConversion(pSet,points) ;
				}				
		  return 0 ;
	  case WM_MOUSEMOVE:
	  		pt=MAKEPOINT(lParam) ;   
	  		if(isFile) {
		  		pt.x=pt.x-(int)(pai->arWidth/2) ;
		  		pt.y=(int)(pai->arHeight/2)-pt.y ;
				SendMessage(hwndCur, WM_COMMAND,
						ID_UPDATE, MAKELPARAM(pt.x,pt.y)) ;			
				}
	  	  return 0 ;
	  case WM_COMMAND:
		switch (wParam)
			{
				case ID_LOADARR:      
					if (isFile) {
						UnloadArray(pai) ;
						DestroyWindow(hwndCur) ;
						isFile=FALSE ; 
						}
					if(NULL!=(pai=OpenArray(hwnd))) {
						isFile=TRUE ;               
						/* Finestra puntatore */
			    		hwndCur = CreateWindow( szCursorName, NULL,     
			    			WS_POPUP | WS_SYSMENU | WS_CAPTION,     
			    			100, 100, 140, 180,          
			    			hwnd, NULL, hInst, 0) ;		        
			    		ShowWindow(hwndCur,SW_SHOW) ;
						InvalidateRect(hwnd,NULL,TRUE) ;
						}
				  break ;
				case ID_SETMETRIC:
					lpfnSetMetricProc=MakeProcInstance((FARPROC)SetMetricProc, hInst) ;
					DialogBoxParam(hInst, "SETMETRICBOX", hwnd, (DLGPROC)lpfnSetMetricProc, (LPARAM)pSet) ;
					FreeProcInstance(lpfnSetMetricProc ) ; 
				  break ;	
				case ID_HELP:
					lpbBuf=(LPSTR)GAP(256) ;
					wsprintf(lpbBuf,"%s%s%s%s",strings[0],strings[1],strings[2],strings[3]) ;
					MessageBox(hwnd, lpbBuf, "Istruzioni", MB_OK | MB_ICONINFORMATION ) ;
					GFP(lpbBuf) ;
				  break ;
				case ID_EXIT:
					if (isFile) 
						UnloadArray(pai) ;
					SendMessage(hwnd,WM_CLOSE,0,0L) ;
				  break ;	
		}
      break ;
    case WM_CLOSE:
		DestroyWindow(hwnd) ;
      return FALSE ;
	}
    return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  CursorProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{     
HDC 	hdc ;
int		len ;
char 	buf[10] ;
RECT	wr, cr ;
PAINTSTRUCT	 ps ; 
static POINT pt ;               
static LOGFONT	lf ;
    
    switch (message) {   
      case WM_CREATE:
			GetWindowRect(hwnd,&wr) ;
			GetClientRect(hwnd,&cr) ;
			GetObject(GetStockObject(SYSTEM_FONT), sizeof(LOGFONT), &lf) ;
			MoveWindow(hwnd,wr.left,wr.top,
				10*lf.lfWidth,wr.bottom-wr.top-(cr.bottom-cr.top)+6*lf.lfHeight/5,TRUE) ; 
      	return 0 ;
	  case WM_PAINT:                      
	  		if(Touch==1)
				len=wsprintf(buf,"%3d<%3d°",modulus(pt.x,pt.y),argument(pt.x,pt.y)) ;
	  		else
	  			len=wsprintf(buf,"%3d;%3d",pt.x,pt.y) ;
			hdc=BeginPaint(hwnd,&ps) ;
			TextOut(hdc,0,lf.lfHeight/10,buf,len) ;
			EndPaint(hwnd,&ps) ;
	    return 0 ;                         
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_UPDATE:  
				pt.x=LOWORD(lParam) ;
				pt.y=HIWORD(lParam) ;
				InvalidateRect(hwnd,NULL,TRUE) ;
			  break ;	
		}
        break ;
	  case WM_CLOSE:
			DestroyWindow(hwnd) ;
	    return FALSE ;
	  }
    return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  CalcProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{     
static PTRSET	pSet ;
static FARPROC  lpfnRTParamProc ;

    switch (message) {
	  case WM_CREATE:                   
			pSet=(PTRSET)(((CREATESTRUCT *)lParam)->lpCreateParams) ;
			SendMessage(hwnd, WM_COMMAND, ID_STARTSTOP, 0L) ;
		return 0 ;                                          
	  case WM_PAINT:
	  		if (pSet->record!=NULL)
	  			PaintCalc(hwnd,pSet) ;
	    break ;                         
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_STARTSTOP:
				if(!IsBackProp) 
					IsBackProp=BackPropInit(hwnd,pSet) ; 
			  break ;
			case ID_CALCPAUSE:
				if(IsBackProp) 
					IsEscKey=TRUE ;					
			  break ;	
			case ID_RTPARAM:
				lpfnRTParamProc=MakeProcInstance((FARPROC)RTParamProc, hInst) ;
				DialogBoxParam(hInst, "BACKCALCBOX", hwnd,
					(DLGPROC)lpfnRTParamProc,(LPARAM)pSet) ;
				FreeProcInstance(lpfnRTParamProc ) ;
			  break ;	
			case ID_EXIT:                               
				SendMessage(hwnd, WM_CLOSE, 0, 0L) ;
			  break ;	
		}
        break ;
	  case WM_CLOSE:
			if(!IsBackProp) {
				opFlag = 0 ; 
				GlobalFreePtr(pSet->record) ;      
				pSet->record=NULL ;
				DestroyWindow(hwnd) ; }
	    return FALSE ;
	  }
    return DefWindowProc (hwnd, message, wParam, lParam) ;
}

long PASCAL  ReckProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{     
int	   item ;       
HCURSOR hCur ;
HWND	hwndCalib ;
static double  *output ;      
static PMBINFO	pmbi ;
	   PIMAGE 	pOldImage ;        
static IMAGE	NewImage ;
static PTRSET	pSet ;      
static PARRINFO pArrOrg ;
static FARPROC  lpfnGetMetricProc ;
static COMPINFO cInfo ;

    switch (message) {
	  case WM_CREATE:                                       
	  		pmbi=NULL ;
	  		NewImage.pai=NULL ;
			pSet=(PTRSET)(((CREATESTRUCT *)lParam)->lpCreateParams) ;
			output=(double *)GAP(pSet->images*sizeof(double)) ;
		return 0 ;                                          
	  case WM_PAINT:                 
	  		if((pmbi!=NULL)&&(NewImage.pai!=NULL))
				PaintReckBox(hwnd, pmbi, &NewImage, &cInfo, pSet->images, output) ;
			else
				PaintEmptyBoxes(hwnd) ;
	    break ; ;                         
	  case WM_COMMAND:
		switch (wParam)
			{
			case ID_CALIBPROC:
	    		hwndCalib=CreateWindow( szCalibName, "Calibrazione",     
	    			WS_POPUP | WS_OVERLAPPEDWINDOW ,     
	    			25, 25, 325, 325,          
	    			hwnd, NULL, hInst,  (void *)pSet) ;		        
	    		ShowWindow(hwndCalib,SW_SHOW) ;
			  break ;
			case ID_LOADARR:
				pArrOrg=OpenArray(hwnd) ;
				if(pArrOrg!=NULL) {      
					// image purging
					if(NewImage.pai!=NULL)
						UnloadArray(NewImage.pai) ;
					NewImage.isGeom=FALSE ;
					NewImage.isCalc=FALSE ;
					NewImage.isCatch=FALSE ;
					// clessidra
		            hCur=SetCursor(LoadCursor(NULL,IDC_WAIT)) ;
		            // titolo
		            SetChildTitle(hwnd, pArrOrg->arFileName, "ReckBox\0") ;
		            // copia
					NewImage.pai=AllocArray(pArrOrg) ;
					CopyArray(NewImage.pai,pArrOrg) ;
					// momenti e trasformazione
					ImageTrasform(&NewImage) ;
					// item 
					item=Classify(pSet, NewImage.phi, output) ;
					pOldImage=GetImagePointer(pSet, item) ;
	       			// scala
	       			PrepComp(&NewImage, pOldImage, &cInfo) ;
					ZoomArray(NewImage.pai, cInfo.ratio, 0, 0, 0, cInfo.mirror) ;
					// confronta
					pmbi=ArrayROP(NewImage.pai, pOldImage->pai) ;       
					cInfo.density=BitmapDensity(pmbi) ;              
					// immagine originale
					CopyArray(NewImage.pai,pArrOrg) ;
					// punti di presa
					TransCatchPoints(&NewImage, pOldImage, cInfo.mirror) ;
					// punti di presa
					PixelToMetric(pSet, &NewImage) ;
					// fine
					UnloadArray(pArrOrg) ;
					SetCursor(hCur) ;
					MessageBeep(0xFFFFFFFF) ;
					InvalidateRect(hwnd,NULL,TRUE) ;
					}
			  break ;	
			case ID_SCAN:
              	MessageBox(hwnd,"Telecamera non collegata!",NULL,MB_STOP) ;
			  break ;	
			case ID_GETMETRIC:
				if(NewImage.pai!=NULL) {
					lpfnGetMetricProc=MakeProcInstance((FARPROC)GetMetricProc, hInst) ;
					DialogBoxParam(hInst, "GETMETRICBOX", hwnd,
						(DLGPROC)lpfnGetMetricProc, (LPARAM)&NewImage) ;
					FreeProcInstance(lpfnGetMetricProc ) ; 
					}
				break ;
			case ID_EXIT:
				GFP(output) ;
				if (NewImage.pai) UnloadArray(NewImage.pai) ;
				if (pmbi) UnloadBitmap(pmbi) ;
				SendMessage(hwnd, WM_CLOSE, 0, 0L) ;
			  break ;	
		}
        break ;
	  case WM_CLOSE:
			DestroyWindow(hwnd) ;
	    return FALSE ;
	  }
    return DefWindowProc (hwnd, message, wParam, lParam) ;
}
