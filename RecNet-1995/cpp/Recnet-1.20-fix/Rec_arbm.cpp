/**********************/
/*   rec_arbm.cpp     */
/* header: rec_arbm.h */
/*     funzioni       */
/* per array e bitmap */
/**********************/

#include "rec_defs.h"

#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "resource.h"  
#include "rec_math.h"

/*	Alloca un array della stessa
	dimensione dell'argomento	*/
PARRINFO AllocArray(PARRINFO pArrInfo)
{
PARRINFO pNewAI ;

	pNewAI=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)) ;
	if (!pNewAI) return NULL ;

	_fmemcpy(&pNewAI->arWidth,&pArrInfo->arWidth,2*sizeof(LONG)) ;
	
	pNewAI->arPointer=(PHBYTE)GlobalAllocPtr(GHND,pArrInfo->arWidth*pArrInfo->arHeight) ;
	if (!pNewAI->arPointer) {
		GlobalFreePtr(pNewAI) ;
		return NULL ; }
	
	return pNewAI ;
} ;                

/*	Copia array su array simile	*/
PARRINFO CopyArray(PARRINFO pNewAI, PARRINFO pArrInfo)
{
	if ((pNewAI->arWidth!=pArrInfo->arWidth)||(pNewAI->arHeight!=pArrInfo->arHeight))
		return NULL ;

	_fmemcpy(pNewAI,pArrInfo,PATHMAX) ;
	hmemcpy(pNewAI->arPointer,pArrInfo->arPointer,pArrInfo->arWidth*pArrInfo->arHeight) ;
	
	return pNewAI ;
} ;                

/*	Alloca la memoria necessaria 
	e carica il bitmap			*/
PMBINFO LoadBitmap(LPSTR szInFile)
{
HFILE				hInput;    
BITMAPFILEHEADER 	bmfh ;   
BITMAPINFOHEADER    bmih ;
PMBINFO             pMBI ;
int					c = 0 ;

		if((hInput=_lopen(szInFile,OF_READ))==HFILE_ERROR)
				return NULL ;

		// lettura del file header
		if((_lread(hInput, &bmfh, sizeof(bmfh)))==HFILE_ERROR) {
				_lclose(hInput) ;
				return NULL ; }

        /* legge la dimensione di bmih sul file */
        _lread(hInput,&bmih.biSize,sizeof(DWORD)) ;
        /* si riposiziona alla fine di bmfh */
        _llseek(hInput,sizeof(bmfh),0) ;
        /* copia in bmih statica la porzione sul file */
        _lread(hInput,&bmih,__min((int)bmih.biSize,sizeof(BITMAPINFOHEADER))) ;
        /* avanza o torna indietro */
        _llseek(hInput,bmih.biSize-sizeof(BITMAPINFOHEADER),1) ;
        
        bmih.biSize=sizeof(BITMAPINFOHEADER) ;
        bmih.biClrUsed=(bmfh.bfOffBits-sizeof(BITMAPFILEHEADER)-bmih.biSize)/sizeof(RGBQUAD) ;
        
        pMBI=(PMBINFO)GlobalAllocPtr(GHND,sizeof(MBINFO)) ;
        if (!pMBI) return NULL ;
        
        if (bmih.biBitCount!=24) c = (int)pow(2,bmih.biBitCount) ;

   		pMBI->lpDibs=(PHBYTE)GlobalAllocPtr(GHND,sizeof(BITMAPINFOHEADER)+
     			bmih.biClrUsed*sizeof(RGBQUAD)+bmfh.bfSize-bmfh.bfOffBits) ;
   		_fmemcpy(LpDibs(pMBI),&bmih,sizeof(BITMAPINFOHEADER)) ;
		_hread(hInput,LpDibs(pMBI)+sizeof(BITMAPINFOHEADER),
				bmfh.bfSize-sizeof(BITMAPFILEHEADER)-bmih.biSize) ;
				
        _fstrcpy(pMBI->mbFileName,szInFile) ; 

		_lclose(hInput) ;
        return pMBI ;
} ;                           

/*	Libera la memoria per il bitmap	*/
int UnloadBitmap(PMBINFO pMBI)
{  
	if (NULL!=GlobalFreePtr(pMBI->lpDibs))
		return 2 ;
	if (NULL!=GlobalFreePtr(pMBI))
		return 1 ;
	return 0 ;
} ;

