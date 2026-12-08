# RecNet-1995

Ricostruzione completa di **RecNet 1.2**, il software scritto nel 1995 per la tesi di laurea
"Analisi di immagini in linea per riconoscimento e presa di componenti meccanici con
presentazione casuale" (relatore prof. F. Angrilli, correlatore ing. R. Da Forno,
Università di Padova, A.A. 1994-1995).

RecNet riconosceva componenti meccanici (staffa L, staffa T, flangia) presentati in
posizione e rotazione arbitrarie, estraendo gli invarianti di Hu da immagini binarizzate
e classificandoli con una rete neurale feed-forward addestrata in back-propagation,
poi calcolava i punti di presa per una pinza a 3 dita a 120 gradi.

## Contenuto della repository

```
porting-python/            Porting Python/NumPy del motore (fedele al C++ del 1995)
    recnet.py              Motore: sagome, Hu, TNet 6-8-3, addestramento, demo
    experiments.py         Esperimenti A (bug phi5) e B (bug srand)
cpp/Recnet-1.20-fix/       Progetto C++ originale 1.20 con 6 correzioni marcate
                           [fix 2026-12-08] + icone ICO e BMP ricostruite + FIXES.md
```

## Porting Python

Requisito: Python 3 con NumPy.

```bash
cd porting-python
python3 recnet.py        # addestramento + demo staffa L ruotata di 17 gradi
python3 experiments.py   # esperimenti sui due bug storici
```

Il porting è fedele all'implementazione del 1995: formula dell'asse principale della tesi,
inizializzazione Nguyen-Widrow, momento con scalamento (1-mc) come in Rec_bkpx.cpp,
addestramento con ripristino e vincolo dei pesi, scansione dei raggi per i punti di presa.
Riproduce i risultati della sessione 1995: convergenza all'obiettivo (MME <= 0.01) in 99
epoche con accuratezza 100% sul pattern set di 36 elementi (3 classi x 12 rotazioni).

### Esperimento A: il bug della phi5 di Hu

In `CalculateMoments` (rec_math.cpp) la formula 1995 della phi5 conteneva un errore di
trascrizione: `pow(3*x,2)` produceva 9x^2 invece di 3x^2, con la sottrazione di y^2
esterna al prodotto. Risultato sperimentale: la rete con il bug converge in 100 epoche
contro 99 della formula corretta, con accuratezza 100% in entrambi i casi. Il bug non
comprometteva il riconoscimento: la stessa formula deterministica era applicata sia
all'addestramento sia al riconoscimento, quindi il valore restava una caratteristica
discriminante.
Il costo era solo un numero che non era la phi5 canonica di Hu (1962).

### Esperimento B: il reseed di srand nel ciclo dei tentativi

`NewWeightBias` chiamava `srand(time(NULL))` a ogni tentativo di inizializzazione:
i tentativi nello stesso secondo partivano dagli stessi pesi. Risultato
sperimentale: con il bug, l'errore iniziale (SSE) su 10 tentativi era la costante
55.67; 250 tentativi (MaxTry del recnet.ini) valevano da 1 (tentativi istantanei,
misurato ~37 microsecondi nel 2026) a 126 inizializzazioni distinte (0.5 s per
tentativo), con stime di 3-25 sul 486 del 1995. Parte della varianza dei tempi di
convergenza che la tesi attribuiva alle condizioni iniziali Nguyen-Widrow era in
realtà un artefatto del reseed, non del metodo.

## Progetto C++ corretto

`cpp/Recnet-1.20-fix/` contiene i sorgenti originali con 6 correzioni documentate
una per una in [FIXES.md](cpp/Recnet-1.20-fix/FIXES.md): phi5 di Hu, reseed di
srand, slot sbagliato in SaveTempSet per le reti a 3 strati, x>hei al posto di
x>wid in RectSurround, copia di tkangle non inizializzato nel ramo VY di LoadSet,
e le coppie di ID duplicati in resource.h chiarite (in finestre di dialogo diverse,
nessun conflitto in esecuzione).

Le 7 icone ICO 32x32 a 16 colori e STATCALC.BMP (48x24, grafico dell'errore) sono
ricostruite in modo deterministico dallo script `resources.py` nella cartella del
progetto C++ (i file binari non sono inclusi nella repository):

```bash
cd cpp/Recnet-1.20-fix
python3 resources.py   # rigenera le 7 ICO e STATCALC.BMP e ne verifica la struttura
```

## Crediti

Software originale, tesi e porting: Vincenzo Cusolito (Engineering Studies, 1995).
