# DECISIONS

Formato: data — decisione — motivazione — alternative scartate.

## Decisioni

### 2026-12-08 — PROVA DI RIGIDITÀ DEL CONTATTO A 550 kN/m
- Su richiesta di ElectroNick, provare `model_kc` a 550.000 N/m per tutte le corde di T1 e T2, lasciando invariati smorzamento (0,8 kg/s), geometria e accordatura.
- Poiché la rigidità è globale e il pitch dipende anche dal jawari, rigenerare tutte le colonne standard/upper per i jawari 1–6 e gli overlay ad alta risoluzione jawari 2/4. Misurare i residui sulla griglia, il costo CPU e la variazione dei render.
- È una prova d'ascolto, non una conclusione sul timbro. Alternativa scartata: aggiornare solo i default jawari 6/1 e lasciare tabelle pitch stale per gli altri valori.

### 2026-12-08 — DEFAULT TANPURA T1 PA/JAWARI 6 E T2 NI/JAWARI 1
- Su richiesta di ElectroNick, T1 parte con Pa e jawari `6/6/6/6`; T2 parte con Ni e jawari `1/1/1/1`.
- Gli altri parametri restano invariati. Alternativa scartata: mantenere i default T1 Ni/jawari 1 e T2 Pa/jawari 6.

### 2026-12-08 — PROVA DI RIGIDITÀ DEL CONTATTO A 450 kN/m
- Su richiesta di ElectroNick, aumentare la rigidità della molla di contatto jawari `model_kc` da 300.000 a 450.000 N/m per tutte le corde di T1 e T2.
- Lasciare invariati smorzamento, geometria e accordatura; rigenerare a 450 kN/m solo le colonne jawari 1 e 6 delle griglie standard e upper. Le colonne 2–5 e gli overlay 2/4 restano invariati. È una prova d'ascolto, non una conclusione sulla qualità del timbro.
- Alternativa scartata per questa prova: mantenere il valore precedente di 300.000 N/m.

### 2026-12-08 — SCALA EQUABILE PER TANPURA E TONO DI RIFERIMENTO
- Su richiesta di ElectroNick, tutti i 18 swara usano semitoni equabili: 100 cent per indice da Sa grave, quindi Ni = 1100 cent e Sa superiore = 1200 cent. Si applica la stessa mappatura al DSP condiviso e al renderer Tanpura Lab; il tono di riferimento la eredita dal DSP.
- I codici legacy del temperamento restano compatibili con le impostazioni, ma non alterano la scala equabile. Sa, A4, fine tuning e parametri timbrici restano indipendenti.
- Alternativa scartata: mantenere i rapporti custom nel tanpura mentre il preview FX resta equabile, perché crea uno scarto udibile tra Ni e D#4.

### 2026-12-08 — RIMOZIONE DI THREAD POS E DELLA SUA TABELLA DI COMPENSAZIONE
- Su conferma di ElectroNick, non esiste più un offset THREAD POS: T1 e T2 usano entrambi la geometria base del ponte, senza +0,5 mm su T2. Le tabelle pitch dedicate ai valori THREAD POS non vanno applicate né generate.
- Motivazione: THREAD POS non è più un parametro del modello richiesto; non va mantenuto come compensazione nascosta.
- Alternativa scartata: mantenere l'offset fisso di T2 con una tabella di pitch distinta o con la tabella standard.

### 2026-12-08 — LIMITE PITCH-FIRST ±10: PRE-SHIFT OTTIMO E3 +5/−5
- Per la prova con limite massimo ±10 cent, il renderer host seleziona T1 Pa +5 e T2 Ni −5 cent minimizzando l'RMS dello scarto sulle coppie candidate. Non si forza lo spostamento alle estremità ±10.
- Su E3/jawari 6/1 si ottengono 14/14 coppie; RMS gap 9,926 cent, massimo 14,822 → 0,0000 cent dopo il matching. Sample host: `renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-10c.wav`, peak −17,7 dBFS, 0 clipped.
- Il firmware dell'audition usa questi offset scelti e il matching condiviso; resta limitato allo stesso profilo E3 Pa/Ni. Alternativa scartata: applicare +10/−10 esatti, dato che il criterio di ricerca entro il limite sceglie +5/−5.
- Build target via Colima: `1CE2A75B`, app 489.060 B su slot 581.564 B, margine 92.504 B (7.496 B sotto il minimo progettuale). Flash app-only con `--no-resources --yes` completato; `FM-1_7700 [running]`. Risorse escluse e bootloader/SPL preservati.
- Su successiva richiesta di ripristino, questa prova è stata sostituita sul dispositivo dal codice committato in `bansurynth/TeenTaal-FM1:main` (`a7f2b4a`), build `8171BC22`; l'offset sperimentale non è più attivo.

### 2026-12-08 — PROVA FIRMWARE PITCH-FIRST GRID ±4 PER E3 PA/NI
- Su richiesta aggiornata di ElectroNick, trasferire nel firmware la variante host pitch-first grid ±4: T1 Pa +4 cent, T2 Ni −4 cent, poi matching selettivo dei modi nelle famiglie già usate.
- Limitare l'attivazione al profilo E3/A4 440 con prima corda T1 Pa/jawari 6 e T2 Ni/jawari 1; conservare i fine tuning impostati dall'utente separando gli offset sperimentali. La configurazione non corrispondente resta invariata.
- La preparazione dei coefficienti avviene fuori dal loop per-campione; il render host ±4 esistente resta il riferimento da confrontare. Flash richiesto app-only, senza risorse e preservando bootloader/SPL.
- Motivazione: ElectroNick vuole confrontare sul dispositivo la variante ±4 dopo aver scelto temporaneamente la baseline grid 0c.
- Il core di matching ora è condiviso tra host e target e usa `fastmath` float; il test E3 trova 14/14 coppie con residuo 0,0000 cent. Regressioni: 0 fallimenti; host simulator: superato.
- Build `A408ED2F`: app 489.060 B, 92.504 B liberi (7.496 B sotto il margine progettuale); `.data+.bss` 67.920 B, pool 212.020 B e `.ram_text` 5.800 B. Su richiesta aggiornata, flash app-only completato con risorse escluse; `FM-1_7700 [running]`, bootloader/SPL preservati.
- Il margine di flash resta inferiore ai 100.000 B desiderati: la build rientra nello slot, ma questa riduzione è da tenere presente per ulteriori modifiche.

### 2026-12-08 — BUILD FIRMWARE SU PITCH-FIRST GRID 0C; ±4 SOLO HOST
- Su indicazione aggiornata di ElectroNick, il firmware da buildare e flashare resta sulla baseline pitch-first grid 0c, senza offset aggiunti alle fondamentali e senza matching incrociato dei modi.
- Il sample host pitch-first grid ±4 è un confronto d'ascolto separato; non cambia la configurazione del firmware. La richiesta precedente di portare la variante ±2 è superata per questo build.
- Motivazione: mantenere il firmware sulla baseline richiesta mentre si ascolta l'effetto più ampio nel render host.
- Alternativa scartata: includere nel firmware il pre-shift ±2 o la variante ±4 prima del feedback d'ascolto.

### 2026-12-08 — PROVA HOST DI PITCH-FIRST PRIMA DEL MATCHING MODALE PA/NI
- Il codice già genera i modi Pa/Ni come `n × f1`; non serve cambiare il modello per legare i modi alle rispettive fondamentali. Si prova invece a ritoccare `f1` prima della compensazione e del matching modale storico, poi ad allineare le coppie selezionate.
- Per E3 e jawari T1/T2 `6/1`, la ricerca simmetrica con limite ±2 cent sceglie Pa `+2` e Ni `−2`. Le fondamentali misurate sull'audio sono rispettivamente `+2,00` e `−1,80` cent dai rapporti custom.
- Su 14 coppie, l'RMS dello scarto pre-correzione scende da 14,538 a 11,955 cent e il massimo da 17,964 a 14,022 cent; il retune locale massimo scende da 8,982 a 7,011 cent. L'RMS dello spostamento totale di tutti i modi, contando anche il pre-shift, sale invece da 4,100 a 4,412 cent: il metodo è un compromesso d'ascolto, non un miglioramento assoluto.
- La correzione resta host-only; nessun cambiamento ai coefficienti DSP del firmware. Alternative scartate per questa prova: modificare il modello modale (già armonico per Pa/Ni) o spostare le fondamentali oltre ±2 cent.
- A/B: `renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-0c.wav` (baseline) e `renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-2c.wav` (pre-shift). In attesa dell'ascolto.

### 2026-12-08 — DEFAULT TANPURA T1 NI / T2 PA, JAWARI 1 / 6
- Su richiesta aggiornata di ElectroNick, T1 parte con prima corda Ni e jawari `1/1/1/1`; T2 parte con prima corda Pa e jawari `6/6/6/6`. L'ordine dei gruppi è first, extra, Sa alto, kharaj.
- Nella Tanpura Lab web, il singolo slider Jawari per ciascun tanpura rappresenta il gruppo della prima corda: T1 parte da `1` e T2 da `6`; i due menu della prima corda partono da Ni e Pa rispettivamente.
- Motivazione: rendere espliciti i default richiesti per ciascuno strumento.
- I valori persistiti dall'utente restano invariati; la modifica si applica ai nuovi default/reset, non migra le impostazioni già salvate.
- Decisione precedente superata: T1 `1/1/1/6`, T2 `1/1/6/1`, prima corda T1 Pa e T2 Ni.

### 2026-12-08 — PA/Ni: PRESERVARE IL PITCH DELLE NOTE, SENZA MATCHING INCROCIATO
- Su richiesta aggiornata di ElectroNick, rimuovere gli offset nascosti T1/T2 e i target modali condivisi; le fondamentali seguono i rapporti custom Pa=0,750 e Ni=0,949. Le singole corde Pa e Ni restano armoniche, ma i loro parziali tra corde diverse possono non coincidere.
- Al default E3, jawari T1/T2 6/1, i test misurano Pa a −0,03 cent da 123,610 Hz e Ni a +1,75 cent da 156,408 Hz; il 5° modo Pa e il 4° modo Ni differiscono di 17,96 cent.
- Motivazione: ElectroNick preferisce il pitch corretto delle note anche quando i modi Pa/Ni non sono perfettamente allineati.
- Alternativa scartata: matching selettivo dei modi con spostamento di entrambe le fondamentali fino a ±4 cent, introdotto nella decisione immediatamente precedente.

### 2026-12-08 — PA/Ni: ESTENDERE IL MATCHING MODALE ENTRO ±4 CENT SU ENTRAMBE LE FONDAMENTALI
- **Decisione superata il 2026-12-08** dalla voce "PRESERVARE IL PITCH DELLE NOTE, SENZA MATCHING INCROCIATO" sopra.
- La coppia Pa/Ni seleziona modalità vicine nelle famiglie di rapporti 5:4, 19:15, 24:19, 43:34 e 67:53. I conflitti tra coppie condivise sono risolti assegnando ogni modo una sola volta, privilegiando lo scarto iniziale minore.
- L'offset medio di ciascuna fondamentale viene distribuito tra T1 e T2 in direzioni opposte; il delta relativo è limitato a ±8 cent, quindi ogni fondamentale resta entro ±4 cent. Le frequenze dei modi selezionati vengono poi portate allo stesso target durante il calcolo dei coefficienti, non nel loop per campione.
- La griglia regressiva copre 1.944 configurazioni (972 Sa/jawari per ciascun orientamento Pa/Ni): 18.432 coppie 5:4 e 8.928 coppie aggiuntive sono state selezionate senza riutilizzare modalità; le coppie selezionate coincidono entro 0,02 cent. Le modalità non selezionate non sono promesse prive di battimenti.
- Motivazione: ElectroNick preferisce l'armonia dei parziali alla perfetta intonazione assoluta e autorizza fino a ±4 cent anche su T1.
- Alternativa scartata: allineare solo la famiglia 5:4 oppure alterare uniformemente ogni modo Pa/Ni, che avrebbe ridotto il numero di coincidenze o modificato anche i modi non abbinati.

### 2026-12-08 — RAPPORTI SWARA CUSTOM E CONTROLLI LEGACY NON MODIFICABILI
- I 18 rapporti richiesti da ElectroNick sono il profilo swara unico. Il valore 0,500 è Sa grave; la normalizzazione produce Sa=1/1 e Sa superiore=2/1.
- Decisione superata il 2026-12-08: THREAD POS e i relativi campi persistenti sono stati rimossi; non si applica più alcun offset geometrico a T2.
- TEMPERAMENT resta solo come campo legacy compatibile con le impostazioni salvate, ma non cambia più l'accordatura e non è esposto in UI.
- Motivazione: rispettare la scala e semplificare i controlli senza invalidare il formato persistito.
- Alternativa scartata: conservare opzioni di temperamento o regolazioni THREAD POS che non fanno più parte dell'interfaccia richiesta.

### 2026-12-08 — PA/Ni: PRESERVARE IL PITCH DELLE NOTE, NON ALLINEARE I MODI
- Su richiesta aggiornata di ElectroNick, Pa e Ni mantengono i pitch previsti dai rapporti custom; non si applica più la correzione incrociata di T2 per far coincidere i modi Pa/Ni.
- Le singole corde Pa e Ni mantengono le proprie serie armoniche. I parziali tra le due corde possono quindi non coincidere: sulle 972 configurazioni Sa/jawari il test misura almeno 9,72 cent di distanza tra il 5° modo Pa e il 4° modo Ni.
- Al default E3, jawari T1/T2 6/1, il test audio misura Pa a −0,03 cent da 123,610 Hz e Ni a +1,75 cent da 156,408 Hz.
- Motivazione: privilegiare il corretto intervallo musicale tra le fondamentali rispetto alla coincidenza di un sottoinsieme dei parziali.
- Alternativa scartata: mantenere l'allineamento selettivo dei modi con uno spostamento della fondamentale di T2 fino a 4 cent; la decisione precedente è superata.

### 2026-12-08 — PA/Ni: ALLINEAMENTO SELETTIVO DEI MODI, FUNDAMENTAL T2 ENTRO 4 CENT
- **Decisione superata il 2026-12-08** dalla voce "PA/Ni: PRESERVARE IL PITCH DELLE NOTE, NON ALLINEARE I MODI" sopra.
- Su richiesta di ElectroNick, dare priorità all'allineamento modale esatto rispetto all'intonazione assoluta di T2, con errore della fondamentale limitato a ±4 cent.
- Per la coppia Pa/Ni, mantenere la fondamentale T2 entro il limite e correggere selettivamente in T2 i modi corrispondenti ai modi Pa/Ni condivisi, così le coppie si allineano senza spostare l'intera nota oltre soglia. La verifica coprirà la griglia Sa e tutte le coppie jawari configurabili.
- Motivazione: con i rapporti forniti (Pa 0,750, Ni 0,949), allineare la coppia Pa 5 / Ni 4 spostando tutta la fondamentale di T2 richiede circa −18 cent. La correzione selettiva permette di conservare tale allineamento e rispettare il limite di pitch di ±4 cent.
- Alternativa scartata: limitare la correzione alla sola fondamentale, che lascia un battimento residuo sui modi condivisi; spostare tutta T2 di circa −18 cent, oltre il limite.

### 2026-12-08 — NESSUN OFFSET GLOBALE PER I PARZIALI
- **Decisione superata il 2026-12-08** dalla voce "PA/Ni: ALLINEAMENTO SELETTIVO DEI MODI, FUNDAMENTAL T2 ENTRO 4 CENT" sopra, dopo la scelta esplicita di ElectroNick.
- L'audit completo delle combinazioni discrete mostra che l'offset ottimo T2 varia con swara, jawari, THREAD POS e Sa; per il default Pa/Ni servono +3,143 cent per l'allineamento modale esatto, oltre il limite di circa 0,5 cent accettato da ElectroNick.
- Non applicare un offset universale: sulle 15.552 configurazioni armoniche Just 7L gli offset ottimi vanno da −11,39 a +11,39 cent e l'ottimo globale è −0,009 cent. L'offset +0,5 cent migliora solo parzialmente il default, senza garantire un miglioramento per tutte le coppie.
- EQUAL resta scartato come soluzione al battimento Pa/Ni: non allinea i loro parziali e le misure preliminari mostrano uno scarto maggiore nel caso predefinito. Nessuna modifica DSP finché ElectroNick non ascolta gli A/B e sceglie se vuole correzioni locali, eventualmente oltre il limite accettato.

### 2026-12-07 — DEFAULT TANPURA AGGIORNATI
- Default T1: Pa, jawari 6 per tutti i gruppi, volume 50%. Default T2: Ni, fase 50%, ritardo 250 ms, jawari 1 per tutti i gruppi, THREAD POS +0,5 mm e volume 50%. Irregolarità condivisa 50%, filtro condiviso 7,0 kHz.
- Motivazione: configurazione richiesta da ElectroNick; il THREAD POS T2 era già al valore richiesto. Questa voce sostituisce i default discordanti indicati nella voce del 2026-12-07 più sotto.
- Alternativa scartata: mantenere i default precedenti o applicare il jawari uguale ai due tanpura.

### 2026-12-07 — RICALIBRAZIONE PITCH A 300 kN/m
- Rigenerate le tabelle standard, registro alto, jawari 2/4 e THREAD POS +0,5 mm dopo aver ricompilato il probe con `model_kc = 300000 N/m`, così la compensazione pitch riflette la rigidità condivisa dalle due istanze.
- L'overlay jawari passa alla scala 10.000 (0,0001 cent): con la precedente risoluzione di 0,001 cent una cella di bordo non poteva rispettare il gate stretto di 0,01 cent. La griglia di verifica passa: errore massimo standard 0,088 cent per prima corda, 0,068 Sa, 0,049 kharaj e 0,366 preview; gli overlay jawari 2/4 e THREAD POS restano entro i rispettivi gate.
- I casi casuali fuori griglia non sono gate e mostrano errori maggiori; la precisione dichiarata vale sulla griglia verificata, non per ogni accordatura intermedia.
- Regressioni host: 0 fallimenti dopo l'aggiornamento intenzionale dei golden audio; costo stimato massimo 79,68% di un core. Build `AFE450A0`, app 484.936 B (96.628 B liberi nello slot da 581.564 B). Flash app-only su richiesta, risorse escluse e bootloader/SPL preservati; verifica `FM-1_7700 [running]`.
- Alternativa scartata: mantenere le tabelle calibrate alla vecchia rigidità o allentare il gate; entrambe avrebbero lasciato una correzione non coerente con il modello corrente o una tolleranza più debole.

### 2026-12-07 — PROVA DI RIGIDITÀ DI CONTATTO COMUNE A 300 kN/m
- Su richiesta di ElectroNick, T1 e T2 usano entrambi `model_kc = 300000 N/m` per verificare se la diversa rigidità contribuiva alla lieve dissonanza al jawari 6.
- La lunghezza delle corde resta derivata dallo stesso Sa condiviso; regressione confronta le cinque corde corrispondenti su tutta l'estensione Sa supportata. È una prova d'ascolto, non una conclusione che il battimento sia risolto.

