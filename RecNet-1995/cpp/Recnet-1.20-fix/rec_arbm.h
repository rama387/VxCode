/***********************/
/*     rec_arbm.h      */
/* header per funzioni */
/*   array e bitmap    */
/***********************/

PMBINFO LoadBitmap(LPSTR) ;
int UnloadBitmap(PMBINFO) ;
int SaveBitmap(PMBINFO) ;

PARRINFO LoadArray(LPSTR) ;  
BOOL UnloadArray(PARRINFO) ;
int SaveArray(PARRINFO) ; 

int SaveARX(HWND hwnd, PARRINFO pAI) ;
PARRINFO LoadARX(LPSTR arxName, PIMAGE pim) ;

PMBINFO ArrayToMB(PARRINFO) ;     
PARRINFO MBToArray(PMBINFO) ;

PARRINFO AllocArray(PARRINFO) ;
PARRINFO NormArray(PARRINFO) ;
PARRINFO CopyArray(PARRINFO, PARRINFO) ;
PARRINFO ModifyArray(PARRINFO,PARREDIT) ;

void * GPBITS(PMBINFO) ;
POINT GBDIM(PMBINFO) ;

PMBINFO ArrayROP(PARRINFO, PARRINFO) ;