/*	Alloca la memoria necessaria
	e carica l'array			*/
PARRINFO LoadArray(LPSTR szInFile)
{
HFILE 	 hFile ;
PARRINFO pArrInfo ;
long 	 c ;         
                     
		if(HFILE_ERROR==(hFile=_lopen(szInFile,OF_READ)))
				return NULL ;                         
				
		if((c=_llseek(hFile,0L,2))>LONGMAXDIM) return NULL ;
		_llseek(hFile,0L,0) ;
            
        if(NULL==(pArrInfo=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)))) {
				_lclose(hFile) ;
				return NULL ; }
        
		_fstrcpy(pArrInfo->arFileName,szInFile) ;
        
		// alloca un blocco da c byte
		if(NULL==(pArrInfo->arPointer=(PHBYTE)GlobalAllocPtr(GHND,c))) {
				_lclose(hFile) ;
				GlobalFreePtr(pArrInfo) ;
				return NULL ; }

		// lettura del file array
		if(-1L==_hread(hFile,pArrInfo->arPointer,c)) {
				_lclose(hFile) ;
				GlobalFreePtr(pArrInfo) ;
				return NULL ; }			

		pArrInfo->arWidth=(ULONG)floor(sqrt(c)) ;
        pArrInfo->arHeight=pArrInfo->arWidth ;

		_lclose(hFile) ;
        return pArrInfo ;
} ;

/*	Libera la memoria per l'array	*/
int UnloadArray(PARRINFO pAi)
{       
	if (NULL!=GlobalFreePtr(pAi->arPointer))
		return 2 ;
	if (NULL!=GlobalFreePtr(pAi))
		return 1 ;
	return 0 ;
} ;

/*	Conversione da array a bitmap,
	alloca la memoria necessaria	*/
PMBINFO ArrayToMB(PARRINFO pArrInfo)
{
PHBYTE				pAdr=pArrInfo->arPointer ;
PHBYTE	 			pPar  ;
BITMAPINFOHEADER 	bmih ;
RGBQUAD				quad ;
int 				c ;                                  
ldiv_t				ld ;               
BYTE 				a[]={ 0, 0, 0 } ;
long				i, size, wid ;			
PMBINFO             pMBI ;             

	pMBI=(PMBINFO)GlobalAllocPtr(GHND,sizeof(MBINFO)) ;
	if (!pMBI) return NULL ;

    c = _fstrcspn(pArrInfo->arFileName,"\0")-3 ;
    _fstrncpy(pMBI->mbFileName,pArrInfo->arFileName,c);
    _fstrcpy(pMBI->mbFileName+c,"BMP\0");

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

    size = sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD)+wid*pArrInfo->arHeight ;
    	
    pMBI->lpDibs=(PHBYTE)GlobalAllocPtr(GHND,size);
 	if(!pMBI->lpDibs) {
 		GlobalFreePtr(pMBI) ;
 		return NULL ; }

 	_fmemcpy(LpDibs(pMBI),&bmih,sizeof(BITMAPINFOHEADER)) ;        

	for (c=0;c<256;c++) {
		quad.rgbBlue  = (BYTE)c ;
		quad.rgbGreen = (BYTE)c ;
		quad.rgbRed   = (BYTE)c ;
		quad.rgbReserved  = 0 ; 
		_fmemcpy(pMBI->lpDibs+sizeof(BITMAPINFOHEADER)+c*sizeof(RGBQUAD),
					&quad,sizeof(RGBQUAD)) ;
		}
     	
 	pPar=LpBits(pMBI,256) ;
	for (i=pArrInfo->arHeight;i>0;i--) {
    	pAdr=(pArrInfo->arPointer)+(i-1)*pArrInfo->arWidth ;
		hmemcpy(pPar,pAdr,pArrInfo->arWidth) ;
		pPar+=wid ;
		}
 		
	return pMBI ;
} ;

/*	Conversione da bitmap ad array,
	alloca la memoria necessaria	*/
