/****************/
/* rec_bkpr.hpp */
/* header file  */
/* rete neurale */
/****************/

/*///////////////////////////////////*/
/* 		  Classe Neuron: Base		 */
/*///////////////////////////////////*/

class TNeuron
{
	inline void 	neuarg(PMATRIX) ;
public:                      
    int     lay ;

    TNeuron(int,PMATRIX,int) ;
	TNeuron() ;
	~TNeuron() ;
	int		error() ;
	void	random() ;
	void	transfer(PMATRIX,PMATRIX) ;     
    void    loadwb(PMATRIX *) ;
	void 	savewb(PMATRIX *) ;
	void	writewb(char *, char *) ;
	DWORD   sizewb() ;
   PMATRIX *exportwb(PMATRIX *) ;
protected:
    int     bErr ;
	PMATRIX mxWeight, mxBias ;     
	PMATRIX mx1, mx2, mx3, mx4 ;
	void 	randsh() ;
	void 	nwtan() ;
	inline 	void 	tansig(PMATRIX,PMATRIX) ;
	inline	void 	purelin(PMATRIX,PMATRIX) ;
} ;

/*	Costruttore	*/
TNeuron::TNeuron(int neus, PMATRIX mxInput, int type)
{             
long rows, cols;

	lay=type ;
	rows=mxInput->nr ;
	cols=mxInput->nc ;
    mxWeight=AllocMat(neus,rows) ;
    mxBias=AllocMat(neus,1) ;
    mx1=AllocMat(neus,cols) ;
    mx2=AllocMat(neus,cols) ;
    mx3=AllocMat(neus,cols) ;
    mx4=AllocMat(1,cols) ;
	bErr=FALSE ;
} ;                                        

/*	Costruttore di default	*/
TNeuron::TNeuron()
{
    bErr=TRUE ;
}           

/*	Restituisce i valori di errore:
	rende il valore di ritorno del
	costruttore						*/
int TNeuron::error()
{
	return bErr ;
}

/*	Distruttore	*/
TNeuron::~TNeuron()
{     
	FreeMat(mxWeight) ;
	FreeMat(mxBias) ;
	FreeMat(mx1) ;
	FreeMat(mx2) ;
	FreeMat(mx3) ;
	FreeMat(mx4) ;  
} ;                  

/*	Inzializzazione	*/
void TNeuron::random()
{
	if(lay==0)
		randsh() ;
	else
		nwtan() ;
}

/*	Funzione neurale	*/
void TNeuron::transfer(PMATRIX mxTarget,PMATRIX mxInput)
{
	if(lay==0)
		purelin(mxTarget, mxInput) ;
	else
		tansig(mxTarget, mxInput) ;
}

/*	Inizializzazione standard	*/
void TNeuron::randsh()
{       
long    i, j ;
PMATRIX pmat ;

	pmat=mxWeight ;
	for(j=0;j<pmat->nc;j++) 
		for(i=0;i<pmat->nr;i++) 
			Set(pmat,i,j,(double)(2.*rand()/RAND_MAX-1.)) ;
	pmat=mxBias ;
	for(i=0;i<pmat->nr;i++) 
		Set(pmat,i,0,(double)(2.*rand()/RAND_MAX-1.)) ;
	ProdScal(mxWeight,.5) ;
	ProdScal(mxBias,.5) ;
} ;

/*	Inizializzazione di
	Niguyen-Widroof		*/
void TNeuron::nwtan()
{       
int     i, j ;
double  magw, ssq ;
PMATRIX pmat ;

	// normalizza
	pmat=mxWeight ;
	magw = .7*pow(pmat->nr,(1./pmat->nc)) ;
	for(j=0;j<pmat->nc;j++) 
		for(i=0;i<pmat->nr;i++) 
			Set(pmat,i,j,(double)(2.*rand()/RAND_MAX-1.)) ;
	for(i=0;i<pmat->nr;i++) {
		ssq=0. ;
		for(j=0;j<pmat->nc;j++)                                         
			ssq+=pow(Get(pmat,i,j),2) ;
		ssq=pow(ssq,.5) ;
		for(j=0;j<pmat->nc;j++)                                         
			Set(pmat,i,j,magw*(Get(pmat,i,j)/ssq)) ; }
	pmat=mxBias ;
	for(i=0;i<pmat->nr;i++) 
		Set(pmat,i,0,(double)(2.*rand()/RAND_MAX-1.)) ;
} ;

