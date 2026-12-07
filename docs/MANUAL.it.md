# TeenTaal — manuale d'uso

> Versione italiana. English: [MANUAL.md](MANUAL.md). Firmware generato con l'IA (Claude) e provato solo negli emulatori: si usa a proprio rischio (vedi il Disclaimer in [README.md](../README.md#disclaimer)).

TeenTaal trasforma l'FM-1 in uno strumento per esercitarsi nella musica classica indiana: un **tanpura**, i
**tabla** che suonano undici taal, e un **tono di riferimento** per l'intonazione. Tutto si suona da una sola
schermata. All'accensione è tutto spento; le impostazioni salvate tornano come le avevi lasciate.

## La schermata

```
 TEENTAAL                     UNSAVED      ← nome; UNSAVED se ci sono modifiche non salvate
 SA A3          TANPURA A2                 ← il tuo Sa; il Sa del tanpura
 Teentaal > Ektaal            120 /MIN     ← il taal (e il prossimo, se l'hai cambiato); il tempo
                              TABLA V100   ← il volume dei tabla, sotto il tempo
 9 /16          KHALI                      ← la matra che suona ora: rossa sul sam, blu nel khali
 X       2       0       3                 ← il ciclo: una casella per matra, divise in vibhag
 ■ □ □ □ □ □ □ □ ■ □ □ □ □ □ □ □
 TANPURA ON     PA V50                     ← tanpura 1: prima corda, volume (default 50%)
 TANPURA 2 ON   NI V50                     ← tanpura 2: prima corda, volume (default 50%)
 TONE    OFF    SA V15                     ← swara del tono, ottava, volume (con un tasto tenuto: nome della nota)
 CPU …
```

La notazione degli swara è quella indiana: uno swara **komal** (RE, GA, DHA, NI) è sottolineato sullo schermo; l'apostrofo
indica l'ottava alta (SA', MA'); MA TIVRA è la Ma tivra. La corda extra, impostata con EXTRA STRING (OFF di default), segue
la prima dopo ` + `.

## I comandi

| Comando | Cosa fa |
|---|---|
| **SEQ** | tanpura: entrambi accesi / 2° in MUTE / 1° in MUTE / entrambi spenti |
| **PLAY** | tabla: partono dal sam / si fermano (luce verde mentre suonano) |
| **ARP** | tono di riferimento acceso / spento |
| **un tasto** | il tono sulla nota di quel tasto (da F2 a G4, temperamento equabile, indipendente dal Sa) **finché lo tieni premuto** (come un harmonium); OCT− / OCT+ lo spostano di ottave; SEL non lo cambia |
| **FX + un tasto** (tutti i 27 tasti, da F2 a G4) | con entrambi i tanpura spenti, pizzica una corda sulla nota del tasto, fino a quattro note insieme, senza cambiare Sa. L'ottava del pizzico è quella del tono (OCT− / OCT+), al massimo un'ottava sotto |
| **SEL + OCT− / OCT+** | il Sa un'ottava sotto / sopra |
| **PRESETS** | il taal; se i tabla suonano, il nuovo taal parte **alla fine del ciclo** |
| **SELECT** | il tempo, 1 matra al minuto per scatto (**SEL + SELECT**: 10) |
| **ALGORITHM** | il Sa al semitono successivo, su o giù, per scatto (i cents fini si perdono); **SEL + ALGORITHM**: di un cent |
| **KNOB1** | volume dei tabla |
| **KNOB2 / KNOB3** | volume del tanpura 1 / del tanpura 2 (default 40% / 50%) |
| **KNOB4** | volume del tono |
| **ENV** | il menu del jawari (sotto): KNOB1–4 regolano i quattro gruppi di corde del tanpura 1; ENV di nuovo passa al tanpura 2 |
| **OCT− / OCT+** | l'ottava del tono, da tre sotto a tre sopra il Sa (mandra, madhya, tar); con un tasto tenuto, sposta di ottave la nota di quel tasto; sposta anche l'ottava del pizzico FX (vedi FX + un tasto) |
| **MASTER** | volume generale |
| **EDIT** | le impostazioni (sotto); **HOME** torna indietro |
| **SAVE** | salva le impostazioni (scompare UNSAVED) |

