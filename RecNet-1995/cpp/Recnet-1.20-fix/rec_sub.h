/*****************/
/*   rec_sub.h   */
/*  header  per  */
/*  rec_sub.cpp  */
/*****************/

// MACRO
#define GetIniPath(p) AppTaskPath((p),"ini")
#define GetLogPath(p) AppTaskPath((p),"log")

// USER
void  	SetChildTitle(HWND hwnd,LPSTR szPath,LPSTR szType) ;
LPSTR 	MakeCatchTitle(PTRSET pSet, LPSTR buf, int i) ;
LPSTR 	MakeMainTitle(HGLOBAL hgSet, LPSTR szTitle, LPSTR szBuf) ;

// COMMDLG
PARRINFO OpenArray(HWND) ;
PARRINFO OpenARX(HWND) ;
PMBINFO  OpenBitmap(HWND) ;

// PATTERN SET
void 	FreeWBMatrix(HGLOBAL) ;
int 	SaveSet(PTRSET pSet) ;
int 	SaveAs_Array(HWND,PARRINFO) ;
int 	SavePatternSet(HWND hwnd ,HGLOBAL hSet) ;
HGLOBAL AllocPatSet() ;
HGLOBAL LoadPatternSet(HWND hwnd) ;
HGLOBAL LoadSet(HWND hwnd, LPSTR patName) ;

// METAFILE
int 	SaveErrorWMF(HWND hwnd, PTRSET pSet) ;
void 	CopyErrorWMF(HWND hwnd, PTRSET pSet) ;

// BATCH
BOOL 	ConvertMultiArray(HWND) ;
BOOL 	ConvertMultiBitmap(HWND) ;

// BATCH-COMMDLG
BOOL 	LBAddMSel(HWND hDialog, int ID) ;
void 	FreeMultiSelVect(char far **ppVect, int num) ;
char far **LBRetMSelVect(HWND hDialog, int ID, int *num) ;

// BASIC
int 	MakeImageChain(HGLOBAL,ARRLIST *,int) ;
void 	FreeImageChain(PIMAGE pim) ;
void	FreePatternSet(HGLOBAL hSet) ;

// INI READ-WRITE
int 	GetDefParam(BPPARAM *bpp) ;
int 	GetDefStruct(BPPARAM *bpp) ;
int 	DefaultParameters(PTRSET pSet);
int 	ReadDefaultEffector(int *num, float *angle) ;
void 	WriteDefaultEffector(PTRSET pSet) ;
UINT	ThresholdValue() ;

// VARIE                     
BOOL 	MakeNewIniFile(HWND hwnd) ;
int 	AppTaskPath(LPSTR path, LPSTR ext) ;
PIMAGE 	GetImagePointer(PTRSET, int) ;
void 	SetRegistry(HINSTANCE) ;