/*	Oggetto della funzione neurale	*/
inline void TNeuron::neuarg(PMATRIX mxInput)
{  
	Prod(mx2,mxWeight,mxInput) ;
	Ones(mx4,1.) ;
	Prod(mx3,mxBias,mx4) ;        
	Sum(mx1,mx2,mx3) ;        
} ;

/*	Funzione neurale tansigmoide	*/
inline void TNeuron::tansig(PMATRIX mxTarget,PMATRIX mxInput)
{ 
double  num1, num2 ;   
long    i, j ;
	
	neuarg(mxInput) ;
	
	for(i=0;i<mxTarget->nr;i++) {
		for(j=0;j<mxTarget->nc;j++) {
			num1=Get(mx1,i,j) ;
			num2=(2./(1.+exp(-2.*num1)))-1. ;
			/*	controllo valore	*/
			if ((num2==DBL_MAX)||((num2==0.)&&(num1!=0.)))
				num2=(num1/fabs(num1)) ;                    
			Set(mxTarget,i,j,num2) ; 
			}
		}
} ;     

/*	Funzione neurale lineare	*/
inline void TNeuron::purelin(PMATRIX mxTarget,PMATRIX mxInput)
{ 
double  num ;   
long    i, j ;
	
	neuarg(mxInput) ;
	
	for(i=0;i<mxTarget->nr;i++) {
		for(j=0;j<mxTarget->nc;j++) {
			num=Get(mx1,i,j) ;
			Set(mxTarget,i,j,num) ; 
		}
	}
} ;               

/*	Copia internamente	*/
void TNeuron::loadwb(PMATRIX *mxVect)
{
	Copy(mxWeight,mxVect[0]) ;
	Copy(mxBias,mxVect[1]) ;
}

/*	Copia esternamente 	*/
void TNeuron::savewb(PMATRIX *mxVect) 
{
	Copy(mxVect[0],mxWeight) ;
	Copy(mxVect[1],mxBias) ;
}

/*	Esporta i puntatori	*/
PMATRIX *TNeuron::exportwb(PMATRIX *mx)
{
	mx[0]=mxWeight ;	
	mx[1]=mxBias ;
	return mx ;
}

/*	Scrive su disco le matrici	*/
void TNeuron::writewb(char *wname, char *bname)
{
	WriteMatrix(wname,mxWeight) ;
	WriteMatrix(bname,mxBias) ;
} ;

/*	Dimensioni	*/
DWORD TNeuron::sizewb()
{
	return MAKELONG(mxWeight->nr,mxWeight->nc) ;
}
	
/*///////////////////////////////////*/
/* 		  Classe Presentation		 */
/*///////////////////////////////////*/
class TPresent : public TNeuron
{
public:
    TPresent(int,PMATRIX,int) ;
	~TPresent() ;
    void impsumwb(PMATRIX *) ;
} ;	

TPresent::TPresent(int neurons, PMATRIX mxInput, int type):
TNeuron(neurons,mxInput,type)
{ }

TPresent::~TPresent()
{ }

void TPresent::impsumwb(PMATRIX *mxV)
{
	Sum(mxWeight,mxV[0],mxV[2]) ;	
	Sum(mxBias,mxV[1],mxV[3]) ;
}

/*///////////////////////////////////*/
/* 			Classe Layer			 */
/*///////////////////////////////////*/
class TLayer : public TNeuron                              
{
	inline PMATRIX deltalin(PMATRIX) ; 			
	inline PMATRIX deltatan(PMATRIX,PMATRIX) ; 	
	PMATRIX mxDeltaWeight, mxDeltaBias ;	
	PMATRIX mxDelta, mxDeltaErr ; 
	PMATRIX mx5, mx6, mx7, mx8, mx9, mx10, mx11 ;

public:
    TLayer(int,PMATRIX,int) ;
	~TLayer() ;
	PMATRIX deltaerr() ;
	PMATRIX deltatrans(PMATRIX,PMATRIX) ;
	void 	learnbpm(PMATRIX,double,double) ;         
	PMATRIX *exportwb(PMATRIX *, BOOL) ; 

} ;