I tasti si illuminano dal Sa in su: **Sa e Pa accesi**, gli altri swara shuddha (Re, Ga, Ma, Dha, Ni) tenui. Così
la tastiera mostra dove sono gli swara rispetto al Sa scelto.

## Il Sa

Il Sa di default è **La3 (220 Hz)**, adatto a un bansuri in La (il Sa del flauto è un'ottava sopra). Per un bansuri
in Sol: con **ALGORITHM** scendi di due scatti dal La3 al Sol3 (196 Hz). I 27 tasti danno da F2 a G4, una nota per tasto; SEL + OCT− / OCT+ sposta il Sa di un'ottava. Il tanpura suona sulla nota del Sa che vedi (di default La3). Il dayan dei tabla si accorda da solo sul Sa.

Con entrambi i tanpura spenti, tieni premuto FX e premi uno dei 27 tasti, da F2 a G4: parte una corda del primo
tanpura sulla nota del tasto, senza cambiare Sa. Suonano insieme fino a quattro note; la quinta sostituisce la più
vecchia. Ogni nota dura circa 5 secondi, poi sfuma in 0,3 secondi. Se uno dei tanpura è acceso, la combinazione FX non
pizzica e i tasti restano muti; Sa si imposta solo con ALGORITHM (SEL + un tasto non lo cambia). L'ottava del pizzico segue OCT− / OCT+, ma resta fra la
nota del tasto e un'ottava sotto: OCT− la abbassa di un'ottava (non di più), OCT+ non la alza sopra la nota del tasto.
SEL non cambia il pizzico.

Il ciclo predefinito del tanpura (5 secondi) pizzica la prima corda, Sa, Sa e la kharaj grave a 0, 1,0, 1,75 e 2,5 secondi,
poi fa una pausa. Con EXTRA STRING attiva, la corda aggiuntiva viene pizzicata dopo la prima; le due corde Sa e la kharaj
seguono a 1,75, 2,5 e 3,25 secondi. Entrambi i tanpura sono spenti all'avvio. Ogni pressione di SEQ passa allo stato
successivo: entrambi accesi; il secondo in MUTE (suona il primo); il primo in MUTE (suona il secondo); entrambi spenti.
Un tanpura in MUTE continua il suo ciclo, quindi riparte in tempo; nella schermata principale compare MUTE al posto di ON.
Il primo tanpura parte con PA come prima corda e volume 50%; il secondo con NI, fase 50%, THREAD POS a +0,5 mm
e volume 50%. L'irregolarità del tanpura parte da 50%; il filtro condiviso parte da 7,0 kHz. Il secondo tanpura ha la propria prima corda, fase, accordatura fine della prima corda e corda
aggiuntiva opzionale; il ciclo di pizzico e le altre accordature fini sono condivisi con il primo tanpura, tranne 2ND: DELAY, che allunga solo il ciclo del secondo.
Ogni tanpura ha il proprio jawari (il ronzio della corda sul ponticello), regolato nel menu del jawari. **ENV** lo apre
sul tanpura 1; **ENV** di nuovo passa al tanpura 2. Le quattro righe sono i gruppi di corde: **KNOB1** NOTA (prima
corda), **KNOB2** NOTA AGGIUNTIVA (la corda extra, se EXTRA STRING è attiva), **KNOB3** SA ALTO (le due corde Sa più
acute, regolate insieme) e **KNOB4** SA BASSO. Ogni valore va da 1 a 6, cioè la distanza di contatto sul ponticello da
4 a 9 mm; i default sono 6 (9 mm) per T1 e 1 (4 mm) per T2, per tutti i gruppi. **HOME** torna indietro. La schermata principale non mostra i valori del jawari.

## Le impostazioni (EDIT)

SELECT sceglie la riga, PRESETS cambia il valore, ALGORITHM imposta il Sa, HOME torna alla schermata principale. I puntini in basso mostrano
dove sei nell'elenco.

| Riga | Cosa regola |
|---|---|
| TEMPERAMENT | l'intonazione degli swara: JUST 7L (default), EQUAL (temperamento equabile) o JUST PYTH (giusta pitagorica). JUST 7L usa per Sa, Re, Ga, Ma, Pa, Dha, Ni i rapporti 1/1, 9/8, 5/4, 4/3, 3/2, 5/3, 15/8; i cinque swara cromatici mantengono i rapporti 7-limit esistenti, inclusi 7/5 per Ma tivra e 7/4 per Ni komal. Il Sa non cambia; la prima e la corda aggiuntiva di entrambi i tanpura e il tono di riferimento seguono la scelta; il pizzico FX dalla tastiera resta equabile |
| PLUCK CYCLE | la durata del ciclo di pizzico, condivisa dai due tanpura: 2,5–60 s (passi di 0,1 s fino a 10 s, poi 1 s) |
| FIRST STRING | la prima corda del tanpura: Pa (default), Ni, Ma o qualsiasi swara |
| EXTRA STRING | OFF di default; scegli uno swara per aggiungere una corda dopo la prima e prima delle due corde Sa e del kharaj |
| 2ND: FIRST STRING, 2ND: EXTRA STRING | la prima corda del secondo tanpura (Ni di default) e la sua corda aggiuntiva indipendente, OFF di default |
| FINE: 1ST STRING T1 | accordatura fine della prima corda del tanpura 1, ±50 cent |
| FINE: 1ST STRING T2 | accordatura fine della prima corda del tanpura 2, ±50 cent |
| FINE: EXTRA, SA (2ND), SA (3RD), KHARAJ | accordatura fine condivisa delle altre quattro corde, ±50 cent |
| 2ND: PHASE | la fase del secondo tanpura (50% di default) |
| 2ND: DELAY | 0, 250 o 500 ms in più al ciclo di pizzico del secondo tanpura (250 ms di default): i due tanpura si sfasano lentamente |
| TANPURA IRREG. | quanto il pizzico è irregolare, come una mano vera (50% di default; vale per entrambi) |
| TANPURA PITCH VAR | variazione casuale del pitch a ogni pizzico, default 10% (circa ±1 cent); 100% arriva a circa ±10 cent. Non cambia i FINE né il tono di riferimento |
| THREAD POS (1ST / 2ND) | indipendente per ciascun tanpura; default T1 0 mm e T2 +0,5 mm, solo sulla prima corda e sull'eventuale corda aggiuntiva. Le due corde Sa alte e il kharaj non cambiano |
| TANPURA FILTER | filtro passa-basso condiviso, 2,0–8,5 kHz (7,0 kHz di default) |
| TABLA IRREG. | lo stesso per i tabla (tempi e forza dei colpi) |
| TONE SWARA | lo swara del tono acceso con ARP |
| A REFERENCE | il La di riferimento, 415–466 Hz (default 440) |

## I taal

Teentaal (16), Ektaal (12), Jhaptaal (10), Rupak (7), Keherwa (8), Dadra (6), Jhoomra (14), Deepchandi (14),
Dhamar (14), Chautaal (12), Addha (16). Il tempo va da 20 a 600 matra al minuto. Ogni taal suona la sua theka; le fonti sono
nei file `data/taal/`. Per aggiungere un taal basta scrivere un file nuovo (formato in `data/taal/FORMAT.md`) e
ricompilare.

## Salvare

**SAVE** salva: Sa, La di riferimento, il taal e il tempo, i quattro volumi (i due tanpura, i tabla, il tono), il jawari dei quattro gruppi di entrambi i tanpura, le posizioni del filo indipendenti, prima corda, accordature fini, ciclo del tanpura, le irregolarità, swara e ottava del tono. Non salva se le sorgenti sono accese:
all'accensione l'FM-1 parte in silenzio. Durante il salvataggio il suono si abbassa per un istante (meno di un decimo di secondo): la scrittura nella
memoria flash ferma l'audio per circa 12 ms, e il firmware sfuma prima e dopo per non fare un click.

Dalla schermata HOME, tieni premuti **SEL + SAVE** per 2 secondi per ripristinare le impostazioni predefinite di
TeenTaal. Il reset interrompe i tanpura, i tabla e il tono di riferimento, poi salva i default lasciando tutte le sorgenti
spente. Rilasciando i tasti prima dei 2 secondi, il reset viene annullato. La calibrazione dell'FM-1 e gli abbinamenti
Bluetooth non vengono modificati.

## Crediti

I colpi dei tabla sono registrazioni del pacchetto Freesound "tabla bols" di **mmiron** (CC0). Il tanpura segue il
modello di van Walstijn, Bridges e Mehes (DAFx-16). Piattaforma: **fm1-base** di Charles Vestal e felucca-bsp
(MPL-2.0).