PARRINFO MBToArray(PMBINFO pMBI)
{
BITMAPINFOHEADER bmih ;
PARRINFO pArrInfo, pRevArr ;
PHBYTE  pBit;
PHBYTE  pLum ;
LONG 	x, y ;                               
BYTE 	triplo[3] ;
BYTE 	doppio[2] ;                 
BYTE 	unico ;
short 	z ;                 
div_t	dt ;    
RGBQUAD far* pQuad ;
ldiv_t  ldt ;


    pArrInfo=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)) ;
    if (pArrInfo==NULL) return NULL ;
	_fmemcpy(&bmih,LpDibs(pMBI),sizeof(BITMAPINFOHEADER)) ;

    pBit=LpBits(pMBI,bmih.biClrUsed) ;
    pQuad=(RGBQUAD far*)LpColors(pMBI) ;
    
    pArrInfo->arPointer=(PHBYTE)GlobalAllocPtr(GHND,(DWORD)(bmih.biHeight*bmih.biWidth)) ;
    if(pArrInfo->arPointer==NULL) {
    	GlobalFreePtr(pArrInfo) ;
    	return NULL ; }
    z = (short)(_fstrcspn(pMBI->mbFileName,"\0")-3) ;
    _fstrncpy(pArrInfo->arFileName,pMBI->mbFileName,z);
    _fstrcpy(pArrInfo->arFileName+z,"ARR\0");
	pArrInfo->arWidth  = bmih.biWidth ; 
	pArrInfo->arHeight = bmih.biHeight ;
    
    pLum=pArrInfo->arPointer ;                             
    
    	/*	switch sul numero di bit per pixel	*/
    	switch(bmih.biBitCount) {
			case 24:
                for( y=bmih.biHeight ; y>0 ; y-- ) {
                    for( x=0 ; x<bmih.biWidth ; x++ ) {
						// copia la tripletta
						hmemcpy(triplo,pBit,sizeof(triplo)) ;
						// calcola la luminosità arrotondando al più prossimo
						dt=div(triplo[0]+triplo[1]+triplo[2], 3) ;
						if(dt.rem>1) dt.quot++ ; 
						unico=(BYTE)dt.quot ;
						// registra la luminosità
						hmemcpy(pLum, &unico, 1) ;                            
						// incrementa i puntatori
						pBit=pBit+sizeof(triplo) ;
						pLum++ ;
					}                   
					
                ldt=ldiv(bmih.biWidth*24,32) ;
				if(ldt.rem!=0) pBit=pBit+(size_t)((32-ldt.rem)/8) ;
				}
			  break ;
			
			case 8:
                for( y=bmih.biHeight ; y>0 ; y-- ) {
                    for( x=0 ; x<bmih.biWidth ; x++ ) {
						// copia il pixel
						hmemcpy(&unico,pBit,sizeof(unico)) ;
						// calcola la luminosità arrotondando
                        if (bmih.biClrUsed!=0) {
							dt=div( pQuad[unico].rgbBlue+
									pQuad[unico].rgbGreen+
									pQuad[unico].rgbRed, 3) ;
							if(dt.rem>1) dt.quot++ ; 
							unico=(BYTE)dt.quot ;
							}
						// registra la luminosità
						hmemcpy(pLum, &unico, 1) ;                            
						// incrementa i puntatori
						pBit++ ;
						pLum++ ;
					}
                ldt=ldiv(bmih.biWidth*8,32) ;
				if(ldt.rem!=0) pBit=pBit+(size_t)((32-ldt.rem)/8) ;
				}
			
			  break ;
			
			case 4:
                for( y=bmih.biHeight ; y>0 ; y-- ) {
                    for( x=0 ; x<bmih.biWidth ; x++ ) {
						// copia due pixel
						hmemcpy(&unico,pBit,sizeof(unico)) ;
						doppio[0] = unico>>4 ;
						doppio[1] = unico & 0x0F ;
						for( z=0 ; z<2 ; z++ ) {
							// calcola la luminosità
								dt=div( pQuad[doppio[z]].rgbBlue+
										pQuad[doppio[z]].rgbGreen+
										pQuad[doppio[z]].rgbRed, 3) ;
								if(dt.rem>1) dt.quot++ ; 
								unico=(BYTE)dt.quot ;
							// registra la luminosità
							hmemcpy(pLum, &unico, 1) ;                            
						// incrementa il puntatore lumimosità ;
						pLum++ ;
						}
					pBit++ ;
					}
                ldt=ldiv(bmih.biWidth*4,32) ;
				if(ldt.rem!=0) pBit=pBit+(size_t)((32-ldt.rem)/8) ;
				}
			  break ;
			
			case 1:
                for( y=bmih.biHeight ; y>0 ; y-- ) {
                    for( x=0 ; x<bmih.biWidth ; x++ ) {
						// copia otto pixel
						hmemcpy(&doppio[0],pBit,sizeof(doppio[0])) ;
						for( z=7 ; z>-1 ; z-- ) {      
							doppio[1]=((doppio[0]>>z) & 0x01) ;
							// calcola la luminosità
								dt=div( pQuad[doppio[1]].rgbBlue+
										pQuad[doppio[1]].rgbGreen+
										pQuad[doppio[1]].rgbRed, 3) ;
								if(dt.rem>1) dt.quot++ ; 
								unico=(BYTE)dt.quot ;
							// registra la luminosità
							hmemcpy(pLum, &unico, 1) ;                            
						// incrementa il puntatore lumimosità ;
						pLum++ ;
						}
					pBit++ ;
					}
                ldt=ldiv(bmih.biWidth,32) ;
				if(ldt.rem!=0) pBit=pBit+(size_t)((32-ldt.rem)/8) ;
				}
			  break ; 
			}       
		// rovescia l'array	        
		pRevArr=AllocArray(pArrInfo) ;
		for(y=0;y<pArrInfo->arHeight;y++) 
				hmemcpy(pRevArr->arPointer+(long)y*pArrInfo->arWidth,
						pArrInfo->arPointer+(long)(pArrInfo->arHeight-y-1)*pArrInfo->arWidth,
						pArrInfo->arWidth) ;
		_fmemcpy(pRevArr->arFileName,pArrInfo->arFileName,PATHMAX) ;
		UnloadArray(pArrInfo) ;
		return  pRevArr ;
			
} ;
                  