/*	Costruttore derivato	*/
TLayer::TLayer(int neus, PMATRIX mxInput, int type):
TNeuron(neus,mxInput,type)
{
long rows, cols ;

	rows=mxInput->nr ;
	cols=mxInput->nc ;
	mxDeltaWeight=AllocMat(neus,rows) ;
	mxDeltaBias=AllocMat(neus,1) ;
	mxDeltaErr=AllocMat(rows,cols) ;
	mxDelta=AllocMat(neus,cols) ;
	mx5=AllocMat(neus,1) ;  
	mx6=AllocMat(cols,1) ;   
	mx7=AllocMat(neus,rows) ;
	mx8=AllocMat(cols,rows) ;
	mx9=AllocMat(rows,neus) ;
	mx10=AllocMat(neus,rows) ;
	mx11=AllocMat(neus,1) ;
} ;

/*	Distruttore ;
	chiama il distruttore TNeuron()	*/
TLayer::~TLayer()
{     
	FreeMat(mxDelta) ;  
	FreeMat(mxDeltaErr) ;  
	FreeMat(mxDeltaWeight) ;
	FreeMat(mxDeltaBias) ;
	FreeMat(mx5) ;  
	FreeMat(mx6) ;
	FreeMat(mx7) ;
	FreeMat(mx8) ;
	FreeMat(mx9) ;
	FreeMat(mx10) ;
	FreeMat(mx11) ;
} ;

/*	Differenze per transfer	*/
PMATRIX TLayer::deltatrans(PMATRIX mxTarget, PMATRIX mxExtErr) 
{
	if(lay==0)
		return deltalin(mxExtErr)  ;
	else
        return deltatan(mxTarget, mxExtErr)  ;
}

/*	Errore d'uscita	*/
PMATRIX TLayer::deltaerr()
{
    Transpose(mx9,mxWeight) ;
    Prod(mxDeltaErr,mx9,mxDelta) ;
    return mxDeltaErr ;
} ;

/*	Differenze per purelin	*/
inline PMATRIX TLayer::deltalin(PMATRIX mxExtErr) 
{
	Copy(mxDelta,mxExtErr) ;
	return mxDelta ;
} ;

/*	Differenze per tansig	*/
inline PMATRIX TLayer::deltatan(PMATRIX mxTarget, PMATRIX mxExtErr) 
{
    ProdVect(mx1,mxTarget,mxTarget) ;
	Ones(mx3,1.) ;
	Diff(mx2,mx3,mx1) ;
	ProdVect(mxDelta,mx2, mxExtErr) ;
	return mxDelta ;
} ;

/*	Apprendimento	*/
void TLayer::learnbpm(PMATRIX mxInput,double lr,double mc) 
{
	Copy(mx1,mxDelta) ;
	ProdScal(mx1,(1.-mc)*lr) ;

	Transpose(mx8,mxInput) ;
	Prod(mx7,mx1,mx8) ;
	Copy(mx10,mxDeltaWeight) ;
	ProdScal(mx10,mc) ;
	Sum(mxDeltaWeight,mx7,mx10) ;

	Ones(mx6,1.) ;
	Prod(mx5,mx1,mx6) ;
	Copy(mx11,mxDeltaBias) ;
	ProdScal(mx11,mc) ;
	Sum(mxDeltaBias,mx5,mx11) ;
} ;              

/*	Esporta i puntatori alle matrici private */
PMATRIX *TLayer::exportwb(PMATRIX *mxVect, BOOL expdelta)
{
	mxVect[0]=mxWeight ;	
	mxVect[1]=mxBias ;
	if(expdelta) {
		mxVect[2]=mxDeltaWeight ;
		mxVect[3]=mxDeltaBias ; }
	return mxVect ;
}



