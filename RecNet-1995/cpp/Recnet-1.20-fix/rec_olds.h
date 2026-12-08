/****************************************/
/*	Strutture dell'header di versioni   */
/*	meno recenti per il pattern set		*/
/****************************************/
	
#define FIRSTPSTTYPE  "VX"
#define SECONDPSTTYPE "VY"
#define THIRDPSTTYPE  "VZ"

typedef struct tagBackPropParam_VX {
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
} BPPARAM_VX ;					// parametri della back propagation

typedef	struct tagCalcStat_VX {
		ULONG	disp_trained ;	// epochs/disp_freq
		ULONG	time_passed ;
		float	reached_sserr ;
		float	reached_mmerr ;
} CSTAT_VX ;					// statistiche del calcolo

/* intestazione del file */
typedef struct tagPatternSetHeader_VX {
	int		compno ;			// numero delle componenti
	int 	images ;			// numero delle immagini                    
	int		layers ;			// strati
	int		hidlayn ;			// neuroni dello strato interno, se presente
	BPPARAM_VX bparm ;             // parametri della bkpr
	int		tknum ;				// numero dei punti di presa
	float	tkangle[AG] ;		// delta angoli fra le direz. di presa
	CSTAT_VX	cstat ;				// statistiche del calc
	BOOL	isGoal ;			// flag sull'obiettivo raggiunto 
	BOOL	isWBMatrix ;		// flag sulla presenza delle matrici dei pesi e bias 
} PATSETHDR_VX ;


typedef struct tagBackPropParam_VY {
	int	compno ;			// neuroni del 1° strato
	int	layers ;			// strati                                   
	BYTE	lay1 ;			// struttura del 1° strato: 0 lineare, 1 sigmoide
	BYTE	lay2 ;			// struttura del 2° strato
	BYTE	lay3 ;			// struttura del 3° strato
	BYTE	bAlign ;		// garantisce l'allineamento
	float	err_goal ;		// errore massimo obiettivo
	float	learn_rate ;	// tasso d'apprendimento
	float	lr_inc ;		// incremento del t.d'a.
	float	lr_dec ;		// decremento del t.d'a.
	float	momentum ;		// momento
	float	err_ratio ;		// correttivo dell'errore
	UINT	disp_freq ;		// freq. di visualizzazione (in epoche)
	ULONG	max_epoch ;		// massimo numero di epoche
	ULONG	save_freq ;		// freq. di salvataggio (in epoche)
	BOOL	ask_double ;	// se TRUE richiede conferma
							// 		del raddoppio di max_epoch
} BPPARAM_VY ;				// parametri della back propagation

typedef	struct tagCalcStat_VY {
		ULONG	disp_trained ;	// epochs/disp_freq
		float	mini_sserr ;	//	minimo dell'SSE
		float	reached_sserr ;	//	SSE istantaneo
		float	reached_mmerr ;	//	MME	istantaneo
} CSTAT_VY ;					// statistiche del calcolo

typedef struct tagPatSetHeader_VY {
	int 	images ;		// numero delle immagini                    
	BPPARAM_VY bparm ;         // parametri della bkpr
	int		tknum ;			// numero dei punti di presa
	float	tkangle[AG] ;	// delta angoli fra le direz. di presa
	CSTAT_VY	cstat ;			// statistiche del calc
	BOOL	isGoal ;		// flag sull'obiettivo raggiunto 
	BOOL	isWBMatrix ;	// flag sulla presenza delle matrici dei pesi e bias 
} PATSETHDR_VY ;
	
/*	Conserva bpparam e cstat di patsethdr	*/
typedef struct tagPatternSetHeader_VZ {
	int 	images ;			// numero delle immagini                    
	BPPARAM bparm ;             // parametri della bkpr
	int		tknum ;				// numero dei punti di presa
	float	tkangle[AG] ;		// delta angoli fra le direz. di presa
	CSTAT	cstat ;				// statistiche del calc
	BOOL	isGoal ;			// flag sull'obiettivo raggiunto 
	BOOL	isWBMatrix ;		// flag sulla presenza delle matrici dei pesi e bias 
} PATSETHDR_VZ ;
	