/*	Salva l'array su disco	*/
int SaveArray(PARRINFO pAi)
{
HFILE 		hOutput ;
OFSTRUCT	of ;
char		buf[PATHMAX] ;

		hOutput=OpenFile(pAi->arFileName,&of,OF_EXIST) ;
		if (hOutput==HFILE_ERROR) {
			if (of.nErrCode==0x0002) {
				hOutput=_lcreat(pAi->arFileName,0) ;
				_hwrite(hOutput,(LPCSTR)pAi->arPointer,pAi->arWidth*pAi->arHeight) ;
				_lclose(hOutput) ; 
				return 1 ;            
				}
			}
		else {          
			wsprintf(buf,"%s\nFile già esistente.\n\nSostituire il file?",pAi->arFileName) ;
			if(IDYES==MessageBox(NULL,buf,"Avviso",MB_ICONEXCLAMATION | MB_YESNO)) {
				hOutput=_lcreat(pAi->arFileName,0) ;
				_hwrite(hOutput,(LPCSTR)pAi->arPointer,pAi->arWidth*pAi->arHeight) ;
				_lclose(hOutput) ; 
				return 1 ;            
				}
			}
		return 0 ;
} ;

/*	Converte l'array in array compresso	*/
int _arxop(PARRINFO pOldAi) 
{
NEWIMAGEHEADER nih ;   
BYTE 	prev, next, count;
char	z ;          
HFILE	hOutput ;
IMAGE	image ;
DWORD	i ;

	image.pai=AllocArray(pOldAi) ;
	CopyArray(image.pai,pOldAi) ;
	GravityCentre(image.pai,&(image.g)) ;
	CalculateMoments(&image) ;
	RectSurround(&image) ;
	
    z = (char)(_fstrcspn(image.pai->arFileName,"\0")-3) ;
    _fstrcpy(image.pai->arFileName+z,"ARX\0");

	hOutput=_lcreat(image.pai->arFileName,0) ;

    memcpy(&nih.niType,ARXTYPE,2) ;
	nih.niSizeHeader=(DWORD)sizeof(NEWIMAGEHEADER) ;
	_fmemcpy(&nih.niPhi, &image.phi,7*sizeof(double)) ;
	_fmemcpy(&nih.niGravity, &image.g, 2*sizeof(double)) ;
	_fmemcpy(&nih.niRose, &image.rose, sizeof(REALWIND)) ;
	nih.niTeta=image.teta ;

	nih.niSizeUnCompress=(DWORD)(image.pai->arWidth*image.pai->arHeight) ;
	nih.niSizeCompress=0 ;
	
	_lwrite(hOutput,(LPCSTR)&nih,sizeof(NEWIMAGEHEADER)) ;

	/* il contatore è bsato sullo zero:
	   cioè allo zero corrisponde uno   */
	count=0 ;
	prev=*(image.pai->arPointer) ;
	for(i=1;i<nih.niSizeUnCompress;i++)
		{
		next=image.pai->arPointer[i] ;
		if((next!=prev)||(count==255)) {
			_lwrite(hOutput,(LPCSTR)&count,1) ;
			_lwrite(hOutput,(LPCSTR)&prev,1) ;
			count=255 ; 
			nih.niSizeCompress++ ;
			}
		prev=next ;                
		count++ ;
		}
	
	_llseek(hOutput,sizeof(nih.niType)+sizeof(nih.niSizeHeader),0) ;
	_lwrite(hOutput,(LPCSTR)&nih.niSizeCompress,sizeof(nih.niSizeCompress)) ;
		
	_lclose(hOutput) ;         
	UnloadArray(image.pai) ;
	
	return 1 ;
};