### 2026-12-07 — TUTTI I MODI PA/NI SU SERIE ARMONICA
- Per ogni corda impostata su Pa o Ni, il modo `n` viene portato a `n × f1`; la correzione è applicata in fase di calcolo dei coefficienti, non nel percorso per-campione. Il modello di contatto/jawari resta attivo, ma la dispersione delle frequenze modali dovuta alla rigidità della corda viene rimossa.
- Motivazione: dopo l'ascolto della correzione limitata ai modi Pa 4q / Ni 16q condivisi con Sa, ElectroNick ha chiesto di armonizzare anche i modi non coincidenti. Per questi ultimi non esiste un parziale Sa intero a cui agganciarsi; si usa quindi la serie armonica ideale della corda.
- Questa decisione supera, come comportamento runtime, la tabella di correzione dei soli modi condivisi descritta sotto; il CSV precedente resta come misura storica. Sa e gli altri swara non vengono armonizzati.

### 2026-12-07 — ALLINEAMENTO ESATTO DEI MODI CONDIVISI PA/NI
- Le correzioni si calibrano sulle frequenze dei modi effettivi (`tstring_coefs`), non sui massimi FFT: il jawari può sopprimere o dividere i picchi e il massimo locale portava ad associare parziali diverse.
- La tabella interviene solo sui modi Pa 4q e Ni 16q che coincidono con Sa 3q e 15q; jawari e modi non condivisi restano senza correzione. È attiva solo con Just 7L, A4=440 Hz, fine tuning zero, jawari uguale tra corda prima e Sa, e i parametri predefiniti di lunghezza, rigidità e smorzamento.
- La griglia completa ha residuo massimo 0,005 cent. Le correzioni arrivano a −180,56 cent (Pa) e −29,30 cent (Ni); 682 casi invertono l'ordine di due modi adiacenti.
- ElectroNick ha scelto l'allineamento esatto di tutti i modi condivisi, accettando le inversioni. Alternative scartate: limitare le correzioni per preservare l'ordine (lasciando residui) o redistribuirle sui modi non condivisi (variazione più ampia del timbro).

