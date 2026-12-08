RecNet 1.20 - Correzioni 2026-12-08 ("1.20-fix")
================================================

Progetto: RecNet ("Recognition Network") - Vincenzo Cusolito, 1995.
Questa release corregge i bug individuati dalla code review del dicembre 2026.
Ogni correzione e' marcata nel codice con [fix 2026-12-08].
Nessun bug e' stato riscontrato nella logica di backpropagation, negli altri
invarianti di Hu, nella normalizzazione geometrica, nel formato PST/ARX.

FIX 1 - Rec_math.cpp, CalculateMoments: quinto invariante di Hu
  BUG   : il secondo termine usava pow(3*x,2), che calcola 9*x^2 invece di
          3*x^2, e la sottrazione di y^2 avveniva fuori dal prodotto:
          phi5 = A + 9*B*x^2 - y^2  anziche'  A + B*(3*x^2 - y^2)
  FIX   : (3*mms[2][1]-mms[0][3])*(mms[2][1]+mms[0][3])*
          (3*pow(mms[3][0]+mms[1][2],2)-pow(mms[2][1]+mms[0][3],2))
  IMPATTO: la caratteristica restava discriminante (la stessa formula era applicata
          ad addestramento e riconoscimento), ma il valore non era la phi5
          canonica di Hu (1962). I pattern set d'epoca allenati con il bug
          non sono compatibili con la phi5 corretta.

FIX 2 - Rec_bkpx.cpp, SaveTempSet: strato sbagliato nelle reti a 3 strati
  BUG   : nel ramo LAYERS==2 il salvataggio temporaneo (.TMP) registrava
          pLayer[1] nello slot pm[4] riservato al terzo strato.
  FIX   : pLayer[2]->savewb(&(TempSet.pm[4]))
  IMPATTO: le sessioni riprese dopo un'interruzione su reti a tre strati
          ripartivano con l'ultimo strato errato.

FIX 3 - Rec_bkpx.cpp, NewWeightBias: reseed di srand nel ciclo dei tentativi
  BUG   : srand((unsigned)time(NULL)) era chiamato a ogni tentativo: con
          risoluzione di un secondo, tutti i tentativi nello stesso secondo
          generavano la stessa sequenza di pesi (i "250 tentativi" del
          recnet.ini d'epoca erano in gran parte copie).
  FIX   : rimossa la chiamata dentro il ciclo; l'inizializzazione unica
          resta prima del ciclo. I tentativi ora proseguono la stessa
          sequenza e sono effettivamente indipendenti.
  IMPATTO: elimina l'artefatto che riduceva la diversita' delle
          inizializzazioni Nguyen-Widrow.

FIX 4 - Rec_math.cpp, RectSurround: bordo Est
  BUG   : il loop del bordo Est confrontava l'ascissa con l'altezza
          (x>hei, copiaincolla dai loop Nord/Sud) invece che con la
          semilarghezza (x>wid).
  FIX   : while ((x>wid)&&(*ptr>THRS))
  IMPATTO: mai visto in funzionamento perche' gli array erano quadrati
          (ARRSIDE 256, "NON MODIFICARE!"); latente su array rettangolari.

FIX 5 - Rec_arbm.cpp, ArrayROP: type punning HBITMAP/HDC
  BUG   : hdc=(HDC)CreateBitmapIndirect(...): CreateBitmapIndirect
          restituisce un HBITMAP, usato poi come HDC in SelectObject,
          StretchDIBits, GetDIBits e DeleteDC. Handle non valido.
  FIX   : hdc=CreateCompatibleDC(NULL) con controllo di errore e
          scarico delle bitmap in caso di fallimento.
  IMPATTO: il punto piu' fragile del progetto (il commento d'epoca
          "!!! Verificare la Sostituzione !!!" era un avviso giusto).

FIX 6 - Rec_sub.cpp, LoadSet ramo VY: angoli di presa casuali
  BUG   : nel ramo VY la copia di tkangle leggeva da pstvx (struttura
          non inizializzata in quel ramo) invece che da pstvy.
  FIX   : memcpy(...,&(pstvy.tkangle[0]),AG*sizeof(float))
  IMPATTO: angoli di presa casuali al caricamento dei vecchi file VY.

RISORSE RICOSTRUITE (non originali)
----------------------------------
Manca all'archivio il set grafico d'epoca; questi file sono ricostruzioni
funzionali in formato d'epoca (ICO 32x32, 16 colori, maschera AND; BMP 4 bpp):

  RECNET.ICO    occhio (riconoscimento)
  ARRAY.ICO     griglia di pixel
  BITMAP.ICO     cornice con paesaggio
  CATCHBOX.ICO   gripper a tre dita a 120 gradi
  CALCULUS.ICO   calcolatrice
  RECKON.ICO     lente d'ingrandimento
  RECALIB.ICO    mirino di calibrazione
  STATCALC.BMP   grafico dell'errore (48x24, 4 bpp)

NOTE
----
* rec_code.cpp e' codice morto (non compare nel Recnet.mak): conservato
  nell'archivio per fedelta' storica, non compilare.
* Il makefile resta quello Visual C++ 4.x (Win32); Recnet.def e' il fossile
  Win16 dell'epoca tesi, ininfluente per la build a 32 bit.
* Il porting completo del motore (Hu + backpropagation + presa) vive in
  ../porting-python/ (e, in formule vive, nel workbook Excel della
  conversazione d'origine).