/*	Salva un array standard in array compresso	*/
int SaveARX(HWND hwnd, PARRINFO pAI)
{           
HFILE		hFile ;                   
OFSTRUCT	of ;
char		z, buf[PATHMAX] ;

	    z = (char)(_fstrcspn(pAI->arFileName,"\0")-3) ;
	    _fstrncpy(buf,pAI->arFileName,z);
	    _fstrcpy(buf+z,"ARX\0");

		hFile=OpenFile(buf,&of,OF_EXIST) ;
		if (hFile==HFILE_ERROR) {
			if (of.nErrCode==0x0002) {
				_arxop(pAI) ;
				return 1 ;            
				}
			}
		else {          
			wsprintf(buf,"%s\nFile già esistente.\n\nSostituire il file?",buf) ;
			if(IDYES==MessageBox(hwnd,buf,"Avviso",MB_ICONEXCLAMATION | MB_YESNO)) {
				_arxop(pAI) ;
				return 1 ;            
				}
			}
		return 0 ;

} ;                                 

/*	Carica un array compresso	*/
PARRINFO LoadARX(LPSTR arxName, PIMAGE pim)
{
HFILE 	 hFile ;
DWORD    size, c ;
PARRINFO pArrInfo ;
BYTE	 val, num ;
UINT     type, i, j ;
NEWIMAGEHEADER nih ;
                     
		if(HFILE_ERROR==(hFile=_lopen(arxName,OF_READ)))
				return NULL ;                         
				
        _lread(hFile, &nih, sizeof(NEWIMAGEHEADER)) ;

        _fmemcpy(&type, ARXTYPE, 2) ;
        if(nih.niType!=type) {
            MessageBox(NULL, "Formato del file non riconosciuto.",
                "Avviso", MB_ICONSTOP | MB_OK) ;
            _lclose(hFile) ;
            return NULL ;
            }
        
        _fmemcpy(pim->phi,nih.niPhi,7*sizeof(double)) ;
        _fmemcpy(&pim->rose,&nih.niRose,sizeof(REALWIND)) ;
        _fmemcpy(&pim->g,&nih.niGravity, 2*sizeof(double)) ;
        pim->teta=nih.niTeta ;
        pim->isGeom=TRUE ;
        pim->isCalc=TRUE ;

        size=_llseek(hFile,0,2) ;
        if(size!=(DWORD)(sizeof(NEWIMAGEHEADER)+2*nih.niSizeCompress)) {
            MessageBox(NULL, "La dimensione del file non è corretta.",
                "Avviso", MB_ICONSTOP | MB_OK) ;
                _lclose(hFile) ;
                return NULL ;
                }
        _llseek(hFile,sizeof(NEWIMAGEHEADER),0) ;

        if(NULL==(pArrInfo=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)))) {
				_lclose(hFile) ;
				return NULL ; }
        
        _fstrcpy(pArrInfo->arFileName,arxName) ;
        
        // alloca un blocco per il file decompresso
        if(NULL==(pArrInfo->arPointer=(PHBYTE)GlobalAllocPtr(GHND,nih.niSizeUnCompress))) {
				_lclose(hFile) ;
				GlobalFreePtr(pArrInfo) ;
				return NULL ; }

        // decodifica
        c=0 ;
        for(i=0;i<nih.niSizeCompress+1;i++) {
			/* attenzione all'ordine:
						numero, valore */
            _lread(hFile,&num,1) ;
            _lread(hFile,&val,1) ;
            for( j=0; j<(UINT)(num)+1; j++) {
                if(c<nih.niSizeUnCompress) {
                    pArrInfo->arPointer[c]=val ;
                    c++ ;
                }
            }                              
        }

        pArrInfo->arWidth=(ULONG)floor(sqrt(nih.niSizeUnCompress)) ;
        pArrInfo->arHeight=pArrInfo->arWidth ;

		_lclose(hFile) ;
        return pArrInfo ;

} ;