### 2026-12-07 — JUST 7L PREDEFINITO CON SCALA SHUDDHA 5-LIMIT
- Il temperamento predefinito passa da EQUAL a JUST 7L nel firmware e nei renderer host/webapp. Per Sa, Re, Ga, Ma, Pa, Dha e Ni si usano rispettivamente 1/1, 9/8, 5/4, 4/3, 3/2, 5/3 e 15/8; i cinque swara cromatici mantengono i rapporti Just 7L esistenti.
- Il renderer DAFx della webapp usa gli stessi rapporti (compreso l'ottava 2/1); il renderer firmware condivide `dsp/tuning.c`. Le opzioni EQUAL e JUST PYTH restano selezionabili.
- Motivazione: richiesta di ElectroNick di usare la scala maggiore fornita come default, mantenendo le scelte cromatiche già concordate.
- La precedente decisione EQUAL predefinito è superata; non si cambiano Sa, la scala Pythagorean o il pizzico da tastiera FX.

### 2026-12-07 — WEBAPP: FILTRO FX INDIPENDENTE PER TANPURA
- Aggiunti a ciascuna scheda i controlli FX per bypass, low-pass/band-pass/high-pass, frequenza 20–18.000 Hz e risonanza Q 0,1–18. Il default è bypassato per mantenere invariato il suono esistente.
- Il filtro Web Audio è post-processato nel percorso di riproduzione del singolo tanpura, con ramo dry/wet e aggiornamento live; non entra nel payload di `/api/render` e non modifica il DSP firmware.
- Motivazione: isolare l'effetto sul solo tanpura selezionato, senza alterare gli altri moduli o richiedere nuovi parametri al renderer.
- Alternative scartate: filtro su un bus audio globale o elaborazione nel renderer condiviso, che non isolerebbero il singolo tanpura.

### 2026-12-07 — JUST INTONATION 7-LIMIT PER GLI SWARA
- La scala esplicita usa, in ordine Sa, re, Re, ga, Ga, Ma, Ma tivra, Pa, dha, Dha, ni, Ni: `1/1, 16/15, 9/8, 6/5, 5/4, 4/3, 7/5, 3/2, 8/5, 5/3, 7/4, 15/8`.
- Motivazione: richiesta di ElectroNick di usare Just Intonation 7-limit al posto del profilo Just 5; una mappa dichiarata evita di trattare "7-limit" come una scala univoca.
- Assunzione: si mantengono le scelte 5-limit già in uso quando musicalmente compatibili, con Ma tivra a `7/5` e Ni komal a `7/4` per includere i rapporti settimali caratteristici.
- Alternativa scartata: conservare il profilo Just 5 o introdurre più varianti per lo stesso swara in questa revisione.

### 2026-12-07 — GRIGLIA THREAD POS RIFERITA A JUST 7-LIMIT
- La tabella di compensazione a +0,5 mm è stata ricalibrata sui nodi Just 7; il probe usa la stessa sequenza float32 del firmware e deve essere ricompilato dopo la generazione della tabella.
- Verifica: 2.916 nodi, nessuno oltre 0,01 cent (massimo stampato 0,010). Nei 500 casi fuori griglia il massimo è 1,943 cent: riportato come limite misurato, non come gate.
- Cross-check informativi: sulla stessa griglia, Equal arriva a 3,158 cent (607/2.916 oltre 0,1) e Pythagorean a 3,020 cent (625/2.916 oltre 0,1). La tabella non promette precisione equivalente negli altri temperamenti.
- Motivazione: la correzione dipende dalla nota effettiva; cambiando l'asse swara da Just 5 a Just 7, la tabella precedente non era più valida per i nuovi nodi.
- Alternativa scartata: lasciare attiva la griglia Just 5 o introdurre in questo aggiornamento una tabella distinta per ogni temperamento.
- Build target `720D2366`: app 484.896 B, margine 96.668 B sullo slot da 581.564 B, inferiore di 3.332 B al margine di progetto di 100.000 B.
- Su richiesta esplicita di ElectroNick, flash app-only eseguito con `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`: fast install, risorse escluse e staging OTA usato come autorizzato; bootloader e SPL originali preservati. La verifica post-riavvio riporta `FM-1_7700 [running]`; il build ID non è esposto dall'interrogazione `--info`.
- Il margine sotto il minimo di progetto è stato segnalato prima del flash; l'installazione è stata comunque richiesta esplicitamente. Non è stato eseguito un test nell'emulatore target.

### 2026-12-07 — DEFAULT TANPURA RICHIESTI DA ELECTRONICK
- Default T1: prima corda Ni, irregolarità 0%, THREAD POS 0 mm, volume 40%. Default T2: prima corda Pa, fase 10%, THREAD POS +0,5 mm, volume 50%.
- Motivazione: configurazione richiesta da ElectroNick per la prossima versione firmware.
- Alternativa scartata: mantenere i default precedenti (T2 a fase 65%, THREAD POS 0 mm, volumi 50%/50%, irregolarità 100%).

### 2026-12-07 — GRIGLIA THREAD POS RIFERITA A JUST 5 (SUPERATA IL 2026-12-07)
- **Superata** dalla voce "GRIGLIA THREAD POS RIFERITA A JUST 7-LIMIT" sopra.
- La griglia ad alta risoluzione di +0,5 mm usa i centesimi degli swara Just 5 come nodi di riferimento; il firmware interpola usando la nota effettiva, non un indice di temperamento.
- Motivazione: richiesta di ElectroNick di rifare la calibrazione usando Just 5 come riferimento, preservando la regolazione fine e l'accordatura A4.
- Alternativa scartata: mantenere nodi equabili da 100 cent o duplicare una tabella completa per ciascun temperamento.
- Il probe imposta il pitch corretto con la stessa sequenza float32 del firmware (`fine + intervallo swara`); `note - Sa` introduceva un ULP e portava cinque celle appena oltre il gate. Allentare la soglia è stato scartato.
- Il gate di accuratezza vale per la griglia Just 5. I cross-check Equal/Pythagorean restano diagnostici: con la singola griglia Just 5 misurano fino a 3,158 cent (593/2.916 casi Equal oltre 0,1 cent) e 3,020 cent (618/2.916 Pythagorean oltre 0,1 cent), quindi non si dichiara accuratezza equivalente fuori dal temperamento di riferimento.
- Per garantire la stessa precisione in tutti i temperamenti servirebbe una calibrazione distinta o una griglia combinata; non inclusa in questo aggiornamento.

### 2026-12-07 — THREAD POS PER TANPURA, SOLO CORDE SWARA
- Il parametro diventa indipendente per T1 e T2. In ciascun tanpura l'offset +0,5 mm si applica alla prima corda e alla corda extra, se attiva; non si applica alle due corde Sa alte, al kharaj o alle preview.
- La UI EDIT espone un valore per tanpura, entrambi predefiniti a 0 mm e persistiti separatamente.
- La tabella di compensazione resta quella calibrata per il profilo swara con la configurazione T1; la rigidità di T2 (400 kN/m) non è stata ricalibrata, quindi la sua precisione pitch va verificata separatamente.
- Motivazione: richiesta di ElectroNick di limitare THREAD POS alle corde nota e regolare i due tanpura indipendentemente.
- Alternativa scartata: un solo valore globale applicato a tutte le corde.

### 2026-12-07 — THREAD POS: TABELLA AD ALTA RISOLUZIONE E GATE 0,01 CENT
- La tabella di correzione per +0,5 mm copre i jawari 1–6 e usa passi di 0,0001 cent (scala 10.000). La prima ricerca a passi di 0,001 cent lasciava quattro celle tra 0,011 e 0,014 cent; provando passi più fini è stato possibile rispettare il gate senza allentarlo.
- La verifica completa della griglia ha superato il limite di 0,01 cent per prima corda, Sa e kharaj e 0,5 cent per preview. La calibrazione è riferita alla configurazione predefinita da 120 kN/m; T2 usa 400 kN/m e la sua accuratezza con la tabella condivisa resta da verificare.
- Inclusa anche la posizione jawari 6 (9 mm), benché la richiesta specifichi 1–5, per non lasciare una posizione selezionabile priva di correzione. Da confermare con ElectroNick.
- La build target è riuscita nel container Debian `linux/amd64` collegato al contesto Docker Colima, con Pillow/`libraqm`. App: 513.940 B su uno slot di 581.564 B, quindi 67.624 B liberi: 32.376 B sotto il margine minimo di 100.000 B. I margini RAM passano (`.data+.bss` 67.920/98.304 B; pool 211.996/344.064 B). Il simulatore host non è stato costruito perché il Python host ha Pillow senza `libraqm`; i test host DSP sono passati.
- Su richiesta esplicita di ElectroNick è stato autorizzato lo staging OTA. Installazione `fm1_install.py ... --no-resources --yes` sulla porta `TEENTAAL FM-1`: fast install, solo settori cambiati, risorse escluse. Verifica post-riavvio: `FM-1_7700 [running]`. Il bootloader e lo SPL originali restano intatti. Il margine flash sotto il minimo è stato accettato per questa installazione; T2 resta da verificare.

### 2026-12-07 — WEBAPP: QUATTRO TANPURA IN DUE COPPIE SINCRONIZZATE
- Aggiunte le schede C e D con controlli e start/stop indipendenti, mantenendo i default di Sa e della prima corda copiati rispettivamente da A e B.
- Su scelta di ElectroNick, Synch gestisce due coppie separate: A/B e C/D. Attivandolo, il ciclo del primo elemento di ciascuna coppia viene condiviso; avviare un elemento avvia il compagno, ma gli stop restano indipendenti.
- Scartate la sincronizzazione unica di tutti e quattro e l'estensione di Synch alla sola coppia A/B.

### 2026-12-07 — WEBAPP: SA PREDEFINITO E3 PER ENTRAMBI I TANPURA
- Su richiesta di ElectroNick, i due controlli Sa della webapp partono da −800 cent rispetto a C4 (E3, circa 164,81 Hz con A4=440 Hz), allineandosi al default firmware.
- Cambia solo il valore iniziale dei controlli; l'utente può continuare a regolare Sa indipendentemente per ciascun tanpura.

### 2026-12-07 — CALIBRAZIONE JAWARI 2 E CLAMP TANPURA ±1
- Aggiunta una correzione pitch dedicata a jawari 2 (posizione del filo 5 mm), separata dalle tabelle di jawari 1 e 4. La tabella usa passi di 0,001 cent ed è generata da `tools/reference/calibrate_pitch.py`; si applica ai profili prima corda, Sa, kharaj e preview.
- Criterio sulla griglia: massimo 0,01 cent per prima corda, Sa e kharaj, e 0,5 cent per preview. La verifica jawari 2 ha superato la griglia: 486 casi prima corda (massimo 0,010 cent), 27 Sa (0,010), 27 kharaj (0,009) e 1053 preview (0,303). I casi casuali fuori griglia sono informativi, non gate: massimi osservati 2,772 cent prima corda, 2,159 Sa, 0,656 kharaj e 3,670 preview.
- Ripristinato il clamp float del tanpura a ±1; il clamp finale del mixer resta a ±`DSP_Q23_MAX`. Questo stato sostituisce la prova a ±0,9 documentata sotto, che rimane nella cronologia come prova precedente.
- Nessuna build target o flash eseguite. Regressione host: 0 fallimenti, costo massimo stimato 79,68% di un core; su macOS il contatore CPU hardware non è disponibile.

### 2026-12-06 — SA PREDEFINITO E4
- Su richiesta di ElectroNick, il Sa iniziale condiviso da tanpura, tabla e tono passa da A3 a E4 (+400 cent rispetto a C4, circa 329,63 Hz con A4=440 Hz).
- La selezione manuale di Sa e l'intonazione condivisa restano invariate; A3 era il default precedente scelto per il bansuri in La.

### 2026-12-06 — CORREZIONE DEL SA PREDEFINITO A E3
- Correzione di ElectroNick: il Sa iniziale deve essere E3 (−800 cent rispetto a C4, circa 164,81 Hz con A4=440 Hz), non E4.
- Questa scelta sostituisce la modifica E4 immediatamente precedente, che non era stata flashata.

### 2026-12-06 — PROVA COMPENSAZIONE DEL NI J4 A 25,52 CENT (ANNULLATA)
- La prova aveva ridotto di 3,730271 cent la compensazione del Ni a jawari 4; la sonda misurava +25,519712 cent a Sa E3/A4=440.
- Su richiesta di ElectroNick, rimosso l'offset e ripristinati gli hash audio precedenti. Build di ripristino `037D7772` flashata app-only senza risorse; dispositivo verificato `FM-1_7700 [running]`. La compensazione torna a +29,250271 cent.

### 2026-12-05 — PROVA CLAMP TANPURA A ±0,9 FS (flashata)
- Su richiesta di ElectroNick, applicato un limite solo sul tanpura di ±0,9 FS (circa −0,92 dBFS); il mixer resta al full scale nominale Q23.
- È un clamp dei picchi, non un attenuatore lineare. Build `F43FE68A` flashata app-only senza risorse, bootloader o SPL; dispositivo verificato `FM-1_7700 [running]`. In attesa dell'ascolto.

### 2026-12-05 — CLAMP DEL TANPURA A ±0,5 FS (annullata)
- Il clamp solo-tanpura era stato ridotto temporaneamente a ±0,5 FS (circa −6,02 dBFS) e flashato come build `3F53D2A8`.
- Su richiesta di ElectroNick, ripristinato a ±1; il mixer resta al full scale nominale Q23. Build `131193F8` flashata app-only senza risorse, bootloader o SPL; dispositivo verificato `FM-1_7700 [running]`.

### 2026-12-05 — HEADROOM TANPURA E MIXER A 2× Q23 (annullata)
- La modifica temporanea a ±2 è stata riapplicata e flashata dopo un primo rollback; ElectroNick ha poi chiesto di riportare tutto al comportamento nominale.
- Stato corrente: clamp float del tanpura ±1 e clamp finale mixer ±`DSP_Q23_MAX`. Build `131193F8` riflashata app-only senza risorse, bootloader o SPL; dispositivo verificato `FM-1_7700 [running]`.

### 2026-12-05 — JAWARI 4 A 0,01 CENT SULLA GRIGLIA
- Richiesta di ElectroNick: provare il limite di 0,01 cent e, dopo la prova di fattibilità, applicarlo e flasharlo.
- Scelta: soglia stretta di 0,01 cent per le sole corde principali J4 sui punti della griglia di calibrazione; correzioni memorizzate a passi di 0,001 cent. Il criterio di arresto della ricerca segue il gate stretto per queste celle. PREVIEW conserva il gate di 0,5 cent; gli altri jawari restano invariati.
- Misura: 1.026/1.026 celle principali trovate entro 0,01 cent; massimi 0,009996 (prima corda), 0,009796 (Sa), 0,009856 (kharaj). Verifica firmware-host: zero casi oltre il gate. Fuori griglia restano errori fino a 2,060 cent sulla prima corda, 1,612 su Sa e 0,659 sul kharaj.
- Installazione autorizzata: build `131193F8`, flash app-only, senza risorse; dispositivo riavviato come `FM-1_7700 [running]`. Non sono stati modificati bootloader o SPL.
- Limite esplicito: 0,01 cent vale per i punti di calibrazione verificati, non per interpolazione, fine tuning o A4 variabili. La verifica d'ascolto di ElectroNick è ancora in attesa.

### 2026-12-05 — CALIBRAZIONE JAWARI 4 AD ALTA RISOLUZIONE (RISULTATO PARZIALE)
- Scelta implementata: overlay dedicato J4 con correzioni a 0,001 cent, attivo solo per jawari 4; le altre colonne e il modello sonoro restano invariati.
- Motivazione: la calibrazione precedente lasciava un caso di corda a circa 0,065 cent. Il generatore ora passa esplicitamente scala e gate anche ai job reinseriti nel pool. La verifica della griglia conferma zero superamenti di 0,05 cent per prima corda, Sa e kharaj (massimi visualizzati: 0,050, 0,049 e 0,041 cent).
- Il massimo di 0,09 cent stampato dal generatore riguarda le PREVIEW, il cui gate resta 0,5 cent.
- Limite misurato: il risultato non garantisce 0,05 cent fuori griglia. Casi casuali J4 arrivano a 2,261 cent sulla prima corda, 1,700 su Sa e 0,659 sul kharaj; le PREVIEW fino a 3,268. Fine tuning e La di riferimento variabili non sono quindi coperti dal requisito globale.
- Accettazione di ElectroNick: il criterio è limitato ai punti della griglia; non si prosegue con modifiche al modello per gli errori fuori griglia.
- Alternativa non applicata: cambiare il modello sonoro o la metrica per ridurre gli errori fuori griglia.

### 2026-12-05 — POSIZIONE DEL PIZZICO T2 UGUALE A T1
- Richiesta di ElectroNick: riportare la posizione del pizzico di T2 uguale a T1 e lasciare la rigidità del filo come unica personalizzazione del modello T2.
- Scelta: rimuovere l'override `model_xe_ratio` per T2; entrambe le istanze usano il default comune del 35%. T2 mantiene `model_kc = 400000 N/m` (400 kN/m), mentre T1 resta a 120000 N/m.
- Motivo: la posizione richiesta torna al comportamento condiviso, senza cambiare la rigidità del filo impostata per T2.
- Alternativa scartata: cambiare il default globale del modulo, che avrebbe modificato anche T1.

### 2026-12-05 — UNITÀ CORRETTA: RIGIDITÀ DEL FILO T2 A 400 kN/M
- Chiarimento di ElectroNick: il valore desiderato è 400 kN/m, cioè 400000 N/m.
- Scelta: impostare `model_kc` a 400000 N/m per tutte le corde di T2; T1 resta al default 120000 N/m e il pizzico T2 al 10%.
- Motivo: il campo DSP è espresso in N/m; non installare il build intermedio che interpretava 400 come N/m.
- Nota successiva: il pizzico T2 al 10% è stato riportato al 35%, uguale a T1; la rigidità resta a 400 kN/m.

### 2026-12-05 — RIGIDITÀ DEL FILO DI T2 A 400 N/M (revisione richiesta da ElectroNick)
- Revisione precedente all'esplicitazione dell'unità kN/m: il numero 400 era stato interpretato erroneamente come 400 N/m.
- Esito: sostituita dalla decisione 400 kN/m immediatamente precedente; il pacchetto di questa prova non è stato installato.

### 2026-12-05 — PROVA DELLA RIGIDITÀ DEL FILO DI T2 A 500 N/M (sostituita)
- Richiesta: impostare a 500 la rigidità del filo del secondo tanpura e riflashare.
- Prova iniziale: `model_kc` (rigidità della molla di contatto del filo, in N/m) a 500 per tutte le corde di T2; T1 a 120000 N/m e pizzico T2 al 10%.
- Esito: ascoltata da ElectroNick e sostituita prima con il valore 400, poi chiarita come 400 kN/m. `EI`, rigidità flessionale della corda, non è stata modificata.

### 2026-12-05 — POSIZIONE DEL PIZZICO DI T2 AL 10% (richiesta di ElectroNick)
- **Superata il 2026-12-05**: T2 usa ora la stessa posizione predefinita del 35% di T1; resta solo la rigidità del filo di T2 a 400 kN/m.
- Richiesta: impostare nel firmware la posizione del pizzico del secondo tanpura al 10%.
- Scelta: `engine_init` configura il rapporto `model_xe_ratio` di T2 a 0,10; T1 mantiene il default del modulo al 35%. Vale per tutte le corde di T2 e non aggiunge un nuovo controllo utente.
- Motivo: modifica limitata a T2 e al suo default, senza cambiare il DSP condiviso, i parametri manuali o il suono di T1.
- Alternativa scartata: cambiare il default comune del modulo, che avrebbe spostato anche il pizzico di T1.

### 2026-12-05 — WEBAPP: DAFx-16 COME SECONDO MOTORE HOST
- Richiesta: dopo aver completato e approvato il DSP firmware e Synch, aggiungere il modello DAFx-16 selezionabile per entrambi i tanpura.
- Scelta: riutilizzare `tools/reference/tanpura_ref.c` in doppia precisione, con quattro corde, ciclo di pizzico e parametri per materiale/raggio, L, EI, filo, ponte e smorzamento. La UI sceglie un motore condiviso; avvio indipendente e Synch restano invariati. I controlli specifici di DAFx vengono disabilitati nel modo firmware.
- Uscita web: il riferimento simula alla frequenza interna del modello firmware (24 MHz / 544 / 2) e usa il fit IIR del corpo da `tanpura/body_coefs.h`, ottenuto dalle risposte misurate descritte in `tools/reference/body_iir.py`. L'uscita viene normalizzata a −1,4 dBFS e poi scalata col volume, per evitare clipping e mantenere il controllo volume. Il WAV dichiara la frequenza intera più vicina.
- Motivo: il riferimento resta il modello completo a doppia precisione, ma la stessa risposta del corpo e la frequenza di lavoro del firmware rendono l'ascolto A/B direttamente utilizzabile nella webapp. L'IIR evita dipendenze Python/NumPy e filtra in tempo reale durante il render host.
- Alternative scartate: le FIR originali a 44,1 kHz richiederebbero una diversa pipeline di convoluzione e un diverso rate d'uscita; incorporare un renderer separato duplicando il modello avrebbe creato due implementazioni del riferimento.

### 2026-12-05 — WEBAPP: SYNCH CON PERIODO COMUNE E RIAVVIO IN FASE
- Richiesta: aggiungere l'opzione Synch alla webapp per sincronizzare i cicli dei due tanpura.
- Scelta concordata: Synch condivide il periodo; premendo «Renderizza e avvia» su uno dei due, entrambi vengono renderizzati e avviati allo stesso istante. Attivando Synch mentre almeno uno suona, entrambi vengono riallineati e riavviati. Stop resta indipendente.
- Quando Synch è attivo, il ciclo di Tanpura A è il controllo comune e quello di B è disabilitato. Disattivandolo, entrambi conservano il valore comune, poi tornano regolabili separatamente.
- Alternativa scartata: riallineare una volta mantenendo periodi diversi; si desincronizzerebbero di nuovo.

### 2026-12-05 — WEBAPP LOCALE A DUE MOTORI, IMPLEMENTATA PER STEP
- Richiesta: webapp su localhost con due tanpura indipendenti, controlli fini oltre al jawari, e selezione tra DSP firmware e modello di riferimento.
- Scelta concordata: dividere in step. Il primo implementa soltanto il DSP firmware e i controlli fisici; il modello DAFx-16 sarà aggiunto come alternativa dopo l'ascolto e l'approvazione esplicita di ElectroNick. La webapp resta separata dall'interfaccia e dai default del firmware.
- Motivazione: il renderer DAFx-16 è oggi un tool host batch, non un motore interattivo per browser; integrarlo insieme alla UI e al DSP firmware allargherebbe troppo lo step e renderebbe più difficile verificare l'audio dei due modelli.
- Alternativa scartata: implementare subito entrambi i motori in un unico passaggio. La scelta dei parametri fisici specifici da esporre e la loro risposta sonora vanno ascoltate prima di aggiungere il renderer di riferimento.

### 2026-11-30 — 2ND DELAY: IL CICLO DI T2 SI ALLUNGA DI 0/250/500 MS (richiesta di ElectroNick)
- Richiesta: "aggiungi una opzione nei settings, dopo "2ND PHASE" chiamata "2ND DELAY" con valori "0 - 250 - 500 msec" che introducono un ritardo nel tempo di cyclo del secondo tampura rispetto al primo (in pratica aumenta il cycle per il T2 della quantità indicata)". Dopo la build: "vorrei che i due tampura si sfasino leggermente, questo è il comportamento atteso dopo la modifica non un comportamento attuale".
- Scelta: la riga EDIT "2ND: DELAY" (dopo "2ND: PHASE") imposta 0, 250 o 500 ms. Il periodo di T2 diventa `cycle + delay`: `period_samples` in `tanpura/tanpura.c` (~300) è usato da `run_string` (~590) per avanzare la pianificazione di ogni corda. Il pattern dentro il ciclo mantiene i suoi tempi in ms; si allunga solo la pausa prima del ciclo successivo.
- Effetto: con delay 0 il periodo è quello di T1 e i due restano agganciati. Con delay D, T2 si ritarda di D a ogni ciclo, quindi i due tanpura si sfasano lentamente, come richiesto. Con ciclo 5 s e 250 ms, rientrano in fase dopo circa 20 cicli (500 ms: circa 10).
- Alternativa scartata: allungare proporzionalmente l'intero pattern di T2. La richiesta parla del ciclo e non del tempo interno dei pizzichi, quindi il pattern resta come con delay 0.
- Dettagli: default 0 (suono e hash golden invariati). `mixer/engine.c` instrada DELAY solo a T2. Il clamp 0..500 è in `tanpura_set_param`. Le modifiche valgono dal pizzico successivo di ogni corda. Etichetta "2ND: DELAY" con i due punti, come "2ND: PHASE". Versione impostazioni 13 → 14.

### 2026-11-30 — SELECT CAMBIA IL TEMPO, ALGORITHM IL SA (richiesta di ElectroNick)
- Richiesta: "grazie, ora inverti i knob select e algorithm, voglio che select cambi i bpm e che algorithm cambi il tono".
- Scelta: in home SELECT cambia il tempo (1 matra al minuto per scatto; SEL + SELECT 10 per scatto). ALGORITHM cambia il Sa (semitono per scatto, come prima faceva SELECT; SEL + ALGORITHM di un cent). In `ui/ui.c` il ramo degli encoder usa `dsel` per `TAAL_P_MPM` e `dalg` per `ui_sa_semitones` (con SEL, `ui_sa_clamp`).
- "Tono" letto come Sa: il Sa era la funzione di SELECT, e la richiesta scambia le due funzioni. Il volume del tono (KNOB4) e lo swara del tono di riferimento non cambiano. Da confermare con ElectroNick.
- Pagina EDIT: ALGORITHM cambia il Sa anche lì, perché il ramo è condiviso con la home (pagine 0 e 1). SELECT resta la navigazione delle righe. Il tempo si cambia quindi solo dalla home.
- Alternativa non fatta: tenere ALGORITHM sul tempo anche su EDIT (serve un controllo di pagina in più). Da confermare.
- Effetto: DSP invariato (`taal/taal.c` clamp 20–600 e `ui_sa_clamp` -1900..700 restano). `tools/test/fw_basic.txt` aggiornato: comandi Sa su ALGORITHM, tempo su SELECT in home, controllo EDIT in fondo allo scenario. Docs e aiuto dell'emulatore aggiornati.

### 2026-11-30 — CORDE EXTRA IN HOME SULLA STESSA RIGA, CPU IN FONDO (richiesta di ElectroNick)
- Richiesta: "mi sono accorto che le extra note dei tampura non appiaono nella schermata home. aggiungile"; "e sposta la linea in basso con il consumo di risorse più in basso (in fondo)"; "non serve avere una riga in più per il tampura, dvrebbe starci tutto".
- Scelta: `ui_main_tan` in `ui/ui.c` scrive la prima corda, poi " + " e la corda extra sulla stessa riga (quando è attiva), e infine il volume allineato a destra a x=230. La riga CPU va a y=226, sotto il blocco del tanpura (y=162, 46 px).
- Motivo: la riga nuova non serve; la corda extra entra nella riga già presente e il caso più lungo (`MA TIVRA + MA'`) sta nei 240 px.
- Scartato: una riga in più per la corda extra a y=30, provata e tolta su richiesta di ElectroNick.

### 2026-11-30 — KOMAL SOTTOLINEATO, APOSTROFO PER L'OTTAVA ALTA (richiesta di ElectroNick)
- Richiesta: "indica con sottolineato una nota komal e con un apostrofo la nota alt".
- Scelta: in `ui/ui.c` i nomi (`UI_SWARA`) non hanno la parola KOMAL. `UI_KOMAL` indica i komal (RE, GA, DHA, NI e le ottave alte RE', GA'). `ui_swara` disegna una riga di 1 px sotto il nome. Le note dell'ottava alta hanno l'apostrofo (SA', RE', GA', MA'). Vale per la home e per la pagina EDIT.
- Motivo: la sottolineatura basta a indicare il komal e lascia spazio alle corde extra sulla riga.
- Effetto: il DSP non cambia. `dsp/tuning.c` (`SWARA_NAME`) e il commento di `dsp/tuning.h:38` restano come sono, perché render e test usano quei nomi. I nomi degli swara non passano dal lettore dello schermo, quindi `words.tsv` non cambia.
- Confermato da ElectroNick (2026-11-30): "MA TIVRA" resta il nome della Ma tivra sullo schermo (nessun apostrofo). Nel commento di `dsp/tuning.h:38` "Ma'" è la tivra: le due notazioni non coincidono, e il testo a schermo non cambia.

### 2026-11-29 — SEL + TASTO: IL TONO SUONA ANCHE CON SEL (scelta di ElectroNick)
- Domanda: con SEL premuto, un tasto deve suonare o restare muto? Risposta di ElectroNick: "sel_silent = no, ignora semplicemente il SEL".
- Scelta: SEL viene ignorato. Con SEL premuto un tasto suona il suo tono come senza SEL, finché è tenuto. In `ui_frame` (`ui/ui.c`, ~928) la condizione è `kp && !preview_chord`; prima c'era anche `!sel`.
- Motivo: SEL serve solo per il passo fine di SELECT e per OCT, non deve togliere il tono di riferimento.
- Effetto: risolta la voce precedente «Da confermare: con SEL premuto un tasto ora è muto», che resta com'era come storia. La scelta di restare muto è stata scartata. Righe di `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md` e dell'aiuto dell'emulatore aggiornate: SEL non cambia il tono del tasto. `tools/test/fw_basic.txt` verifica il caso: con SEL premuto suona `kt_key 6` e Sa resta a -300.
- Da verificare sul device: SEL + OCT con un tasto tenuto sposta ancora il Sa di un'ottava.

### 2026-11-29 — SEL + TASTO TOLTO: IL SA SI IMPOSTA SOLO CON SELECT (richiesta di ElectroNick)
- Richiesta: "poi togli il vecchio modo di cambiare nota SEL + nota".
- Scelta: in `ui_frame` (`ui/ui.c`, ~931) tolto il ramo SEL + tasto e la funzione `ui_sa_key`. Con SEL premuto un tasto non cambia il Sa e non suona. Il tono del tasto resta solo senza SEL. FX + tasto resta com'è (pizzico con entrambi i tanpura spenti).
- Motivo: un solo modo per impostare il Sa. SELECT copre i semitoni (senza SEL) e i cents (con SEL), quindi il tasto con SEL non serve più.
- Effetto: righe rimosse da `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`; testo di `README.md` e dell'aiuto dell'emulatore (`platform/fm1-base/web/emu/index.html`) aggiornato. Le voci storiche di questo file restano invariate, quindi quelle su SEL + tasto descrivono lo stato precedente.
- Da confermare: con SEL premuto un tasto ora è muto (scelta mia, ElectroNick non l'ha ancora detto).

### 2026-11-29 — SELECT SENZA SEL: IL SA VA AL SEMITONO (richiesta di ElectroNick)
- Richiesta: "il cambio fine SEL + select va bene, ma fai in modo che quando non si usa il SEL ma solo il select i valori fini spariscano (si va a finire al semitono più alto o più basso a seconda della direzione del select)".
- Scelta: in `ui_frame` (`ui/ui.c`, ~966–970) SELECT senza SEL chiama `ui_sa_semitones`. Ogni scatto porta il Sa al semitono successivo: salendo `100*floor(sa/100)+100`, scendendo `100*ceil(sa/100)-100`. Il calcolo in interi gestisce i valori negativi con un aggiustamento di segno. SEL + SELECT resta a 1 cent. Il clamp `ui_sa_clamp` (-1900..700) non rompe la griglia dei semitoni.
- Motivo: SEL + SELECT serve ad accordare in cents; senza SEL il Sa torna sulla griglia dei semitoni, dove sta l'accordatura equabile del tanpura.
- Scartato: arrotondare al semitono più vicino (`ui_sa_semi`). Da -350 uno scatto in giù salirebbe a -300, cioè nella direzione sbagliata.

### 2026-11-29 — DEFAULT: TONO 15, T2 75 (richiesta di ElectroNick)
- Richiesta: "il valore di default del tono mettilo a 15, quello di T2 a 75".
- Scelta: in `ui_settings_defaults` (`ui/ui.c`, ~161) `vol_tanpura2 = 75` e `vol_tone = 15`. Il default del modulo in `reftone/reftone.c:31` passa da 70 a 15, così il tono parte da 15 anche prima che la UI applichi le impostazioni. Il default del tanpura 1 resta 100.
- Effetto: il build ID cambia, quindi le impostazioni salvate vengono scartate al primo avvio, come per ogni build.
- Scartato: cambiare il default del mixer (`mixer/mixer.c:15`, 100): la UI lo sovrascrive all'avvio, quindi non avrebbe effetto.

### 2026-11-29 — SELECT = SA, PRESETS = TAAL (richiesta di ElectroNick)
- Richiesta: prima "cambia il modo in cui si seleziona la nota del tampura. Con il knob preset ci si sposta di un semitono alla volta, mentre premendo SEL + knob preset ci si sposta in maniera fine"; poi "inverti i knob select e preset, in modo che select cambi la nota (SEL + select nota fine) mentre presets deve cambiare il tal". Stesso messaggio: "aggiorna anche le descrizioni, anche quelle che finiranno sull'emulatore online su github pages".
- Scelta: in `ui_frame` (`ui/ui.c`, ~953–957) SELECT sposta il Sa di un semitono per scatto, con i cents che restano; SEL + SELECT lo sposta di 1 cent. PRESETS cambia il taal, in tondo sulla lista (`taal_count()`). La pagina EDIT resta com'è: SELECT sceglie la riga, PRESETS cambia il valore (ElectroNick: "keep").
- Passo fine: 1 cent, lo stesso passo fine di SEL + tasto (`ui_sa_key`). Confermato da ElectroNick ("il cambio fine SEL + select va bene").
- Descrizioni: `docs/CONTROLS.md`, `docs/MANUAL.md`, `docs/MANUAL.it.md`, `README.md` e l'aiuto di `platform/fm1-base/web/emu/index.html`, che la pagina GitHub Pages pubblica tramite `.github/workflows/emulator.yml`. In `docs/CONTROLS.it.md` la proposta dello step 1 e la tabella dello step 7 restano come storia; la sezione «Knob della schermata principale (aggiornamento)» ha le righe di SELECT e PRESETS.
- Motivo: il Sa cambia spesso durante la pratica, e SELECT è il knob che lo muove direttamente. ElectroNick ha chiesto che SELECT regoli la nota e PRESETS il taal.
- Scartato: lasciare il taal su SELECT e il Sa su PRESETS (versione precedente, sostituita dalla richiesta); cambiare anche la pagina EDIT (ElectroNick ha scelto di tenerla com'è).

### 2026-11-29 — KNOB DEL VOLUME: KNOB1 TABLA, KNOB2 T1, KNOB3 T2, KNOB4 TONO (richiesta di ElectroNick)
- Richiesta: "ok, una ultima cosa prima di committare, il volume setting cambialo così: knob1 tabla, knob 2-3 T1 e T2, knob4 tono". Stesso messaggio: la scritta "TABLA Vxx" bianca, non grigia.
- Scelta: in `ui_frame` (`ui/ui.c`, ~965–975) KNOB1 regola `MIX_TABLA`, KNOB2 `MIX_TANPURA` (T1), KNOB3 `MIX_TANPURA2` (T2), KNOB4 `REFTONE_P_VOLUME`. ALGORITHM resta sui BPM. Passi di 5 e clamp 0..100 come prima (per il tono il clamp è in `reftone/reftone.c:47`).
- Prima: KNOB1 T1, KNOB2 T2, KNOB3 tabla, KNOB4 tono.
- Scritta: `TABLA V<n>` in `C_WHITE` (`ui/ui.c` ~364), come la riga dei BPM sopra. Prima era `C_GRAY`, un grigio neutro che il firmware usa per le etichette secondarie.
- Conseguenza: il build ID cambia, quindi le impostazioni salvate tornano ai default al primo avvio dopo il flash.
- Scartato: tenere la tabella su KNOB3, che è in contrasto con la richiesta; tenere `C_GRAY` per la scritta, che è in contrasto con "la voglio bianca".

### 2026-11-29 — PIZZICO FX: L'OTTAVA SEGUE OCT, SEL NON LO SPOSTA PIÙ (richiesta di ElectroNick)
- Richiesta: prima "FX + SEL fa uscire la nota bassa", poi "usa lo stesso approccio del tono": OCT− / OCT+ cambia l'ottava, con la precisazione "con oct viene cambiata sia l'ottava del tono che quella del pizzico".
- Scelta: OCT− / OCT+ cambia l'ottava del tono e quella del pizzico FX. SEL con FX non sposta più il pizzico: `UI_FX_SEL_CENTS` è rimosso da `ui/ui.c`. Il pizzico usa `ui_pluck_cents()`, cioè `clamp(1200 · ottava, −1200, 0)`.
- Motivo dei limiti: `PITCH_PREVIEW` copre −3100..+700 cent rispetto a C4 (`tanpura/pitch_coefs.h`, 39 righe). Con offset 0 i tasti F2..G4 stanno in −1900..+700; con offset −1200 stanno in −3100..−500. Il limite superiore è 0 perché un offset positivo porterebbe G4 sopra +700. Così ogni tasto resta dentro la tabella: nessuna lettura fuori tabella.
- Effetto: con OCT+ il tono sale mentre il pizzico resta sulla nota del tasto. Il tono di riferimento arriva a G5 con OCT+ (non usa la tabella). Il pizzico non arriva a G5 senza estendere la tabella (`tools/reference/calibrate_pitch.py --upper`).
- Da confermare con ElectroNick: il clamp. La domanda (clamp oppure estendere la tabella) non ha avuto risposta; scelto il clamp.
- Alternativa rimandata: estendere la tabella verso l'alto (più flash e una nuova calibrazione). Scartata: FX + SEL che abbassa il pizzico, sostituito dalla richiesta di ElectroNick.

### 2026-11-29 — JAWARI 6 = 9 MM CONFERMATO
- Motivo: ElectroNick ha confermato "per il punto 3 va bene così con 9", cioè il valore 6 del jawari resta a 9 mm e non passa a 10 mm.
- Scelta: nessuna modifica al firmware. Il valore 6 = 9 mm è già in `tanpura/tanpura.h` (`TANPURA_JAWARI_MIN` / `ten_mm` limita `xc` a 9,1 mm in `tanpura/tanpura.c`), nelle tabelle `tanpura/pitch_coefs.h` e `tanpura/pitch_upper_coefs.h`, e in `docs/MANUAL.md` e `docs/CONTROLS.it.md`.
- Scartato: 10 mm, che supererebbe il limite di 9,1 mm imposto dal ponte.

### 2026-11-29 — KNOB DELLA HOME: ALGORITHM = BPM, KNOB1 / KNOB2 = VOLUME DI T1 / T2
- Motivo: ElectroNick: "il knob algorithm, ora non usato, cambiasse i bpm mentre il knob1 il volume del t1 e knob2 il volume di t2".
- Scelta: ALGORITHM cambia `TAAL_P_MPM` di ±1 per scatto, ±10 con SEL (come il vecchio SEL + KNOB1). KNOB1 regola `MIX_TANPURA`, KNOB2 `MIX_TANPURA2`, con clamp 0..100 nel mixer. Mappatura in `ui_frame` (`ui/ui.c`).
- Scartato: SEL + KNOB1 per i BPM e KNOB1 per il volume. La richiesta chiede esplicitamente ALGORITHM per i BPM.

### 2026-11-29 — VOLUME PROPRIO DI T2: `MIX_TANPURA2`, VERSIONE IMPOSTAZIONI 13
- Motivo: KNOB2 deve regolare il volume di T2 da solo.
- Scelta: `MIX_TANPURA2` in `mixer/mixer.h`, aggiunto prima di `MIX_NSRC` (gli ID esistenti non cambiano). In `mixer/engine.c` (`engine_render_with`) T1 e T2 sono sorgenti separate, ciascuna con guadagno 0,75. Campo `vol_tanpura2` (default 100) in `ui/ui.c`; versione 12 → 13.
- Conseguenza: le impostazioni salvate non sono più valide e tornano ai default al primo avvio.
- Scartato: un solo bus tanpura con un volume unico, che non dà volumi indipendenti.

### 2026-11-29 — 16 GOLDEN RIGENERATI PER ARROTONDAMENTO DI 1 LSB
- Motivo: il regress segnalava 16 hash cambiati dopo lo split di T1/T2.
- Misura: `4 0:tan.on=1 0:tan2.on=1` renderizzato da `3b20bab` e dall'albero di lavoro. Differenza massima 1 LSB (24 bit), 66 234 campioni su 353 280. Causa: `(tan+tan2)*3/4` contro `tan*3/4 + tan2*3/4` con troncamento intero.
- Scelta: `GOLDEN_UPDATE=1`, solo le 16 righe interessate. Il costo non cambia (peggiore 79,68 % di un core).
- Scartato: tenere la somma vecchia, che impedisce il volume indipendente di T2.

### 2026-11-29 — HELP DEI COMANDI FIRMWARE NELL'EMULATORE: NEL TEMPLATE DI FM1-BASE
- Motivo: ElectroNick: "scrivi un helper specifico sui comandi del fw (come azionare il tampura, cambiare tonalità, ecc)".
- Scelta: blocco aggiunto a `platform/fm1-base/web/emu/index.html`, prima di `<details class="speak">`, in inglese come il blocco precedente (`3b20bab`). Ogni comando è verificato contro `docs/MANUAL.md`.
- Scartato: una pagina `APP/web/emu/index.html` dedicata. È una copia di 647 righe del template, e `build_web()` in `platform/fm1-base/tools/build.py` riempie solo `{{NAME}}`, `{{ID}}` e `{{PANEL_JS}}`.
- Da decidere: spostarlo in un hook generico o in una pagina dell'app (vedi PROGRESS.md).

### 2026-11-29 — DEFAULT: T1 SU PA, T2 SU NI, FASE DI T2 AL 40%
- Motivo: ElectroNick: "rimetti default PA T1 e NI T2, e cambia 2ND PHASE default a 50%", poi corretto in "anzi 2N PHASE a 40%".
- Scelta: T1 parte da Pa (`m->first = SW_PA` in `tanpura_init`, `tanpura/tanpura.c`; `p->first = SW_PA` in `ui_settings_defaults`, `ui/ui.c`). T2 parte da Ni con fase 40% (`ENGINE_TAN2_FIRST SW_NI` e `ENGINE_TAN2_PHASE 40` in `mixer/engine.h`).
- Test: 17 golden di `tools/test/golden.txt` cambiano. Sono tutti gli scenari che si affidano al default di T1 o di T2 (es. `tan_single_A2`, `tan_Fs2_j4_Ma`, `taal_teentaal_tanpura`). Gli scenari con first e phase espliciti, o con T2 spento (es. `tan_A3_Ga_alto_sustain`), non cambiano. Regress: 0 falliti. `fw_basic`: 0 falliti.
- Scartato: fase 50%, sostituita dalla correzione di ElectroNick.

### 2026-11-29 — INDAGINE SUL BATTIMENTO NI/PA: MISURE, NESSUN CAMBIO DI SUONO
- Motivo: ElectroNick sente il battimento tra NI e PA in EQUAL e in JUST 5, e chiede la causa.
- Scelta: nessuna modifica al DSP. CLAUDE.md richiede approvazione all'ascolto prima di cambiare il suono.
- Misure: EQUAL, 4° parziale di NI contro 5° di PA, 14 cent e circa 4,4 Hz (statico, dal temperamento). JUST 5, differenza media circa 0,2 Hz, con deriva ±0,5 Hz legata all'ampiezza del pizzico. Dettagli in `PROGRESS.md`.
- Scartato come causa: il jitter (la deriva resta con `human=0 pitchvar=0`) e un salto dei rami di contatto (la traccia è continua).
- Alternative da decidere con ElectroNick: (a) JUST 5 come default, che elimina il battimento statico; (b) ridurre la deriva ampiezza-dipendente nel modello di contatto (rischio: l'opzione A è fallita); (c) accettare la deriva come ombreggiatura naturale del jawari. Spostare NI o PA di circa 14 cent in EQUAL è scartato: falserebbe il temperamento.

### 2026-11-29 — ROLLBACK DELL'OPZIONE A (CONTACT_BLEND 0) E CHIAVE `temperament=` PER IL RENDER
- Motivo: ElectroNick: "vai di rollback, il battimento c'è sempre e con le note basse il dsp non ce la fa".
- Scelta: `CONTACT_BLEND` a 0.0f in `tanpura/tstring.c`. Il codice del blend resta nel sorgente disattivato, la rimozione è da decidere. Build E908B8F3 flashato, non A6B504C3: il build ID cambia con il sorgente.
- Scartato: ricompilare esattamente A6B504C3. Richiederebbe di rimuovere il blend, e ElectroNick non ha chiesto questo.
- Chiave `temperament=equal|just5|justpyth` (o 0..2) in `tools/common/scen.c`, che imposta `DSP_P_TEMPERAMENT` su `ENG_ALL`. Scartato: un parametro per modulo, perché il motore applica già il temperamento a tutti i moduli.
- Default invariato: EQUAL.
- Verifica: il render EQUAL con la nuova chiave è identico bit per bit al render precedente. Il render JUST 5 non ha gate di precisione, perché il gate esiste solo per EQUAL. Le frequenze a singola corda confermano lo spostamento della terza NI (−5,6 Hz). Non confermano una riduzione del battimento.

### 2026-11-29 — OPZIONE A (CONTATTO): PROVA A ε=0,02 FLASHATA, MISURE NEGATIVE
- Motivo: ElectroNick ha scelto l'opzione A ("voglio la A) Regolarizzare la selezione del contatto...") e poi ha chiesto di flashare la prova a ε=0.02.
- Implementazione: transizione smoothstep di larghezza ε·sig attorno ai confini dei quattro rami di contatto in `tanpura/tstring.c` (`CONTACT_BLEND`, `contact_ramp`, `contact_blend`). Con ε=0 il codice è bit-identico alla base (`cmp`).
- Misure rispetto alla base (host):
  - residuo sulla griglia (max su 24 celle, gate 0,1 cent): base 0,049; ε=0,005 0,236; ε=0,01 0,383; ε=0,02 0,311; ε=0,05 1,370; ε=0,2 24,8.
  - jitter (std della seconda differenza su sweep di 0,01 cent), celle Sa 410 jw1 / Sa 410 jw6 / Sa −800 jw1: base 0,031 / 0,017 / 0,006; ε=0,02 0,050 / 0,006 / 0,012; ε=0,05 0,355 / 0,010 / 0,065; ε=0,2 40 / 42 / 29.
  - ε=0,02 cambia la forma d'onda (differenza RMS sul canale sinistro 0,07–0,7 relativa, da ε=0,02 a 0,05). A ε=0,2 il segnale arriva a fondo scala: il blend immette energia.
- Esito: l'opzione A NON stabilizza il contatto. Peggiora il residuo di griglia e il jitter in due celle su tre. Causa probabile: il blend interpola `sb` e `Fb` separatamente, quindi rompe `Fb = f(sb)` dentro la banda. Sulle celle sensibili la traiettoria è caotica e ogni perturbazione cambia il centroide.
- Flash (su richiesta esplicita): build B44D94EF (ε=0,02), app 446 128 B, `fm1_install.py build/teentaal.fwsc --yes` exit 0, `--info`: `FM-1_7700 [running]`. Il device ora gira la prova, non A6B504C3.
- Rollback: `CONTACT_BLEND` a 0.0f e ricompilare. Il build ID risultante va verificato: A6B504C3 non è stato ricompilato da questo albero.
- Test: `sh tools/test/run_tests.sh` exit 1, 19 golden di tanpura falliti, attesi perché il suono cambia. `golden.txt` NON riscritto: resta sulla base A6B504C3.
- Gate `verify_pitch.py --jobs 4` sulla prova (tabelle NON rigenerate): exit 1. Griglia, prima corda max 4,87 cent (1876 casi sopra 0,1), Sa 1,76 (118/162 sopra 0,1), kharaj 1,49 (47/162), PREVIEW 4,32 (565 sopra 0,5). Base A6B504C3: 0,10 / 0,05 / 0,05 / 0,46. La prova NON passa il gate.
- Alternative aperte: tenere ε=0,02 (le misure lo sconsigliano), tornare a ε=0 (base misurata meglio) o opzione C (nessun cambio di suono, 0,1 cent sui soli punti di griglia). Decide ElectroNick dopo l'ascolto.

### 2026-11-29 — RIGENERAZIONE DEL SA DI DEFAULT (A3) PER IL TANPURA SU E/F
- Motivo: richieste "vorrei avere un tampura precisissimo per E e F" e "rigenera". La diagnosi in `PROGRESS.md` mostra che E e F sono già sotto 0,06 cent con la metrica ufficiale (centroide su 4 s). Le tabelle rigenerate non cambiano E e F, ma correggono le righe Sa −400, −300, −200 (G#3, A3, A#3) per le swara 6, 7, 8, 11, 12, più le superiori +11/+12.
- Effetto: sul Sa di default A3 le tabelle precedenti erano fuori fino a 1,13 cent (swara 6–8 circa +0,7 cent, swara 11–12 circa −0,7…−0,9 cent). Quelle applicate: massimo 0,05 cent. Misura con il probe e la metrica di `calibrate_pitch.py`, script `/tmp/regen/old_vs_new.py` (scratch).
- Gate: `verify_pitch.py --jobs 4` exit 0 sulle tabelle applicate. Griglia: prima corda 0,10 cent, Sa 0,05, kharaj 0,05, PREVIEW 0,46. Fuori griglia restano i limiti già dichiarati (prima 4,31, Sa 2,46, kharaj 1,05, PREVIEW 3,35 cent).
- Golden: cambiati solo `tan_extra_strings` (sa=A3) e `taal_teentaal_tanpura`. Il suono non è ancora stato ascoltato. Flashato su richiesta esplicita ("intanto flasha il nuovo build") come build A6B504C3: pacchetto 614 938 B, app 445 436 B, `fm1_install.py build/teentaal.fwsc --yes` exit 0, `--info`: `FM-1_7700 [running]`. Il build ID cambia, quindi i settings salvati possono essere scartati.
- Finestra di misura: 4 s mantenuta, perché scelta esplicita di ElectroNick. Alternative scartate: finestra 0,5–2,5 s (rumorosa, con differenze di 1,3–2,9 cent a jawari bassi) e centroide sostenuto (da definire, in attesa della sua decisione).
- Makefile: `build-host/pitch_probe` dipende ora dai header di tabella. Prima dopo ogni rigenerazione serviva `make -B`, altrimenti il probe usava tabelle vecchie.
- Discrepanza chiarita: il device aveva B16E46EE, costruita prima di questa rigenerazione, quindi con le tabelle vecchie. Il gate di «STATO CORRENTE» si riferisce alle tabelle di 422004E9. Perché quel gate non ha colto l'errore di 1,13 cent non è verificato.

### 2026-11-29 — STATO CORRENTE: TABELLE RIGENERATE, GOLDEN RISCRITTI, BUILD 422004E9 SUL DEVICE
- Registro: rimosso il registro grande (un'ottava sotto, attivo solo con Sa ≥ F#3). Sul device era già spento (`reg = 0` forzato all'init), quindi il suono ascoltato non cambia. Scelta di ElectroNick: "scelgo 1" (solo il registro normale). Impostazioni `ui_settings_t` alla versione 12: i record precedenti vengono scartati e si parte dai default.
- Percorso float della calibrazione: `firmware_correction()` in `tools/reference/calibrate_pitch.py` (riga 68) passa al probe la correzione come la calcola il firmware (float32 di 0,01·n). Prima il generatore usava un valore double diverso. Effetto sulle tabelle: PITCH_FIRST[17][22][0] da 6058 a 6075. Dopo ogni rigenerazione il probe va ricompilato (`make -B build-host/pitch_probe`): `verify_pitch.py` usa la correzione `auto` del probe, che legge le tabelle compilate in esso.
- Tabelle rigenerate: standard (`--generate --jobs 12`, 10 206 job) e superiori (`--generate --upper --jobs 12`, 2 268 job). Gate di griglia (`verify_pitch.py`) con exit 0: prima corda massimo 0,10 cent (0 sopra 0,1), Sa 0,05, kharaj 0,05, PREVIEW 0,46 (0 sopra 0,5).
- Fuori griglia (limiti dichiarati, non gated): prima corda massimo 4,31 cent (979 casi su 2444 sopra 0,1), Sa 2,46 (91 su 200), kharaj 1,05 (43 su 200), PREVIEW 3,35 (16 su 200 sopra 0,5). Il target di 0,1 cent NON è raggiunto fuori dai punti di griglia.
- Contatto (richiesta "stabilizza il contatto"): NON modificato in quella build, perché cambiava il suono e la scelta spettava a ElectroNick. Superato dalla voce «OPZIONE A (CONTATTO)» di questa data: la prova ε=0,02 è stata flashata, con misure negative. Diagnosi: il ramo fuori contatto (`sb` in `tanpura/tstring.c`) non causa il jitter in float. La forma stabile coincide con l'originale entro 0,01 cent in float e a 2·10⁻⁵ relativo in double a 4 s. Le traiettorie in double divergono da perturbazioni di 1e-10 in circa 1 s (esponente di Lyapunov ~8/s). In float32 compaiono gradini di 0,1–0,2 cent. Meccanismo non identificato.
- Misura: finestra di 4 s (`MEASURE_SECONDS = 4.0`). Su una stessa cella la correzione cambia molto con la finestra: −1,04 cent a 2,5 s, +0,51 a 4 s, +0,006 a 6 s.
- Golden: riscritti con `GOLDEN_UPDATE=1 sh tools/test/run_tests.sh` dopo la rigenerazione, su richiesta esplicita. Esito: 0 failed, costo peggiore 79,68 % (budget 85 %). I golden riflettono un suono non ancora ascoltato.
- Test `tan_G4_modes`: soglia 220 → 125 modi. Al Sa alto il modello ora suona l'ottava normale, mentre il registro grande dava oltre 220 modi.
- Build 422004E9: app 445 436 B, pacchetto 614 938 B, sha256 `7426d436…2097`, margine slot 136 128 B (sopra il limite di 100 KB). Flash con `fm1_install.py build/teentaal.fwsc --yes` dal venv `~/.venvs/teentaal`: exit 0, `FM-1_7700 [running]`.
- Alternative aperte (decide ElectroNick): A) regolarizzare la selezione del contatto (cambia il suono, serve ascolto); B) isteresi sulle transizioni di contatto (cambia il suono, serve ascolto); C) mantenere la fisica, accettare 0,1 cent solo sui punti di griglia e dichiarare i limiti fuori griglia (stato attuale, nessun cambio di suono); D) cambiare la misura, finestra o stimatore (cambia la definizione di intonazione).

### 2026-11-29 — MARGINE DI FLASH DELLO SLOT: LIMITE A 100 KB
- Il margine libero minimo dell'immagine nello slot app passa da 150 KB a 100 KB, su richiesta di ElectroNick. Le voci precedenti che citano 150 KB sono superate da questa.
- Il build non verifica il margine: `platform/fm1-base/tools/build.py` controlla solo che l'immagine stia nello slot (`APP_SLOT`, 581 564 B). Il limite è una regola di progetto, scritta in `CLAUDE.md`, `docs/DEVELOPMENT.md` e `PROGRESS.md`.
- Motivo: una terza colonna di compensazione di pitch (circa 5 KB) con 150 KB di regola avrebbe portato il margine barlow (150 416 B) sotto il limite (circa 145 KB). Con 100 KB la colonna entra senza deroga.
- Alternativa scartata: mantenere 150 KB e chiedere una deroga per ogni colonna in più.

### 2026-11-29 — FONT DI DEFAULT BARLOW PER IL BUILD TARGET
- Il build target usa il font di default di `platform/fm1-base/tools/gen_font.py` (`X0X_FONTSET=barlow`). Serve libraqm (Homebrew) e Pillow con raqm. Il wheel PyPI 11.3.0 non include raqm, quindi Pillow è stato ricompilato da sorgente nel venv `~/.venvs/teentaal`.
- Il primo flash (F4B7CC09) è stato fatto con `X0X_FONTSET=terminus` per assenza di libraqm. È stato sostituito con il reflash barlow, autorizzato da ElectroNick.
- Alternativa scartata: terminus (bitmap, dimensioni 12/16/24/32). Resta disponibile solo come override di `X0X_FONTSET`.

### 2026-11-29 — JAWARI PER GRUPPO DI CORDE NEL MENU ENV, SCALA 1–6 (4–9 mm)
- Menu ENV: ENV apre la pagina JAWARI su T1, ENV di nuovo passa a T2, HOME torna alla pagina principale. KNOB1 FIRST NOTE (corda 0), KNOB2 EXTRA NOTE (corda 4), KNOB3 SA HIGH (2 STRINGS, corde 1–2), KNOB4 SA LOW (corda 3). La schermata principale non mostra più J, e ALGORITHM non controlla più il jawari.
- Scala: valore v = distanza di contatto (3 + v) mm, quindi 1…6 = 4…9 mm, con xc limitato a 9,1 mm. Sostituisce 0/25/50/75/100 (4–8 mm) della voce 2026-11-26. Impostazioni salvate: 0→1, 25→2, 50→3, 75→4, 100→5, con la stessa distanza fisica. Default 4 (7 mm).
- Il 10 mm della richiesta iniziale è diventato 9 mm (ElectroNick: "fai 6 = 9 mm, ten_mm = limita xc a 9,1"). Il 100 vecchio va a 5 (8 mm), default applicato: l'alternativa 6 (9 mm) resta da confermare.
- Compensazione di pitch: due colonne calibrate (valore 1 = 4 mm, valore 6 = 9 mm), interpolate linearmente per 2–5. Motivo: una terza colonna costa circa 5 KB di flash sul margine di 150 KB dello slot.
- Errore misurato al valore 4 (7 mm): mediana 0,45 cent, p90 1,2, p99 2,0, massimo 4,8, con 94 % dei casi positivi. Il target di 0,25 cent NON è raggiunto. Scartati: terza colonna a 7 mm (più accurata, costa flash) e peso fisso 0,70 (stima mediana 0,17 cent, ma non ri-misurata).
- Calibrazione del pitch: il limite di 0,6 cent è stato respinto da ElectroNick ("non approvo"). Target per le corde: 0,1 cent. Per le celle PREVIEW il gate resta 0,5 cent (approvato).
  - Causa del salto di circa −1,3 cent: il cutoff della serie di modi in `tstring_coefs` a fmax = 6 kHz (corda 0). Rimedio approvato: taper di 200 Hz su fmax (`TAPER_HZ` in `tanpura/tstring.c`). Effetto all'ascolto: fino a −11,8 dB tra 5,5 e 6,5 kHz su alcune celle a Sa basso.
  - Tabelle a 0,01 cent (`TABLE_SCALE = 100`), scansione locale ±0,3 cent più fallback ±1,5 cent. Verifica fuori griglia: FALLISCE (1516 casi su 4388 sopra 0,1 cent sulla prima corda, massimo 1,95).
  - Misura: il suono udibile di ogni pluck dura circa 2,5 s (l'rms oltre i 2 s è silenzio, e le finestre lì danno valori spuri). Sulla prima pluck (0–2,5 s), a correzione 38,10, centroide +3,4…+3,9 cent e picco +4,0 cent. Il centroide su 6 s dà +0,1 cent perché mescola le due pluck (la seconda a circa 5–6 s) con la finestra di Hann su 6 s. Le tabelle sono calibrate su quel valore 6 s, quindi la prima pluck risulterebbe circa 3,5 cent sopra il target. Nello sweep di correzione la riga dominante della prima pluck scende di circa 1 cent per cent di correzione (da +7 a +3 su 34,5–38,5), ma le finestre da 0,5 s hanno risoluzione di circa 10 cent, quindi non dimostrano il jitter.
  - Causa del jitter non isolata. In double la risposta è sensibile a 1e-5 cent (divergenza a circa 14 ms), quindi non è un arrotondamento float32, né fastmath (il build double usa libm esatta). Ipotesi da verificare: il jitter del valore a 6 s deriva dal mescolamento delle due pluck, non da una deriva del suono. Sospetto secondario: contatto ponte non lineare in `tstring_run`.
  - Criterio di misura: ElectroNick ha prima approvato la finestra di 6 s ("centroide 6 secondi va bene"), poi l'ha sostituita con 4 s, senza mescolare due pluck ("anzi metti lo stimatore su 4 secondi, senza ovviamente mescolare due pluck"). `MEASURE_SECONDS = 4.0` in `tools/reference/calibrate_pitch.py`. Il 4 s copre solo la prima pluck (il suono dura circa 2,5 s), quindi il valore di 6 s, che mescolava le due pluck, non è più il criterio.
  - Risultato con le tabelle a 4 s: sui punti esatti della tabella le corde passano 0,1 cent per costruzione; le PREVIEW passano 0,5 (massimo sul punto 0,49). Verifica fuori griglia FALLITA (`verify_pitch.py`): prima corda 1410 su 4388 casi sopra 0,1 cent (massimo 4,31); Sa 84 su 200; kharaj 42 su 200; preview 22 su 200 sopra 0,5 (massimo 2,62). Sulla griglia di semitoni la prima corda ha 2 casi su 5832 sopra 0,1 (massimo 0,33, swara 16 e 17, dove il blend FLAT/SHARP è lineare tra i passi di shift).
  - Diagnosi: l'interpolazione lineare della correzione tra i punti Sa non è liscia, con salti di 1–5 cent tra Sa vicini. Float32 e double danno correzioni diverse allo stesso valore (+1,306 contro +0,679 a 38,22), quindi la sensibilità non è solo arrotondamento.
  - Test dei rami di contatto (copia scratch con contatore, sweep di 0,32 cent): i cambi di ramo sono frequenti in tutte le celle (30k–53k), quindi il conteggio non distingue le celle caotiche. L'ipotesi dei rami di contatto in `tstring_run` come causa resta non confermata e non esclusa. Il caos dipende dal Sa: a Sa 410, jitter (deviazione standard della seconda differenza) 0,65 cent con jawari 1 e 0,32 con jawari 4, pendenza −0,2 e −0,5 cent/cent. A Sa −1600, jitter 0,002–0,009 con jawari 1 e 4, pendenza −1,01. Causa del caso Sa 410 non trovata.
  - Alternative aperte: i numeri fuori griglia di questa voce sono superati. Vedi la voce 2026-11-29 «STATO CORRENTE», sopra.

### 2026-11-29 — SILENZIO DELLA CORDA A CORREZIONE ~30 CENT: COEFFICIENTI STABILI (tstring.c)
- Causa: con θ ≈ π il termine 1+cos θ cancella in float (`fm_cosf` ha errore assoluto ~1e-6). Il denominatore va a 0, il coefficiente diventa inf, il NaN si propaga e l'uscita lo converte in 0, cioè silenzio. Esempio: Sa con correzione 29,90 cent, modo 54 della corda 0, blocco 0.
- Fix: den = omR² + 4Rg², con h = sin(θ/2) e g = cos(θ/2). Il retune risolve (b+2)R² + 2bcR + (b−2) = 0 con un fallback limitato.
- Verifica: 0 coefficienti non finiti (HEAD: 2 con valori accordati, 11 con retune). Errore del percorso random-walk 0,0 contro 8,4·10⁻³ di HEAD.
- Effetto collaterale: i coefficienti a passo normale cambiano solo per modi ≥ ~10,9 kHz, vicino al Nyquist della corda (~11 kHz). Caso peggiore −19 % sul coefficiente di un modo a 11 026 Hz per f1 = 261,6 Hz, dove HEAD era nella zona di cancellazione. Cambiano tutti i 19 hash golden del tanpura. L'effetto all'ascolto non è stato giudicato.
- Scartato: aritmetica double (vietata da CLAUDE.md).

### 2026-11-29 — LIVELLO PER SA E PER GRUPPO: ASSE SA EFFETTIVO E RI-ANCORAGGIO A −23,5 dBFS
- `LEVEL_SA` usa il Sa effettivo (nominale + offset di registro), come `level_targets` e `pitch_compensation`. Il vecchio `level_grid.py` etichettava le colonne con il Sa nominale, quindi le tabelle erano associate al Sa sbagliato.
- `GROUP_DB` applicato per gruppo. `LEVEL_DB` ri-ancorato a −23,5 dBFS RMS al valore 4: da {3,7; 1,8; 2,1; 2,4; 3,7; 4,6} a {6,4; 4,9; 4,9; 4,0; 5,5; 11,7}.
- Verifica tutti-gruppi, registro spento: ogni Sa effettivo entro ±0,1 dB da −23,5. Picchi −3,0…−8,1 dBFS, nessun clipping.
- Residui aperti: (a) registro acceso, Sa nominale 700 (effettivo −500): spread 2,85 dB, causato da `high_sa` in `tanpura_string_par`, che usa il Sa nominale come nella decisione 2026-11-17 (commit 00e21c8). Con il Sa effettivo lo spread scende a 0,25 dB, ma cambia il DSP con registro acceso: decide ElectroNick. (b) Nominale −600 (effettivo −1800): valore 6 circa +1,85 dB, causa non verificata, probabilmente l'interpolazione fra i punti −1900 e −1500.

### 2026-11-29 — STRUMENTI E TEST ALLA SCALA 1–6
- `pitch_grid.py`: `JAWARI` = 1…6. La chiave `tan.jawari` senza indice non esiste (`scen.c` accetta solo `tan.jawari0..3`), quindi era un bug: ora imposta le quattro corde. Anteprima in mm: (3 + v).
- `verify_pitch.py`: valori (1, 6), cioè le due colonne calibrate.
- `deliver2b.py`: 50→3, 0→1, 100→5, nomi file aggiornati. Non eseguibile su macOS perché `tanpura_var.c` include `linux/perf_event.h`.
- `tanpura_stress.c`: jawari {1, 6}. Il retune ora scorre 1–6. Il vecchio `k·37 % 101` veniva limitato a 6 e copriva solo gli estremi.

### 2026-11-26 — TANPURA PITCH VAR: variazione di pitch per pizzico, separata da IRREG.
- Nuovo parametro `TANPURA_P_PITCHVAR` 0–100, comune a T1/T2 ma con sequenze casuali indipendenti. Default 10%:
  deviazione massima circa ±1 cent; 100%: circa ±10 cent.
- Il valore viene applicato solo quando la corda riceve un nuovo pizzico. I coefficienti della frequenza modale sono
  ricalcolati con lo stesso smorzamento e contatto jawari; FINE, Sa, registro e anteprime FX restano invariati.
- Il parametro è separato da `TANPURA IRREG.` (timing e dinamica), così la variazione di pitch può essere disattivata
  indipendentemente con 0.
- Record impostazioni v9. Il salvataggio conserva il nuovo valore; i record precedenti partono dai nuovi default.

### 2026-11-26 — FINE della prima corda separato T1/T2; fase T2 20% (richiesta di ElectroNick)
- `FINE: 1ST STRING` diventa `FINE: 1ST STRING T1`. La riga successiva `FINE: 1ST STRING T2` scrive direttamente
  sul parametro FINE della prima corda del secondo tanpura.
- T1 non propaga più il proprio FINE 0 a T2. EXTRA, Sa seconda/terza e kharaj continuano a essere condivisi, e i
  relativi parametri restano propagati.
- La fase predefinita di T2 resta 20%, come prima.
- Record impostazioni v10 con campo `tan2_fine0`; i record precedenti vengono scartati. SAVE conserva i due FINE
  separatamente. Questa build parte quindi dai default 0/0 e fase 20%.

### 2026-11-26 — Jawari separato T1/T2, cinque passi 0/25/50/75/100
- ALGORITHM senza modificatore cambia solo il jawari di T1; con FX premuto cambia solo quello di T2.
- Ogni scatto cambia un gradino da 25. Il valore fisico del filo è 4, 5, 6, 7 o 8 mm.
- Le tabelle di compensazione restano calibrate a 75/100: 0/25/50 usano estrapolazione lineare, 75/100 sono invariati.
- Il setting è salvato separatamente (`tan2_jawari`) nel record impostazioni v10; default 75 per entrambi.
- La schermata principale mostra J0/J25/J50/J75/J100 per T1 e T2. PH e CYC sono rimossi dalla riga T2.

### 2026-11-26 — Tabelle del tanpura: griglia Sa a 27 punti, gate 0,31 cent, limite di verifica 0,25 cent (opzione B di ElectroNick)
- Causa degli errori di intonazione: gap di 200–300 cent sulla colonna Sa (350 mancante); righe FLAT/SHARP upper con blend lineare ±200; clamp inferiore per swara 0–1 quando nota+ref < 0.
- Scelta: griglia Sa a 100 cent, −1900..700 (27 colonne), 350 tolto. Limite di verifica 0,25 cent, 0,5 per le anteprime FX (misura del centroide su 6 s). Gate di calibrazione 0,31 cent sul punto di griglia, accettato da ElectroNick per un punto a −0,3133.
- Non risolto: reg 1 con Sa negativo non calibrata (0,82 cent); errori fuori griglia fino a 2,4 cent (ipotesi: interpolazione lineare in Sa). Righe sotto 0 cent e limite ±50 per upper non ancora fatti.
- Alternative scartate: 0,5 cent come limite generale (ElectroNick ha chiesto 0,25). Griglia a 10 cent: non valutata sul budget flash.

### 2026-11-26 — Estensione di PITCH_PREVIEW a −3100..+700: FX + SEL sui tasti 0–11 (richiesta di ElectroNick)
- Nota del 2026-11-29: il motivo "FX + SEL" è superato (vedi la voce in cima), ma l'estensione resta necessaria: con il pizzico che segue OCT, i tasti 0–11 a offset −1200 cadono in −3100..−1900.
- Con FX + SEL i tasti 0–11 (F2–E3) cadono a −3100..−2000 cent rispetto a C4 (F1..E2, 43,65–82,41 Hz). La tabella
  copriva −1900..+700 e `pitch_compensation` si fermava al bordo: quelle note non erano misurate.
- `PITCH_PREVIEW` e `PITCH_PREVIEW_LARGE` passano da 27 a 39 righe. Le 27 righe precedenti sono invariate (offset 12).
  Offset firmware +3100 (`pitch_compensation` in `tanpura/tanpura.c`). Tutte le altre tabelle sono byte-identiche.
- Calibrazione: `calibrate_pitch.py --generate --jobs 4`, 2898 job, residuo massimo ai punti di griglia 0,31 cent.
- Verifica delle note nuove (`−3100..−1900`, 27 Sa, due registri, due jawari, 108 casi per nota): massimo 0,16 cent,
  nessun caso sopra 0,5 cent. `tan_preview_F1` misura +0,33 cent.
- Regressione: un solo FAIL, `tan_preview_G4_large` (+6,96 cent, già noto). Hash golden invariati. Host: 226 ok, 0 FAIL.
- Controllo completo (`verify_pitch.py --all-notes`, log `build-host/verify_pitch.log`): casi sopra 0,5 cent in tutte
  le categorie (`first` 71 casuali / 35 a griglia, `preview` 13 / 41, `sa` 9 / 2, `kharaj` 11 / 3). Il massimo è
  2,39 cent (`preview`, nota +700, Sa −1815, A4 4320). Il log mostra solo i 50 casi più alti, quindi non dice se ce ne
  siano sulle note nuove. Su quelle il controllo mirato dà zero casi sopra 0,5 cent (`build-host/verify_new_rows.log`).
  Il controllo esce con codice 1. Il limite di 0,5 cent non è stato cambiato.
- Causa degli errori non ancora chiusa. Per i casi a griglia (Sa multipli di 100) gli errori sopra 1 cent sono su Sa
  non di colonna (−1400, −1300, −1100, −200, −100, 100), dove `PITCH_STANDARD_SA` (non uniforme) è interpolato
  linearmente. Ma nel run casuale `first` supera 1 cent anche su colonne esatte (Sa 0, 350, 500), con A4 e fine diversi
  da 4400 e 0. Quindi l'interpolazione non spiega tutto. Non ho ancora verificato la causa (ipotesi: ramo flat/sharp di
  `PITCH_FIRST` o asse `fine`). Questo punto va chiarito prima di decidere il limite.
- Scelte aperte per ElectroNick: fissare la causa e correggerla, oppure infittire le colonne Sa, oppure accettare il
  residuo e alzare il limite (errori fino a circa 2,4 cent).
- Alternativa scartata: tabella separata solo per F1..E2. Un'unica tabella con offset è più semplice e usa la stessa
  interpolazione.

### 2026-11-26 — Tono di riferimento assoluto sui 27 tasti (richiesta di ElectroNick)
- Il tasto da solo suona la nota del tasto (F2–G4) in modo assoluto, non lo swara rispetto al Sa: stesso tasto, stessa
  nota, qualunque sia il Sa. ElectroNick ha scelto `mapping = abs` e `low_keys = keep` (intonazione vera anche dove
  l'altoparlante è debole).
- Tasto k = (k − 19) · 100 cent sopra C4, da −1900 a +700 (`REFTONE_NOTE_MIN/MAX`). Il calcolo è
  `tuning_hz(t, nota − sa_cents + 1200 · oct)`, quindi la nota non dipende dal Sa.
- Temperamento equabile, come il pizzico FX. L'impostazione TEMPERAMENT non si applica ai tasti.
- OCT− / OCT+ sposta la nota del tasto di ottave, da −3 a +3, senza clamp. A OCT−3 F2 sta a circa 11 Hz, quasi
  inudibile; i tasti più bassi scendono sotto il DO0 (da qui la divisione per difetto in `ui_note`). Da confermare.
- La riga TONE mostra il nome della nota con l'ottava mentre un tasto è tenuto, poi lo swara come prima. Non si
  salva nulla di nuovo: la nota dei tasti non è un'impostazione.
- Alternative scartate: tono relativo al Sa (la versione precedente, udibile solo sulle 12 note centrali); clamp di OCT
  alle ottave del tasto (l'ottava resta un'azione esplicita).

### 2026-11-26 — FX + SEL: pizzico di un'ottava sotto, Sa invariato (SUPERATA il 2026-11-29)
- **Superata**: FX + SEL non sposta più il pizzico; la sua ottava è quella di OCT (vedi la voce del 2026-11-29 in cima).
- Con FX e SEL insieme il pizzico FX suona un'ottava sotto (`UI_FX_SEL_CENTS = −1200`). Il pizzico non cambia Sa.
  SEL premuto con un tasto continua a impostare Sa.
- Ipotesi da confermare con ElectroNick: Sa invariato con FX + SEL.
- I tasti F2–E3 (0–11) con FX + SEL cadono sotto −1900 cent, fuori dalla tabella originale. Superato dall'estensione di
  `PITCH_PREVIEW` a −3100 (voce del 2026-11-26 più in alto): quei tasti ora sono misurati in host.

- Alternativa scartata: FX + SEL che cambia Sa (si confonderebbe con SEL + tasto).

### 2026-11-25 — Cutoff del tanpura a 1× (6000/8000/3000 Hz) con cap di 80 modi
- **Decisione**: `fmax` torna ai valori del commit (6000/8000/3000 Hz, cutoff 1×). Il cap dei modi resta a 80 (`TANPURA_MAXM`). ElectroNick ha ascoltato il firmware su device con questa configurazione e ha confermato: "regge tutto".
- **Misure**: costo peggiore del modello host 79,68 %, contro 84,72 % con 1,5× e cap 80. Con 2× e cap 80 il costo sale a 86,73 %, sopra il 85 %, quindi 2× è scartato. Sul device ElectroNick ha riportato CPU 99 con E3 (in precedenza E3 dava 105 %). Il tipo di lettura (CPU0 o TANPURA MEAN) non è stato specificato: da confermare.
- **Stato noto**: 16 hash golden diversi da `golden.txt` (il cap è cambiato, non ancora rigenerati). 23 controlli di intonazione fuori di 5–11 cent: le tabelle `pitch_coefs.h` e `pitch_upper_coefs.h` sono calibrate su un cutoff diverso e non sono ancora rigenerate.
- **Aperto**: `TANPURA_MAXM` è ancora un hook `#ifndef` sperimentale in `tanpura.h`. Va trasformato in costante fissa o tabella per registro. Il costo per Sa non è ancora spiegato dal modello (vedi la decisione del 2026-11-25 sotto).
- **Alternative scartate**: 1,5× con cap 80 (84,72 %, margine troppo ridotto); 2× con cap 80 (86,73 %, sopra il budget).

### 2026-11-25 — Budget del tanpura riportato all'85 % (il 105 % non regge sul device)
- **Decisione**: `BUDGET_TANPURA_PCT` torna a 85 % (regress.c) e CLAUDE.md §6 torna a 85 %. Il limite a 105 % non è sostenibile: il dispositivo non regge il carico.
- **Stato**: con il limite a 85 % il tanpura sfora in quasi tutti gli scenari (stima 75–101 % del secondo core; peggiore 100,83 %). Il tanpura va ridotto di circa il 16 % nel caso peggiore, con modifiche al DSP da approvare allo step 2b.
- **Alternative scartate**: tenere 105 % (il device non regge); rimuovere il controllo di costo dal test (non accettabile).

### 2026-11-24 — Jawari a valori discreti 0, 25, 50, 75, 100; valore per nota da ElectroNick
- **Decisione**: il jawari usa le cinque colonne delle tabelle (0, 25, 50, 75, 100). Il valore per ogni nota lo fornisce ElectroNick. Fino ad allora il controllo resta in UI a cinque scatti. Nessuna modifica al codice in questo passo.
- **Motivazione**: le colonne esistono già, quindi niente tabelle nuove. Un jawari fisso per nota toglie l'interpolazione sull'asse jawari, che è una possibile causa dell'errore fuori griglia (4,88 cent al massimo su 5.948 prove). La causa non è ancora verificata.
- **Scartato per ora**: scegliere io il valore per nota (decide ElectroNick); togliere il controllo dalla UI (resta finché ElectroNick non decide).
- **Nota**: la richiesta dice "4 valori" ma elenca cinque valori. Uso i cinque elencati.
- **Target**: ±0,5 cent obbligatorio, ±0,1 cent se possibile.

### 2026-11-21 — TEMPERAMENT: EQUAL / JUST 5 / JUST PYTH, prima riga dell'EDIT
- **Decisione**: nuova prima riga EDIT con tre opzioni. EQUAL resta il default e produce lo stesso suono di prima. Il Sa non cambia mai. Seguono la scelta la prima corda e la corda aggiuntiva di entrambi i tanpura, e il tono di riferimento (ARP e tasto da solo). Il pizzico FX dalla tastiera resta equabile, perché usa cents assoluti. Il tabla salva il campo senza usarlo.
- **Tabelle** (cents sopra il Sa, dal Re al Ni): 5-limit 16/15, 9/8, 6/5, 5/4, 4/3, 45/32, 3/2, 8/5, 5/3, 9/5, 15/8. Pitagorica 256/243, 9/8, 32/27, 81/64, 4/3, 729/512, 3/2, 128/81, 27/16, 16/9, 243/128. La deviazione dall'equabile arriva a circa ±18 cent.
- **Compensazione**: `pitch_compensation` è indicizzata sull'altezza richiesta, non sullo swara. Così la deviazione JUST entra nella correzione delle tabelle di intonazione, invece di essere sommata dopo.
- **Motivazione**: ElectroNick ha chiesto la scelta fra le due tradizioni giuste, con EQUAL come comportamento attuale. Le due JUST sono le più usate nella pratica.
- **Impostazioni**: versione 5. Il build id cambia, quindi i settaggi precedenti vengono scartati al primo flash, come da politica.
- **Scartato**: spostare anche il Sa con il temperamento (ElectroNick: il Sa non cambia); applicare JUST al pizzico FX (modifica non richiesta); una sola opzione JUST (ElectroNick ha chiesto le due).
- **Da verificare all'ascolto**: quale delle due JUST suona meglio sul tanpura reale.

### 2026-11-21 — FINE del secondo tanpura segue il primo (righe "2ND: FINE" rimosse)
- **Decisione**: le cinque righe "2ND: FINE" sono state tolte. Il secondo tanpura usa i FINE del primo. `ENG_TANPURA` inoltra a `tanpura2` tutti gli id tranne FIRST, PHASE, EXTRA e MUTE, quindi l'accordatura fine è già condivisa. `tan2_fine` non esiste più nelle impostazioni.
- **Motivazione**: richiesta esplicita di ElectroNick ("si useranno quelli legati ai settaggi già presenti per il Tampura 1").
- **Scartato**: mantenere cinque righe FINE per il secondo tanpura (il comportamento precedente); una sola riga FINE dedicata al secondo.
- **Effetto sui settaggi**: la struttura `ui_settings_t` cambia, quindi il build id cambia e i settaggi precedenti vengono scartati al primo flash, come da politica.

### 2026-11-21 — SEQ a quattro stati con MUTE, senza interruzione del ciclo
- **Decisione**: SEQ alterna quattro stati: entrambi accesi; secondo in MUTE (il primo suona); primo in MUTE (il secondo suona); entrambi spenti. Il MUTE porta il guadagno a zero con una rampa di 20 ms. Le corde continuano a suonare durante il MUTE, così il ciclo resta in fase quando il tanpura torna udibile. Il MUTE non è salvato nelle impostazioni: si azzera allo spegnimento e all'avvio. Nella schermata principale compare MUTE al posto di ON.
- **Motivazione**: il MUTE deve restare un comando di sessione, senza cambiare la configurazione. Il ciclo di pizzico deve restare allineato fra i due tanpura: se il secondo ripartisse dal primo pizzico alla riaccensione, non sarebbe più in fase con il primo.
- **Scartato**: taglio netto del segnale (produce un click); fermare il ciclo del tanpura in MUTE (la riaccensione lo farebbe ripartire fuori fase); una riga MUTE separata nell'EDIT (il comando richiesto è sulla SEQ); salvare il MUTE nelle impostazioni (una sessione di pratica non dovrebbe riaprirsi con un tanpura muto).
- **Da verificare all'ascolto**: l'assenza di click con la rampa di 20 ms. Il test host verifica il silenzio, non la qualità percepita.

### 2026-11-21 — Ordine delle righe EDIT dei due tanpura
- **Decisione**: "2ND: FIRST STRING" e "2ND: EXTRA STRING" stanno subito sotto "EXTRA STRING", come richiesto. Le cinque FINE vengono dopo, poi "2ND: PHASE". Le righe dell'EDIT passano da 25 a 20.
- **Motivazione**: le impostazioni del secondo tanpura stanno vicine a quelle del primo; le FINE, condivise, sono un blocco unico.
- **Assunzione da confermare**: "2ND: PHASE" non era stato indicato. È messo dopo le FINE, per tenere le impostazioni proprie del secondo tanpura in un solo gruppo. Alternativa: subito sotto "2ND: EXTRA STRING".

### 2026-11-20 — Ciclo di pizzico condiviso, prima riga dell'EDIT
- **Decisione**: un solo PLUCK CYCLE per entrambi i tanpura, prima riga dell'EDIT (`ROW_CYCLE` = 0). La riga
  `2ND: PLUCK CYCLE` è stata tolta e `tan2_cycle` non esiste più nelle impostazioni. `ui_edit_step(ROW_CYCLE)` scrive
  su ENG_TANPURA e copia su ENG_TANPURA2; `ui_settings_apply` applica il valore a entrambi.
- **Motivazione**: richiesta di ElectroNick. Il ciclo è un parametro comune di sessione; tenerlo in due righe permetteva
  di impostare valori diversi per i due tanpura senza un motivo musicale.
- **Scartato**: due cicli indipendenti, una riga per tanpura (il comportamento precedente); una riga comune in fondo
  all'EDIT (ElectroNick ha chiesto la prima posizione).
- **Effetto sui settaggi**: il record v4 cambia dimensione (manca `tan2_cycle`), quindi i record precedenti vengono
  scartati dal controllo di dimensione e di `build`. Il build di questo step è `43A2407D`; il precedente era `BFE9E738`.
- **Limite di test**: lo scenario `tan.cycle` imposta solo ENG_TANPURA, quindi ENG_TANPURA2 resta al valore di default.
  Non tocca il firmware; da sistemare se uno scenario deve controllare il secondo tanpura.

### 2026-11-20 — Ciclo fino a 60 s, FINE per la extra, impostazioni v4
- **Ciclo**: 25..600 decimi di secondo (2,5–60 s). Il valore arriva a 60 s, dato che serve per accordare le corde.
  Passo 0,1 s fino a 10 s, poi 1 s. I tempi relativi delle corde restano quelli attuali (no slot uguali).
- **Motivazione del formato v4**: il ciclo era un `uint8_t` (massimo 25,5 s) e `fine[]` cambiava dimensione. Entrambi
  spostano gli offset, quindi serve un layout nuovo.
- **Nessuna retrocompatibilità** (richiesta di ElectroNick): il caricamento accetta solo un record v4 della dimensione
  attesa e con `build == FM1B_BUILD`. Ogni altro record viene scartato e si parte dai default. Il codice di lettura
  v1–v3 e il file di test della migrazione sono stati rimossi.
- **Chiave di scarto**: `FM1B_BUILD` è l'hash dei sorgenti dell'app, di `device/`, `include/` e del chip (`build_id()`
  in `platform/fm1-base/tools/build.py`). Un build con sorgenti modificati scarta i settaggi; reflashare un build
  identico li conserva. Scartare a ogni flash richiederebbe che l'installer cancelli lo storage, ma `fm1_install.py`
  è di fm1-base, che non si modifica.
- **FINE per la extra**: indice 4 di `TANPURA_NFINE` (ora 5), con la stessa scala ±50 cent delle altre corde.
- **Ordine**: EXTRA STRING subito sotto FIRST STRING, perché è la corda che viene pizzicata per seconda. Stessa regola per 2ND: EXTRA STRING sotto 2ND: FIRST STRING.
- **Scartato**: slot di tempo uguali per ogni nota, rifiutato da ElectroNick nella domanda di conferma.
- **Scartato**: estendere `ui_settings_t` in place senza un layout nuovo. Sposterebbe i campi dei record esistenti.

### 2026-11-20 — Taratura dell'intonazione sul ciclo effettivo
- Le correzioni sono generate dal DSP effettivo, con il pizzico schedulato dal ciclo e i filtri del corpo. La misura
  è il centroide di potenza entro ±80 cent dalla fondamentale, fra 0,5 e 2,5 s dopo il pizzico: è una convenzione
  riproducibile, non una garanzia che coincida sempre con l'altezza percepita.
- Due tabelle generate, in decimi di cent, coprono 5.830 configurazioni per Sa, jawari, registri e profili distinti
  di prima/extra, Sa, kharaj e anteprima. Le corde alte mantengono la loro geometria quando variano La e accordatura
  fine: interpolare fra swara accorciati diversi produceva errori. Il lookup avviene solo preparando i coefficienti.
- Il generatore parte da correzione zero, senza usare la tabella precedente come riferimento. Il più grande residuo
  sui punti di calibrazione è 1,50 cent. In 5.948 prove fra tutti i 26 Sa cromatici, registri, swara, jawari e valori
  fuori griglia il massimo è 4,88 cent. Interpolazione e modello non lineare non garantiscono lo stesso errore per ogni
  combinazione continua.
- Scartati un abbassamento globale di 30 cent, non riscontrato nelle configurazioni G3 misurate, e un'unica curva per
  corde con geometrie e taglio dei modi diversi.

### 2026-11-20 — Compensazione dell'intonazione del tanpura — **superata dalla revisione sopra**
- I contatti del modello al ponte e al filo spostano il picco rispetto al modo libero; uno scarto fisso non basta
  perché dipende dalla nota, dalla geometria della corda e dal jawari.
- La frequenza interna viene corretta interpolando in cent le misure per Sa, jawari e profilo della corda, incluse le
  corde alte accorciate, il kharaj e l'anteprima. L'accordatura fine resta applicata alla nota richiesta.
- I render a E3 per Pa, Ni e Ma alto risultano entro un cent nel tratto 1,0–4,9 s. Il test della forza grezza del Ma
  alto misura +5,92 cent nel tratto 0,5–2,5 s, oltre il limite di 5 cent: la differenza tra misure va approfondita.
  Gli hash audio precedenti non sono ancora aggiornati dopo il cambio intenzionale del suono.
- `tools/reference/pitch_grid.py` misura ora i residui usando il renderer compensato; il profilo di anteprima usa invece
  il modello grezzo senza compensazione. I residui del renderer non rigenerano direttamente le tabelle originali.

### 2026-11-26 — Tono di riferimento: il tasto imposta lo swara, OCT l'ottava (richiesta di ElectroNick)
- Tasto da solo: imposta lo swara e accende il tono. L'ottava è quella impostata con OCT− / OCT+, non quella della
  posizione del tasto.
- Range di OCT: da −3 a +3 rispetto al Sa (`REFTONE_OCT_MIN/MAX`). Scelta di ElectroNick (opzione "pm3").
- Motivo: ogni pressione di un tasto salvava l'ottava e la ripristinava al rilascio. Un OCT premuto mentre si teneva un
  tasto andava perso. Ora il tasto non tocca l'ottava, quindi OCT resta.
- Alternative scartate: il tasto che imposta anche l'ottava (comportamento precedente, con OCT perso durante la
  pressione); OCT limitato a ±1 (troppo poco per i tasti F2–G4 con Sa a F2).
- Il comando SEL + OCT (cambio di Sa di un'ottava) non cambia.

### 2026-11-26 — Anteprima FX su tutti i 27 tasti, F2–G4 (richiesta di ElectroNick)
- Superato in parte: l'estensione del 2026-11-26 (più in alto) porta `PITCH_PREVIEW` a −3100..+700 (39 righe, offset
  +3100). Il testo qui sotto descrive lo stato precedente.
- FX + un tasto qualsiasi pizzica una corda alla nota del tasto. `PITCH_PREVIEW` copre −1900..+700 cent rispetto a C4
  (27 righe), offset firmware +1900, range UI 0..26. Tabelle rigenerate con `calibrate_pitch.py`: residuo 0,31 cent.
- Questa voce supera per il range la voce "Anteprima FX: nota del tasto, quattro voci" (B2..C#4).
- Metrica aperta: `tan_preview_G4_large` (regress) misura +6,96 cent contro tolleranza 5. Il centroide di 6 s legge circa
  0 per tutte le configurazioni. Il picco per secondo legge circa +2 cent per le note standard e circa +7 cent per LARGE
  a Sa 500–700, stabile nel tempo. Tabelle, metrica e soglia non sono cambiate: ElectroNick ascolta prima di decidere.
  Opzioni: allargare la finestra per LARGE a Sa alto e documentarlo; ricalibrare LARGE sul picco; tenere il centroide e
  documentarlo.

### 2026-11-26 — Tastiera F2–G4: un tasto, una nota (richiesta di ElectroNick)
- SEL + tasto imposta il Sa alla nota del tasto: tasto 0 = F2, tasto 26 = G4, un tasto per semitono (27 tasti). Prima
  i tasti erano ripiegati su C3–B3. I cents fini restano.
- Il tono del singolo tasto prende l'ottava rispetto al Sa centrale. Con Sa tra −1900 e +700 cents l'ottava va da −3 a
  +2, quindi la clamp del tono di riferimento è ±3 (`REFTONE_OCT_MIN/MAX`). I pulsanti OCT− / OCT+ restano entro ±1.
  Superato: il tasto non imposta più l'ottava (vedi "Tono di riferimento" più sopra), e OCT va da −3 a +3.
- Anteprima FX: superata, vedi "Anteprima FX: nota del tasto, quattro voci" più sotto.
- La base (`platform/fm1-base/include/plat.h`) chiama i 27 tasti F3…G5. Il firmware segue la richiesta F2–G4. Da
  verificare sul device: se le etichette fisiche sono F3–G5, la mappatura va rivista.

### 2026-11-26 — Anteprima FX: nota del tasto, quattro voci (richiesta di ElectroNick)
- Superato: il pizzico usa la tabella `PITCH_PREVIEW` calibrata da −1300 a +100 cent rispetto a C4 (intervallo
  B2..C#4, tasti 6..20). Con l'estensione a −3100..+700 il range copre tutti i 27 tasti (voce del 2026-11-26 più in alto).
  Il testo qui sotto descrive lo stato precedente.
- FX + tasto pizzica una corda alla nota del tasto, non più un'ottava sotto. Il pizzico usa la tabella `PITCH_PREVIEW`,
  calibrata da −1300 a +100 cent rispetto a C4: intervallo B2..C#4 (tasti 6..20). Fuori da questo intervallo
  `pitch_compensation` si fermerebbe ai bordi della tabella e suonerebbe la nota sbagliata, quindi il tasto non pizzica.
  Coprire tutti i 27 tasti richiede una nuova calibrazione. Da decidere con ElectroNick.
- Polifonia: quattro voci (`TANPURA_PREVIEW_VOICES`). Un tasto nuovo prende una voce libera. Con tutte occupate ruba la
  più vecchia: rampa in uscita di 20 ms, poi riparte. Se tutte e quattro sono in attesa, la pressione viene scartata.
- Rilascio: ogni voce tiene la nota per 5 s, poi sfuma in 0,3 s. Il guadagno globale resta a 1 finché una voce suona, quindi
  il corpo risuona circa 0,6 s invece di 0,3 s.
- Il pizzico resta rifiutato se un tanpura è acceso o ha ancora corde attive (come prima).
- Golden `tan_preview_G3` cambiato (`a3ea06a6a3de7d3b`). Il render è identico bit per bit fino a 5,0 s. La differenza è
  nella coda: massimo 26 LSB a 24 bit (circa −110 dBFS), picchi finali uguali (−58,2 dBFS), stesso massimo salto
  campione (4085). Nessun click nuovo.
- Costo a quattro voci: stima 44,5–57,8 % del secondo core, budget 85 %. Non misurato sul device. Con un accordo di prova
  il picco è −3,8 dBFS senza campioni a fondo scala. Altri accordi e livelli non sono ancora provati.

### 2026-11-26 — Jawari a due valori: 75 e 100 (richiesta di ElectroNick)
- Il jawari è 75 (LO) o 100 (HI), non più un valore libero. Le tabelle di intonazione hanno due colonne (standard e
  upper). Default 75, prima 50. Scartata l'opzione "100 fisso" (chiesta prima, poi superata).
- Pulsante ALGORITHM: senso orario → 100, antiorario → 75. Geometria del contatto: 75 → 7 mm, 100 → 8 mm.
- Tabelle rigenerate con `tools/reference/calibrate_pitch.py`: standard 1794/1794 punti, residuo 0,31 cent; upper
  644/644, residuo 0,29 cent. Sa da −1900 (F2) a +700 (G4).

### 2026-11-26 — Effetti tolti: reverb, delay ed echo (richiesta di ElectroNick)
- Eliminati `mixer/fx.c` e `mixer/fx.h`, le righe e le impostazioni dell'interfaccia e gli scenari `fx.*`. Il buffer
  dell'echo (17,6 KB) e quelli di reverb e delay non esistono più. La pizzicata FX + tasto resta: è un'altra funzione.
- Versione del record di impostazioni: 7. I record precedenti vengono scartati e il primo avvio riparte dai default.
- Build target: .data+.bss 67 920 di 98 304 B; pool 178 848 di 344 064 B.

### 2026-11-26 — Test di stress del tanpura: finestre a cicli interi
- Il test 2 di `tanpura_stress` confrontava il picco del primo attacco con una finestra parziale del ciclo di 5 s, e
  falliva di circa 6 dB senza instabilità. Le finestre ora coprono cicli interi (10 s in quick, 20 s in full).
  L'inviluppo è periodico con periodo di 5 s: il suono non cresce.

### 2026-11-17 — Più modi sulle note alte del tanpura
- Il limite statico resta a 96 modi per corda: nei render ad alta Sa non era quello il limite, ma il taglio `fmax`.
- Il taglio per corda cresce da 1x a Sa C4 fino a 2x a G4; sotto C4 resta invariato. A G4 i modi attivi sulle quattro corde standard passano da 151 a 238.
- La regressione include G4 con corda extra e stima il picco CPU al 78,93%, sotto il budget dell'85%. Il default jivari non cambia.

### 2026-11-16 — Tanpura: nuovo ciclo; Echo tolto (richiesta di ElectroNick)
- **Ciclo**: attacchi nominali a 0, 20, 35 e 50% di un ciclo di 4 s: Pa, Sa, Sa, kharaj a 0, 0,8, 1,4 e 2,0 s; restano 2 s di pausa prima del ciclo seguente. Si conserva il ritardo interno di 20 ms e l'irregolarità già esistente.
- **Echo**: introdotto il 2026-11-12 (ritardo 400 ms in feedback, impostazione 0–100%) e tolto il 2026-11-16 perché non serve; l'impostazione salvata torna al campo riservato (`pad`), il buffer di 17,6 KB e `PLAT_POOL` su `engine_t` non servono più.

### 2026-11-06 — Base: fm1-base (proposta, da confermare con ElectroNick)
- **Decisione**: usare fm1-base (Charles Vestal, MPL-2.0) su felucca-bsp, fissata a un commit come submodule.
- **Motivazione**: licenza permissiva file per file, progetto attivo, supporto delle due flash (Puya e UC25HQ80),
  aggiornamento app-only con loader OTA, simulatore host con scenari di test, controlli automatici della build
  (soft-double, registri, limiti di memoria). Host e target compilati e funzionanti allo step 0.
- **Rischio**: è in beta, `plat.h` può cambiare → fissare il commit e aggiornare solo di proposito.
- **Scartate**: felucca-bsp da solo (dovremmo riscrivere display, pannello, storage, update); Felucca (GPL-3.0,
  firmware completo da svuotare); Dinghy/foma (più piccoli, pensati per Docker o un solo file).

### 2026-11-06 — Toolchain e SDK
- JieLi Linux toolchain `20260730.1` (clang 4.0.1), SDK AC79 `AC79NN_SDK_V1.2.1_2023-12-13` (la versione provata
  da fm1-base; hash dei tre file verificati). Nessun Docker: su WSL x86-64 il toolchain gira nativamente.

### 2026-11-06 — Metodo di misura della CPU
- **Host**: istruzioni per campione con `perf_event_open` (funziona sotto WSL2), tolleranza +25 %, come Felucca.
- **Target**: `plat_cpu_pct()` sul dispositivo. L'emulatore conta istruzioni (8 ns ciascuna per convenzione), non
  cicli: utile per il conteggio delle istruzioni, non per il costo reale.

### 2026-11-06 — float32 nel DSP (approvato da ElectroNick)
- **Decisione**: float32 per tanpura e tabla; virgola fissa solo dove conviene (oscillatori a tabella, mixer).
  `-ffp-contract=off` su host e target, niente double.
- **Motivazione**: FPU a singola precisione presente. Il modello DAFx-16 (contatto in forma chiusa) è molto più
  robusto in float; la riduzione dello step 2b si concentra sul numero di modi, non sulla stabilità numerica.
- **Scartata**: virgola fissa Q15/Q31 ovunque (più lavoro e più rischio di overflow e instabilità, senza vantaggi
  di velocità con la FPU).

### 2026-11-06 — Interfaccia dei moduli in int32 Q23 (approvato da ElectroNick)
- `mod_render(m, int32_t *out, n)`: somma in un buffer mono a 32 bit con scala Q23 (quella dell'uscita della
  piattaforma). Il mixer satura e copia su L/R.
- **Scartata**: `int16_t` (la somma di più moduli satura).

### 2026-11-06 — Blocco 256 di piattaforma, sotto-blocchi di 64 (approvato da ElectroNick)
- `APP_BLOCK 256` (default di fm1-base, meno overhead per blocco, latenza 5,8 ms ininfluente per la pratica);
  i moduli vengono chiamati 4 volte per blocco con n = 64.

### 2026-11-06 — Step 2b: il tanpura sul secondo core, variante Q (deciso da ElectroNick)
- **Decisione**: variante Q (troncamento 6/8/8/3 kHz, corde a metà frequenza) sul **secondo core**; il primo core resta
  per tabla, taal, tono, mixer e UI con i budget di §6. Budget del tanpura: 85 % del core 1 (stima 54–70 % a Sa A2,
  61–79 % a Sa F#2, da misurare allo step 3).
- **Motivazione**: Q è vicino al riferimento d'oro; E (che entrava nel 35 % di un core) ha un fruscio tra 4 e 10 kHz.
- **Da fare allo step 3**: far girare il render del tanpura come job del secondo core (`plat_cpu2_run` / `wait` di
  fm1-base, un job per blocco), misurare il costo reale, verificare che il primo core non aspetti.
- Sostituisce la decisione precedente "secondo core in riserva".

### 2026-11-06 — Secondo core in riserva (lasciato a me da ElectroNick) — **superata** dalla decisione dello step 2b
- **Decisione**: si parte con un solo core. Il secondo si attiva solo se allo step 2b/3 il tanpura non entra nel
  budget con un numero di modi accettabile all'ascolto.
- **Motivazione**: il secondo core si avvia solo in `app_init`, ha un fallback a un core e sincronizzazione per
  blocco. Introduce complessità e casi di errore (avvio fallito, job in ritardo) che conviene affrontare solo se
  servono. L'interfaccia dei moduli (render per blocco su buffer propri) permette comunque di spostare in seguito
  il tanpura sul secondo core senza riscriverlo.
- **Scartata**: dual core da subito.

### 2026-11-06 — fm1-base recente e audio muto in fm1-emu (da decidere con ElectroNick)
- felucca-bsp `e7a22e3`/`4d39207` (2026-11-05) rifiuta in silenzio l'avvio dell'audio se il PLL audio non ha i valori
  stock; fm1-emu (joakimeriksson) non li imposta → i firmware su fm1-base recente sono muti in quell'emulatore.
- **Proposta**: restare su fm1-base recente (dopo `3c4a57e` ci sono 91 commit, tra cui il "flash gate" che limita le
  scritture in flash alle regioni ammesse, utile per la sicurezza §3) e risolvere dal lato emulatore (segnalazione a
  fm1-emu; nel frattempo fm1-emulator di simonjohansson, che precarica i valori).
- **Scartata**: patch locale a `main_fm1.c` per ignorare il controllo (toglierebbe una protezione sul dispositivo
  reale e il firmware provato non sarebbe quello consegnato).
- **Alternativa di riserva**: fissare fm1-base a `3c4a57e` (suona in fm1-emu, supporta già entrambe le flash, ma
  perde il flash gate e le correzioni dell'installer).

### 2026-11-06 — Repository
- Niente operazioni git per ora (ElectroNick). `refs/` contiene cloni di sola consultazione.

### 2026-11-06 — Modifica locale B a fm1-base (approvata da ElectroNick)
- **Decisione**: in `platform/fm1-base/bsp/boards/fm1/fm1_audio.h`, `fm1_audio_init_checked` accetta anche un PLL
  audio mai impostato (0x119A0 = 0 e 0x119A4 & 0x07FFFFFF = 0), oltre ai valori stock. Ogni altro valore non stock è
  rifiutato come a monte. Elencata in `platform/FM1-BASE-VERSION.txt`.
- **Motivazione**: ElectroNick prova i firmware solo in fm1-emu (joakimeriksson), che non esegue il bootloader e lascia il
  PLL a 0; con il controllo originale l'audio non partiva mai. Sull'FM-1 il bootloader imposta sempre il PLL, quindi
  il comportamento non cambia; un link audio senza clock sarebbe comunque solo muto.
- **Verifica**: la build di prova ha suonato in fm1-emu con controlli funzionanti; la build del progetto è identica
  byte per byte (sha256 `a6a91137…839f5`).
- **Scartate**: fissare fm1-base a `3c4a57e` (perde 91 commit, tra cui la protezione delle scritture in flash);
  segnalare il problema a fm1-emu o a fm1-base (ElectroNick non vuole issue pubbliche); un altro emulatore (ElectroNick
  preferisce fm1-emu).
- Licenza: la modifica a un file MPL-2.0 va pubblicata sotto MPL-2.0 se il firmware viene distribuito.

### 2026-11-06 — Step 1: struttura del progetto
- **La radice del progetto è la APP_DIR di fm1-base** (`fm1.toml`, `app.h`, `app.c`, `words.tsv`). Motivo: fm1-base
  compila a parte (-O2) solo file dentro la APP_DIR, e il DSP deve stare in `dsp/`, `reftone/`, ecc. come da §6.
- fm1-base è una **copia fissata** in `platform/fm1-base/` (`317cb86`, bsp `5b0879b`, vedi
  `platform/FM1-BASE-VERSION.txt`), non un submodule: niente git per ora. Non va modificata.
- `vendored = ["platform/", "refs/", "tools/step0/"]` in `fm1.toml`: il controllo di fm1-base sugli accessi ai
  registri salta le cartelle non nostre (altrimenti scambia la copia della base per codice dell'app); il nostro
  codice resta controllato.
- `mixer/engine.c` è **l'unico percorso audio**: lo usano il firmware (`app.c`) e i tool host (`render`,
  `regress`), quindi un render su host è ciò che suona l'FM-1.
- Parametri di accordatura condivisi (`DSP_P_A4_DHZ`, `DSP_P_SA_CENTS`) inviati a tutti i moduli; parametri dei
  moduli da `DSP_P_MODULE` (16) in su.

### 2026-11-06 — Step 1: tono di riferimento
- **Seno da tabella float di 1024 punti con interpolazione lineare**, fase a 32 bit. Armoniche misurate sotto
  −135 dB (test), costo minimo. Scartati: risonatore a 2 poli (deriva d'ampiezza in float su tempi lunghi),
  `fm_sinf` per campione (più caro, nessun guadagno udibile).
- **Accordatura**: f = La · 2^((Sa − 900 + cents)/1200), Sa in cents sopra C4. Calcolata solo al cambio di
  parametro con `fm_exp2f` di fm1-base; errore misurato < 0,001 cents.
- **Intonazione degli swara: temperamento equabile** (100 cents a semitono), scelta di ElectroNick alla chiusura dello
  step 1. Scartata: intonazione giusta a 5 limiti (usata nei primi WAV dello step 1).
- **Timbro: seno puro** per ora (ElectroNick). Un'eventuale variante con armoniche leggere resta possibile più avanti.
- **Sa di default A3 (220 Hz)**: ElectroNick suona bansuri in La e in Sol. Convenzione confermata da ElectroNick (il suo flauto: Sa = A4, 440 Hz): il bansuri
  in La ha Sa = A4 (440 Hz); il Sa medio di tanpura e tono sta un'ottava sotto (A3), e l'ottava tar del tono dà il
  Sa del flauto. Estensione del Sa medio F#2–G4: copre i bansuri dal basso (Sa del flauto ~E4, Sa medio E3) ai
  medi e piccoli; il tono arriva un'ottava sopra (tar).
- La di riferimento 415–466 Hz a passi di 0,1 Hz: confermato.
- Livello: volume 100 % = −6 dBFS prima del mixer, curva quadratica del volume.

### 2026-11-06 — Step 1: niente click
- Ogni guadagno (volume e on/off del tono, livelli del mixer, MASTER) si muove al massimo di un'escursione piena
  in **20 ms**, a rampe lineari per blocco (`dsp/ramp.h`). Trovato dal test: con la rampa su un solo sotto-blocco
  (1,45 ms) un salto di MASTER da 500 a 4096 produceva un click (passo 96961 contro un limite di 83617).
- La fase non salta mai al cambio di nota.
- Il mixer satura a ±8388607 e conta i campioni saturati (i test richiedono zero).

### 2026-11-06 — Step 1: test e misura del costo
- `tools/test/run_tests.sh`: 9 scenari; hash FNV-1a 64 (`golden.txt`), istruzioni host per campione
  (`cpu_baseline.txt`, +25 %), costo stimato sull'FM-1 = istruzioni host × 1,2 / 8160 cicli, confrontato col
  budget; frequenza confrontata con un riferimento in double calcolato dai rapporti (non dalla tabella del
  firmware), armoniche, click (passo massimo tra campioni ≤ pendenza massima del seno), silenzio, saturazione.
- `tools/test/wavcheck.py`: verifica indipendente delle frequenze nei WAV.
- WAV a 24 bit con header a 44118 Hz (un intero è obbligatorio): 0,14 cents di differenza all'ascolto su PC.

### 2026-11-06 — Step 2a: modello di riferimento del tanpura
- **C99 in double** (`tools/reference/tanpura_ref.c`), non Python: 10 s di una corda in 0,4 s, quindi anche le
  versioni sovracampionate 8× restano rapide. Analisi in Python (numpy/scipy/matplotlib) nel venv
  `~/.venvs/teentaal` (solo host: nessuna dipendenza nel firmware).
- **Forza al ponte per casi in forma chiusa** invece del rapporto di differenze di energia dell'eq. 30: stesso
  valore, ma senza cancellazione numerica quando il passo s_b è minuscolo. Le quattro formule di s_b (Fig. 4) sono
  state ricavate di nuovo e coincidono con il diagramma.
- **Corpo**: le risposte all'impulso **misurate** degli autori (FIR 2048, come nel paper), recuperate dalla loro
  pagina su web.archive.org. L'IIR richiesto da CLAUDE.md §7 è compito dello step 2b, che avrà questo come bersaglio.
- **Parametri non dati dal paper** (assunzioni, da rivedere all'ascolto): stessi σ, ponte e filo per tutte le corde;
  corde G2 in acciaio r 0,14 mm (T 18,6 N); C2 in bronzo r 0,2 mm (ρ 8800, E 1,1·10¹¹); per il Sa A3 di ElectroNick un
  tanpura femminile L = 0,85 m, Pa E3 e Sa A3 in acciaio r 0,13 mm (T 33 e 58 N), kharaj A2 in bronzo r 0,18 mm
  (T 31 N). Ciclo di 4 s.
- **r_c = 1,2 kg/s** dalla Tabella 1. Il testo dice k_c·10⁻⁶ (= 0,12): il confronto con ex1 degli autori (1,2 dB)
  conferma il valore della tabella.
- "Senza smorzamento" = σ₀ = σ₁ = σ₃ = 0 **e** r_c = 0 (così combacia con ex3: 0,8 dB; con r_c mantenuto: 13 dB).
- La forza al capotasto è valutata a n+½ come nel paper (media di due campioni): a 44,1 kHz attenua di ~10 dB la
  banda 15–20 kHz del segnale del capotasto (60–80 dB sotto il picco, inudibile); sparisce sovracampionando.
- Il "senza filo" degli autori (ex4) non si riproduce con nessuna lettura plausibile (scarto minimo ~5 dB): non è
  documentato nel paper e non riguarda il nostro strumento, che ha sempre il filo.

### 2026-11-06 — Step 2a: scelte dopo il primo ascolto di ElectroNick
- **Filo a 6 mm** come default (ElectroNick).
- **Riferimento di qualità per lo step 2b: la versione sovracampionata 2×** (ElectroNick la sente più ricca).
- **Dopo il secondo ascolto (deciso)**: pizzico a dito (2 cm al 35 % della corda) invece di quello del paper su tutta
  la corda (che eccita solo il primo modo: effetto "Minimoog"); smorzamento σ₀ 0,4 e r_c 0,8 (Tabella 1: 0,6 e 1,2;
  0,3/0,6 era "troppo forte troppo a lungo"); irregolarità umana ±25 ms e ±15 %, seconda corda Sa +1 cent;
  **tanpura grande con Sa A2** (corde 1,1 m: Pa E2 e Sa in acciaio r 0,16 mm, kharaj A1 in bronzo r 0,25 mm).
  Il carattere del jvari del modello del paper è accettato da ElectroNick: nessuna estensione (contatto distribuito,
  due polarizzazioni).
- Scartato: aumentare la forza del pizzico per allungare il suono (il modello è invariante di scala: non cambia nulla).

### 2026-11-06 — Step 2b: il tanpura per il firmware (`tanpura/`)
- **Stesso schema del riferimento in float32**, con formule stabili per i coefficienti (1−cos, 1−e⁻ˣ senza
  cancellazione: in float l'errore sarebbe arrivato a mezzo cent sui modi bassi) e tensione risolta per avere il
  primo modo esattamente intonato. Forza al ponte F_b = (s_b + u)/θ (dalla eq. 48, valida in tutti i casi): nessuna
  divisione per campione; radice con `fm_sqrtf`; pizzico da tabella (512 punti).
- **Corde a metà frequenza (22058,8 Hz)** e corpo alla stessa frequenza, poi interpolatore half-band a 39 tap
  (immagini −45 dB). Motivo: sopra 11 kHz il riferimento ha −44 dB della sua energia; a parità di modi la qualità
  sotto 10 kHz è identica (2,26 contro 2,24 dB) a metà costo. Scartato: 44,1 kHz con meno modi (stesso costo,
  qualità peggiore).
- **Troncamento dei modi per corda** (prima corda 6 kHz, Sa 8 kHz, kharaj 3 kHz): la kharaj non ha bisogno di modi
  alti (2,0–2,4 dB contro 2,26 con tutte a 8 kHz). Troppi pochi modi non rende il suono solo più scuro: lo rende
  aspro (il contatto diventa impulsivo).
- **Passa-basso a 8,5 kHz** (Butterworth 4° ordine, alla metà frequenza) prima dell'interpolatore: il contatto
  impulsivo lasciava energia vicino a 11 kHz (+19 dB nella banda dei 10 kHz rispetto al riferimento); ora −6 dB.
  Scartato: 2° ordine a 9 kHz (+5 dB residui).
- **Ciclo interno unico per modo**, con y_b e y_c aggiornati dalla soluzione del contatto (ricalcolati esattamente a
  ogni chiamata), e **stato e coefficienti di un modo in un record** (con array separati il compilatore pi32v2
  ricostruiva le basi a ogni modo): da 39 a **31 istruzioni** per modo e passo (il minimo per questo algoritmo:
  10 load, 3 store, 16 operazioni float). Uscita identica bit per bit.
- **Corpo IIR**: 24 sezioni del secondo ordine in parallelo con poli condivisi tra ponte e capotasto (un'unica
  ricorsione per l'uscita mono), adattate (metodo di Bank, rif. [24] del paper) a un bersaglio a fase minima
  ricavato dallo spettro di potenza misurato, smussato a 1/6 d'ottava: errore 1,2 dB (ponte) e 1,5 dB (capotasto)
  per terzo d'ottava. Scartati: fit nel tempo (4–10 dB), fit complesso diretto (perdeva 5–10 dB sopra 3 kHz).
- **Lo strumento segue il Sa**: corde da 1,1 m (Sa A2 e sotto) a 0,85 m (A3) fino a 0,7 m (G4), diametri
  interpolati. Con corde da 1,1 m a ogni altezza, a G4 la tensione sarebbe stata ~470 N e i picchi 22–25 dB sopra
  l'RMS (saturazione).
- **Volume indipendente da Sa e jawari**: tabella di compensazione 6×5 misurata (RMS), interpolata; la cella G4 /
  jawari 0 limitata a +3 dB (picchi).
- **Riaccordatura**: entro un semitono la corda continua a suonare; oltre, dissolvenza di 20 ms, corde azzerate,
  ciclo riavviato (altrimenti l'energia della corda cambiava fino a 64 volte e l'uscita saturava).
- **Memoria**: 96 modi per corda al massimo; RAM statica del firmware 64,3 KB di 96.
- **Correzione della brillantezza** (dopo l'ascolto A/B di ElectroNick): filtro a campana 5,5 kHz, +6 dB, Q 1,1, alla metà
  frequenza, attivo per default (`tanpura_config_t.eq`). La metà frequenza e il troncamento lasciavano 4–6,4 kHz
  3,6–5,9 dB sotto il riferimento; ora entro ~1,5 dB. Scartati: Sa a frequenza piena e le altre corde a metà (non
  risolve), tutto a frequenza piena (~160 % di un core).
  **Spenta per default** (ElectroNick, 2026-11-06: non sente differenza tra con e senza); il codice resta, disattivato.
- **Pulizia delle alte rimandata** (ElectroNick: "lasciamolo così e miglioriamolo in futuro"): vedi "Proposte rimandate".

### 2026-11-07 — Step 3: emulatori in WSL (opzioni A + B, approvate da ElectroNick)
- **Contesto**: in fm1-emu nel browser il firmware a due core era muto (256 blocchi audio al secondo invece di 172),
  quello a un core suonava; ElectroNick ha poi sentito qualcosa anche dal due core: il problema è (almeno in parte)
  dell'emulatore nel browser.
- **A** (`tools/web.sh`): il codice del nostro firmware compilato in WebAssembly (l'emulatore browser di fm1-base, lo
  stesso tipo di fmel-1), servito da WSL su 127.0.0.1:8790 per Chrome. Per ascoltare e provare i controlli. Non è il
  `.fwsc`. Emscripten 6.0.10 (la versione indicata da fm1-base) in `~/emsdk`.
- **B** (`tools/emu.sh`): il `.fwsc` vero nel runner senza finestra di fm1-emu (joakimeriksson, commit `1c6e80a`,
  compilato in `refs/fm1-emu`), entrambi i core, audio in WAV, schermate, e la modalità `FM1_STRICT` (cicli misurati).
  È l'emulatore che conta per la regola §3. Rust in `~/.cargo` (rustup ufficiale, profilo minimo, nessuna modifica
  ai file di avvio della shell). Il runner non usa nessun crate esterno; `fm1-live` (finestra e audio) richiederebbe
  librerie di sistema (sudo): non compilato.
- **Regola di ElectroNick**: tutto resta in WSL, nessun accesso ai file di Windows.
- **Rimandato**: GitHub (Actions + Pages) quando il progetto sarà pubblicato: richiede la licenza, la modifica a
  fm1-base pubblicata sotto MPL-2.0, i crediti per le risposte all'impulso degli autori del paper (e i loro esempi
  sonori fuori dal repository pubblico).

### 2026-11-08 — Step 4: tabla da registrazioni, non da sintesi (ElectroNick)
- **Contesto**: i prototipi modali (Na, Tin, Ge, Ke) "sembrano usciti da un videogioco" (ElectroNick). ElectroNick non ha un
  tabla né un tablista per registrare; chiede campioni liberi e lascia a me l'approccio, **esplicitamente senza il
  vincolo di CLAUDE.md §7** ("campioni solo come transienti brevissimi").
- **Decisione**: colpi **registrati** (interi, compressi ADPCM, intonati sul Sa per ricampionamento), da fonti con
  licenza che consente di includerli in un firmware libero: solo CC0 o CC BY.
- **Fonti scelte**: pacchetto Freesound "tabla bols" di mmiron (26 colpi, **CC0**, un tablista e un tabla:
  na, na_sharp, na-open, tun ×3, te ×4, tas ×3, re, ke ×3, ghe ×8, dhec); per ciò che manca (Tin) e per varietà, il
  dataset "Four-Way Tabla" (Rohit, Bhattacharjee, Rao, IIT Bombay, ISMIR 2021, Zenodo 10.5281/zenodo.7110248,
  **CC BY 4.0**: va citato).
- **Scartati**: pacchetto Freesound di msarkar (set completo ma "Sampling+": non commerciale, non adatto); pacchetti
  commerciali e "free" senza diritto di redistribuzione; la sintesi modale (bocciata all'ascolto); un modello fisico
  della membrana (esito incerto, costo alto).

### 2026-11-08 — Step 4: scelte di ElectroNick sul tabla registrato
- Il tabla da registrazioni (pacchetto CC0 di mmiron) **suona come un tabla vero** (ElectroNick).
- **Dayan in La3 (220 Hz)**: ricampionato −6 semitoni dalle registrazioni (315,2 Hz); in generale il dayan sta sul Sa
  nell'ottava più vicina a quella scelta, il bayan alla sua altezza naturale.
- **Tin = "na-open"** (il pacchetto non ha un Tin): Dhin = Ge + na-open.
- **Code lunghe tagliate a ~1 s** con dissolvenza (Ge lunghi fino a 3,6 s): flash stimata ~160 KB in ADPCM 4 bit a
  22 kHz per tutte le prese.
- Da fare allo step 5: libreria completa (tutti i colpi del pacchetto e i bol composti, tabella bol→colpi nei dati),
  formato di memorizzazione (ADPCM, frequenza, dove in flash), misura della qualità dopo la compressione.

### 2026-11-08 — Step 5: memorizzazione dei colpi del tabla
- **Formato**: IMA ADPCM 4 bit (decodifica esatta, solo interi: tabella di 89 passi; indice di partenza scelto per
  presa, predittore da 0). Il decoder C (`tabla/tabla.c`) coincide bit per bit con quello Python
  (`tools/tabla_data/adpcm.py`): `tabla_demo -selftest` confronta l'hash di ogni presa decodificata.
- **Frequenza per tamburo**: **dayan a 44,1 kHz** (i suoi colpi sono brillanti e vengono ricampionati verso il basso
  per il Sa: a 22 kHz si perde tutto sopra 11 kHz, e sopra 7,7 kHz una volta portati in La3), **bayan a 22 kHz** (sta
  in basso: sopra 8 kHz c'è −57 dB della sua energia).
- **Misura** (`tools/tabla_data/eval_codecs.py`, tutte le prese tagliate a 1 s): mediana dell'errore sotto il segnale
  PCM16 22 kHz 41,4 dB / 693 KB; ADPCM 22 kHz 29,8 dB / 173 KB; ADPCM 44 kHz 35,4 dB / 346 KB; µ-law 22 kHz 36,0 dB /
  346 KB. Ma per i colpi brillanti del dayan (dhec, na_sharp, re, tas, na-open) il 22 kHz, anche in PCM16, si ferma a
  19–26 dB: è la banda che manca, non il codec. Scelta mista: **220 KB** (dayan 150, bayan 70) per 23 prese.
- **Più dei ~160 KB stimati allo step 4** (quella stima era tutto a 22 kHz). L'immagine dell'app passa da 109 a
  **339 KB** su 581: restano 243 KB, sopra i 150 di margine richiesti ma da sorvegliare con la UI (step 7–8). Se
  servirà posto: (a) le prese nell'area dati `plat_data` (292 KB, fuori dall'immagine), (b) meno prese (il Ge ne ha 5),
  (c) dayan a 44 kHz solo per i primi ~250 ms e il resto a 22 kHz (−48 KB circa).
- **Confermato** (ElectroNick, 2026-11-08: nessuna differenza udibile all'A/B; la scelta dello spazio lasciata a me):
  restano 220 KB; si rivede solo se allo step 7–8 lo slot scende sotto il margine.
- **Scartati**: µ-law (doppio dello spazio dell'ADPCM a pari frequenza, poco meglio), PCM16 (troppo grande),
  tutto a 22 kHz (perde la brillantezza del dayan, che è ciò che ElectroNick ha apprezzato).
- **Interpolazione**: Hermite a 4 punti (la stessa per il ricampionamento del dayan e per il raddoppio del bayan):
  sul bayan dista 58 dB da un sovracampionamento polifase; costo trascurabile.
- **Fonte**: solo il pacchetto CC0 di mmiron. Il dataset Four-Way Tabla (CC BY 4.0) non è servito: non va citato
  finché non se ne usa nulla.

### 2026-11-08 — Step 5: il modulo `tabla/`
- **6 voci** (3 per tamburo); il colpo nuovo spegne quello che suona sullo stesso tamburo in 8 ms; si ruba la voce più
  vecchia se servisse. Il bayan suona sotto il dayan.
- **Eventi**: `tabla_trigger(bol, dinamica, offset)` con offset al campione (coda di 16, ordinata nel tempo; gli
  offset oltre il blocco passano ai successivi). Per il motore dei taal (step 6).
- **Dinamica 0..127**: volume `d·(0,35 + 0,65·d)` e passa-basso a un polo da 2 kHz (0) a 22,6 kHz (127, spento); ±5 %
  di volume casuale a ogni colpo; prese a rotazione da un punto casuale.
- **Dayan**: Sa ripiegato nell'ottava [190, 380) Hz (Sa La3 → 220 Hz, G3 → 196, Do4 → 262, Fa#3 → 370). Il passo di
  ricampionamento si aggiorna a ogni sotto-blocco: un cambio di Sa vale anche per il colpo che suona.
- **Livelli fra i colpi** (`level_db` in `data/tabla/strokes.json`): messi a orecchio da me, da confermare.
- **Dati**: `data/tabla/strokes.json` (colpi → prese) e `data/tabla/bols.json` (bol → colpi, al massimo uno per
  tamburo), validati e convertiti da `tools/tabla_data/build_samples.py` (con `--check` solo validazione, in
  `make test`). Nessun parser JSON sul dispositivo.

### 2026-11-08 — Step 6: motore dei taal
- **Formato** (`data/taal/FORMAT.md`): quello di CLAUDE.md §7, più `S` (avagraha) come pausa (`"S"`, `"S-Dha"`),
  `tempo` consigliato, `source`. Segni di un carattere (X, 0, 1..9); il sam è sempre la prima matra, anche quando il
  suo vibhag è segnato 0 (Rupak). Al massimo 8 parti in una matra.
- **Generazione**: `tools/taal_data/build_taal.py` → `taal/taal_tables.h` (~0,5 KB di tabelle). Gli id dei bol sono le
  posizioni in `data/tabla/bols.json`; la tabella porta anche i nomi e `taal_selftest` li confronta con quelli del
  tabla (in `make test`), così un riordino di `bols.json` senza rigenerare viene scoperto.
- **Posizione esatta in interi**: una matra = 60·24 000 000 unità, un campione avanza 544·mpm unità (la frequenza è
  24 MHz/544): **nessun arrotondamento, nessuna deriva**. Scartata la prima versione con frazione a 32 bit: l'incremento
  arrotondato derivava di 16 campioni in 2 cicli a 20 mpm (misurato). Ora ogni evento cade entro 1 campione dall'istante
  esatto, per tutti i taal a 20, 137 e 600 mpm (regressione). Una divisione intera per evento, nessuna per campione.
- **Cambio di tempo**: cambia solo l'incremento; la posizione nella matra resta: nessun salto (verificato in
  regressione). Nessuna rampa: un passo di encoder è già piccolo, e l'accelerando continuo suona liscio.
- **Cambio di taal mentre suona**: **alla fine del ciclo** in corso, dal sam del nuovo taal (ElectroNick, 2026-11-08; la
  prima versione cambiava alla matra successiva).
- **Dinamica**: sam 112, prima matra degli altri vibhag 100, le altre 92; le parti successive di una matra divisa
  all'85 %. Irregolarità (0..100, default 30): a 100 ±10 di dinamica e ±4 ms (ritardo casuale 0..8 ms).
- **Tempo**: 20..600 matra al minuto.
- **Mappature dei bol dei taal da pakhawaj** (Dhamar, Chautaal) sul tabla: Ka = Ke, Ga = Ge, Di = Dhin, Ki-Ta =
  Ke + Na, Ti-Ta = Ti + Na, Ka-Ta = Ke + Na, Ga-Di = Ge + Dhin, Ga-Na = Ge + Na (da confermare con ElectroNick).

### 2026-11-08 — Step 7: tabla e taal nel firmware
- **Fili**: la UI scrive i parametri del taal dal ciclo principale; l'audio li legge. L'avvio è una richiesta
  (`start`) presa dal render, che azzera lì la posizione: il ciclo principale non tocca mai la posizione. Gli altri
  parametri sono parole singole. Il tabla riceve colpi solo dal percorso audio (dal taal); `TABLA_P_HIT` e
  `TABLA_P_STOP` restano per gli scenari dell'host.
- **Schermo**: la striscia del taal (100 righe) si ridisegna da sola a ogni cambio di matra, il resto della schermata
  come prima (a ogni comando e ogni 30 frame).
- **Colori fissi** per sam (rosso) e khali (blu), indipendenti dal tema: devono leggersi a colpo d'occhio.

### 2026-11-08 — Step 8: salvataggio, UI finale, installazione
- **Impostazioni**: un oggetto dello store di fm1-base (`OBJ_SETTINGS`: due settori A/B, CRC, sicuro contro le
  interruzioni) a **0xDA000/0xDB000**, nell'area dati dell'app (0x97000–0xDFFFF, `plat.h`), accanto alla calibrazione
  del pannello (0xDC000). Scartato 0xFC000 (quello del template di fm1-base): è la finestra XDATA2, dove Felucca tiene i
  suoi globali; l'area dati è senz'altro dell'app. Record di 36 byte con magic, versione e dimensione; al caricamento
  ogni campo è controllato: un record fuori gamma non si usa (default). Le sorgenti accese/spente non si salvano:
  l'FM-1 parte in silenzio (da confermare con ElectroNick).
- **UNSAVED** sullo schermo (e la luce di SAVE) finché le impostazioni differiscono da quelle salvate: confronto del
  record a ogni frame.
- **Tasto da solo = tono finché è premuto** (ElectroNick, step 1): swara e ottava dal Sa medio; più tasti: vince l'ultimo
  premuto, al rilascio il tono passa a uno ancora premuto, poi torna com'era. Il tono di un tasto non è un'impostazione
  (non segna UNSAVED).
- **Luci dei tasti**: dal Sa in su, Sa e Pa accesi, Re Ga Ma Dha Ni tenui (le luci dell'FM-1 hanno pochi livelli: i
  komal e il tivra restano spenti).
- **EDIT a scorrimento** (11 righe, 7 visibili), con l'accordatura fine delle 4 corde.
- **Installazione**: la pagina d'installazione di fm1-base (Web MIDI, Chrome/Edge), che scrive solo l'area dell'app,
  servita da WSL (`tools/site.sh`), **senza m-bootloader** (lo script toglie il pacchetto: la pagina allora non lo
  offre), perché sostituirebbe il bootloader (CLAUDE.md §3). Una build di release richiede in `fm1.toml` licenza,
  autore, repository, descrizione, tag, pagina d'installazione e uno screenshot: dati da decidere con ElectroNick.

### 2026-11-08 — Pubblicazione su GitHub (ElectroNick: open source, citazione obbligatoria)
- **Licenza: Apache-2.0** per i file del progetto, con un file **NOTICE** che dà credito a ElectroNick
  (https://github.com/ELENICK97): la sezione 4(d) obbliga chi ridistribuisce a conservarlo. È la licenza open source
  diffusa più vicina a "chi lo usa deve citarmi"; MIT/BSD chiedono solo di tenere la nota di copyright, MPL-2.0 e GPL
  non chiedono attribuzione in più e impongono copyleft. CC BY non è adatta al codice. Compatibile con fm1-base e
  felucca-bsp (MPL-2.0 file per file: "your own files may use any licence", LICENSING.md) e con le parti Apache dell'SDK.
  In più `CITATION.cff` e la richiesta esplicita nel README.
- **Campioni**: pacchetto "tabla bols" di mmiron, tutte le 26 prese **CC0** (verificato in `_readme_and_license.txt`):
  ridistribuibili senza obblighi; citati per cortesia. Il dataset Four-Way Tabla (CC BY 4.0) non è usato né pubblicato.
- **Non pubblicati** (`.gitignore`): il PDF del paper e gli esempi sonori degli autori (diritti non chiari: si citano e
  si linkano), i cloni in `refs/`, i render di sviluppo (centinaia di MB: cinque demo brevi in `docs/audio/`), le build.
- **File modificato di felucca-bsp** marcato nell'intestazione (MPL-2.0).
- **Release 1.0**: build di release (identità FM-1_77010000) provata in fm1-emu; il pacchetto va nelle Release di
  GitHub, non nel repository; la pagina d'installazione (senza m-bootloader) può andare su GitHub Pages.
- Documentazione in inglese (README, INSTALL, MANUAL, CONTROLS, DEVELOPMENT, CREDITS); quella italiana resta
  (`*.it.md`) insieme ai diari di sviluppo (PROGRESS, DECISIONS, CLAUDE.md).

## Proposte rimandate
- ~~Tap tempo~~: ElectroNick non lo vuole (2026-11-06).
- **Alte più pulite nel tanpura** (dopo lo step 2b): il riferimento ha alte più pulite e un po' più brillanti; la causa
  è la metà frequenza delle corde. Da riprendere quando ci sarà la misura reale della CPU (step 3): se il secondo
  core ha margine, alzare la frequenza delle corde (es. 2/3 o piena per alcune corde, con un trattamento dello
  sporco vicino a Nyquist), oppure altre idee (contatto meno impulsivo). La correzione a 5,5 kHz è già nel codice,
  spenta.
