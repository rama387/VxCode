/* rec_defs.h */     

#define STRICT
#include <windows.h>
#include <windowsx.h>

// costanti
#define ARRAYSIDE   256		// NON MODIFICARE! 
#define ARRAYMAXDIM 65536	// NON MODIFICARE: PUNTATORE unsigned int!
#define LONGSIDE	1024
#define LONGMAXDIM	1048576

#define AG			10		// NON MODIFICARE: STRUTTURA DEL FILE!
#define CP			AG+1	// NON MODIFICARE: STRUTTURA DEL FILE!
#define PATHMAX 	256     // NON MODIFICARE: SOSTITUISCE _MAX_PATH e MAX_PATH!
#define HSIDE		(ARRAYSIDE/2)-1		// CENTRO LATO
#define MAXARR 		24					// NUMERO DI IMMAGINI
#define TABLEMAX 	127					// 
#define MB_STOP MB_OK | MB_ICONSTOP		// STILE ERRORBOX
#define PATSETSIZEINFO 3*sizeof(int)+sizeof(BPPARAM)+sizeof(CSTAT)+2*sizeof(BOOL)
#define ARXTYPE     "RY"			// intero senza segno che identifica l'array esteso
#define PSTTYPE     "VA"			// intero senza segno che identifica il pattern set                                                         
#define DEFPSNAME	"NEWSET.PST"	// nome di default per un nuovo pattern set

// tipi
#define PHBYTE BYTE _huge *
#define LPHBYTE LPBYTE _huge *
#define ULONG unsigned long       
#define PHDOUBLE double _huge *

// macro
	// point
	#define MAKEPOINT(l) (*((POINT *)&(l)))
	// bitmap
	#define LpDibs(ptr) ((ptr)->lpDibs)
	#define LpColors(ptr) (((ptr)->lpDibs)+sizeof(BITMAPINFOHEADER))
	#define LpBits(ptr,c) (((ptr)->lpDibs)+sizeof(BITMAPINFOHEADER)+((c)*sizeof(RGBQUAD)))
	// menu
	#define EnItem(hm,id) EnableMenuItem((hm),(id),MF_BYCOMMAND | MF_ENABLED) 
	#define DisItem(hm,id) EnableMenuItem((hm),(id),MF_BYCOMMAND | MF_GRAYED) 
	// memory
	#define GAP(size) GlobalAllocPtr(GHND,(size))
	#define GFP(ptr)  GlobalFreePtr((ptr))  
	// debug
	#define ErrorBox(str) MessageBox(NULL,(str),NULL,MB_STOP) 

// MyBitmapInfo 
typedef struct tagMBInfo {		
	char		    mbFileName[PATHMAX]  ;	
    PHBYTE          lpDibs ;    
} MBINFO;
typedef MBINFO * PMBINFO;

typedef struct tagArrInfo {
	char		     arFileName[PATHMAX] ;
	BYTE _huge *     arPointer ;
	long             arWidth;
    long             arHeight;
} ARRINFO;
typedef ARRINFO * PARRINFO;

typedef struct tagArrEdit {
	WPARAM 	wOp ;
	int		grayThr ;
	float	zoom ;
	float	angle ;
	float	xOff ;
	float	yOff ;
} ARREDIT ; 
typedef ARREDIT * PARREDIT;

typedef struct tagArrList{
	int		   num ;
	char  **names ;
} ARRLIST ;

typedef struct tagRealWind {
	double N;
	double W;
	double S;
	double E;
} REALWIND ;

typedef struct tagRealRect {
	double up;
	double left;
	double down;
	double right;
} REALRECT ;
typedef REALRECT * PRRECT;

typedef struct tagLongRect {
	long 	left;
	long 	top;
	long	right;
	long 	bottom;
} LONGRECT ;

typedef struct tagRealPoint {
	double x;
	double y;
} REALPOINT ;
typedef REALPOINT * PRPOINT;              

typedef struct tagRealTrasform {
	double 	xOff ;
	double 	yOff ;
	double 	alfa ;
	double 	zoom ;
} TRASFORM ;

typedef struct tagCompInfo {
	double 	dens1 ;			// densità dell'immagine 1
	double 	dens2 ;			// densità dell'immagine 1
	double 	area1 ;			// area dell'immagine 1
	double 	area2 ;			// area dell'immagine 1
	double 	ratio ;			// rapporto di ridimensionamento
	BOOL	mirror ;		// flag sulla specularità
	double	density ;		// densità del confronto
} COMPINFO ;

typedef struct tagMatrix {
	long nr ;
	long nc ;
	double _huge * mat ;
} MATRIX ;
typedef MATRIX * PMATRIX ;

typedef struct tagRealInfo{
	double	  gamma ;
	REALPOINT baric ;
	REALPOINT rcp[CP] ;
} REALINFO ;