/*	Salva un bitmap su disco	*/
DWORD _savebmp(PMBINFO pMBI) 
{
DWORD	c=0L ;
HFILE	hOutput ;
BITMAPFILEHEADER bmfh ;
BITMAPINFOHEADER bmih ;

	hOutput=_lcreat(pMBI->mbFileName,0) ;
	_fmemcpy(&bmih,LpDibs(pMBI),sizeof(BITMAPINFOHEADER)) ;
	memcpy(&bmfh.bfType,"BM",2) ;
	bmfh.bfSize		= sizeof(BITMAPFILEHEADER)+bmih.biSize 
		+bmih.biClrUsed*sizeof(RGBQUAD)+bmih.biSizeImage ;
	bmfh.bfOffBits  = sizeof(BITMAPFILEHEADER)+bmih.biSize
		+bmih.biClrUsed*sizeof(RGBQUAD); 
 	c+=_lwrite(hOutput,(LPCSTR)&bmfh,sizeof(BITMAPFILEHEADER)) ;
 	c+=_lwrite(hOutput,(LPCSTR)&bmih,(UINT)bmih.biSize) ;                          
	c+=_hwrite(hOutput,(LPCSTR)LpColors(pMBI),
		bmih.biClrUsed*sizeof(RGBQUAD)+bmih.biSizeImage) ;
	_lclose(hOutput) ;
	return c ;
}

/*	salva e controlla l'esistenza del bitmap	*/	
int SaveBitmap(PMBINFO pMBI)
{           
HFILE		hFile ;                   
OFSTRUCT	of ;
char		buf[PATHMAX] ;

		hFile=OpenFile(pMBI->mbFileName,&of,OF_EXIST) ;
		if (hFile==HFILE_ERROR) {
			if (of.nErrCode==0x0002) {
				_savebmp(pMBI) ;
				return 1 ;            
				}
			}
		else {          
			wsprintf(buf,"%s\nFile già esistente.\n\nSostituire il file?",pMBI->mbFileName) ;
			if(IDYES==MessageBox(NULL,buf,"Avviso",MB_ICONEXCLAMATION | MB_YESNO)) {
				_savebmp(pMBI) ;
				return 1 ;            
				}
			}
		return 0 ;

} ;                         

/*	Modifica l'array secondo
	le opzioni contenute in 
	parredit                	*/
PARRINFO ModifyArray(PARRINFO pArrInfo, PARREDIT pAD)
{
TRASFORM tr ;

	ToneOpArray(pArrInfo,pAD) ;
                               
    tr.alfa = (acos(-1.)*pAD->angle)/180. ;
    tr.zoom = pAD->zoom/100. ;
    tr.xOff	= pAD->xOff ;
    tr.yOff = pAD->yOff ;
	GeomOpArray(pArrInfo,&tr) ;

	return pArrInfo ;
} ;

/*	Resituisce in una struttura
	punto le dimensioni del bitmap	*/
POINT GBDIM(PMBINFO pMBI)
{ 
POINT p ;
BITMAPINFOHEADER bmih ;
	
	_fmemcpy(&bmih,LpDibs(pMBI),sizeof(BITMAPINFOHEADER)) ;
	p.x=(int)bmih.biWidth ;
	p.y=(int)bmih.biHeight ;
	
	return p ;
} ;

/*	Resituisce un puntatore ai bits	*/
void * GPBITS(PMBINFO pMBI)
{ 
BITMAPINFOHEADER bmih ;
	
	_fmemcpy(&bmih,LpDibs(pMBI),sizeof(BITMAPINFOHEADER)) ;
	return (void  *)LpBits(pMBI,bmih.biClrUsed) ;
} ;

/*	Normalizza un array:
	aggiunge righe e colonne fino
	ad ottenere un array quadrato	*/
PARRINFO NormArray(PARRINFO pAI)
{
DWORD 		i, j, wid, hei ;   
PARRINFO 	pNewAI ; 

	pNewAI=(PARRINFO)GlobalAllocPtr(GHND,sizeof(ARRINFO)) ;
	if (!pNewAI) return NULL ;

	if (pAI->arWidth%2) wid=pAI->arWidth ;
	else wid=pAI->arWidth+1 ;
	if (pAI->arHeight%2) hei=pAI->arHeight ;
	else hei=pAI->arHeight+1 ;
	if (wid!=hei) {
		wid = __max(wid,hei) ;
		hei = wid ; }
	
	pNewAI->arWidth=wid;
	pNewAI->arHeight=hei;
	_fmemcpy(pNewAI->arFileName,pAI->arFileName,PATHMAX) ;
	pNewAI->arPointer=(PHBYTE)GlobalAllocPtr(GHND,wid*hei) ;
	if (!pNewAI->arPointer) {
		GlobalFreePtr(pNewAI) ;
		return NULL ; }
		
	for(j=0;j<wid;j++)  
		for (i=0;i<hei;i++) {
			if((j<(DWORD)pAI->arWidth)&&(i<(DWORD)pAI->arHeight)) 
				pNewAI->arPointer[i*wid+j]=pAI->arPointer[i*pAI->arWidth+j] ;
			else
				pNewAI->arPointer[i*wid+j]=255 ;
			}

	GlobalFreePtr(pAI) ;	     
	     
	return pNewAI ;
} ;                

/*	Effettua un AND sui bit di due
	array restituisce un nuovo bitmap	*/
PMBINFO ArrayROP(PARRINFO pa1, PARRINFO pa2) 
{
HDC	 	hdc ;
PMBINFO	pmb1, pmb2 ;
HBITMAP hbmpNew, hbmpOld ;

	/*
	// Rimozione dell'isodimensionalità.
	if((pa1->arWidth!=pa2->arWidth)||(pa1->arHeight!=pa2->arHeight))
		return NULL ;
	*/
	pmb1=ArrayToMB(pa1) ;  
	if(pmb1==NULL)
		return NULL ;

	pmb2=ArrayToMB(pa2) ;
	if(pmb2==NULL) {
		UnloadBitmap(pmb1) ;
		return NULL ; }
	/*
	hdc=CreateDC("DIB",NULL,NULL,(LPBITMAPINFO) LpDibs(pmb1));
	!!! Verificare la Sostituzione !!!
	*/
    /*	[fix 2026-12-08]	CreateBitmapIndirect restituisce un HBITMAP, non un
    	HDC: il cast produceva un handle non valido. DC di memoria	*/
    hdc=CreateCompatibleDC(NULL) ;
    if(hdc==NULL) {
    	UnloadBitmap(pmb1) ;
    	UnloadBitmap(pmb2) ;
    	return NULL ; }
    hbmpNew=CreateDIBitmap(hdc, (LPBITMAPINFOHEADER) LpDibs(pmb1), CBM_INIT,
	   	   GPBITS(pmb1), (LPBITMAPINFO) LpDibs(pmb1), DIB_RGB_COLORS ) ;
	hbmpOld=(HBITMAP)SelectObject(hdc,hbmpNew) ;

	// ROP
	StretchDIBits(hdc,
				  0, 0, (int)pa1->arWidth, (int)pa1->arHeight,
		   		  0, 0, (int)pa2->arWidth, (int)pa2->arHeight,
  		   	   	  GPBITS(pmb2), (LPBITMAPINFO) LpDibs(pmb2), DIB_RGB_COLORS,
  		   	   	  0x990066 ) ;

	hbmpNew=(HBITMAP)SelectObject(hdc,hbmpOld) ;

	GetDIBits(hdc, hbmpNew, 0, (int)pa1->arHeight,
	   	   GPBITS(pmb1), (LPBITMAPINFO) LpDibs(pmb1), DIB_RGB_COLORS ) ;
	
    DeleteObject(hbmpNew) ;
    DeleteDC(hdc) ;
	UnloadBitmap(pmb2) ;
	
	return pmb1 ;
} ;