typedef struct tagImage {
	double 		phi[7] ;	// momenti
	double		density ;	// area imm/area tot.
	REALPOINT   g ;			// baricentro
	double 		teta ;		// asse
	REALWIND	rose ;		// rettangolo d'ingombro
	BOOL		catchdir ;	// 0: presa interna, 1: presa esterna
	int			cpnum ;		// numero dei punti di presa
	float		cpangle[AG] ;	// offset angolari
	POINT		cp[CP] ;		// punti di presa rispetto al baricentro
	float		cpdir[CP] ; 	// direzezione della presa
	BOOL		isCalc ;	// TRUE -> il calcolo è stato effettuato 
	BOOL		isCatch ;	// TRUE -> sono assegnati i punti di presa 
	PARRINFO	pai ;		// puntatore ad arrayinfo
	BOOL		isGeom ;	// TRUE -> l'array è trasformato
	REALINFO	rInfo ;		// informazioni metriche
 tagImage  * lpNext ;	// puntatore al prossimo
} IMAGE ;
typedef IMAGE * PIMAGE ;                        

// Questa struttura ricopia 
// la precedente fino al nome dell'array. 
typedef struct tagImageInfo {
	double 		phi[7] ;                         
	double		density ;
	REALPOINT   g ;
	double 		teta ;
	REALWIND	rose ;
	BOOL		catchdir ;
	int			cpnum ;
	float		cpangle[AG] ;
	POINT		cp[CP] ;
	float		cpdir[CP] ;
	BOOL		isCalc ;
	BOOL		isCatch ;
	char		arrpath[PATHMAX] ;
} IMAGEINFO ;

typedef struct tagNewImageHeader {
	UINT		niType ;			// tipo: deve essere "RY"
	DWORD		niSizeHeader ;		// dimensione della struttura
	DWORD		niSizeCompress ;	// dimensione dell'array compresso
	DWORD		niSizeUnCompress ;	// dimensione del file originale
	double		niPhi[7] ;			// invarianti di Hu
	double		niTeta ;			// angolo originale
	REALWIND	niRose ;			// rettangolo d'ingombro
	REALPOINT	niGravity ;			// baricentro originale
} NEWIMAGEHEADER ;

typedef struct tagBackPropParam {
	int		input_nodes ;		// neuroni del 1° strato
	int		layers ;			// strati                                   
    int     hidden_nodes ;      // numero dei neuroni dello strato nascosto
    int     lay1 ;              // struttura del 1° strato: 0 lineare, 1 sigmoide
    int     lay2 ;              // struttura del 2° strato
    int     lay3 ;              // struttura del 3° strato
	float	err_goal ;			// errore massimo obiettivo
	float	learn_rate ;		// tasso d'apprendimento
	float	lr_inc ;			// incremento del t.d'a.
	float	lr_dec ;			// decremento del t.d'a.
	float	momentum ;			// momento
	float	err_ratio ;			// correttivo dell'errore
	UINT	disp_freq ;			// freq. di visualizzazione (in epoche)
	ULONG	max_epoch ;			// massimo numero di epoche
	ULONG	save_freq ;			// freq. di salvataggio (in epoche)
	BOOL	ask_double ;		// se TRUE richiede conferma
								// 		del raddoppio di max_epoch
} BPPARAM ;						// parametri della back propagation

typedef	struct tagCalcStat {
		ULONG	disp_trained ;	// epochs/disp_freq
		float	mini_sserr ;	//	minimo dell'SSE
		float	reached_sserr ;	//	SSE istantaneo
		float	reached_mmerr ;	//	MME	istantaneo
} CSTAT ;						// statistiche del calcolo

typedef struct tagInfoMetric {
		float	xorg ;
		float	yorg ;
		float	angle ;
		float	xscale ;
		float	yscale ;
} IMETRIC ;

/* intestazione del file */
typedef struct tagPatternSetHeader {
	int 	images ;			// numero delle immagini                    
	BPPARAM bparm ;             // parametri della bkpr
	int		tknum ;				// numero dei punti di presa
	float	tkangle[AG] ;		// delta angoli fra le direz. di presa
	CSTAT	cstat ;				// statistiche del calc
	BOOL	isGoal ;			// flag sull'obiettivo raggiunto 
	BOOL	isWBMatrix ;		// flag sulla presenza delle matrici dei pesi e bias 
	IMETRIC infometric ;		// trasformazioni metriche
} PATSETHDR ;
	
/* memory version di PatternSetHeader */
typedef struct tagPatternSet {
	int 	images ;		
	BPPARAM bparm ;               	
	int		tknum ;
	float	tkangle[AG] ;
	CSTAT	cstat ;     
	BOOL	isGoal ;		
	BOOL	isWBMatrix ;		
	IMETRIC infometric ;		
	PIMAGE  pFirstImage ;		// puntatore alla prima immagine
	PMATRIX pm[6] ;				// puntatori alle matrici dei pesi
	ULONG	start_disp ;		// visualizzazioni dall'inizializzazione
    float  *record ;            // puntatore al record dell'errore
	char	psFileName[PATHMAX] ;
	BOOL	isModif ;			// flag sulla modifica
} PATSET ;
typedef PATSET * PTRSET ;     


	
