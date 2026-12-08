# PROGRESS

## Iterazione completata — prova rigidità di contatto a 550 kN/m (2026-12-08)
- `model_kc` portato da 450.000 a 550.000 N/m per tutte le corde di T1 e T2; `rc` resta 0,8 kg/s. Ricalibrate con 16 worker le tabelle per jawari 1–6: 10.206 configurazioni standard, 2.268 upper e 2.079 per ciascun overlay jawari 2/4.
- Griglia standard verificata: massimi 0,092 cent (prima corda), 0,048 (Sa), 0,050 (kharaj) e 0,496 (preview); zero casi oltre i gate 0,1/0,5 cent. Overlay 2/4: corde entro 0,01 cent e preview entro 0,5. I casi casuali fuori griglia restano diagnostici, con massimi fino a 3,67 cent.
- Golden audio aggiornati; `sh tools/test/run_tests.sh`: 0 regressioni fallite e 4 test web superati; massimo costo stimato 79,68% di un core (budget 85%). `tools/fw.sh --host`: scenario superato, 125.944 ms simulati, 3.279 blit, render allo 0,3% del tempo reale.
- Build target `1FAB7903`: app 467.308 B, `.data+.bss` 67.920/98.304 B, pool 212.012/344.064 B, `.ram_text` 5.800/32.768 B.
- Flash app-only con risorse escluse: installer conferma `FM-1_7700` in esecuzione; bootloader e SPL originali preservati.
- In attesa dell'ascolto di ElectroNick; questa prova non conclude ancora la scelta timbrica.

## Iterazione completata — default T1 Pa/jawari 6, T2 Ni/jawari 1 (2026-12-08)
- T1 parte con Pa e jawari `6/6/6/6`; T2 parte con Ni e jawari `1/1/1/1`. Aggiornati test, scenario host e manuali; gli altri parametri restano invariati.
- `sh tools/test/run_tests.sh`: regressioni superate e 4 test web superati; costo stimato massimo 79,68% di un core. `tools/fw.sh --host`: scenario superato, 125.944 ms simulati, 3.279 blit, render allo 0,3% del tempo reale.
- Build target `572D8103`: app 467.308 B, `.data+.bss` 67.920/98.304 B, pool 212.012/344.064 B, `.ram_text` 5.800/32.768 B.
- Flash app-only con risorse escluse: l'installer conferma `FM-1_7700` in esecuzione; bootloader e SPL originali preservati.
- Commit pubblicato sul remote GitHub tracciato `fork/main`.

## Iterazione completata — rigidità di contatto a 450 kN/m (2026-12-08)
- `model_kc` portato da 300.000 a 450.000 N/m per tutte le corde di T1 e T2; il test regressivo verifica il valore su tutte le corde e conferma smorzamento invariato a 0,8 kg/s.
- Rigenerate con 16 worker solo le colonne jawari 1 e 6 nelle griglie standard (3.402 configurazioni) e upper (756). Verifica differenziale: colonne 2–5 identiche al baseline; overlay jawari 2/4 invariati.
- `verify_pitch.py --jawari-values 1 6 --jobs 16`: griglia gated superata; massimi 0,103 cent per prima corda (0 casi oltre gate 0,1), 0,046 Sa, 0,047 kharaj e 0,398 preview (gate 0,5). I casi fuori griglia restano diagnostici.
- Rigenerati i golden audio per il cambiamento intenzionale. `sh tools/test/run_tests.sh`: 0 regressioni fallite, 4 test web superati; costo stimato massimo 79,68% di un core. `perf_event_open` non è disponibile su macOS.
- Build host e scenario superati: 125.944 ms simulati, 3.279 blit, render allo 0,3% del tempo reale. Build target `A1E6C26E`: app 467.308 B, `.data+.bss` 67.920/98.304 B, pool 212.012/344.064 B, `.ram_text` 5.800/32.768 B; nessuna routine soft-double.
- Su richiesta, flash app-only con `--no-resources --yes`: fast install, solo settori cambiati, risorse escluse. Verifica prima e dopo il riavvio: `FM-1_7700 [running]`; bootloader e SPL originali preservati.

## Iterazione completata — scala equabile e rimozione THREAD POS (2026-12-08)
- Tutti gli swara dei tanpura restano equabili: 100 cent per indice, Ni a 1100 cent e Sa superiore a 1200 cent. Rimosso l'offset geometrico +0,5 mm di T2; entrambi i tanpura usano ora la geometria jawari senza offset aggiuntivi.
- Rimossi parametro, campi persistenti, riferimenti runtime, opzioni degli strumenti di calibrazione e tabella generata dedicata a THREAD POS. Aggiornati manuali, controlli, documentazione di sviluppo e scenario host.
- Aggiornati i golden per il cambiamento intenzionale della geometria. Regressioni host: 0 fallimenti, costo stimato massimo 79,68% di un core; test web: 4 superati.
- `verify_pitch.py --jobs 4`: griglia superata, massimi 0,088 cent (prima corda), 0,068 (Sa), 0,049 (kharaj) e 0,366 (preview); nessun punto oltre i gate 0,1/0,5 cent. I casi fuori griglia restano diagnostici.
- `calibrate_pitch.py` ha riportato residui fuori griglia per gli esempi con fine tuning continuo (+0,36 cent a +37 cent e −0,24 cent con A4=415); la verifica gated sulla griglia resta superata.
- Il primo tentativo di `tools/fw.sh --host` col Python globale si era fermato perché Pillow non includeva `libraqm`. Ripetendo con `PATH="$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH"`, il venv verificato (Pillow 11.3.0, `libraqm=True`) ha completato la generazione font e lo scenario host: 125.944 ms simulati, render al 0,3% del tempo reale.
- Build target con lo stesso `PATH` e Colima/QEMU `x86_64`: superata, build ID `C98686EA`; app 467.308 B, pacchetto `teentaal.fwsc` 614.938 B, `.data+.bss` 67.920/98.304 B, pool 212.012/344.064 B e `.ram_text` 5.800/32.768 B.
- Su richiesta esplicita, flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes --port "TEENTAAL FM-1"`: fast install, solo settori cambiati, risorse escluse. Verifica prima e dopo il riavvio: `FM-1_7700 [running]`; bootloader e SPL originali preservati.

## Ripristino firmware dal commit GitHub — completato (2026-12-08)
- Sorgente: branch pubblicato `bansurynth/TeenTaal-FM1:main`, commit `a7f2b4a220e3f686d2e608ff81958e09daa98c8d` (`a7f2b4a`); `ELENICK97/TeenTaal-FM1:main` è più vecchio. Build effettuata in un worktree detached pulito, lasciando intatte le modifiche locali non committate.
- Verifiche sul commit esatto: regressioni 0 fallite; scenario host superato (125.944 ms simulati, nessun crash). Build target con Colima superata, ID `8171BC22`; app 484.748 B su slot 581.564 B (96.816 B liberi, 3.184 B sotto il margine progettuale), `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B, `.ram_text` 5.800/32.768 B.
- Flash app-only su `TEENTAAL FM-1` con `fm1_install.py ... --no-resources --yes`: completato, risorse escluse e solo settori cambiati scritti. Verifica post-riavvio: `FM-1_7700 [running]`; bootloader e SPL originali preservati.
- Il firmware sperimentale ±10 è stato sostituito. Il build ID diverso invalida i settings salvati dal firmware di prova: il dispositivo riparte dai default del commit ripristinato.

## Stato corrente Step 2b — priorità al pitch Pa/Ni (2026-12-08)

### Esito — pitch Pa/Ni prima della griglia modale (limite ±2 cent)
- Confermato nel codice corrente: Pa/Ni hanno già i modi legati alla fondamentale (`w = n × w1`). Il `partials.csv` allegato non era disponibile dopo il ripristino; le misure sono state rigenerate dai coefficienti effettivi del modello host.
- La ricerca opposta entro ±2 cent sceglie T1 Pa `+2` e T2 Ni `−2` prima della compensazione pitch e della griglia modale storica. Le fondamentali misurate sull'audio sono Pa `+2,00` cent e Ni `−1,80` cent dai rapporti custom.
- Su E3, jawari T1 `6/6/6/6`, T2 `1/1/1/1`, 14/14 coppie modali selezionate senza riuso: prima della correzione, RMS dello scarto `14,538 → 11,955` cent (−17,8%) e massimo `17,964 → 14,022` cent (−21,9%). Dopo la correzione, residuo massimo `0,0000` cent. Il retune locale massimo scende `8,982 → 7,011` cent; includendo il pre-shift, RMS dello spostamento di tutti i modi sale `4,100 → 4,412` cent e il massimo resta circa `8,983` cent. Quindi l'allineamento iniziale migliora, ma non è una riduzione uniforme dello spostamento totale.
- A/B host di 30,01 s, peak `−17,7 dBFS`, 0 clipped:
  - baseline senza pre-shift: [pa_ni_e3_pitch-first_grid-0c.wav](./renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-0c.wav), SHA-256 `8fe5a1936a52462c81c715bf68cb70408af5a7e2788ae7490d931ea4073b858f`;
  - pre-shift entro ±2 cent: [pa_ni_e3_pitch-first_grid-2c.wav](./renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-2c.wav), SHA-256 `22a2206ae010c668634c00db978082abe581df755332dce3b6a0c2a3db3c0ca4`.
- Build host e regressioni superati: 0 fallimenti, costo stimato massimo `79,68%` di un core; `git diff --check` superato. Esperimento solo host, senza modifica al DSP firmware, build target o flash. STOP in attesa dell'ascolto.

### Iterazione richiesta — build pitch-first grid 0c e sample host ±4
- Per il firmware usare la baseline pitch-first grid 0c: nessun pre-shift Pa/Ni e nessun matching modale sperimentale. Questa indicazione aggiorna la precedente richiesta di portare nel firmware la variante ±2.
- Il render host ±4 resta separato dal firmware: 30,01 s, 14/14 coppie, picco −17,0 dBFS, nessun clipping, Sa finale a 164,814 Hz. SHA-256 `b3ae490299ad97355eff93cf64c5041dccd48b9ae883133720a30e21b283779f`.
- Simulatore host superato, inclusi reset e persistenza. Build target `3B2019B4`: app 484.748 B su slot 581.564 B (96.816 B liberi); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. La build usa il DSP firmware esistente, senza il helper host modal-lock.
- Il test del pacchetto in fm1-emu non è stato eseguito: `refs/fm1-emu` non è presente nel workspace. Il simulatore host ha invece eseguito con successo lo scenario firmware.
- Flash app-only completato con `fm1_install.py build/teentaal.fwsc --no-resources --yes --port "TEENTAAL FM-1"`: installazione rapida, solo settori cambiati, risorse escluse. Verifica post-riavvio: `FM-1_7700 [running]`; bootloader e SPL preservati.
- STOP per l'ascolto di ElectroNick sul firmware grid 0c e sul sample host ±4. Non promuovere il render ±4 a firmware senza una nuova richiesta.

### Nuova iterazione richiesta — prova firmware pitch-first grid ±4
- Su richiesta aggiornata, provare sul dispositivo la variante già renderizzata su host: E3, T1 Pa/jawari 6 con pre-shift +4 cent; T2 Ni/jawari 1 con pre-shift −4 cent; poi matching delle stesse famiglie modali.
- Applicare la prova solo quando la configurazione corrisponde al caso E3 Pa/Ni; niente lavoro per campione. Mantenere i parametri fine utente separati dagli offset sperimentali.
- Il matching è condiviso da host e target e usa solo float; gli offset interni ±4 non cambiano i fine tuning salvati. L'attivazione è confinata a Sa E3/A4 440, T1 Pa/fine 0/jawari first 6, T2 Ni/fine 0/jawari first 1, con extra disattivata. Il matching si esegue a blocco, fuori dal loop per-campione; fuori profilo gli offset vengono rimossi.
- `sh tools/test/run_tests.sh`: regressioni 0 fallimenti, costo stimato massimo 79,68% di un core e 4 test web superati. Il test dedicato verifica 14/14 coppie allineate entro 0,02 cent e rimozione degli offset uscendo dal profilo. `tools/fw.sh --host` supera lo scenario del simulatore, inclusi reset e persistenza.
- Render host ±4 aggiornato: T1 +4/T2 −4 cent, 14/14 coppie, RMS gap 10,274 cent, massimo 12,851 → 0,0000 cent, retune modale massimo 6,426 cent, spostamento totale RMS/massimo 5,236/8,984 cent. WAV 30,01 s, picco −17,1 dBFS, 0 clipping, SHA-256 `f29055258d1dcb8f3516a753227d42a07185fd43186fe8b2bee93989c85b5da6`.
- Build target `A408ED2F`: app 489.060 B su slot 581.564 B (92.504 B liberi, 7.496 B sotto il margine progettuale di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 212.020/344.064 B e `.ram_text` 5.800/32.768 B. Nessuna routine soft-double.
- Flash app-only completato con `--no-resources`: fast install, scritti solo i settori cambiati. Verifica post-riavvio: `FM-1_7700 [running]`; bootloader e SPL preservati. Il test pacchetto in fm1-emu non era disponibile perché `refs/fm1-emu` manca nel workspace.
- Il nuovo build ID può azzerare le impostazioni persistite: per attivare la prova impostare Sa E3, T1 Pa/jawari first 6 e T2 Ni/jawari first 1, con fine 0 ed extra off; poi avviare i due tanpura. STOP per l'ascolto di ElectroNick.

### Nuova iterazione richiesta — prova pitch-first grid ±10
- Su richiesta di ElectroNick, ripetere l'audition Pa/Ni a E3 con limite massimo ±10 cent, mantenendo le stesse famiglie modali e la stessa configurazione del test ±4.
- Il renderer host seleziona T1 +5/T2 −5 cent entro il limite ±10; 14/14 coppie, RMS gap 9,926 cent, massimo 14,822 → 0,0000 cent. Il firmware userà lo stesso pre-shift selezionato.
- Sample host: 30,01 s, picco −17,7 dBFS, 0 clipping, Sa finale 164,814 Hz. SHA-256 `2b54a94eea39ac4b2fde73952722978a62137011ea05e0381c677bef808b4da6`.
- Regressioni: 0 fallite; costo audio stimato massimo 79,68% di un core. Scenario host superato (125.944 ms simulati, nessun crash).
- Build target con Colima (`linux/x86_64`): ID `1CE2A75B`; app 489.060 B su slot 581.564 B (92.504 B liberi, 7.496 B sotto il margine progettuale di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 212.020/344.064 B, `.ram_text` 5.800/32.768 B. Pacchetto 614.938 B; controlli target superati.
- Flash app-only su `TEENTAAL FM-1` con `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`: completato, fast install dei soli settori cambiati, risorse escluse. Verifica post-riavvio: `FM-1_7700 [running]`; bootloader e SPL originali preservati.
- Il nuovo build ID può resettare i settings. Per attivare il profilo audition: Sa E3/A4 440, T1 Pa/fine 0/jawari first 6, T2 Ni/fine 0/jawari first 1, extra disattivata; avviare entrambi i tanpura.
- STOP per l'ascolto di ElectroNick sul dispositivo e sul [sample host](./renders/step-2b-modal-lock/pa_ni_e3_pitch-first_grid-10c.wav).

### Iterazione richiesta — default jawari per gruppo
- Impostare T1 con prima corda Ni e jawari 1/1/1/1, T2 con prima corda Pa e jawari 6/6/6/6, nell'ordine first/extra/Sa/kharaj.
- Allineare firmware, reset/fresh settings, Tanpura Lab, test e documentazione; verificare default e persistenza.
- Eseguire i test, buildare e flashare app-only su richiesta esplicita, poi creare il commit senza includere i WAV non tracciati.

### Esito — default jawari per gruppo
- Default finali: T1 Ni con jawari `1/1/1/1`, T2 Pa con jawari `6/6/6/6` (first/extra/Sa/kharaj). Aggiornati motore, impostazioni nuove/reset, Tanpura Lab, manuali e test; i settings di una build precedente vengono ignorati dal normale controllo `FM1B_BUILD`.
- `sh tools/test/run_tests.sh`: 0 regressioni fallite e 4 test web superati; costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile. `PATH="$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH" sh tools/fw.sh --host` supera lo scenario completo, inclusi reset e persistenza.
- Build target `8171BC22`: app 484.748 B su slot 581.564 B (96.816 B liberi); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. Nessuna routine soft-double.
- Flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes --port "TEENTAAL FM-1"`: fast install riuscita, scritti solo i settori cambiati; risorse escluse. L'installer ha verificato il riavvio come `FM-1_7700 [running]`; bootloader e SPL originali preservati.
- `git diff --check` superato.

### Iterazione richiesta — ripristino del pitch Pa/Ni
- Rimuovere il matching incrociato dei modi e gli offset nascosti delle fondamentali per la coppia Pa/Ni, mantenendo l'armonicità interna delle singole corde e il pitch definito dai rapporti custom.
- Verificare su host le fondamentali Pa/Ni a E3, la loro distanza modale, il costo CPU e un sample di 30 s con T1 Pa/jawari 6 e T2 Ni/jawari 1.
- Dopo il superamento dei test, build target e flash app-only esplicitamente richiesto da ElectroNick, senza risorse né modifiche a bootloader/SPL.

### Esito — pitch-priority ripristinato
- Rimosso il matching cross-modale e i relativi target per modo/offset nascosti; resta attiva l'armonizzazione interna delle singole corde Pa e Ni.
- A E3, jawari T1/T2 6/1, la regressione misura Pa a −0,03 cent da 123,610 Hz e Ni a +1,75 cent da 156,408 Hz (gate ±2 cent). Il 5° modo Pa e il 4° modo Ni restano separati di 17,96 cent.
- `sh tools/test/run_tests.sh`: 0 regressioni fallite e 3 test web superati; costo stimato massimo 79,68% di un core. Aggiornati intenzionalmente gli 11 hash golden audio modificati. Lo scenario `fw.sh --host` passa; su macOS `perf_event_open` non è disponibile per misure CPU hardware.
- Sample host di 30,01 s: [pa_ni_e3_pitch-priority.wav](renders/step-2b-pitch-priority/pa_ni_e3_pitch-priority.wav), picco −14,8 dBFS, 0 campioni clipped, SHA-256 `c163ff559bb540fedc01053b7cfdd15f11ceffe2dba818a00a868b7bb136a825`.
- Build target `E57DD3F9`: app 484.748 B su slot 581.564 B (96.816 B liberi, 3.184 B sotto il margine progettuale di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. Nessuna routine soft-double.
- Flash app-only con `--no-resources --yes`: fast install completata, scritti solo i settori cambiati; risorse, bootloader e SPL preservati. La verifica post-riavvio riporta `FM-1_7700 [running]`; `--info` non espone il build ID.
- `git diff --check` superato.

### STOP
- In attesa dell'ascolto di ElectroNick sul nuovo sample e sul dispositivo. I pitch delle fondamentali rispettano i rapporti custom; il test conferma che i parziali Pa/Ni possono restare disallineati.
- Non passare allo step successivo senza approvazione esplicita.

### Storico — esito del matching modale esteso (superato)
- La selezione include le famiglie 5:4, 19:15, 24:19, 43:34 e 67:53; i conflitti sono risolti assegnando ogni modo una sola volta e privilegiando le coppie con minore scarto.
- La regressione copre 1.944 configurazioni: 27 Sa × 6 jawari T1 × 6 jawari T2, per entrambi gli orientamenti Pa/Ni. Sono state allineate 18.432 coppie 5:4 e 8.928 coppie aggiuntive; ogni coppia selezionata resta entro 0,02 cent. Le coppie non selezionate non sono garantite senza battimenti.
- Entrambe le fondamentali restano entro ±4 cent. Nel caso E3 predefinito il test misura T1 Pa a +4,00 cent e T2 Ni a −3,71 cent dai rispettivi rapporti custom.
- `sh tools/test/run_tests.sh`: 0 regressioni fallite e 3 test web superati; costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile per misure CPU hardware. `PATH="$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH" sh tools/fw.sh --host` supera lo scenario del simulatore firmware.
- Sample host di 30,01 s: [pa_ni_e3_modal-lock-extended.wav](renders/step-2b-modal-lock/pa_ni_e3_modal-lock-extended.wav), picco −17,5 dBFS, 0 campioni clipped, SHA-256 `c2267b31f72bf7e7419d0617663bcc5654f44ac0befb26b1dc6b67737e9fd3a5`.
- Build target `2A5B3A6D`: app 486.500 B su slot 581.564 B (95.064 B liberi, 4.936 B sotto il margine progettuale di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 212.772/344.064 B e `.ram_text` 5.800/32.768 B. Verificata assenza di routine soft-double.
- Flash app-only su richiesta esplicita, con `--no-resources --yes`: installazione rapida completata e scritti solo i settori cambiati; bootloader, SPL e risorse preservati. La verifica post-riavvio riporta `FM-1_7700 [running]`; il comando `--info` non espone il build ID.
- `git diff --check` superato.

### STOP della prova modal-lock (superato)
- In attesa dell'ascolto di ElectroNick sul nuovo sample e sul dispositivo. I test coprono entrambi gli orientamenti e l'intera griglia discreta, ma non garantiscono l'assenza percettiva di battimenti tra modalità non selezionate o tra valori continui fuori griglia.
- Non passare allo step successivo senza approvazione esplicita.

### Storico — flash precedente con allineamento modale
- Il build `81A908D4` era stato flashato app-only come prova precedente; è stato sostituito dal build pitch-priority qui sotto.
- Quella build aveva app 485.396 B su slot 581.564 B, `.data+.bss` 67.920/98.304 B, pool 212.004/344.064 B e `.ram_text` 5.800/32.768 B.

### Storico — prova temporanea con priorità all'intonazione Pa/Ni (superata)
- Interpretazione di "pitch corretto": rispettare i rapporti custom per Pa e Ni senza l'offset selettivo che spostava T2 fino a 4 cent per allineare i modi.
- Restano armoniche le singole corde Pa/Ni; è stato rimosso l'allineamento incrociato dei modi tra i due tanpura. La decisione è registrata in `DECISIONS.md` e la modalità precedente è marcata come superata.

### Esito della prova pitch-priority (superato)
- Test pitch al default E3, jawari T1/T2 6/1: Pa misurato a −0,03 cent da 123,610 Hz; Ni a +1,75 cent da 156,408 Hz. La tolleranza del test è ±2 cent.
- Verificati 972 casi (27 Sa × 6 jawari T1 × 6 jawari T2); il 5° modo Pa e il 4° modo Ni restano intenzionalmente separati, con distanza minima di 9,72 cent.
- `sh tools/test/run_tests.sh`: regressioni host superate (0 fallite), 3 test web superati; costo stimato massimo 79,68% di un core. `perf_event_open` non è disponibile su macOS, quindi non è una misura CPU hardware.
- `PATH="$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH" sh tools/fw.sh --host`: scenario firmware superato, inclusi navigazione EDIT, valori fine/extra, reset e persistenza.
- Sample Pa/Ni E3, T1 jawari 6, T2 jawari 1, 30,01 s: [pa_ni_e3_pitch-priority.wav](renders/step-2b-pitch-priority/pa_ni_e3_pitch-priority.wav). Picco −16,3 dBFS, nessun clipping; SHA-256 `ffc5a330e23b8d23395fbc6224f795f7cffde8527bacd7a7d38f816b62bf34cb`.
- Build target `0606090B`: app 484.744/581.564 B (96.820 B liberi, 3.180 B sotto il margine progettuale di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. Nessuna routine soft-double.
- Flash eseguito app-only con `--no-resources --yes` sulla porta `TEENTAAL FM-1`; installazione rapida completata, risorse escluse. Pre- e post-flash `--info`: `FM-1_7700 [running]`. Bootloader e SPL preservati.
- `git diff --check` superato.

### STOP della prova pitch-priority (superato)
- In attesa dell'ascolto di ElectroNick sul nuovo sample e sul dispositivo. I test misurano il pitch delle fondamentali e la separazione modale, non garantiscono l'assenza percettiva di battimenti per ogni configurazione.
- Non passare allo step successivo senza approvazione esplicita.

## Audit precedente della scala Just 7L (storico, superato)

> Le misure, i piani e i render sotto si riferiscono alla scala Just 7L precedente e non descrivono il DSP custom corrente. La regressione `modal_match` e i WAV in `renders/step-2b-custom-scale/` sono i riferimenti aggiornati.

### Nuova richiesta: profilo swara unico (2026-12-08)
- Implementare i 18 rapporti richiesti, interpretando SA 0,500 come Sa grave e normalizzando per 0,500 (Sa di riferimento = 1/1; Sa superiore = 2/1).
- Rendere questo l'unico profilo di accordatura disponibile, senza opzioni EQUAL/Just/Pyth; mantenere i controlli di Sa/A4 e gli altri parametri indipendenti.
- Rimuovere i controlli THREAD POS per entrambi i tanpura, bloccando T1 a 0 mm e T2 al default attuale di +0,5 mm per non cambiare il suono.
- Per Pa/Ni, privilegiare l'allineamento modale esatto rispetto all'intonazione assoluta di T2, con deviazione massima di 4 cent: mantenere la fondamentale di T2 entro tale limite e correggere selettivamente i modi corrispondenti.
- Aggiornare firmware, web renderer, UI e documentazione; testare i 18 intervalli, i default fissati e l'allineamento dei modi sulla griglia Sa/jawari. Produrre WAV host per ascolto. Nessun flash senza richiesta.

### Piano
- Misurare i battimenti tra le coppie di parziali dei due tanpura per tutte le combinazioni discrete configurabili: swara (0–17) × temperamento × jawari T1/T2 (1–6) × THREAD POS T1/T2 (0/0,5 mm), ai 27 nodi Sa supportati.
- Separare coincidenze armoniche teoriche previste dal temperamento da scarti prodotti da compensazione pitch, dispersione o jawari; non alterare gli intervalli musicali per eliminare battimenti intenzionali.
- Considerare EQUAL come alternativa, come autorizzato da ElectroNick, ma cambiare temperamento solo se le misure lo giustificano. Aggiungere uno strumento host ripetibile, rendere WAV A/B del default e del caso peggiore e intervenire solo sui parziali con discrepanza verificata. Verificare anche i nodi Sa, i test host e il costo CPU.

### Verifica prevista
- Test modal-match Pa/Ni su tutti i 27 nodi Sa e le 36 coppie jawari T1/T2: modi accoppiati identici entro la tolleranza numerica, offset della fondamentale T2 sempre entro ±4 cent.
- Verificare anche la scala esatta dei 18 swara, la persistenza dei setting legacy, la rimozione dei controlli THREAD POS e i test host/web. Riportare il costo CPU, i casi non coperti (altre coppie di swara e valori continui) e produrre WAV A/B. Nessun flash target senza nuova richiesta.

### Misure preliminari
- Regressioni host prima delle modifiche: 0 fallimenti; costo stimato massimo 79,68% di un core. Nessuna modifica DSP ancora applicata.
- Con Sa E3/A4 440, T1 Pa/jawari 6/THREAD POS 0 e T2 Ni/jawari 1/THREAD POS +0,5 mm, le prime otto coppie Pa 5k/Ni 4k in JUST 7L differiscono di 0,35–1,89 Hz. In EQUAL la prima coppia differisce di 4,39 Hz e l'ottava di 36,99 Hz: tornare a EQUAL peggiora questa causa di battimento.
- ElectroNick ha scelto di privilegiare l'allineamento dei parziali, accettando offset fino a circa 0,5 cent. La prova +0,5 cent resta un A/B host: nessun offset runtime è stato applicato.
- Anche le corde Sa uguali con jawari 6/1 mostrano differenze spettrali di 0,17–0,50 Hz nei primi sei modi. Il jawari cambia l'evoluzione spettrale nel tempo; l'allineamento di un singolo pitch offset non garantisce di coincidere su tutti i parziali.

### Audit modale completato (2026-12-08)
- Aggiunto `make build-host/verify_partials`: analizza 1.259.712 configurazioni per temperamento (27 Sa × 18 swara T1 × 18 swara T2 × jawari 6×6 × THREAD POS 2×2), a A4=440 e fine tuning zero. Sono state conteggiate 638.711 coppie teoriche in EQUAL, 10.198.149 in JUST 7L e 8.160.207 in PYTH. Per Sa e swara inarmonici, l'accoppiamento di indici è diagnostico, non una misura del battimento udibile; la stima pitch-offset è limitata alle coppie di corde Pa/Ni a modi armonici e ai primi otto modi comuni sotto 8,5 kHz.
- Default E3, JUST 7L, T1 Pa/jawari 6/thread 0, T2 Ni/jawari 1/thread +0,5 mm: i modi 5/4 sono 608,724/607,620 Hz, scarto 1,104 Hz. Allineare esattamente i primi otto modi comuni richiede +3,143 cent su T2, oltre il limite concordato; limitando l'offset a +0,5 cent, l'RMS non pesato dei primi otto scarti passa da 5,575 a 4,689 Hz.
- Sulle 15.552 configurazioni armoniche JUST 7L, l'offset ottimo locale varia da −11,39 a +11,39 cent; solo 4.122 ottimi rientrano in ±0,5 cent. Un offset globale ottimo è praticamente nullo (−0,009 cent), quindi non esiste una correzione globale che sistemi tutte le coppie. PYTH ha uno scarto RMS più basso sulla propria griglia; EQUAL non crea coincidenze Pa/Ni e dalle misure preliminari peggiora il default. Non cambio temperamento né DSP.
- WAV A/B mono da 12 s, renderer firmware host, stessi livelli per ogni coppia: [pa_ni_current.wav](./renders/step-2b-partials-audit/pa_ni_current.wav), [pa_ni_t2_plus_0.5cent.wav](./renders/step-2b-partials-audit/pa_ni_t2_plus_0.5cent.wav), [pa_ni_high_sa_current.wav](./renders/step-2b-partials-audit/pa_ni_high_sa_current.wav), [pa_ni_high_sa_t2_plus_0.5cent.wav](./renders/step-2b-partials-audit/pa_ni_high_sa_t2_plus_0.5cent.wav). I render sono prove d'ascolto, non una validazione percettiva automatica.
- `sh tools/test/run_tests.sh`: 0 regressioni fallite, 3 test web superati; costo stimato massimo 79,68% di un core. Nessuna modifica DSP e nessun flash. ElectroNick non ha potuto valutare gli A/B; Step 2b resta in STOP, senza offset applicati, in attesa di feedback d'ascolto o di una nuova indicazione sul compromesso.

## Default tanpura aggiornati (2026-12-07)

- Impostati i default richiesti: T1 Pa, volume 50% e jawari 6 su tutti e quattro i gruppi; T2 Ni, fase 50%, ritardo 250 ms, volume 50%, jawari 1 su tutti i gruppi e THREAD POS +0,5 mm.
- Irregolarità condivisa 50% e filtro condiviso 7,0 kHz.
- Aggiornati i default iniziali e di ripristino, i controlli regressivi e i manuali. `sh tools/test/run_tests.sh` passa (0 regressioni, massimo stimato 79,68% di un core) e lo scenario `fw_basic.txt` passa, inclusi reset e riavvio.
- `tools/fw.sh --host` non rigenera il font in questo ambiente perché Pillow non include libraqm; il simulatore è stato compilato usando l'header font già generato e lo scenario è stato eseguito con esito positivo. `perf_event_open` non è disponibile per misure CPU reali su macOS.
- Build target `DD09033C`: app 484.988 B su slot 581.564 B, margine 96.576 B (3.424 B sotto il minimo progettuale). Su richiesta, flash app-only con `--no-resources`; completato e verificato al riavvio come `FM-1_7700 [running]`. Bootloader e SPL non sono stati aggiornati.

## Completato: ricalibrazione pitch con rigidità di contatto a 300 kN/m (2026-12-07)

- Feedback di ascolto sulla build `58F23286`: resta una lieve dissonanza al jawari 6 anche con THREAD POS di T2 a 0 mm.
- Prova richiesta: portare la rigidità di contatto `model_kc` di entrambi i tanpura a 300.000 N/m, senza alterare gli altri parametri.
- Verifica: test regressivo conferma `model_kc = 300000 N/m` su tutte le corde di T1 e T2. Le cinque lunghezze corrispondenti coincidono con scarto massimo stampato di 0,000 µm per 27 valori di Sa da −1900 a +700 cents.
- Implementazione precedente: estendere l'allineamento a tutti i modi delle corde Pa/Ni, anche non coincidenti con Sa.
- Implementazione completata: per Pa/Ni il modo `n` usa `n × f1`; il contatto jawari resta attivo, ma la rigidità non introduce più dispersione nelle frequenze modali. Sa e gli altri swara mantengono il modello precedente.
- La tabella di 4.440 correzioni dei soli modi condivisi e il relativo codice di calibrazione sono stati rimossi dal runtime; il CSV in `renders/step-2b-pa-ni-partials/` resta solo come storico.
- Verifica modale: 29.698 modi sull'intera griglia Sa −1900…+700 cents, jawari 1–6 e thread 0/+0,5 mm; errore massimo 0,0002 cent. I test verificano anche che Sa e gli altri swara non vengano armonizzati.
- Regressioni: rigenerati intenzionalmente i 19 hash audio dei tanpura; `sh tools/test/run_tests.sh` passa senza aggiornare i golden (0 fallimenti; 3 test web). Costo stimato massimo 79,68% di un core; su macOS `perf_event_open` non è disponibile per misurare il costo reale.
- `make -B build-host/render`: renderer host compilato con il DSP aggiornato.
- Build target `7E4A18EF`: app 484.936 B su slot 581.564 B (96.628 B liberi, 3.372 B sotto il margine di progetto di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. Il firmware rientra nello slot; pacchetto `build/teentaal.fwsc` 614.938 B.
- Flash app-only del pacchetto `build/teentaal.fwsc` su richiesta esplicita: `platform/fm1-base/tools/fm1_install.py ... --port "TEENTAAL FM-1" --no-resources --yes`. Fast install completata (`done`), con scrittura dei soli settori cambiati; risorse escluse e bootloader/SPL originali preservati.
- Flash app-only della build `7E4A18EF` su richiesta esplicita: `platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`. Fast install completata (`done`), solo settori cambiati, risorse escluse e bootloader/SPL preservati.
- Verifica post-riavvio con `fm1_install.py --info --port "TEENTAAL FM-1"`: `FM-1_7700 [running]`. L'identità restituita non espone il build ID.
- Il build ID può resettare le impostazioni salvate; prima dell'ascolto verificare che THREAD POS di T2 sia ancora 0 mm, come nella prova precedente.
- Dopo l'ascolto di `7E4A18EF`, ElectroNick riferisce che resta una differenza minima.
- Misura host con probe DSP aggiornato: Sa E3, Just 7L, jawari 6, THREAD POS 0 su entrambi, rigidità 300 kN/m, centroide di potenza 0–4 s. La 5a parziale del Pa misura 617,9569 Hz e la 4a del Ni 618,0908 Hz contro 618,052 Hz teorici: differenza Pa−Ni −0,1339 Hz (−0,3752 cent), equivalente a un battimento lento di circa 7,5 s.
- Ipotesi principale: le tabelle `pitch_compensation` sono state calibrate con la vecchia configurazione da 120 kN/m e non dipendono da `model_kc`; la correzione residua Pa/Ni quindi non si annulla a 300 kN/m. Il contatto jawari non lineare può aggiungere deriva con l'ampiezza; la deriva storica non è stata rimisurata in questa configurazione. Se dopo il flash T2 è tornato a THREAD POS +0,5 mm, quello aggiunge un'ulteriore differenza geometrica.
- Richiesta esplicita di ElectroNick: rigenerare le tabelle di compensazione con `model_kc = 300000 N/m`.
- Ricalibrazione completata dopo aver ricompilato `build-host/pitch_probe` con il modello a 300 kN/m. Rigenerate le tabelle standard, registro alto, jawari 2/4 e THREAD POS +0,5 mm; gli overlay jawari usano ora passi di 0,0001 cent.
- `verify_pitch.py`: griglia standard superata (prima corda max 0,088 cent, Sa 0,068, kharaj 0,049, preview 0,366; nessun caso oltre i rispettivi gate 0,1/0,5 cent). Overlay jawari 2 e 4 e THREAD POS +0,5 mm superati: nessun punto oltre 0,01 cent per le corde calibrate; preview entro 0,5 cent. I casi casuali fuori griglia restano diagnostici e non gated.
- `sh tools/test/run_tests.sh`: 0 fallimenti dopo aggiornamento intenzionale dei golden audio; costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile.
- Build target `AFE450A0`: app 484.936 B su slot 581.564 B (96.628 B liberi, 3.372 B sotto il margine di progetto di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B e `.ram_text` 5.800/32.768 B. Pacchetto `build/teentaal.fwsc` 614.938 B.
- Su richiesta di ElectroNick: flash app-only `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`; fast install completata, risorse escluse e bootloader/SPL preservati.
- Verifica post-riavvio: `fm1_install.py --info --port "TEENTAAL FM-1"` riporta `FM-1_7700 [running]`; il comando non espone il build ID. Il nuovo build può ripristinare i parametri salvati: verificare THREAD POS di T2 prima di confrontare con la prova a 0 mm (default firmware +0,5 mm).
- **STOP** — attendere l'ascolto e il feedback di ElectroNick; firmware installato, nessuna ulteriore modifica o flash senza nuova richiesta.

## Completato: Just 7L predefinito con scala shuddha 5-limit (2026-12-07)

- JUST 7L è ora il default nel firmware e nei renderer host/webapp. Sa, Re, Ga, Ma, Pa, Dha e Ni usano 1/1, 9/8, 5/4, 4/3, 3/2, 5/3 e 15/8; sono mantenuti i rapporti Just 7L esistenti per i cinque swara cromatici e l'ottava 2/1.
- Aggiornati i default di avvio/ripristino, il renderer DAFx, gli scenari, le regressioni audio e la documentazione. EQUAL e JUST PYTH restano selezionabili.

### Verifiche
- `sh tools/test/run_tests.sh`: regressioni superate dopo l'aggiornamento intenzionale dei golden audio; 0 fallimenti, costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile.
- `python3 tools/test/test_web_tuning.py`: 3 test superati, inclusi rapporti shuddha, mappature cromatiche mantenute e ottava.
- `PATH="$HOME/.venvs/teentaal/bin:$PATH" sh tools/fw.sh --host`: build host e scenario firmware superati; default Just 7L, reset e persistenza verificati. Il PATH usa il venv esistente con supporto RAQM richiesto dalla generazione font.
- Build target `A08ABF96`: app 484.896 B su slot 581.564 B (96.668 B liberi, 3.332 B sotto il margine di progetto di 100.000 B); `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B, `.ram_text` 5.800/32.768 B. Pacchetto `build/teentaal.fwsc` 614.938 B.
- Flash su richiesta esplicita con `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`: fast install, solo settori cambiati, risorse escluse; bootloader e SPL originali preservati. Esito: `done: the FM-1 runs FM-1_7700`.
- Verifica post-riavvio con `fm1_install.py --info --port "TEENTAAL FM-1"`: `FM-1_7700 [running]`. Colima era attivo; per build e' stato aggiunto `/opt/homebrew/bin` al PATH della shell.
- **STOP** — attendere l'ascolto e il feedback di ElectroNick.

## Completato: FX filtro indipendente per i tanpura nella webapp (2026-12-07)

- Ogni scheda Tanpura A–D espone FX con bypass, Low-pass/Band-pass/High-pass, cutoff 20–18.000 Hz e risonanza Q 0,1–18. Default: bypass, 7.500 Hz, Q 0,7.
- Il filtro Web Audio è in tempo reale, con ramo dry/wet, nel percorso di riproduzione del solo tanpura corrispondente; parametri non inviati a `/api/render`. DSP firmware invariato.
- Browser test su localhost: tutte e quattro le schede espongono i controlli; A è stata avviata con filtro attivo, cambiata live da High-pass a Band-pass e regolata, mentre B è stata avviata con FX bypassato. Entrambi sono rimasti in riproduzione; gli stati FX sono rimasti indipendenti.
- Verificati due payload `/api/render` senza campi FX e nessun errore JavaScript nel browser. `git diff --check` superato. `node --check` non disponibile perché Node.js non è installato.
- **STOP** — attendere l'ascolto e il feedback di ElectroNick.

## Completato: Just Intonation 7-limit e griglia THREAD POS (2026-12-07)

- Sostituito il profilo Just 5 con la mappatura 7-limit documentata in `DECISIONS.md`; la griglia THREAD POS +0,5 mm è stata ricalibrata sul nuovo asse. La correzione vale per la prima corda e la corda extra, non per Sa, kharaj o preview.
- La griglia calibra i 12 rapporti nell'ottava, le estensioni d'ottava, 27 valori di Sa e jawari 1–6. Il rapporto 7/5 è assegnato a Ma tivra e 7/4 a Ni komal; la mappatura completa è esplicita in `dsp/tuning.c`.

### Verifiche
- `make build-host/pitch_probe` eseguito dopo aver generato la tabella, così il probe usa i coefficienti nuovi.
- `calibrate_pitch.py --generate --thread-pos05 --jobs 4`: 5.184 configurazioni; residuo massimo sulla griglia 0,01 cent alla precisione stampata.
- `verify_pitch.py --thread-pos05 --jobs 4`: 2.916 nodi Just 7, nessuno oltre 0,01 cent; massimo stampato 0,010 cent. 500 casi fuori griglia: massimo 1,943 cent, informativo e non gated.
- Cross-check sulla stessa griglia: Equal massimo 3,158 cent (607/2.916 oltre 0,1); Pythagorean massimo 3,020 cent (625/2.916 oltre 0,1). La precisione dichiarata non si estende agli altri temperamenti.
- `sh tools/test/run_tests.sh`: 0 fallimenti dopo l'aggiornamento dei golden per i render cambiati intenzionalmente; costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile.
- `sh tools/fw.sh --host`: scenario firmware superato, inclusi Just 7, persistenza, default e controlli T1/T2.
- Build target `720D2366`: app 484.896 B su slot 581.564 B; liberi 96.668 B, cioè 3.332 B sotto il margine di progetto di 100.000 B. `.data+.bss` 67.920/98.304 B, pool 211.996/344.064 B, `.ram_text` 5.800/32.768 B. Pacchetto `build/teentaal.fwsc` 614.938 B.

### Flash e limiti
- Su richiesta esplicita di ElectroNick, flash app-only eseguito con `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`: fast install, risorse escluse, staging OTA usato come autorizzato; bootloader e SPL originali preservati.
- Verifica post-riavvio con `fm1_install.py --info --port "TEENTAAL FM-1"`: `FM-1_7700 [running]`. L'identità restituita non mostra il build ID, quindi non conferma autonomamente `720D2366`.
- Il margine resta 96.668 B, 3.332 B sotto il minimo di progetto di 100.000 B; l'installazione è stata eseguita dopo l'esplicita richiesta di flash. L'emulatore target non è installato.
- **STOP** — attendere l'ascolto e l'approvazione di ElectroNick prima di ulteriori modifiche.

## Completato: nuovi default dei tanpura (2026-12-07)

- T1: prima corda Ni, THREAD POS 0 mm, volume 40%; T2: prima corda Pa, fase 10%, THREAD POS +0,5 mm, volume 50%; irregolarità tanpura 0%.
- Aggiornati i default di avvio e ripristino, lo scenario firmware, le regressioni audio e i manuali.

### Verifiche
- `sh tools/fw.sh --host`: scenario superato; valori verificati all'avvio, dopo reset e dopo riavvio.
- `sh tools/test/run_tests.sh`: `regress ok` (0 fallimenti), costo massimo stimato 79,68% di un core; i golden audio sono stati aggiornati per la configurazione intenzionale.
- Build target `82E0795D`: app `484.896 B` su slot `581.564 B`, liberi `96.668 B` (3.332 B sotto il margine di progetto di 100.000 B); `.data+.bss` `67.920/98.304 B`, pool `211.996/344.064 B`.
- Flash app-only fast con `--no-resources`; risorse escluse e SPL/bootloader non modificati. Verifica post-riavvio: `FM-1_7700 [running]` su `TEENTAAL FM-1`.
- **STOP** — attendere l'ascolto di ElectroNick.

## Storico superato: griglia THREAD POS con riferimento Just 5 (2026-12-07)

- Superata dalla griglia Just 7-limit riportata sopra. La tabella +0,5 mm era calibrata sui nodi Just 5 per i jawari 1–6. Corretto il probe di calibrazione: ricostruire i cents con `note - Sa` differiva di un ULP dal calcolo firmware. Cinque celle al limite erano state ricalibrate col percorso float del firmware.

### Verifiche e installazione
- `verify_pitch.py --thread-pos05 --jobs 4`: 2.916 nodi Just 5, nessuno oltre 0,01 cent (massimo 0,010 cent alla precisione stampata). I casi fuori griglia restano non gated; massimo misurato 1,943 cent.
- Cross-check informativi: Equal massimo 3,158 cent (593/2.916 oltre 0,1); Pythagorean massimo 3,020 cent (618/2.916 oltre 0,1). La tabella non promette la stessa precisione fuori da Just 5.
- `tools/test/run_tests.sh`: 0 regressioni fallite; costo stimato massimo 79,68% di un core. Su macOS `perf_event_open` non è disponibile, quindi i controlli CPU hardware non sono eseguiti. I golden hash sono stati aggiornati per la nuova griglia.
- `tools/fw.sh --host`: scenario firmware superato, inclusi default T1 Ni / T2 Pa, T2 +0,5 mm, volumi 40%/50% e persistenza.
- Build target `E16E54F7`: app 484.896 B su slot 581.564 B; liberi 96.668 B, 3.332 B sotto il margine di progetto di 100.000 B.
- Flash app-only fast su `TEENTAAL FM-1`, con risorse escluse; bootloader e loader OTA preservati. Verifica post-riavvio: `FM-1_7700 [running]`.
- **STOP** — attendere l'ascolto e l'approvazione di ElectroNick prima di procedere oltre.

## Completato: THREAD POS solo sulle corde nota, indipendente T1/T2 (2026-12-07)

- EDIT mostra due righe persistenti, una per tanpura, con 0 mm come default e +0,5 mm come alternativa. La versione delle impostazioni è passata a 16.
- Offset, clamp e compensazione pitch dedicata valgono solo per la prima corda e la corda extra; le due corde Sa alte, il kharaj e la preview restano invariati. T1 e T2 non si inoltrano più il parametro.
- Aggiornati regressioni, scenario UI e manuali.

### Verifiche
- `sh tools/test/run_tests.sh`: 0 fallimenti; costo massimo stimato 79,68% di un core.
- `python3 tools/reference/verify_pitch.py --thread-pos05 --jobs 4`: griglia prima/extra superata, 2.916 casi, massimo 0,010 cent e nessun caso oltre 0,01 cent. I 500 casi casuali fuori griglia non sono gate (massimo 1,846 cent).
- Simulatore host: `fw_basic.txt` superato, inclusi valori T1=+0,5/T2=0 persistiti e verificati dopo riavvio; 126.804 ms simulati.
- Build target con Colima/Docker: superata, build ID `9D5291CB`; app `484.772 B` su slot `581.564 B`, margine `96.792 B` (3.208 B sotto il minimo di progetto di 100.000 B). `.ram_text` `5.800/32.768 B`, `.data+.bss` `67.920/98.304 B`, pool `211.996/344.064 B`.
- Pacchetto `build/teentaal.fwsc` (`614.938 B`, SHA-256 `eef3cacaa8044c5871fbeb26989d849788c74e8edb58dc71a903155978ec756b`) flashato su richiesta esplicita con `fm1_install.py ... --no-resources --yes`: fast install, scritti solo i settori cambiati, risorse escluse. Verifica post-riavvio: `FM-1_7700 [running]` sulla porta `TEENTAAL FM-1`.

### Limiti aperti
- L'emulatore target non è installato (`refs/fm1-emu` e Cargo assenti); il firmware è stato verificato nel simulatore host e sul dispositivo, non nell'emulatore target.
- Il margine flash è inferiore al minimo di progetto di 3.208 B, pur restando l'immagine entro lo slot applicazione.
- La tabella di compensazione pitch è la calibrazione esistente per il profilo swara; la sua accuratezza specifica con la rigidità di T2 (400 kN/m) non è stata ricalibrata.
- **STOP** — firmware installato; attendere l'ascolto e l'approvazione di ElectroNick prima di procedere oltre.

## Stato precedente: THREAD POS condiviso +0,5 mm (build 63BD41B5)

- Implementato un singolo parametro `THREAD POS` condiviso dai due tanpura, con offset a tutte le corde.
- La tabella a +0,5 mm copriva i jawari 1–6. Usava una risoluzione di 0,0001 cent; la calibrazione completa della griglia passava il gate previsto.
- La modifica è stata flashata su richiesta: FM-1_7700 [running]. La nuova richiesta restringe ora l'offset alle sole corde nota e rende il controllo indipendente tra T1 e T2.
- Build flash con app `513.940 B` su slot `581.564 B`: margine libero `67.624 B`, inferiore al minimo richiesto di `100.000 B`. T2 a 400 kN/m non era stato calibrato separatamente.

## Storico verifiche della calibrazione condivisa

- Applicare l'offset a `x_c`, mantenendo il margine dal ponte e la calibrazione pitch per ciascuna posizione.
- La tabella a +0,5 mm copre i jawari 1–6. Uso una risoluzione di 0,0001 cent: con 0,001 cent quattro celle restavano appena oltre il gate di 0,01 cent; la risoluzione più fine le porta entro soglia.
- Corretta anche un'assegnazione nel generatore che duplicava l'ultima colonna jawari su tutte le colonne. La tabella è stata rigenerata e il controllo usa ora i valori distinti per jawari.
- `python3 tools/reference/verify_pitch.py --thread-pos05 --jobs 4`: griglia superata, 2.916 casi prima corda (massimo 0,010 cent), 162 Sa (0,010), 162 kharaj (0,010) e 6.318 preview (0,145; limite 0,5). I casi casuali fuori griglia non sono gate: massimi osservati 3,442 cent prima corda, 2,431 Sa, 0,624 kharaj e 3,435 preview.
- `sh tools/test/run_tests.sh`: 0 fallimenti; costo massimo stimato 79,68% di un core.
- Build target completata nel container Debian `linux/amd64` tramite il contesto Docker Colima; Pillow con `libraqm` ha generato i font e tutti i controlli del firmware sono passati. Build ID `63BD41B5`; app `513.940 B` su slot `581.564 B`, restano `67.624 B`, sotto il margine minimo richiesto di `100.000 B` (mancano `32.376 B`). `.data+.bss` `67.920/98.304 B` e pool `211.996/344.064 B` rispettano i margini RAM; `.ram_text` `5.800/32.768 B`. Pacchetto `build/teentaal.fwsc`: `614.938 B`.
- `sh tools/fw.sh --host` sul Python host resta bloccato perché Pillow non include `libraqm`; i test host separati risultano comunque passati.
- La verifica pitch usa la configurazione tanpura predefinita (rigidità del filo 120 kN/m). La calibrazione specifica di T2, configurato a 400 kN/m, resta da verificare.
- Su autorizzazione esplicita di ElectroNick a usare lo staging OTA, flash app-only eseguito con `fm1_install.py build/teentaal.fwsc --port "TEENTAAL FM-1" --no-resources --yes`: fast install, scritti solo i settori cambiati, risorse escluse. Esito `done: the FM-1 runs FM-1_7700`; verifica successiva `FM-1_7700 [running]`. SPL e bootloader originale non sono stati modificati.
- Il flash è riuscito, ma il margine flash resta sotto il requisito minimo: app `513.940 B` su `581.564 B`, liberi `67.624 B` invece di almeno `100.000 B`. La calibrazione specifica di T2 (400 kN/m) resta da verificare.
- Questa versione condivisa è stata sostituita dalla modifica corrente sopra. Jawari 6 era incluso oltre alla richiesta iniziale 1–5.

## Completato: webapp con quattro tanpura in coppie sincronizzate (2026-12-07)

- Aggiunti i tanpura C e D con controlli e start/stop indipendenti; il default Sa è −800 cent su tutti e quattro.
- Con Synch attivo, A/B e C/D condividono ciascuno il proprio ciclo; avviare un elemento avvia il compagno, mentre gli stop restano indipendenti.
- Verifica browser: quattro schede e quattro Sa a −800 cent; cicli A/B a 6 s e C/D a 7 s; avvio per coppia, stop indipendente e ritorno allo stato fermo superati.
- Webapp attiva su `http://127.0.0.1:8794/`. Firmware DSP invariato.
- **STOP** — attendo ascolto e feedback di ElectroNick.

## Completato: Sa predefinito E3 nella webapp (2026-12-07)

- Impostato il valore iniziale di entrambi gli slider Sa a −800 cent rispetto a C4; i due controlli restano indipendenti e regolabili.
- Verificato ricaricando la webapp su `http://127.0.0.1:8794/`: Tanpura A e B mostrano entrambi −800 ¢. Motori firmware e DAFx invariati.
- **STOP** — modifica limitata al default della webapp.

## Completato: calibrazione jawari 2 e clamp ±1 (2026-12-07)

- Aggiunta una tabella di correzione pitch dedicata a jawari 2 (5 mm), generata dallo script di calibrazione e applicata alle corde principali e alle note preview. La calibrazione J4 resta invariata.
- Ripristinato il clamp float in `tanpura_render` a ±1; il clamp finale del mixer resta a ±`DSP_Q23_MAX`. La precedente prova a ±0,9 è superata.
- `python3 tools/reference/verify_pitch.py --jawari2 --jobs 4`: griglia superata senza eccedenze — prima corda 486 casi, massimo 0,010 cent; Sa 27, massimo 0,010; kharaj 27, massimo 0,009; preview 1053, massimo 0,303 (limite 0,5). I casi casuali fuori griglia sono riportati ma non fanno parte del gate; massimi osservati 2,772 cent prima corda, 2,159 Sa, 0,656 kharaj e 3,670 preview.
- `tools/test/run_tests.sh`: regressione superata, 0 fallimenti; costo massimo stimato 79,68% di un core. Su macOS il contatore CPU hardware non è disponibile (`perf_event_open`).
- `make build-host/pitch_probe`, compilazione sintattica degli script Python e `git diff --check` superati. `make test` completo non è riuscito su macOS perché il target `tanpura_var` richiede `linux/perf_event.h`.
- Nessuna build target né flash eseguite. **STOP** in attesa dell'ascolto e dell'approvazione di ElectroNick.

## Completato: Sa predefinito E3 (2026-12-06)

- Su richiesta di ElectroNick, il Sa condiviso di tanpura, tabla e tono è E3 (−800 cent rispetto a C4, circa 164,81 Hz con A4=440 Hz). Sostituisce la modifica temporanea E4, mai flashata.
- Aggiornati default firmware, test di avvio/ripristino e documentazione.
- `sh tools/fw.sh --host`: build e scenario firmware superati; verificato E3 all'avvio e dopo reset.
- Aggiornati i golden per il cambio intenzionale di accordatura; `sh tools/test/run_tests.sh`: 0 fallimenti, costo massimo stimato 79,68% di un core. Su macOS la misura CPU hardware non è disponibile (`perf_event_open`).
- Build target `sh tools/fw.sh`: riuscita, app 454.572 B, package 614.938 B, build ID `94BA0642`.
- Flash non eseguito: `fm1_install.py` deve caricare l'OTA loader nell'area di staging `0xE0000–0xE4FFF`, fuori da app e dati; `--no-resources` esclude soltanto le risorse. Questa scrittura è vietata dai vincoli di sicurezza hardware. Il device resta sulla build `037D7772`.

## Completato: default tanpura forniti da ElectroNick (2026-12-06)

- Jawari 2 per tutti i gruppi e tutte le note; ciclo 5,5 s; T1 prima corda Ni; T2 prima corda Pa e fase 65%.
- Irregolarità 100%, filtro condiviso a 7,5 kHz, variazione pitch 0%; volume T1/T2 50%, tono 5%, tabla 100%.
- `sh tools/fw.sh --host`: scenario firmware superato, inclusi default all'avvio, salvataggio e ripristino.
- `sh tools/test/run_tests.sh`: 0 fallimenti; aggiornati i golden per il cambio intenzionale del suono; costo massimo stimato 79,68% di un core.
- Nessun build target o flash; sul device resta la build `037D7772`. Sono stati impostati i valori forniti in chat; gli altri campi non specificati restano ai default preesistenti. Il record salvato viene accettato solo se il `FM1B_BUILD` coincide, quindi un flash di build diversa reimposterà anche gli altri campi ai default del firmware.

## Completato: ripristino prova compensazione Ni J4 (2026-12-06)

- Rimosso soltanto l'offset di −3,730271 cent del Ni; conservati la calibrazione J4 e il clamp tanpura ±0,9.
- Ripristinati gli hash pre-prova e verificata la sonda: Ni J4 E3/A440 torna a +29,250271 cent.
- Build `037D7772` riflashata app-only senza risorse; dispositivo verificato `FM-1_7700 [running]`.

## Flashato: clamp tanpura a ±0,9 (2026-12-05) — in attesa di ascolto

- Su richiesta di ElectroNick, clamp float del solo tanpura a ±0,9; il mixer resta a ±DSP_Q23_MAX. Il tetto corrisponde a circa −0,92 dBFS e limita i picchi, non il volume in modo uniforme.
- Golden aggiornati; regressioni host: 0 fallimenti, costo massimo stimato 79,68% di un core. `tanpura_stress quick`: 0 saturazioni oltre il full scale nominale e 0 stati non-finiti; alcuni casi raggiungono il limite di circa −0,9 dBFS.
- Build target `sh tools/fw.sh`: riuscita, app 454.556 B, `.data+.bss` 67.920/98.304 B, pool 211.988/344.064 B; package 614.938 B, build ID `F43FE68A`.
- Flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes`: completato, senza modifiche a risorse, bootloader o SPL. Verifica post-riavvio: `FM-1_7700 [running]`.

## Completato: diagnosi saturazione nel percorso float32 (2026-12-05)

- Individuati due clamp d'ampiezza intenzionali, non dovuti al range limitato di `float32`: `tanpura_render` limita i campioni float a ±1 prima della conversione Q23; `mixer_render` limita la somma finale a ±8388607 e incrementa `mixer.clips`.
- Il modello modale `tstring_run` non ha un clamp d'ampiezza esplicito; `tstring_set_pitch` limita invece la fase modale a fini di stabilità, non il volume.
- `build-host/tanpura_stress quick`: zero campioni clipped e zero stati modali non-finiti; picco più alto riportato circa −0,4 dBFS. Le regressioni host hanno zero clip nel mixer negli scenari testati.
- Non emerge una saturazione causata dalla precisione float singola nelle configurazioni provate. Nessun codice DSP modificato e nessun flash.

## Flashato: calibrazione J4 a 0,01 cent — in attesa di ascolto (2026-12-05)

- Applicata la soglia stretta di 0,01 cent alle sole corde principali J4, conservando correzioni a passi di 0,001 cent; PREVIEW e altri jawari mantengono i gate e le tabelle precedenti.
- Verifica della griglia: 486 casi prima corda, 27 Sa e 27 kharaj; nessun superamento di 0,01 cent. Audit cella per cella: massimi 0,009996, 0,009796 e 0,009856 cent rispettivamente. PREVIEW: massimo 0,093 cent, sotto il gate di 0,5.
- Fuori griglia non c'è garanzia di 0,01: test casuale con massimi 2,060 cent prima corda, 1,612 Sa, 0,659 kharaj e 3,268 PREVIEW.
- Regressioni host dopo aggiornamento dei golden: 0 fallimenti; costo massimo stimato 79,68% di un core.
- Build target `sh tools/fw.sh` riuscita: app 454.552 B, `.data+.bss` 67.920/98.304 B, pool 211.988/344.064 B; pacchetto 614.938 B, build ID `131193F8`. Check memoria, FPU e registri superati.
- Flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes`: completato. Verifica post-riavvio: `FM-1_7700 [running]`. Bootloader, SPL e risorse non modificati.
- In attesa dell'ascolto di ElectroNick.

## Completato: verifica di fattibilità J4 a 0,01 cent (2026-12-05)

- Prova host sulle 1.026 celle di calibrazione delle corde principali (prima corda, Sa, kharaj), con metrica invariata, correzioni a passi di 0,001 cent e gate stretto `abs(residuo) <= 0,01`: **1.026/1.026 celle trovate entro il limite**.
- Massimo residuo trovato: prima corda 0,009996 cent; Sa 0,009796; kharaj 0,009856. È una prova di fattibilità sui punti della griglia, non una garanzia per valori interpolati o fine tuning/A4 variabili.
- Nessuna modifica alla tabella attiva o al DSP; nessun build target e nessun flash. Il firmware sul dispositivo resta quello J4 con soglia 0,05 cent.

## Completato: intonazione del tanpura con jawari 4 (2026-12-05)

### Piano e verifica
- Ricalibrare soltanto la colonna jawari 4 (7 mm), mantenendo invariati il modello sonoro, la UI e le altre colonne.
- Usare la metrica esistente: centroide di potenza della fondamentale nei primi 4 s dopo il pizzico.
- Obiettivo: errore assoluto massimo di 0,05 cent sulle corde principali (prima corda, Sa, kharaj), verificando l'intera griglia Sa e casi fuori griglia con fine tuning e La di riferimento variabili.
- Rendere esplicito il gate nel generatore/verificatore solo se le misure confermano il target; se la variabilità del modello impedisce la soglia, documentare i casi non risolti invece di cambiare il suono o la metrica senza approvazione.
- Verificare anche la regressione host. Nessun build target o flash in questo step.

### Risultati parziali
- Causa del residuo iniziale `+0,07`: il generatore passava la risoluzione da 0,001 cent ai primi job, ma non ai job aggiunti successivamente al pool; questi ultimi ricadevano sulla scala predefinita da 0,01 cent. Corretto il reinvio dei job. Il valore `+0,09` stampato dopo la generazione è il massimo delle PREVIEW, con gate separato di 0,5 cent, non delle corde principali.
- Generata `tanpura/pitch_jawari4_coefs.h` e collegata al DSP solo quando il jawari è 4; le altre impostazioni di jawari continuano a usare le tabelle esistenti.
- Verifica della griglia J4: prima corda 486 casi, massimo visualizzato 0,050 cent; Sa 27 casi, 0,049; kharaj 27 casi, 0,041. Nessun caso supera il gate stretto di 0,05 cent. PREVIEW: massimo 0,093 cent, sotto il proprio gate di 0,5.
- Fuori griglia il requisito globale non è raggiunto: nei casi casuali la prima corda arriva a 2,261 cent, Sa a 1,700 e kharaj a 0,659; PREVIEW arriva a 3,268 cent. Questi risultati sono riportati separatamente e non sono mascherati dal pass della griglia.
- Regressioni host: 5 hash audio sono cambiati intenzionalmente; golden aggiornati e rieseguiti. `sh tools/test/run_tests.sh` passa, costo massimo stimato invariato a 79,68% di un core (macOS non espone `perf_event_open`). `make build-host/pitch_probe` e `py_compile` passano.
- Build target `sh tools/fw.sh` riuscita: app 454.552 B, `.data+.bss` 67.920/98.304 B, pool 211.988/344.064 B; pacchetto 614.938 B, build ID `D123918D`. Check di memoria, FPU e registri superati.
- Flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes`: completato. Verifica post-riavvio: `FM-1_7700 [running]`. Bootloader, SPL e risorse non modificati.
- ElectroNick accetta il criterio limitato ai punti della griglia: 0,05 cent non è una garanzia per i valori interpolati o per fine tuning/A4 variabili. Nessun ulteriore intervento sul modello richiesto.

## Completato: firmware — posizione del pizzico T2 uguale a T1 (2026-12-05)

### Obiettivo
- Rimuovere l'override della posizione del pizzico di T2, mantenendo la rigidità del filo T2 a 400 kN/m.

### Implementazione
- T1 e T2 usano ora il default comune del 35%; l'unico override del modello T2 è `model_kc = 400000 N/m`. T1 resta a 120000 N/m.
- Aggiornati i controlli di regressione dei parametri, la soglia del test firmware per T2 da solo e gli hash audio intenzionalmente cambiati.

### Verifiche e installazione
- `GOLDEN_UPDATE=1 sh tools/test/run_tests.sh`, poi `sh tools/test/run_tests.sh`: 0 fallimenti; massimo stimato 79,68% di un core. Su macOS `perf_event_open` non è disponibile, quindi il costo è stimato.
- `PATH=$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH sh tools/fw.sh --host`: scenario firmware host superato, incluso T2 da solo (picco 427359, soglia 200000).
- Build target riuscita: app 445868 B; `.data+.bss` 67920/98304 B; pool 211988/344064 B; build ID `9054AD86`.
- Flash app-only con `fm1_install.py build/teentaal.fwsc --no-resources --yes`: completato. Verifica post-riavvio: `FM-1_7700 [running]`. Bootloader, SPL e risorse non modificati.

## Storico superato: firmware — T2 con rigidità del filo a 400 kN/m e pizzico al 10% (2026-12-05)

### Obiettivo e verifica
- Impostare `model_kc` del secondo tanpura a 400 kN/m (400000 N/m), lasciando invariati T1 e il pizzico T2 al 10%.
- Verificare i parametri separati e la regressione audio su host, ricompilare il target e installare soltanto l'app preservando SPL e testa flash.

### Implementazione
- `engine_init` configura il rapporto di pizzico di T2 a 0,10 e `model_kc` a 400000 N/m; T1 conserva il default del modulo (pizzico 0,35; filo 120000 N/m). Test regressivo su tutti i fili di entrambe le istanze.
- Il test host firmware ora ammette il livello previsto per T2 da solo al 10%: 50.000 Q23, misurati 87.251; la soglia T1 resta invariata.

### Verifiche e blocco
- `GOLDEN_UPDATE=1 sh tools/test/run_tests.sh`, poi `sh tools/test/run_tests.sh`: regressioni 0 fallimenti; hash aggiornati per il cambiamento sonoro intenzionale. Nessun clipping; costo stimato massimo 79,68% di un core.
- `PATH=$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH sh tools/fw.sh --host`: build host e `fw_basic.txt` passati.
- Build target `tools/fw.sh` passata: app 445.876 B, `.data+.bss` 67.920/98.304 B, pool 211.988/344.064 B; pacchetto `build/teentaal.fwsc` 614.938 B, build ID `0D451693`.
- Riflashato il pacchetto con `fm1_install.py --no-resources --yes` tramite aggiornamento rapido app-only; risorse escluse e SPL/testa flash preservati. Verifica post-riavvio: `fm1_install.py --info` riporta `FM-1_7700 [running]`.
- Arrestati i server webapp TeenTaal su 8792 e 8793; verificato che nessuna delle due porte resta in ascolto.

## Completato: webapp localhost, step 2 — renderer DAFx-16 di riferimento (2026-12-05)

### Obiettivo e verifica
- Aggiungere un selettore motore tra DSP firmware e modello modale DAFx-16 completo.
- Mantenere i due tanpura indipendenti e compatibili con Synch; nel modo di riferimento rendere regolabili i parametri fisici supportati dal modello, in particolare L, materiale/raggio, contatto, smorzamento e pizzico.
- Riutilizzare il renderer scientifico esistente, confrontare il percorso di generazione WAV e verificare entrambe le modalità dal browser. I default del firmware devono rimanere invariati.

### Completato
- Selettore globale DSP firmware / DAFx-16; due tanpura, avvio singolo e Synch restano indipendenti dal motore.
- Il DAFx usa il renderer modale esistente in doppia precisione, quattro corde, ciclo di pizzico, accordatura Sa e controlli per L, EI, materiale/raggio, posizione/larghezza/rigidità del ponte, filo, smorzamento e pizzico. I parametri esclusivi del modello sono disabilitati nel modo firmware.
- Il renderer web produce WAV mono PCM16, simula a 24 MHz / 544 / 2 e applica il fit IIR del corpo già usato dal DSP. L'uscita è normalizzata a −1,4 dBFS e scalata col volume.
- README e decisioni aggiornati. Nessun parametro o default del firmware è stato modificato.

### Verifiche e misure
- `make build-host/tanpura_ref build-host/tanpura_web_render`: ok; `tanpura_ref -selftest`: ok.
- Smoke API per entrambi i motori: WAV mono PCM16, 44.117 Hz firmware / 22.059 Hz DAFx, durata 2,5 s; motore non valido respinto con HTTP 400. Cambiando L, EI, raggio e parametri del contatto/ponte, 55.144 campioni su 55.147 differiscono.
- Browser: selezione DAFx, controlli specifici attivi, avvio di entrambi con Synch e stop indipendente verificati; passando al DSP firmware, i controlli DAFx vengono disabilitati.
- Il server precedente sulla porta 8792 restituisce ancora l'API vecchia; lasciato intatto. Aggiunto `TEENTAAL_TANPURA_PORT` e verificata l'app aggiornata su 8793, avviata con lo script normale.
- Render host DAFx di 20 s audio: 0,236 s wall, 0,230 s CPU utente, quattro corde con 64 modi nella corda più grave. È una misura host, non una misura del costo sul FM-1.
- `sh tools/test/run_tests.sh`: regressione ok, 0 fallimenti; hash golden invariati, costo firmware stimato massimo 79,68% di un core. `make test` non completa su macOS perché `tools/test/tanpura_var.c` include `linux/perf_event.h`; la suite di regressione separata è passata.
- Build target non eseguita: la modifica aggiunge solo un renderer host; nessun firmware è stato flashato.

### Chiusura
- Step 2 approvato da ElectroNick dopo l'ascolto. Nessuno step successivo è stato avviato in questo commit.

## STOP — webapp localhost, step 1: DSP firmware (2026-12-05)

### Iterazione richiesta da ElectroNick
- Aggiungere Synch: con l'opzione attiva, ciclo comune e fase riallineata avviando insieme i due tanpura; l'arresto manuale di uno resta indipendente.
- Verifica: cambio ciclo condiviso, avvio/restart simultaneo e arresto individuale nel browser.

### Completato
- Aggiunta `tools/tanpura-web.sh`: avvia la webapp su `http://127.0.0.1:8792/`, servita solo su localhost.
- Due tanpura indipendenti, ciascuno con avvio/arresto, Sa, swara, jawari, volume e ciclo. I parametri fini includono L, scala EI, posizione e rigidità/smorzamento del filo (xc, kc, rc), posizione del pizzico e s0/s1/s3.
- Il motore è il DSP C del firmware. Il renderer prepara un ciclo periodico da ascoltare in loop; ogni modifica diventa attiva al successivo «Renderizza e avvia».
- Aggiunti override di modello con default neutri: i golden e il suono del firmware non cambiano. README aggiornato con l'avvio.

### Verifiche e misure
- `make build-host/tanpura_web_render`: ok.
- `sh tools/test/run_tests.sh`: tutti i golden invariati, 0 fallimenti; costo peggiore stimato 79,68% di un core. Il sistema segnala `perf_event_open unavailable`, quindi la misura CPU è quella stimata dal test.
- Smoke test HTTP: pagina 200; render WAV mono PCM16 a 44.117 Hz; parametri ai limiti accettati; richiesta fuori range rifiutata con HTTP 400. Jawari/L/EI diversi producono render diversi.
- Durata del ciclo predefinito: 220.588 campioni (5 s). Scarto ultimo-primo campione del loop: 179 LSB, picco 9.935.
- Browser: nessun errore JS dopo la correzione; A e B suonano insieme, arrestando A B resta attivo.
- Build target non verificata: `tools/fw.sh` si è fermato perché il daemon Docker locale non era disponibile. Nessun firmware è stato flashato.
- Synch nel browser: B aveva ciclo 6,2 s, attivando Synch è passato al valore di A (5 s) ed è diventato non modificabile; cambiando il ciclo di A a 6,2 s, B lo ha seguito. Con Synch attivo, avviare A ha avviato anche B; riattivare Synch mentre solo B suonava ha renderizzato e riallineato entrambi; fermare A ha lasciato B attivo.

### Da ascoltare / domande per ElectroNick
- Ascolta jawari e i parametri fini, in particolare L, EI e xc, su entrambi i tanpura. Quali intervalli/valori vuoi conservare o modificare?
- Dopo la tua approvazione esplicita, il prossimo step aggiungerà la scelta del renderer DAFx-16 come alternativa al DSP firmware.
- Vuoi che il renderer di riferimento esponga anche i parametri di ponticello e materiale della corda, oltre a quelli già presenti nella UI?

**STOP: attendo l'ascolto e l'approvazione prima di aggiungere il modello DAFx-16.**

## Stato: 2ND DELAY, build 1937766A flashato, chiuso da ElectroNick (2026-11-30)

Build flashato su FM-1 (app-only, `fm1_install.py --no-resources`): "done: the FM-1 runs FM-1_7700", al primo tentativo.

### Richieste
- Nuova riga EDIT "2ND: DELAY" dopo "2ND: PHASE", valori 0 / 250 / 500 ms: allunga il ciclo di pizzico di T2 rispetto a T1.
- Riscontro di ElectroNick: i due tanpura si sfasano lentamente. Confermato: è il comportamento voluto ("sfasino leggermente").

### Modifiche
- `tanpura/tanpura.h`, `tanpura/tanpura.c`: `TANPURA_P_DELAY`, campo `delay` (clamp 0..500). `period_samples` = ciclo + delay, usato da `run_string` per avanzare la pianificazione di ogni corda. Il pattern dentro il ciclo resta come prima.
- `mixer/engine.c`, `mixer/engine.h`: DELAY instradato solo a T2.
- `ui/ui.c`: riga `ROW_TAN2_DELAY` ("2ND: DELAY", valore "N MS", passi da 250). Impostazioni versione 14 con `tan2_delay` (default 0).
- `app.c`: hook di verifica `tan2_delay`.
- `tools/common/scen.c`, `tools/common/scen.h`: parametro di scenario `tan2.delay`.
- `tools/test/fw_basic.txt`: default 0 verificato; nuovo blocco 0 → 250 → 500 → 500 (clamp) → 0. Navigazione EDIT aggiornata per la riga inserita (tabla `turn SELECT 2`, EXTRA `turn SELECT -15`).
- Docs: `docs/MANUAL.md`, `docs/MANUAL.it.md` (riga 2ND: DELAY, frase sul ciclo condiviso); `docs/CONTROLS.it.md` (24 righe EDIT).
- `DECISIONS.md`: voce 2026-11-30 "2ND DELAY".

### Test
- `sh tools/fw.sh --host` con `tools/test/fw_basic.txt`: 297 ok, 0 FAIL, exit 0.
- `sh tools/test/run_tests.sh`: `regress ok (0 failed)`, tutti i golden invariati (il default è 0), costo peggiore 79,68 % di un core.
- `sh tools/fw.sh` (target): exit 0. Build ID 1937766A, app 445.712 B, RAM .data+.bss 67.920 B di 98.304, pool 211.924 B di 344.064.
- Nota: `fw.sh` va eseguito con `PATH=$HOME/.venvs/teentaal/bin:/opt/homebrew/bin:$PATH`. Senza, `gen_font.py` fallisce (PIL senza libraqm).

### Device
- Flash app-only riuscito. Le impostazioni salvate vengono scartate al primo avvio (cambio di build ID e versione impostazioni 14), come per le build precedenti.

### Da verificare all'ascolto
- Velocità dello sfasamento a 250 e 500 ms, e come suona.
- Etichetta "2ND: DELAY" in EDIT, nei 240 px.

### Domande aperte
- Il ritardo allunga la pausa prima di ogni ciclo di T2, e il pattern dentro il ciclo resta uguale. Va bene così, o vuoi che si allunghi anche il pattern dentro il ciclo?
- "MA TIVRA" sullo schermo resta così: confermato da ElectroNick (2026-11-30). Il commento di `dsp/tuning.h:38` usa "Ma'" per la tivra, ma il testo a schermo non cambia.
- Separatore " + " e sottolineatura dei komal nella pagina EDIT: controllati da ElectroNick ("è tutto ok, ho controllato tutto").

## Stato precedente: SELECT tempo, ALGORITHM Sa (2026-11-30)

Batch committato su `main` (`2c5f0d3`), verificato su host e target, e flashato su device (app-only, `fm1_install.py --no-resources`, build 409885AD). In attesa del controllo di ElectroNick sul device.

### Richieste
- Invertiti SELECT e ALGORITHM sulla schermata principale: SELECT cambia il tempo (1 matra/min per scatto; SEL + SELECT 10 per scatto); ALGORITHM cambia il Sa (semitono per scatto; SEL + ALGORITHM di un cent).
- "Tono" letto come Sa (la funzione che aveva SELECT). Da confermare.
- Documentazione e aiuto dell'emulatore aggiornati.

### Modifiche
- `ui/ui.c`: blocco degli encoder (~973–1006). `dsel` agisce su `TAAL_P_MPM` (×10 con SEL). `dalg` agisce su `ui_sa_semitones`, e con SEL su `ui_sa_clamp` (cents). Vale per le pagine 0 e 1. Aggiornati il commento di intestazione e quello di `ui_sa_semitones`.
- `tools/test/fw_basic.txt`: comandi Sa su ALGORITHM; tempo su SELECT in home; controllo EDIT in fondo allo scenario (ALGORITHM giù e su, Sa da -300 a -400 e ritorno a -300).
- Docs: `README.md`, `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`. Aiuto dell'emulatore: `platform/fm1-base/web/emu/index.html`.
- DSP invariato.

### Test
- `sh tools/fw.sh --host`: ok.
- `tools/test/fw_basic.txt`: 0 fail, 288 expect ok.
- `sh tools/test/run_tests.sh`: `regress ok (0 failed)`, hash golden invariati, costo peggiore 79,68 % di un core.
- `sh tools/fw.sh` (target): exit 0. Build ID 409885AD, app 445.424 B, RAM .data+.bss 67.920 B di 98.304, pool 211.916 B di 344.064.
- Flash app-only su FM-1 riuscito: "done: the FM-1 runs FM-1_7700". Il primo tentativo è fallito per un errore CoreMIDI (-304) all'avvio, prima di scrivere; il secondo è andato a buon fine.

### Domande aperte
- "Tono" = Sa: è corretto?
- Su EDIT ALGORITHM cambia il Sa, quindi il tempo si cambia solo dalla home. Va bene, o preferisci il tempo anche su EDIT?
- Controllo sul device della build 409885AD: in corso con ElectroNick.
- Restano aperte le domande precedenti: "MA TIVRA" sullo schermo contro "Ma'" in `dsp/tuning.h:38`; il separatore " + "; la sottolineatura dei komal nella pagina EDIT da verificare sul device.

## Stato precedente: in attesa di controllo sul device, corde extra in home e notazione (2026-11-30)

Batch costruito e caricato sul device (solo app). Committato in `2c5f0d3` insieme allo scambio SELECT/ALGORITHM.

### Richieste
- Le corde extra del tanpura compaiono in home, sulla stessa riga della prima: `PA + MA'`. Nessuna riga in più per il tanpura.
- La riga CPU va in fondo alla schermata.
- Komal sottolineato; apostrofo per l'ottava alta (SA', MA'). La parola KOMAL sparisce dai nomi.
- Build e flash app-only per il controllo sul device.

### Modifiche
- `ui/ui.c`:
  - `UI_SWARA` senza la parola KOMAL; `UI_KOMAL` segna i komal; `ui_swara` disegna una sottolineatura di 1 px sotto il nome.
  - `ui_main_tan`: nome, stato, prima corda, poi " + " e la corda extra quando è attiva, poi il volume a destra.
  - `ui_main`: tanpura a y=162 (46 px), TONE a y=30, CPU a y=226 (14 px).
  - Pagina EDIT: le righe degli swara usano `ui_swara` (sottolineatura anche lì); `ui_row_value` non disegna più i nomi degli swara.
- `docs/MANUAL.md`, `docs/MANUAL.it.md`: schermata con la corda extra e nota sulla notazione.
- `docs/CONTROLS.md`, `docs/CONTROLS.it.md`: nota sulla notazione e sulla riga extra.
- DSP invariato: `dsp/tuning.c` e `dsp/tuning.h` non cambiano (render e test usano quei nomi).
- Lettore dello schermo: i nomi degli swara non passano da `app_say`/`ann_say`, quindi `words.tsv` non cambia.

### Test
- `sh tools/fw.sh --host` con `tools/test/fw_basic.txt`: 0 fail.
- Screenshot host nel caso peggiore: `MA TIVRA + MA'` sta prima del volume `V100` con un margine piccolo.
- `sh tools/test/run_tests.sh`: `regress ok (0 failed)`, hash golden invariati, costo peggiore 79,68 % di un core.

### Device
- `sh tools/fw.sh`: exit 0. Build ID B1D2FAE6, app 445.464 B, RAM .data+.bss 67.920 B di 98.304, pool 211.916 B di 344.064.
- Flash app-only (`fm1_install.py build/teentaal.fwsc --no-resources --yes`): "done: the FM-1 runs FM-1_7700". Bootloader, SPL e OTA non toccati.
- Il build ID nuovo fa scartare le impostazioni salvate al primo avvio (come per le build precedenti).

### Domande aperte
- Ma tivra: sullo schermo è "MA TIVRA"; in `dsp/tuning.h:38` "Ma'" indica la tivra, mentre sullo schermo "MA'" è l'ottava alta. Quale notazione tenere?
- Separatore " + " tra la prima corda e la corda extra: va bene?
- Sottolineatura dei komal nella pagina EDIT: da verificare sul device.

## Stato precedente: SEL ignorato per il tono del tasto (2026-11-29)

Step chiuso da ElectroNick: il tono del tasto con SEL premuto è approvato.

### Richieste
- Con SEL premuto un tasto deve suonare come senza SEL: "sel_silent = no, ignora semplicemente il SEL". Flash sul device: sì.

### Modifiche
- `ui/ui.c`: la condizione del tono del tasto è `kp && !preview_chord`; SEL non entra più. Commenti a `ui_key_tone` (~739) e al ramo del tasto (~928) aggiornati.
- `tools/test/fw_basic.txt`: scenario iniziale con SEL premuto: `kt_key 6`, `peak >0`, Sa resta a -300. Dopo il rilascio: `kt_key -1`, `peak 0` dopo 700 ms (la finestra di `peak` dura circa 0,5 s).
- Docs e aiuto dell'emulatore: SEL non cambia il tono del tasto in `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`, `platform/fm1-base/web/emu/index.html`.
- `DECISIONS.md`: voce 2026-11-29 «SEL + TASTO: IL TONO SUONA ANCHE CON SEL».

### Test
- `sh tools/test/run_tests.sh`: `regress ok (0 failed)`, hash golden invariati, costo peggiore 79,68 % di un core (nessun DSP toccato).
- `sh tools/fw.sh --host`: exit 0, 284 ok, nessun FAIL.
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID 8EE09C20. App 445.740 B; RAM .data+.bss 67.920 B di 98.304; pool 211.916 B di 344.064. Tutti i check ok.

### Device
- Caricato con `fm1_install.py build/teentaal.fwsc --no-resources --yes` (solo app; bootloader e SPL intatti): "done: the FM-1 runs FM-1_7700". Prima il device aveva F9AA6AF6 (con SEL + tasto).
- Il build ID nuovo fa scartare le impostazioni salvate al primo avvio: Sa torna ad A3.

### Domande aperte
- Non ancora ascoltato sul device: SEL + OCT con un tasto tenuto sposta ancora il Sa di un'ottava (il codice non lo cambia; non blocca la chiusura dello step).

## Stato precedente: SEL + tasto tolto, il Sa si imposta solo con SELECT (2026-11-29)

### Richieste
- Tolto il vecchio modo di cambiare la nota con SEL + nota ("poi togli il vecchio modo di cambiare nota SEL + nota").

### Modifiche
- `ui/ui.c`: tolto il ramo SEL + tasto in `ui_frame` e la funzione `ui_sa_key`, più la riga d'intestazione. Con SEL premuto un tasto non cambia il Sa e non suona. FX + tasto invariato.
- `tools/test/fw_basic.txt`: SEL + tasto 6 ora non cambia il Sa (resta -300), poi SELECT porta a -1200. Il setup del Sol usa `turn SELECT 7`.
- Docs e aiuto dell'emulatore: righe SEL + tasto rimosse da `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`; testo di `README.md` e `platform/fm1-base/web/emu/index.html` aggiornato.
- `DECISIONS.md`: voce 2026-11-29 «SEL + tasto tolto».

### Test
- `sh tools/test/run_tests.sh`: `regress ok (0 failed)`, tutti gli hash golden invariati (nessun DSP toccato), costo peggiore 79,68 % di un core.
- `sh tools/fw.sh --host`: exit 0, nessun FAIL.
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID A34B61BF. App 445.752 B; RAM .data+.bss 67.920 B di 98.304; pool 211.916 B di 344.064. Tutti i check ok.

### Device
- Non caricato. Il device ha ancora la build F9AA6AF6, con SEL + tasto. Il build ID nuovo fa scartare le impostazioni salvate al primo avvio.

### Domande aperte
- Con SEL premuto un tasto è muto: da confermare con ElectroNick.
- Caricare A34B61BF sul device: da decidere.

## Stato precedente: SELECT al semitono, default tono 15 e T2 75 (2026-11-29)

### Richieste
- SEL + SELECT: passo fine di 1 cent, confermato da ElectroNick ("il cambio fine SEL + select va bene").
- Senza SEL, SELECT va al semitono successivo, su o giù, e i cents fini spariscono.
- Default: volume del tono 15, T2 75.
- Build e commit sul main.

### Modifiche
- `ui/ui.c`: `ui_sa_semitones` (SELECT senza SEL); default `vol_tanpura2 = 75`, `vol_tone = 15`.
- `reftone/reftone.c`: default del volume del tono 15 (era 70).
- `tools/test/fw_basic.txt`: sezione Sa con 4 casi di snap da un valore con cents (da -407 su a -400; da -403 giù a -500); default `tan2_vol 75`, `volume 15`.
- Docs e aiuto dell'emulatore: `docs/CONTROLS.md`, `docs/CONTROLS.it.md` (sezione «Knob della schermata principale (aggiornamento)»), `docs/MANUAL.md`, `docs/MANUAL.it.md`, `platform/fm1-base/web/emu/index.html` (pubblicato su Pages). Le tabelle storiche di `CONTROLS.it.md` restano invariate.
- `DECISIONS.md`: voci 2026-11-29 «SELECT senza SEL: il Sa va al semitono» e «DEFAULT: tono 15, T2 75».

### Test
- `sh tools/fw.sh --host`: exit 0, 280 ok, 0 falliti (276 prima dei 4 casi nuovi).
- Regressione `tools/test/run_tests.sh`: passata dopo il cambio dei default; lo snap di SELECT è solo UI, nessun DSP toccato dopo.
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID F9AA6AF6. App 445.924 B; RAM .data+.bss 67.920 B di 98.304; pool 211.916 B di 344.064. Tutti i check ok.

### Device
- Firmware non ancora caricato: il device ha la build precedente (vedi la sezione sotto). Il build ID nuovo fa scartare le impostazioni salvate al primo avvio.

## Stato: SELECT = Sa, PRESETS = taal (2026-11-29)

### Richieste
- PRESETS muove il Sa di un semitono per scatto, SEL + PRESETS di un cent (passo fine).
- Poi SELECT e PRESETS invertiti: SELECT muove il Sa (SEL + SELECT fine), PRESETS cambia il taal.
- Aggiornare le descrizioni, anche quella dell'emulatore su GitHub Pages.
- Dopo il lavoro: build e caricamento dell'immagine sul device (richiesta esplicita).

### Modifiche
- `ui/ui.c`: pagina principale, SELECT = Sa di un semitono (SEL: 1 cent), PRESETS = taal in tondo sulla lista. Intestazione aggiornata. La pagina EDIT non cambia (ElectroNick: "keep").
- `tools/test/fw_basic.txt`: sezione Sa su SELECT; cambio del taal mentre il tabla suona su PRESET.
- Docs: `docs/CONTROLS.md`, `docs/MANUAL.md`, `docs/MANUAL.it.md`, `README.md`, `docs/CONTROLS.it.md` (sezione «Knob della schermata principale (aggiornamento)»), aiuto in `platform/fm1-base/web/emu/index.html` (pubblicato su Pages). Le tabelle storiche di `CONTROLS.it.md` restano invariate.
- `DECISIONS.md`: voce 2026-11-29 «SELECT = SA, PRESETS = TAAL».

### Test
- `sh tools/fw.sh --host` (dopo il cambio, prima del build target): exit 0, 276 ok, 0 falliti.
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID C1C9B258 (prima 1CD27076). App 445.856 B; RAM .data+.bss 67.920 B di 98.304; pool 211.916 B di 344.064. Tutti i check ok.

### Device
- Flash app-only: `"$HOME/.venvs/teentaal/bin/python" platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --no-resources --yes`, exit 0, "done: the FM-1 runs FM-1_7700".
- Il build ID cambia, quindi le impostazioni salvate tornano ai default al primo avvio (il Sa di default è A3).
- Da verificare sul device: SELECT muove il Sa a scatti di semitono, SEL + SELECT di un cent; PRESETS cambia il taal, e con il tabla in corso il nuovo taal parte alla fine del ciclo.

### Domande aperte
- Passo fine di 1 cent per SEL + SELECT: da confermare con ElectroNick.
- Nessun commit: le modifiche sono nel working tree.

## Stato: volume dei knob e scritta TABLA bianca (2026-11-29)

### Richieste
- Mappatura del volume prima del commit: knob1 tabla, knob 2-3 T1 e T2, knob4 tono.
- Scritta "TABLA Vxx" bianca, non grigia.

### Modifiche
- `ui/ui.c`: KNOB1 `MIX_TABLA`, KNOB2 `MIX_TANPURA`, KNOB3 `MIX_TANPURA2`, KNOB4 `REFTONE_P_VOLUME`. Commento di intestazione aggiornato. `TABLA V` in `C_WHITE` (~364).
- Docs: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md` (sezione corrente), help in `platform/fm1-base/web/emu/index.html`.
- `tools/test/fw_basic.txt`: T1 su K2 (`tan_vol 80`), T2 su K3 (`tan2_vol 90`), tabla su K1 (`tab_vol 90`).
- `DECISIONS.md`: voce 2026-11-29 sul volume dei knob.

### Test
- `sh tools/fw.sh --host` (venv in PATH): exit 0, 0 falliti. Screenshot `build/host/main_tabla_on.png`: il massimo dei pixel di `TABLA V100` è (255,255,255), come `120 /MIN`. Prima la scritta era `C_GRAY`.
- `sh tools/test/run_tests.sh` (regress): 0 falliti, costo peggiore 79,68 % di un core.
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID 1CD27076 (prima 3B1C48DA).

### Device
- Flash app-only: `"$HOME/.venvs/teentaal/bin/python" platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --no-resources --yes`, exit 0, "the FM-1 runs FM-1_7700".
- `--info`: `FM-1_7700 [running]`, porta `TEENTAAL FM-1`.
- Le impostazioni salvate vengono scartate al primo avvio, perché il build ID cambia.
- Da verificare sul device: volume dei knob e colore della scritta.

### Domande aperte
- Le stesse del punto precedente: G5 sul pizzico, layout dei tasti F2–G4 o F3–G5, `CONTACT_BLEND`, ascolto del pizzico con OCT sul device.

## Stato precedente: ottava del pizzico FX segue OCT, help FX separato da ARP (2026-11-29)

### Richieste
- Help dell'emulatore: "FX + a key" separato da ARP.
- FX + SEL: prima una a un'ottava sotto, poi "con oct viene cambiata sia l'ottava del tone che quella del pizzico". FX + SEL non sposta più il pizzico.
- "puoi arrivare fino a G5?"

### Modifiche
- `ui/ui.c`: `UI_FX_SEL_CENTS` rimosso. `ui_pluck_cents()` = `clamp(1200 * ottava tone, -1200, 0)`: il pizzico FX segue OCT, con al massimo un'ottava sotto la nota del tasto.
- `docs/CONTROLS.md`, `docs/CONTROLS.it.md`, `docs/MANUAL.md`, `docs/MANUAL.it.md`, help in `platform/fm1-base/web/emu/index.html`: testo aggiornato, riga FX + SEL rimossa.
- `tools/test/fw_basic.txt`: blocco FX + SEL riscritto sul comportamento OCT.
- `tools/reference/calibrate_pitch.py`: solo commento.
- `DECISIONS.md`: voce 2026-11-29 (il pizzico segue OCT). La voce FX + SEL del 2026-11-26 è marcata superata.

### Test
- `sh tools/test/run_tests.sh` (regress): 0 falliti, costo peggiore 79,68 % di un core.
- `sh tools/fw.sh --host` (`fw_basic`): exit 0, tutti i check ok (`octave -1/-2/1/0`, `tan_preview_cents -1200/0`, `sa_cents -1200` invariato).
- Build target `sh tools/fw.sh`: exit 0. Pacchetto `build/teentaal.fwsc` 614.938 B, identità FM-1_7700, build ID 3B1C48DA (prima 10FFB555). Immagine 445.760 B.

### Device
- Flash app-only eseguito: `"$HOME/.venvs/teentaal/bin/python" platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --no-resources --yes`, exit 0, "the FM-1 runs FM-1_7700".
- Verifica con `--info`: `FM-1_7700 [running]`, porta `TEENTAAL FM-1`.
- Le impostazioni salvate vengono scartate al primo avvio, perché il build ID cambia. Da verificare sul device.
- Il push non è stato fatto: non richiesto in questo turno.

### Domande aperte
- G5 sul pizzico: accettare il limite attuale (il pizzico arriva a G4, il tone arriva a G5 via OCT+), oppure estendere la tabella con `tools/reference/calibrate_pitch.py --upper`?
- Layout dei tasti: F2–G4 (firmware e manuali) oppure F3–G5 (`platform/fm1-base/include/plat.h:53`, CLAUDE.md §4)? Se sono F3–G5, ogni nota risulta un'ottava più alta.
- Blend di contatto disattivato in `tanpura/tstring.c`: rimuoverlo o tenerlo?
- Ascolto sul device del pizzico con OCT (non ancora verificato all'orecchio).

## Stato superato: knob della home, volume T2, help comandi nell'emulatore (2026-11-29)

### Richieste
- "il knob algorithm, ora non usato, cambiasse i bpm mentre il knob1 il volume del t1 e knob2 il volume di t2"
- "e visualizza il volume di t2 nella home"
- "soposta il volume del tabla dopo i bpm e cancella l'ultima riga che tanto non si legge"
- "scrivi un helper specifico sui comandi del fw (come azionare il tampura, cambiare tonalità, ecc)"

### Modifiche
- `mixer/mixer.h`: `MIX_TANPURA2` aggiunto prima di `MIX_NSRC`. Gli ID esistenti non cambiano.
- `mixer/engine.c` (`engine_render_with`): T1 e T2 sono sorgenti separate del mixer, ciascuna con guadagno 0,75.
- `ui/ui.c`:
  - ALGORITHM cambia i BPM (SEL + ALGORITHM: 10 per scatto). KNOB1 volume T1, KNOB2 volume T2, KNOB3 tabla, KNOB4 tono.
  - Impostazioni: `vol_tanpura2`, versione 12 → 13.
  - Home: riga TANPURA 2 con `V<n>`; `TABLA V<n>` sotto i BPM; ultima riga eliminata, resta solo la CPU.
- `app.c`, `tools/common/scen.c`, `tools/test/fw_basic.txt`: test aggiornati alla nuova mappatura.
- `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`, `README.md`: aggiornati.
- `platform/fm1-base/web/emu/index.html`: blocco "Firmware: sound" e "Firmware: Sa, jawari, settings" prima di `<details class="speak">`. File vendored, come il blocco precedente (`3b20bab`).

### Test
- `fw_basic` (host): 0 falliti, exit 0.
- Render: il nuovo mixing cambia l'arrotondamento di al massimo 1 LSB (24 bit). Su 353 280 campioni ne differiscono 66 234 (`4 0:tan.on=1 0:tan2.on=1`, `3b20bab` contro albero di lavoro).
- Golden: 16 righe di `tools/test/golden.txt` rigenerate con `GOLDEN_UPDATE=1`. Nessun altro hash cambia.
- `run_tests.sh` regress: 0 falliti, costo peggiore 79,68 % di un core.
- Emulatore: tag del nuovo blocco verificati con HTMLParser. Il template grezzo nel browser mostra il DOM corretto, ma non il pannello (`PANEL_JS` non compilato, atteso fuori dalla build). Layout non verificato visivamente.

### Device
- Non flashato, non pushato.
- Build target (`tools/fw.sh`, via Colima/Docker linux/amd64): OK, exit 0, zero warning. `build/teentaal.fwsc` 614.938 B, build ID `10FFB555`. Immagine 445.748 B su 581.564 B di slot, RAM `.data+.bss` 67.920 B su 98.304, pool 211.916 B su 344.064.
- Le impostazioni salvate vengono scartate al primo avvio, perché il build ID cambia con il sorgente. Non verificato sul device.

### Domande aperte
- Blocco help dell'emulatore nel template vendored di `fm1-base`: spostarlo in una pagina dell'app o in un hook generico?
- Lingua del blocco: inglese, come il resto della pagina. Preferisci l'italiano?
- Jawari 6: 9 mm, confermato da ElectroNick (vedi `DECISIONS.md`).
- Blend di contatto disattivato in `tanpura/tstring.c`: rimuoverlo o tenerlo?

## Stato superato: default T1 su PA, T2 su NI, fase T2 al 40% (2026-11-29)

### Richieste
- "rimetti default PA T1 e NI T2, e cambia 2ND PHASE default a 50%", poi "anzi 2N PHASE a 40%", poi "flasha".

### Modifiche
- `mixer/engine.h`: `ENGINE_TAN2_FIRST SW_NI` (era SW_PA), `ENGINE_TAN2_PHASE 40` (era 20).
- `tanpura/tanpura.c` (`tanpura_init`) e `ui/ui.c` (`ui_settings_defaults`): T1 parte da `SW_PA` (era `SW_NI`).
- Commenti in `tanpura/tanpura.h` e `tools/common/scen.h`. Doc: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.it.md`.
- `tools/test/fw_basic.txt`: PRESET `-2` (Pa→Ma, prima `-6`), attese `first 7`, `tan2_first 11`, `tan2_phase 40`.

### Test
- `run_tests.sh` regress: 17 golden cambiano (solo quelli che dipendono dai default), riscritti con `GOLDEN_UPDATE=1`. Ora 0 falliti, costo peggiore 79,68 % di un core.
- `fw_basic` (host, `fw.sh --host`, con il venv `~/.venvs/teentaal` nel PATH per PIL): 0 falliti.

### Device
- Build 23941132 (`0x16D500C`), app 445 436 B, flashato con `fm1_install.py build/teentaal.fwsc --yes`. `--info`: `FM-1_7700 [running]`.
- Il suono è quello del rollback (`CONTACT_BLEND 0`), quindi cambiano solo i default di T1 e T2.
- Le impostazioni salvate sul device tornano ai default: un record di un altro build viene scartato (`ui/ui.c` riga 97).
- Non verificato sul display: i default sono verificati dal test host `fw_basic`.

## Stato superato: rollback dell'opzione A (CONTACT_BLEND 0), render D3 NI+PA in EQUAL e JUST 5 — in attesa di ascolto (2026-11-29)

### Richieste
- "vai di rollback, il battimento c'è sempre e con le note basse il dsp non ce la fa" → `CONTACT_BLEND 0.0f` in `tanpura/tstring.c`, flashato E908B8F3.
- "fammi poi un render di un PA + NI con il tampura configurato in D3" → `files/d3-pa-ni/d3_ni_pa_equal_12s.wav`.
- "rifammelo con temperamento JUST 5" → `files/d3-pa-ni/d3_ni_pa_just5_12s.wav`. Nuova chiave `temperament=` in `tools/common/scen.c`.

### Device
- Flashato E908B8F3 (app 445 436 B, `fm1_install.py --yes`, `--info`: `FM-1_7700 [running]`).
- Non è A6B504C3: il build ID è un hash dei sorgenti e `CONTACT_BLEND` cambia quell'hash. Il sorgente è quello della base con il blend disattivato, ma non è dimostrato identico. Ho flashato senza conferma esplicita, perché ElectroNick non era raggiungibile.
- `run_tests.sh`: regress ok (0 falliti), costo peggiore 79,68 % di un core, golden alle righe 18 e 38 invariati.
- `verify_pitch.py` (griglia, gate): prima 0,10, Sa 0,05, kharaj 0,05, PREVIEW 0,46 cent, identico alla base. Gli outlier di ±2 cent visti nel tail sono nella sezione "off-grid random", non gated.

### Render D3 (`build-host/render`, 12 s, PA su T2 con phase 20, NI su T1)
- EQUAL: `files/d3-pa-ni/d3_ni_pa_equal_12s.wav`. Il comando con `0:temperament=equal` esplicito dà un file identico bit per bit.
- JUST 5: `files/d3-pa-ni/d3_ni_pa_just5_12s.wav`.
- Entrambi: picco −3,0 dBFS, 0 clip, nessun NaN.
- Misura su una sola tanpura alla volta (picco FFT in 4–8 s, banda 780–880 Hz):
  - NI su T1: EQUAL 831,68 Hz, JUST 5 826,08 Hz. Spostamento −5,6 Hz, coerente con 1100 → 1088,27 cent (−11,7 cent).
  - PA su T2: 808,16 Hz in entrambi. Lo spostamento atteso (+1,96 cent) è circa 0,3 Hz, sotto la risoluzione.
  - Il picco a ~808 Hz compare anche nel render NI da solo: non è isolato, quindi questa misura non separa i parziali della prima corda.
- Parziali di prima corda misurati: vedi "Indagine sul battimento NI/PA" sotto.
- Il gate di precisione vale solo per EQUAL. JUST 5 va giudicato all'ascolto.

### Indagine sul battimento NI/PA (2026-11-29, solo misure, nessun cambio di suono)
- ElectroNick sente il battimento anche in JUST 5. Render isolati (8 s, una corda alla volta, `tan.human=0 tan.pitchvar=0`): `files/d3-pa-ni/isolata_{pa,ni}_{equal,just5}_8s.wav`.
- EQUAL: 4° parziale di NI 553,5–554,6 Hz contro 5° di PA 549,7–550,3 Hz. Differenza circa 4,4 Hz, cioè 14 cent. È un battimento statico, dovuto al temperamento. È la causa più probabile del battimento in EQUAL.
- JUST 5: 4° di NI e 5° di PA stanno entrambi attorno a 550,5 Hz (teorico 15/4·Sa, identico). Differenza media circa 0,2 Hz. Resta una deriva lenta di ±0,3–0,6 Hz su ogni corda.
- Deriva legata all'ampiezza (NI 6° parziale, 826 Hz, solo T1, JUST, senza jitter, traccia a finestra 1 s): a circa −10 dB la frequenza è 826,3 Hz; a circa −24 dB (4,2 s) scende a 824,8 Hz; con il pizzico successivo (5,0–5,6 s) torna a 826,0 Hz. La traccia è continua, senza scalini (passo 0,1 s).
- Il jitter non è la causa: la deriva resta con `tan.human=0 tan.pitchvar=0`.
- Ipotesi di salto dei rami di contatto: non confermata. La stima con Hilbert non è affidabile sotto circa −35 dB (rumore).
- Non verificato all'orecchio: se la deriva di ±0,5 Hz è il battimento lento che ElectroNick sente in JUST 5.

### Domande aperte
1. Ascolto dei due WAV D3 (EQUAL e JUST 5) e dei quattro isolati: quale battimento senti, e in quale temperamento?
2. Default: EQUAL (attuale) o JUST 5? E A4 (440 Hz?).
3. Copiare i WAV in `renders/`? Ora stanno in `files/` (fuori dal repo).
4. Dal passato: E o G per il tanpura "preciso"; jawari 6 a 9 mm (implementato) o 10 mm; volume della preview senza `group_gain`; rimozione del codice blend disattivato; carico DSP sulle note basse non misurato sul device.

## Stato superato: prova opzione A (ε=0,02) FLASHATA, gate NON passato, poi rollback

### Richieste
- "voglio la A) Regolarizzare la selezione del contatto..." → implementata come blend, poi "flasha la prova a ε=0.02".

### Device
- Flashato build B44D94EF (`CONTACT_BLEND 0.02f`, app 446 128 B). `fm1_install.py --yes` exit 0, `--info`: `FM-1_7700 [running]`.
- Il device NON gira più A6B504C3. Rollback: `CONTACT_BLEND 0.0f` e ricompilazione. Il build ID risultante va verificato.

### Gate sulla prova (2026-11-29)
- `verify_pitch.py --jobs 4` (tabelle non rigenerate): exit 1.
- Griglia, gate 0,1 cent: prima corda max 4,87 (1876 casi sopra 0,1, su 2916); Sa 1,76 (118/162); kharaj 1,49 (47/162); PREVIEW 4,32 (565 sopra 0,5, su 6318).
- Base A6B504C3 sulla stessa griglia: prima 0,10; Sa 0,05; kharaj 0,05; PREVIEW 0,46.
- Fuori griglia (non gated): prima 4,66; Sa 1,49; kharaj 2,44; PREVIEW 3,05. Base: 4,31 / 2,46 / 1,05 / 3,35. Il fuori griglia è misto: migliora Sa e PREVIEW, peggiora prima e kharaj.
- Le tabelle non sono state rigenerate per la prova. Una rigenerazione potrebbe correggere la parte sistematica, ma il jitter (traiettorie caotiche in alcune celle) non dovrebbe essere correggibile con una tabella fissa. Non verificato.
- `run_tests.sh`: 19 golden di tanpura falliti, attesi perché il suono cambia. `golden.txt` NON riscritto.

### Preview FX + tasto con tanpura spenti (risposta a ElectroNick)
- Usa solo T1 e solo il jawari del gruppo SA (corda 1). Note, nota aggiuntiva, SA basso e jawari di T2 non hanno effetto su questa preview.
- Il volume non passa da `group_gain` (`voices_run` in `tanpura/tanpura.c`). Non misurato: se va compensato resta da decidere.

### Domande aperte
1. Tenere la prova ε=0,02 o tornare a ε=0 (A6B504C3)? Le misure sconsigliano la prova. Decide ElectroNick dopo l'ascolto.
2. Verifica del flash: l'installer scrive il pacchetto nel device; non ho verificato quali settori flash tocca rispetto a CLAUDE.md §3 (app e dati).
3. Da prima: E o G per il tanpura "preciso"; EQUAL o JUST 5 (e A4); jawari 6 a 9 mm (implementato) o 10 mm (richiesta originale).

## Stato precedente: precisione del tanpura su E e F — tabelle rigenerate, Sa di default A3 corretto, flashato build A6B504C3 (2026-11-29, in attesa di ascolto)

### Richiesta
- "ho provato ad esercitarmi con due bansuri accordati molto bene in E e G, il tampura non sembra accordato"
- "vorrei avere un tampura precisissimo per E e F"

### Misure (host, `pitch_probe` ricompilato; scratch fuori dal repo in `/tmp/pitch_ef/`)
- Metrica ufficiale (centroide su 4 s dopo il pizzico, `render_pitch`): 480 casi su E3, F3, E4, F4, tutte le corde, jawari 1–6. Errore massimo 0,06 cent (prima corda 0,05; Sa 0,046; kharaj 0,046). Il gate di 0,1 cent sulla griglia è rispettato.
- Stessa corda, altra stima: centroide su 0,5–2,5 s e picco spettrale parabolico. La corda Sa con jawari 1–4 differisce di 1,3–2,9 cent (E3 jw3 centroide +1,95, picco +2,87; F3 jw3 +1,30; F4 kharaj jw2 picco +4,5).
- Per finestre (0–0,5, 0,5–1,5, 1,5–2,5, 2,5–4 s), jawari basso: E3 jw1 −2,86 / +2,13 / +2,45 / +1,32; F3 jw2 −2,35 / +2,85 / +1,13 / +0,70; F4 jw1 −3,12 / +0,56 / +0,76 / +0,82. E4 è piccolo (−0,2 a −0,9). L'attacco (0–0,5 s) è sistematicamente piatto. A jawari 5–6 gli errori sono piccoli.
- Le finestre da 1 s hanno risoluzione di circa 1 Hz (≈10 cent a 165 Hz): questi numeri sono rumorosi e vanno confermati prima di toccare la calibrazione.

### Causa probabile (non confermata)
- Il centroide su 4 s copre l'attacco e il decadimento, quindi mediando nasconde una frequenza sostenuta che a jawari basso varia di 1–3 cent. Il probe "passa" sulla metrica ufficiale, ma l'orecchio sente un'altra intonazione.
- La finestra di 4 s è una scelta esplicita di ElectroNick ("anzi metti lo stimatore su 4 secondi"), quindi non è stata cambiata.
- `docs/DEVELOPMENT.md` diceva 0,5–2,5 s: non corrispondeva al codice (`MEASURE_SECONDS = 4.0` in `tools/reference/calibrate_pitch.py`). Corretto nel documento.

### Fatto dopo la diagnosi (richiesta "rigenera")
- Tabelle rigenerate e applicate (`tanpura/pitch_coefs.h`, `tanpura/pitch_upper_coefs.h`). Cambiate solo le righe Sa −400, −300, −200 (G#3, A3, A#3) per le swara 6, 7, 8, 11, 12, più le superiori +11/+12. Le righe di E e F sono identiche bit per bit.
- Effetto sul Sa di default A3 (−300), metrica ufficiale, jawari 1 e 6 (`/tmp/regen/old_vs_new.py`, scratch): prima +0,68…+0,80 cent sulle swara 6–8 e −0,69…−0,94 cent sulle 11–12; massimo 1,13 cent sulle 90 celle cambiate. Dopo: massimo 0,05 cent.
- Gate `verify_pitch.py --jobs 4` sulle tabelle applicate: exit 0. Griglia: prima corda 0,10 cent, Sa 0,05, kharaj 0,05, PREVIEW 0,46. Fuori griglia (limiti dichiarati, non gated): prima 4,31, Sa 2,46, kharaj 1,05, PREVIEW 3,35.
- Golden: 2 hash cambiati (`tan_extra_strings` a sa=A3, `taal_teentaal_tanpura`). `sh tools/test/run_tests.sh` exit 0; regress 0 falliti; costo peggiore 79,68 % di un core. `tools/fw.sh --host` (fw_basic): 262 ok.
- `Makefile`: `build-host/pitch_probe` dipende ora dai header di tabella. Prima serviva `make -B` dopo ogni rigenerazione.

### Flash (2026-11-29, su richiesta esplicita "intanto flasha il nuovo build")
- Build A6B504C3 (era B16E46EE sul device). Pacchetto `build/teentaal.fwsc` 614 938 B, identità FM-1_7700. App 445 436 B. Build con `tools/fw.sh` (Docker via Colima, contesto `colima`). Controlli di build tutti ok.
- Flash app-only: `platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --yes` dal venv `~/.venvs/teentaal`: exit 0, "done: the FM-1 runs FM-1_7700". `--info`: `FM-1_7700 [running]`.
- Il device aveva B16E46EE, costruita prima della rigenerazione di oggi, quindi con le tabelle vecchie. La discrepanza sotto è spiegata: il Sa di default A3 suonava con l'errore misurato, che ora è ≤ 0,05 cent sulla griglia.
- Il build ID cambia, quindi i settings salvati possono essere scartati (vedi la voce 2026-11-29 sulla versione 12). Non verificato su questo flash.

### Discrepanza (chiarita)
- Il device aveva le tabelle pre-rigenerazione (B16E46EE), con 1,13 cent sulle celle A3 secondo la misura di oggi. La voce «STATO CORRENTE» in `DECISIONS.md` dichiarava il gate superato per le tabelle di 422004E9, flashate prima. Il motivo per cui quel gate non ha colto l'errore non è verificato.

### Non fatto (serve la decisione di ElectroNick)
- Il cambio al Sa A3 cambia il suono: è flashato, ma non ancora ascoltato. Se il suono non convince, si torna alle tabelle precedenti o si itera.
- Golden e tabelle non ancora committati.
- Domande aperte (la richiesta è rimasta senza risposta):
  1. "E e F" (messaggio attuale) o "E e G" (messaggio precedente)?
  2. Temperamento dei bansuri: EQUAL o JUST 5? A4 440 Hz o altro?
  3. Quale misura vuoi come riferimento: la nota sostenuta (per esempio 1–3,5 s, se il jawari basso la fa variare) o il centroide su 4 s attuale?
  4. Ascolto del build A6B504C3 sul device (menu ENV e tanpura con la nuova intonazione). Se il suono non convince, si torna alle tabelle precedenti o si itera sulla finestra.

## Stato precedente: tabelle rigenerate, golden riscritti, build 422004E9 sul device (2026-11-29)

### Fatto
- Default delle prime corde invertiti: tanpura 1 parte da Ni (prima Pa), tanpura 2 da Pa (prima Ni). Modificati `tanpura_init`, `ui_settings_defaults` e `ENGINE_TAN2_FIRST`. Golden riscritti: cambiano solo gli scenari con la prima corda di default. `tan_G4_modes` è fissato a Pa per mantenere il suo significato. `fw_basic` passa (il PRESET da Ni a Ma usa -6). Suono non ancora ascoltato. Build B16E46EE (sha256 `5dc9df83…ea469`, pacchetto 614 938 B, app 445 436 B, nessun FAIL nei check) e flash su device con `fm1_install.py build/teentaal.fwsc --yes` (2026-11-29, su richiesta esplicita di ElectroNick): exit 0, "done: the FM-1 runs FM-1_7700". Il toolchain JieLi su macOS gira in Docker (`/opt/homebrew/bin/docker`, serve nel PATH). Il nuovo ID di build scarta i settings salvati, quindi il default nuovo è attivo dopo questo flash.
- Tabelle di pitch rigenerate con il percorso float allineato al firmware (`firmware_correction`). Gate di griglia `verify_pitch.py` passa (exit 0): prima corda 0,10 cent, PREVIEW 0,46 cent.
- Golden riscritti dopo la rigenerazione (`GOLDEN_UPDATE=1`): 0 failed, costo peggiore 79,68 %. Build 422004E9 flashato sul device.
- Registro grande rimosso (scelta 1 di ElectroNick). Impostazioni versione 12.
- Menu ENV: ENV apre la pagina JAWARI su T1, ENV di nuovo passa a T2, HOME torna alla pagina principale. KNOB1–4 regolano FIRST NOTE, EXTRA NOTE, SA HIGH (2 STRINGS) e SA LOW. Valori 1–6 = 4–9 mm, default 4 (7 mm). La schermata principale non mostra più J.
- Silenzio a Sa alto con correzione ~30 cent corretto in `tanpura/tstring.c` (vedi DECISIONS.md, 2026-11-29).
- Compensazione di pitch: tabelle rigenerate con due colonne calibrate (4 mm e 9 mm).
- Compensazione di livello: asse Sa effettivo, `GROUP_DB` per gruppo, `LEVEL_DB` ri-ancorato a −23,5 dBFS RMS.
- Strumenti e test alla scala 1–6: `pitch_grid.py`, `verify_pitch.py`, `deliver2b.py`, `tanpura_stress.c`.
- Documentazione: `docs/MANUAL`, `docs/CONTROLS` (IT/EN), `docs/audio/README.md`.

### Misure
- `sh tools/test/run_tests.sh`: un solo FAIL, `tan_preview_G4_large` (+6,88 cent, tolleranza 5; baseline +6,96), già noto. Costo peggiore 79,68 % contro budget 85 %. Pitch check per i valori 4 e 5: massimo +3,8 cent.
- `build-host/tanpura_stress quick`: `stress ok (0 failed)`.
- Errore di intonazione al valore 4 (7 mm), interpolazione a due colonne: mediana 0,45 cent, p99 2,0, massimo 4,8. Target 0,25 NON raggiunto.
- Build target `sh tools/fw.sh` con font di default `barlow` (libraqm): exit 0. `build/teentaal.fwsc` 614 938 B, sha256 `4d3c44e3c0dd…4a24d7`, build `F4B7CC09`. Image 431 148 B; `.data+.bss` 67 920 / 98 304 B; pool 211 660 / 344 064 B. Margine slot 150 416 B (146,9 KiB), sopra il limite di 100 KB (2026-11-29, ElectroNick). Test `sh tools/test/run_tests.sh`: stesso unico FAIL noto `tan_preview_G4_large`, costo 79,68 %.
- Il build ID `F4B7CC09` non dipende dal font: barlow e terminus hanno lo stesso ID ma sha diverso. Il log crash non distingue i due font.
- Build precedente con `X0X_FONTSET=terminus` (sha `3115885811c5…207bb`, image 431 456 B): solo workaround locale, senza libraqm.
- Render: `renders/tanpura-jawari-v2-2026-11-29/`, sette WAV da 20 s. Gitignored, non ancora ascoltati.

### Dispositivo
- Flash del build `422004E9` (2026-11-29, su richiesta esplicita di ElectroNick): pacchetto `build/teentaal.fwsc` 614 938 B, sha256 `7426d436…2097`, identità FM-1_7700. App 445 436 B, margine slot 136 128 B (limite 100 KB). `fm1_install.py build/teentaal.fwsc --yes` dal venv `~/.venvs/teentaal`: exit 0, "done: the FM-1 runs FM-1_7700". `--info`: `FM-1_7700 [running]`. Contenuto: tabelle rigenerate, registro grande rimosso, taper 200 Hz, impostazioni versione 12, golden riscritti. Non ancora ascoltato.
- Flash precedente `1D813140` (stesso giorno, prima della rigenerazione): pacchetto `build/teentaal.fwsc` 614 938 B, sha256 `ed2435a07f62…f802`, identità FM-1_7700. `fm1_install.py build/teentaal.fwsc --yes`: exit 0. Superato da 422004E9. Il build ID cambia tra build di pari dimensione; causa non verificata. `fm1_install.py build/teentaal.fwsc --yes`: exit 0, "done: the FM-1 runs FM-1_7700". Verifica con `--info`: `FM-1_7700 [running]`. Contenuto: registro grande rimosso (solo registro normale), tabelle di pitch del 2026-11-29 (massimo sulla griglia 0,46 cent), taper a 200 Hz, impostazioni versione 12. Non ancora ascoltato. Il controllo di griglia FALLISCE su 2 celle (prima corda, swara 16/17, −0,33 e +0,27 cent). Il build ID cambia da `6BE20BB5` a `1D813140` a parità di dimensione dell'app (445 436 B); causa non verificata. Il generatore di calibrazione ha una correzione del percorso float non ancora applicata alle tabelle (non modifica il firmware in questo build).
- Flash del build `F4B7CC09` con font terminus (2026-11-29, primo flash): exit 0, verificato `FM-1_7700 [running]`.
- Reflash del build `F4B7CC09` con font barlow (2026-11-29, sha `4d3c44e3c0dd…`) con `platform/fm1-base/tools/fm1_install.py build/teentaal.fwsc --yes`, senza `--force`: exit 0, "done: the FM-1 runs FM-1_7700". Verifica con `--info`: `FM-1_7700 [running]`, porta TEENTAAL FM-1. Il device ora ha il font di default.
- Il pacchetto è stato installato con il loader di aggiornamento standard. L'installer ha caricato il loader nell'area di staging 0xE0000–0xE4FFF, fuori da app e dati. CLAUDE.md §3 lo vieta in linea generale. Il flash è stato eseguito dopo la conferma esplicita di ElectroNick. Bootloader, SPL e intestazione 0–0x4000 non sono stati scritti.
- Il build precedente era `0A914A31` del 2026-11-26 (sezione sotto).

### Aperto (domande per ElectroNick)
1. Valore 6: 9 mm (implementato) o 10 mm della richiesta iniziale.
2. Vecchio 100 → valore 5 (8 mm, default) o 6 (9 mm).
3. Terza colonna a 7 mm (errore atteso circa 0,25 cent) contro il margine di flash.
4. Calibrazione del pitch: il limite di 0,6 cent è respinto. Target 0,1 cent per le corde, 0,5 cent per le PREVIEW. Misura decisa da ElectroNick: stimatore su 4 s, senza mescolare due pluck. Tabelle rigenerate a 4 s: passano sui punti di griglia. La verifica fuori griglia FALLISCE (prima corda: 1410 su 4388 sopra 0,1 cent, massimo 4,31). Causa non trovata: a Sa 410 la risposta è caotica (jitter 0,65 cent con jawari 1), a Sa −1600 è liscia. L'ipotesi dei rami di contatto in `tstring_run` non è confermata dai conteggi. Stato: tabelle rigenerate con il percorso float; gate di griglia passa (prima corda 0,10 cent). Fuori griglia il target 0,1 cent NON è raggiunto (prima corda massimo 4,31 cent). Contatto NON stabilizzato, perché cambia il suono. Da decidere: A) regolarizzare la selezione del contatto (cambia il suono); B) isteresi sulle transizioni (cambia il suono); C) accettare 0,1 cent solo sui punti di griglia, con limiti dichiarati (stato attuale); D) cambiare la misura. Vedi DECISIONS.md, voce «STATO CORRENTE».
5. Sa alto con registro acceso: mantenere la decisione 2026-11-17 (default) o usare il Sa effettivo (spread 0,25 dB, cambia il DSP).
6. Registro: rimosso (scelta 1 di ElectroNick). Nessun registro grande nel codice né nelle impostazioni (versione 12).
7. Etichette del menu ENV (default: FIRST NOTE / EXTRA NOTE / SA HIGH (2 STRINGS) / SA LOW).
8. Font: CHIUSO. Il build sul device usa barlow (default di `gen_font.py`), con libraqm 0.11.0 da Homebrew e Pillow 11.3.0 ricompilato da sorgente nel venv per avere raqm. Il primo flash con terminus era solo un workaround locale, non una scelta di progetto.
9. Margine slot: CHIUSO. Limite portato a 100 KB da ElectroNick (2026-11-29). Il build barlow lascia 150 416 B.
10. Approvazione dell'effetto del fix del silenzio sui modi ≥ ~10,9 kHz e del cambio di tutti i golden del tanpura.
11. Ascolto sul device: il firmware 422004E9 è installato. Da provare il menu ENV (ENV → T1, ENV → T2, KNOB1–4) e il suono del tanpura.

### Note
- `tools/test/tanpura_var.c` non compila su macOS (`linux/perf_event.h`): `deliver2b.py` e `tanpura_var` non si eseguono qui.
- CPU: il costo peggiore misurato è 79,68 % (budget 85 %). `docs/DEVELOPMENT.md` riporta ora l'intervallo misurato.

## Stato precedente: FINE separato della prima corda T1/T2 e pitch variation (2026-11-26)

### TANPURA PITCH VAR
- Nuovo setting separato, range 0–100%, default 10%. A 100 la variazione casuale massima è circa ±10 cent;
  al default 10 è circa ±1 cent.
- Si applica a ogni pizzico del ciclo, indipendentemente su T1 e T2. FINE, Sa e l'anteprima FX non cambiano.
- I coefficienti modali vengono riaccordati al nuovo pizzico senza retune sulla coda esistente. A 0 il percorso audio
  è identico al comportamento precedente.
- Jawari separato T1/T2: ALGORITHM cambia T1; FX + ALGORITHM cambia T2, in passi 0/25/50/75/100. La schermata principale
  mostra J per entrambi e non mostra più PH/CYC sulla riga T2.

### Piano e verifica
- In EDIT: `FINE: 1ST STRING T1` regola solo T1; subito dopo `FINE: 1ST STRING T2` regola solo T2.
  EXTRA, SA (2ND), SA (3RD) e KHARAJ restano FINE condivisi.
- La fase predefinita del secondo tanpura resta al 20%.
- Versione impostazioni 10: FINE T1/T2, jawari T1/T2 e pitch variation sono salvati separatamente/dedicatamente.
- Verifiche: T1 +7 con T2 0; T2 −9 con T1 +7; entrambi ritrovati dopo power cycle; RESET → entrambi 0 e fase 20%.

### Misure
- Simulatore host: tutti i controlli passano.
- Regressione audio: aggiornati solo gli hash degli scenari che includono il T2 sfasato. Rimane il solo fallimento
  preesistente `tan_preview_G4_large` (+6,96 cent). Costo peggiore invariato: 79,68% contro budget 85%.
- Build `0A914A31`: exit 0, app 429 152 B, `.data+.bss` 67 904 B, pool 200 308 B.
- Flash app-only completato al 100%; `FM-1_7700 [running]`.

## Stato: precisione del tanpura su F2–G4 — verifica NON superata, build flashato (2026-11-26)

### Fatto
- Tabelle di intonazione rigenerate con 27 punti di Sa su griglia da 100 cent (−1900..700; 350 tolto): `tanpura/pitch_coefs.h` (53 179 B) e `tanpura/pitch_upper_coefs.h` (12 339 B). Residuo massimo di griglia in calibrazione: 0,44 cent (anteprima), 0,29 (upper).
- `tools/reference/calibrate_pitch.py` e `verify_pitch.py`: limite di verifica 0,25 cent, 0,5 per le anteprime FX. Gate di calibrazione 0,31 cent sul punto di griglia.
- Build target: exit 0, pacchetto 614 938 B, contenuto diverso dal build precedente. Flash app-only completato, `--info`: FM-1_7700 [running].

### Verifica (`build-host/verify_sa27.log`, VERIFY_EXIT=1) — NON superata
- Griglia Sa, fine 0, A4 4400, tutte le note: first 0,31, sa 0,09, kharaj 0,10, preview 0,82 (un punto oltre 0,5).
- Causa del 0,82: la reg 1 con Sa negativo (−600..−100) non è calibrata. La calibrazione copre reg 0 su `STANDARD_SA` e reg 1 solo su `LARGE_SA` (0..700). Reg 0 allo stesso indice effettivo dà −0,06.
- Fuori griglia, raggiungibili dalla UI (PRESETS somma scatti a Sa in cent; fine −50..50): first 1,57, sa 5,06 (Sa 397, fine −10), preview 2,39, kharaj 0,93. Causa probabile: interpolazione lineare in Sa tra punti da 100 cent. Non confermata.

### Aperto
- Scelta da fare con ElectroNick (non disponibile durante la sessione): (a) calibrare reg 1 per Sa negativo, con colonne separate o diversa indicizzazione; (b) interpolazione cubica in Sa, senza costo sul device, da provare sul residuo; (c) asse Sa a 25 cent, con tabelle circa 4 volte più grandi, da verificare sul budget flash; (d) accettare 0,5 cent fuori griglia. Il limite di 0,25 non è stato abbassato.
- Il build flashato contiene tabelle che non passano la verifica. Per tornare al build precedente: commit `3bd46be`, ricostruzione con `sh tools/fw.sh`, flash app-only.
- Ascolto sul device del G3 e del tanpura con le nuove tabelle: non ancora fatto.
- Commit: non fatto. Modifiche non committate: `tools/reference/calibrate_pitch.py`, `tools/reference/verify_pitch.py`, `tanpura/pitch_coefs.h`, `tanpura/pitch_upper_coefs.h`.

## Stato precedente: tono assoluto su 27 tasti, FX + SEL un'ottava sotto, tabella PITCH_PREVIEW estesa a −3100..+700 (2026-11-26)

### Fatto
- Estensione di `PITCH_PREVIEW` a −3100..+700 cent (39 righe). I tasti 0–11 con FX + SEL (F1–E2) ora cadono in tabella e sono misurati. Offset firmware +3100 in `tanpura/tanpura.c`. Le tabelle non preview sono byte-identiche alla versione precedente. Le nuove righe −3100..−1900 hanno errore massimo 0,16 cent (`build-host/verify_new_rows.log`).
- Regressione host: 226 ok, 0 FAIL; solo `tan_preview_G4_large` (+6,96 cent, accettato).
- Tono di riferimento: il tasto suona la sua nota assoluta (F2–G4), indipendente dal Sa, in temperamento equabile. `REFTONE_P_NOTE` va da −1900 a +700 cent; la sentinella `REFTONE_NOTE_SWARA` mantiene il vecchio modo swara. OCT− / OCT+ sposta la nota di ottave (−3..+3).
- Riga TONE: con un tasto tenuto mostra il nome della nota con l'ottava; altrimenti swara come prima.
- FX + SEL: pizzico FX un'ottava sotto, Sa invariato (`UI_FX_SEL_CENTS = −1200`).
- Regressione: due scenari nuovi, `ref_note_G4_sa_A3` (392,00 Hz) e `ref_note_F2_oct_sa_G4` (174,61 Hz). Hash golden aggiunti: solo le due righe nuove, nessun hash esistente cambiato.
- Scenario `ref.note` in `tools/common/scen.c`, documentato in `scen.h`.
- Documentazione: `MANUAL`, `MANUAL.it`, `CONTROLS`, `CONTROLS.it` aggiornati (tono assoluto, OCT sulla nota del tasto, riga TONE). `DECISIONS.md`: due voci del 2026-11-26.

### Misure e test
- `sh tools/fw.sh --host`: 226 ok, 0 FAIL, exit 0.
- `sh tools/test/run_tests.sh`: un solo fallimento, `tan_preview_G4_large` a +6,96 cent (tolleranza 5, già accettato). Nuovi scenari: frequenza entro 0,0002 cent, armoniche sotto −140 dB, nessun click, nessun clipping. Costo peggiore 79,68 % del secondo core.
- Build target (`sh tools/fw.sh`, Colima): exit 0, pacchetto 614 938 B, identità FM-1_7700. .data+.bss 67 904 di 98 304 B; pool 194 868 di 344 064 B. Colima fermato.
- Flash app-only (`fm1_install.py --no-resources`): completato. `--info` dice FM-1_7700 [running].

### Aperto
- Da ascoltare sul device: tono assoluto su tutti i 27 tasti e pizzico FX + SEL un'ottava sotto.
- Tasti F1–E2 (0–11) con FX + SEL: misurati dopo l'estensione. Verifica completa: 2,39 cent di errore massimo (preview, nota +700, Sa −1815). Il caso `first` supera 1 cent anche su colonne Sa esatte (0, 350, 500); la causa non è ancora identificata. Il limite di verifica di 0,5 cent è più severo di quanto il progetto garantisca oggi; da decidere con ElectroNick.
- Build target e flash dell'estensione: fatti. Build `sh tools/fw.sh`: exit 0, nessun avviso, pacchetto 614 938 B, identità FM-1_7700 (il disassemblato mostra `PITCH_PREVIEW` a 39 righe). Flash app-only (`fm1_install.py --no-resources`): completato, `--info` dice FM-1_7700 [running].
- Da confermare con ElectroNick: Sa invariato con FX + SEL; OCT± senza clamp sul tono assoluto (a OCT−3 F2 sta a circa 11 Hz).
- `plat.h` riga 53 chiama F3 il tasto 0; il firmware usa F2. Da verificare sul device.
- `tan_preview_G4_large` (+6,96 cent): invariato, in attesa di ascolto.
- Commit e push: non fatti. Da approvare (origin risponde 403 per ELENICK97).

## Stato precedente: FX + nota su tutti i 27 tasti (F2–G4), tono con ottava da OCT, flashato app-only (2026-11-26)

### Fatto
- Pizzico FX + tasto per tutti i 27 tasti, F2..G4 (tasti 0..26). `PITCH_PREVIEW` copre −1900..+700 cent rispetto a C4 (27 righe). Offset firmware +1900. Tabelle rigenerate, residuo 0,31 cent.
- Quattro voci polifoniche (invariate rispetto alla voce precedente).
- Tono di riferimento: il tasto da solo imposta solo lo swara; l'ottava è quella di OCT− / OCT+ (−3..+3 rispetto al Sa, `REFTONE_OCT_MIN/MAX`). Un OCT premuto mentre si tiene un tasto ora resta al rilascio. `ui_kt_saved` ridotto ad acceso e swara.
- Documentazione: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md` aggiornati a 27 tasti e al tono solo swara. `DECISIONS.md`: due voci nuove del 2026-11-26.
- Test host: `tools/fw.sh --host` con test per tasto = solo swara, OCT durante la pressione e clamp ±3.

### Misure e test
- `sh tools/fw.sh --host`: 221 ok, 0 FAIL, exit 0.
- `sh tools/test/run_tests.sh`: un solo fallimento, `tan_preview_G4_large` a +6,96 cent (tolleranza 5). Gli altri test e tutti gli hash golden corrispondono. Costo peggiore 79,68 % del secondo core (budget 85 %).
- `build-host/tanpura_stress full`: stress ok (0 failed), exit 0.
- Build target (`sh tools/fw.sh`, Colima): exit 0, pacchetto 614 938 B, identità FM-1_7700. Colima fermato. Flashato dopo, app-only (vedi sotto).

### Aperto
- `tan_preview_G4_large` (+6,96 cent): centroide di 6 s contro picco per secondo. Non cambiato, in attesa dell'ascolto di ElectroNick. Opzioni in `DECISIONS.md`.
- Tono con OCT: flashato su FM-1_7700 (app-only, bootloader intatto), `--info` dice [running]. Il comportamento sul device non è ancora provato all'ascolto.
- Costo a quattro voci: stima, non misurata sul device.
- Commit e push: non fatti. Da approvare.

## Stato precedente: anteprima FX su B2–C#4, quattro voci, flash app-only (2026-11-26)

### Fatto
- Tasto FX (pizzico di anteprima) sulla nota del tasto, per B2..C#4 (tasti 6..20). `PITCH_PREVIEW` copre −1300..+100 cent rispetto a C4: fuori da quell'intervallo il tasto non pizzica.
- Quattro voci polifoniche (`TANPURA_PREVIEW_VOICES`). Con tutte occupate, una quinta pressione ruba la più vecchia; se tutte sono in attesa, la pressione è scartata.
- Rilascio: 5 s di tenuta, poi 0,3 s di sfumatura per voce.
- Cambi: `tanpura/tanpura.c/.h`, `mixer/engine.c/.h`, `app.c`, `ui/ui.c`, `tools/test/regress.c`, `tools/test/fw_basic.txt`, `tools/test/golden.txt` (solo `tan_preview_G3`).
- Documentazione: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`. `DECISIONS.md`: nuova voce del 2026-11-26; la voce precedente sull'anteprima un'ottava sotto è marcata superata.
- Flash app-only del pacchetto `build/teentaal.fwsc` (identità FM-1_7700, exit 0). Il device riparte come FM-1_7700 [running]. Bootloader, SPL e OTA non toccati.

### Misure e test
- `./build-host/regress`: 0 fallimenti, exit 0. Costo peggiore 79,68 % (budget 85 %). Poli: 4 voci 44,5–57,8 % del secondo core (stima, non misurata sul device), picco −3,8 dBFS, nessun campione a fondo scala.
- `./build-host/tanpura_stress full`: stress ok (0 failed), exit 0.
- `sh tools/fw.sh --host`: 208 ok, 0 FAIL, exit 0.
- Build target (`sh tools/fw.sh`, Docker via Colima): exit 0. `.data+.bss` 67 920 / 98 304 B (circa 31 % libero, sopra il 25 % richiesto). Pool 194 864 / 344 064 B. `.ram_text` 5 800 / 32 768 B. Pacchetto 614 938 B, identità FM-1_7700.
- Golden `tan_preview_G3` cambiato (`a3ea06a6a3de7d3b`): identico bit per bit fino a 5,0 s. Nella coda, massimo 26 LSB a 24 bit (circa −110 dBFS), picchi finali uguali, stesso massimo salto campione (4085). Nessun click nuovo.

### Aperto
- Il pizzico copre solo B2..C#4, non tutti i 27 tasti. Estendere richiede una nuova calibrazione di `PITCH_PREVIEW`. Da decidere con ElectroNick.
- Costo CPU a quattro voci: stima, non misurata sul device. Va misurato con tutte le voci attive.
- Il clipping a quattro voci è stato provato con un solo accordo (−1300..−300). Altri accordi sono da provare.
- Commit e push: non fatti. In attesa di approvazione per il fork `bansurynth`.

## Stato precedente: tasti F2–G4, jawari 75/100, effetti rimossi (2026-11-26)

### Fatto
- Tabelle di intonazione del tanpura rigenerate con `calibrate_pitch.py`: standard 1794/1794 punti, residuo 0,31 cent; upper 644/644, residuo 0,29 cent. `PITCH_JAWARI_N = 2`, Sa da −1900 (F2).
- Tastiera a 27 tasti: tasto 0 = F2, tasti 0..26 = F2..G4, un tasto una nota. C4 = tasto 19 (cents relativi a C4). SEL + nota imposta il Sa su tutta la tastiera. Il vecchio fold su C3..B3 è stato tolto.
- Jawari a due valori, 75 e 100. `ALGORITHM` su `HI` (100) in senso orario, `LO` (75) in senso antiorario. Default `LO`. Geometria del punto di contatto 7 mm (75) e 8 mm (100).
- Effetti rimossi: `mixer/fx.c` e `fx.h` cancellati, righe e impostazioni tolte dalla UI, `fx.*` tolti da `scen.c`. Settings record versione 7: i record vecchi vengono scartati e il primo avvio usa i default. Liberati circa 17,6 KB di buffer echo più reverb e delay.
- Tasto FX (pluck di anteprima) attivo su C4..G4, con pitch (k−19)·100 − 1200.
- Bug corretto: `ui_key_tone` limitava l'ottava a ±1, ma con Sa tra −1900 e 700 i tasti F2–G4 richiedono −3..+2. Range ampliato a ±3 (`REFTONE_OCT_MIN/MAX`). I pulsanti OCT± restano entro ±1. *Superato (2026-11-26): OCT± va da −3 a +3 e il tasto non imposta più l'ottava.*
- `tanpura_stress`, test 2: finestre a cicli interi (10 s in quick, 20 s in full, ciclo 5 s). Il fallimento era un errore di allineamento delle finestre, non instabilità: l'inviluppo è periodico con periodo 5 s e picchi di ciclo a circa −9,2 / −11,5 / −12 / −9,7 dBFS.
- Documentazione aggiornata: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`, `docs/DEVELOPMENT.md`. Quattro nuove voci in `DECISIONS.md` datate 2026-11-26.

### Misure e test
- `make build-host/regress build-host/render build-host/tanpura_stress`: compilazione pulita con `-Werror`.
- `./build-host/regress`: 0 fallimenti, exit 0. Costo peggiore 79,68 % (budget 85 %). Golden rigenerati (`GOLDEN_UPDATE=1`): cambiano solo gli hash tanpura e `taal_teentaal_tanpura`. Tabla, taal-only e mixer invariati.
- `tanpura_stress quick` e full: 0 fallimenti, exit 0. Nessun clipping, nessun valore non finito.
- Simulatore host (`sh tools/fw.sh --host`, `fw_basic.txt`): 204 ok, 0 FAIL.
- Build target (`sh tools/fw.sh`, Docker via Colima): exit 0, nessuna riga di errore o warning. Immagine app 421 020 B. `.ram_text` 5 800 / 32 768 B. `.data+.bss` 67 920 / 98 304 B. Pool 178 848 / 344 064 B (circa 48 % libero). Pacchetto `build/teentaal.fwsc` 614 938 B, identità FM-1_7700, build C47533FE.
- Controlli su simboli: nessuna routine soft-double, accesso ai registri solo tramite felucca-bsp, stack Bluetooth proprio.
- Commit locale `46a69ef` (`step2b: F2-G4 keyboard, jawari 75/100, effects removed, tables regenerated`), pushato sul fork `bansurynth/main` (fast-forward, senza force). `origin` resta a 403.
- Flash app-only (`fm1_install.py --no-resources`) del pacchetto `build/teentaal.fwsc` (11:09): exit 0, device riavviato, `--info` mostra `FM-1_7700 [running]`. Bootloader, SPL e OTA non toccati. Da verificare all'ascolto: intonazione F2–G4, jawari 75/100, etichette dei tasti.

### Aperto
- `tools/test/cpu_baseline.txt` è obsoleto: contiene ancora `cpu/tan_Fs2_j0_Ma`. Il controllo CPU usa `perf_event_open`, disponibile solo su Linux. Su WSL va eseguito `BUDGET_UPDATE=1 ./build-host/regress` per rigenerarlo. Fino ad allora `tan_Fs2_j75_Ma` e gli scenari tanpura cambiati falliscono il controllo CPU su WSL.
- Il default del jawari è passato da 50 a 75 (`LO`). Da confermare con ElectroNick.
- Le etichette fisiche dei tasti: il base layer (`platform/fm1-base/include/plat.h`, riga 53) chiama il tasto 0 F3. Il firmware lo mappa su F2, come richiesto. Verificare sul device dopo il flash.
- Il loudness di F2 è estrapolato da F#2 (`LEVEL_SA` clampato). Da misurare se suona fuori livello.
- Il registro resta spento sul device (`reg 0`), quindi il tanpura suona la nota mostrata. Il manuale italiano diceva il contrario ed è stato corretto. Confermare che è il comportamento voluto.
- `tanpura_stress` test 1 (quick, 12 s) usa ancora finestre a ciclo parziale. Passa, ma è un punto debole: allinearlo a cicli interi.
- `docs/audio/README.md` cita `01_tanpura_Pa_SaA2_jawari50.wav`, una registrazione vecchia. Da rigenerare quando serve.
- `docs/CONTROLS.md`, riga EDIT: cita un "low-pass cutoff (2.0-8.5 kHz)" che non trovo in `ui.c`. Verificare prima di usarla come riferimento.
- Push: `origin` risponde 403. Il fork `bansurynth` richiede approvazione esplicita. Nessun force-push.

## Stato precedente: tanpura a cutoff 1×, cap 80 (2026-11-25)

### Fatto
- `fmax` ripristinato al valore del commit (6000/8000/3000 Hz). Cap dei modi a 80.
- `sh tools/fw.sh` ok: 614 938 B, RAM `.data+.bss` 67 936 di 98 304 B, pool 326 520 di 344 064 B.
- Flash app-only (`fm1_install.py --no-resources`): device FM-1_7700 riavviato sul nuovo firmware.
- ElectroNick ha ascoltato sul device: "regge tutto".

### Misure
- Regress host: costo peggiore 79,68 %, budget 85 %. 39 fallimenti: 16 hash golden (cap cambiato) e 23 controlli di intonazione fuori di 5–11 cent (tabelle non rigenerate per questo cutoff).

### Aperto
- Letture device: CPU 99 con E3 (tipo di lettura da confermare: CPU0 o TANPURA MEAN/MAX). Servono le letture a C3, D3, F3, A3 con tan2 spento.
- Rigenerare le tabelle di pitch (std e upper) per il cutoff attuale, poi rigenerare i golden.
- Trasformare l'hook `TANPURA_MAXM` in costante.
- Pool margin ~5 % libero contro 25 % richiesto da CLAUDE.md. *Superato (2026-11-26): pool 48 % libero, vedi sezione sopra.*
- Effetti (ECHO, REVERB, DELAY) non coperti da regress. *Superato (2026-11-26): effetti rimossi.*
- Commit locali (non ancora su origin): `2e1c3db` (tanpura cap 80, cutoff 1×, effetti, UI, tooling) e `c837475` (CLAUDE.md, test su device solo su richiesta esplicita).
- Push su `origin main` bloccato: 403, l'account git attivo (`bansurynth`) non ha permesso di scrittura su ELENICK97/TeenTaal-FM1. origin/main (`5f206c4`) è antenato dei commit locali, quindi basta un push normale, senza force. Il remote `fork` non va usato: Pages si aggiorna solo da `origin`.
- Rigenerazione delle tabelle di intonazione: il processo è terminato senza scrivere. `pitch_coefs.h` e `pitch_upper_coefs.h` sono ancora quelli committati, da rigenerare.

## Precisione dell'intonazione: 0,5 o 0,1 cent? Misure e domande (in attesa di ElectroNick)

### Richiesta
Note di riferimento (tono e semitono da Sa grave ad acuto su ogni scala) e tanpura entro ±0,5 cent, se possibile
entro ±0,1 cent. Valutare anche un jawari fisso per nota.

### Misure (host, nessuna modifica a firmware, tabelle o test)
- Note di riferimento: errore −0,0002 cent nella regressione host (197 controlli, 0 errori). Sul dispositivo il limite è il clock audio:
  1 ppm ≈ 0,0017 cent, quindi 0,1 cent corrisponde a circa 58 ppm. Non misurato.
- Tabelle del tanpura: 1,50 cent sulla griglia; 4,88 cent al massimo su 5.948 prove fuori griglia (tutti i Sa,
  registri, swara, jawari); 0,56 cent al massimo negli esempi di `calibrate_pitch.py`; −4,31 cent nel caso
  upper-string della regressione. ±0,5 cent non è ancora garantito fuori griglia.
- Riferimento DAFx-16 (`tools/reference/tanpura_ref`) a 44,1 kHz: offset +12 a +24 cent sull'asse Sa (C3, xc 6 mm),
  con salti di 4–11 cent tra valori vicini. A 88,2 kHz l'offset è piatto (+12,7/+12,8 cent); a 176,4 kHz scende
  a +11,6 cent, quindi non è ancora convergente. Il riferimento non è un oracolo a 0,1 cent.
- Firmware, offset grezzo senza correzione di tabella (jawari 50, Sa −560…−240): liscio, da +31,2 a +36,2 cent.
  Tra passi di 10 cent il centroide oscilla di 0,2–0,5 cent senza andamento fisico: lo scatter dello stimatore è
  maggiore di 0,1 cent.
- Asse jawari: colonne a 1 mm di xc (4–8 mm). L'errore di interpolazione lineare è di circa 0,3 cent a 7–8 mm.
- Quantizzazione: le tabelle sono in decimi di cent, quindi ±0,05 cent di errore.

### Valutazione
- Note di riferimento: ±0,1 cent è raggiungibile sull'host; sul dispositivo dipende dal clock e dalla taratura di A4.
- Tanpura, ±0,5 cent: richiede di ridurre i 4,88 cent fuori griglia.
- Tanpura, ±0,1 cent: richiede tabelle in centesimi di cent, colonne jawari da 0,25 mm (17 colonne, circa 3,4 volte
  la tabella attuale, ancora nel budget di flash) e uno stimatore con scatter sotto 0,1 cent. Non verificato.
- Ascolto (ipotesi da verificare): a 130 Hz un battimento di 0,1 cent dura circa 132 s, sotto la soglia percettiva
  per toni sostenuti. Con 0,5 cent il periodo è circa 26 s.

### Domande per ElectroNick
1. Target: ±0,5 cent (richiede di ridurre i 4,88 fuori griglia) oppure ±0,1 cent (richiede formato tabelle, misura
   più stabile e un flash di verifica)?
2. Jawari fisso per nota (una colonna per nota, senza interpolazione sul jawari): sì o no?
3. Il riferimento DAFx-16 resta solo come controllo qualitativo, oppure lo teniamo come misura assoluta?

### Verifica fuori griglia con il probe ricompilato (2026-11-24)
`verify_pitch.py --all-notes` su 5.948 casi (probe ricompilato dal codice attuale, nessuna modifica):

| Gruppo | Casi | Massimo | Sopra 5 cent |
|---|---|---|---|
| first (corda 1) | 5.036 | 4,88 cent | 0 |
| sa (Sa e kharaj steel) | 356 | 3,06 cent | 0 |
| kharaj | 356 | 1,78 cent | 0 |
| preview | 200 | 1,12 cent | 0 |

- Il limite di 5 cent dello script passa, ma il target di ±0,5 cent non è raggiunto: la corda 1 arriva a 4,88 cent.
- Lo script stampa solo i casi sopra 5 cent, quindi non so ancora quale caso dà il 4,88 né se è dovuto al jawari
  interpolato o al Sa fra due griglie. Da fare: trovare il caso peggiore per valore di jawari.
- Ipotesi (non verificata): calibrare direttamente ogni nota scelta, con il suo jawari fisso, invece di interpolare.
  Questo toglie l'errore di interpolazione. La calibrazione attuale si ferma a 1,0 cent e fa al massimo 5 iterazioni:
  per 0,5 o 0,1 cent va stretta.
- Registrazione: "197 controlli, 0 errori" è confermato (`build-host/regress`: 197 check `ok`, 0 falliti).
  Il costo peggiore stimato è 79,68 % di un core.

### Decisioni di ElectroNick (2026-11-24)
- Jawari a valori discreti 0, 25, 50, 75, 100. Il messaggio dice "4 valori" ma ne elenca cinque: uso i cinque
  elencati, che sono le colonne già presenti nelle tabelle. Non servono tabelle nuove.
- Il valore di jawari per ogni nota lo fornisce ElectroNick.
- Nel frattempo il controllo jawari resta in UI, a cinque scatti. Nessuna modifica al codice in questo passo.
- Target: ±0,5 cent obbligatorio; ±0,1 cent se possibile.
- Stato: STOP, in attesa dei valori per nota.

## TEMPERAMENT: EQUAL, JUST 5, JUST PYTH (ElectroNick, 2026-11-21) — **flash completato, identità non verificabile via `--info`**

### Richiesta
1. EDIT: nuova prima riga TEMPERAMENT, con EQUAL (il comportamento attuale) e le opzioni JUST (confermate da ElectroNick come JUST 5-limit e JUST pitagorica).
2. Dopo il flash: commit su GitHub e verifica dell'emulatore su GitHub Pages.

### Fatto
- `dsp/tuning.c`, `tuning.h`: enum EQUAL / JUST5 / JUSTPYTH, tabelle in cents sopra il Sa, `tuning_swara_cents` come unica fonte delle altezze.
- `tanpura/tanpura.c`: la prima corda e la corda aggiuntiva di entrambi i tanpura seguono la scelta. La compensazione di intonazione è indicizzata sull'altezza richiesta, quindi include la deviazione JUST.
- `reftone/reftone.c`: il tono di riferimento (ARP e tasto da solo) segue la scelta.
- `ui/ui.c`: riga TEMPERAMENT in prima posizione (etichette EQUAL, JUST 5, JUST PYTH). Impostazioni versione 5.
- `tools/test/regress.c`: nuovo controllo `tanpura_just_pitch_checks`, con la tabella JUST scritta in modo indipendente da `dsp/tuning.c`.
- `app.c` (solo host): nome `temperament` per lo scenario.
- `tools/test/fw_basic.txt`: nuovo ordine delle righe e controlli su TEMPERAMENT (impostazione, persistenza dopo riavvio, ripristino defaults).
- Documentazione: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`.

### Verifica (host e target)
- `make -B build-host/regress && ./build-host/regress`: 0 falliti; hash golden invariati (EQUAL è bit per bit uguale a prima); costo peggiore 79,68% di un core. Errore di intonazione JUST sotto 1,6 cent sugli swara testati.
- `./build-host/tanpura_stress quick`: 0 falliti.
- `tools/test/fw_basic.txt` (host): 0 FAIL, incluse le quattro verifiche `temperament` (0 → 1, persistenza, ripristino).
- `sh tools/fw.sh` (target): exit 0. Build id `D5B98004`, app 428.076 B, pacchetto `build/teentaal.fwsc` 614.938 B.

### Flash: completato, con una riserva
- `fm1_install.py build/teentaal.fwsc --port Felucca --yes --no-resources`: scrittura al 100%, poi `error: the FM-1 did not come back: power-cycle it` (exit 5).
- Dopo il power-cycle manuale di ElectroNick: `fm1_install.py --info --port Felucca` risponde `FM-1_7700 [running]` (exit 0).
- `--info` mostra solo l'identità del prodotto, uguale per tutte le build. Non conferma il build id `D5B98004`. Il controllo a vista: la prima riga di EDIT è TEMPERAMENT e le impostazioni sono ai default (versione 5).
- Commit `082acf0` pubblicato su `bansurynth/main`. Il workflow "Browser emulator" è terminato con successo. Il `app.wasm` pubblicato su GitHub Pages contiene `TEMPERAMENT`, `EQUAL`, `JUST 5`, `JUST PYTH`, `2ND: EXTRA STRING`, `FINE: SA (2ND)`.

### Battimento PA + NI in JUST 5 (indagine, 2026-11-21)
- Misure host (`probe` fuori repo, 6 s, Sa 110 Hz, tanpura 1 = PA, tanpura 2 = NI): le fondamentali delle corde sono entro 1,3 cent dal target in tutti e tre i temperamenti. PA è −1,3 cent in EQUAL, JUST 5 e PYTH, quindi non è un effetto del JUST.
- La corda PA ha l'energia concentrata a 660, 742 e 825 Hz (4, 4,5, 5 volte la fondamentale). La fondamentale a 165 Hz è circa 30 dB sotto. La corda NI è simile: energia a 519 e 727 Hz, più debole a 830 Hz. Le corde Sa (110 Hz) hanno invece uno spettro armonico.
- La prima corda è modellata un'ottava sotto il suono (`tanpura_string_par`, `interval = swara − 1200`): i suoi modi cadono su multipli di 82,5 Hz. I modi più forti sono l'8°, il 9° e il 10° (660, 742, 825 Hz). È il progetto attuale, non un errore di accordatura.
- Modo dominante di PA: 825,1 e 826,0 Hz, uguale nei tre temperamenti. Modo dominante di NI: EQUAL 830,8 Hz, JUST 5 825,2 Hz, PYTH 835,6 Hz.
- JUST 5: il 5° parziale di PA e il 4° di NI cadono entrambi su 7,5 Sa, quindi coincidono in teoria. Nelle corde reali (leggera inarmonicità) distano 0,2–0,8 Hz e battono lentamente. È il battimento segnalato.
- EQUAL: distanza circa 5,7 Hz, battimento più veloce (non confermato all'ascolto).
- PYTH: distanza circa 10 Hz, battimento più veloce (coerente con il picco di 9 Hz nell'inviluppo).
- Il picco di inviluppo a 0,75 Hz in EQUAL è un artefatto della modulazione di ampiezza: il metodo dell'inviluppo non separava il battimento dalla modulazione. Il conteggio dei picchi a 825 Hz è più affidabile.
- Coppie Sa–Sa tra i due tanpura: 0,5–1,4 Hz a 770–1650 Hz, presenti in tutti i temperamenti. Sono un effetto dell'evoluzione spettrale nel tempo, non della scelta del temperamento.
- Da chiedere a ElectroNick: se il battimento lento in JUST 5 è accettabile come carattere del temperamento, oppure se NI va spostato di qualche cent per separare i due parziali.

### Da verificare all'ascolto
- Quale delle due JUST preferisci: 5-limit (terze più pure) o pitagorica (quinte pure, terze più larghe).
- Etichette LCD "JUST 5" e "JUST PYTH" a 240 px: entrano e si leggono?
- Corde superiori con JUST (swara 12–17, registro 1): non ancora ascoltate; la compensazione è verificata solo sul pitch misurato.

### Assunzioni
- Il Sa non cambia con il temperamento.
- Il tabla salva il campo ma non lo usa.
- Il pizzico FX dalla tastiera resta equabile: usa cents assoluti, non gli swara.

## EDIT riordinato, SEQ a quattro stati con MUTE, FINE del secondo tanpura condiviso (ElectroNick, 2026-11-21)

Questa sezione sostituisce `tan2_fine[5]` descritto nella sezione precedente: il secondo tanpura non ha più FINE propri.

### Richiesta
1. EDIT: rimuovere le 5 righe "2ND: FINE".
2. EDIT: spostare "2ND: FIRST STRING" e "2ND: EXTRA STRING" sotto "EXTRA STRING".
3. SEQ: dopo la prima pressione (entrambi accesi), la seconda mette in MUTE il secondo tanpura, che resta acceso; la terza mette in MUTE il primo e riattiva il secondo; la quarta spegne entrambi, come prima.
4. Il FINE del secondo tanpura segue quello del primo.
5. Dopo il flash: commit e verifica dell'emulatore su GitHub Pages.

### Fatto
- `ui/ui.c`: righe EDIT ridotte a 20. Ordine: ciclo, primo tanpura, 2ND FIRST e 2ND EXTRA, FINE ×5, 2ND PHASE, poi il resto. Rimossi `tan2_fine`, `ui_fine_target` e le loro voci in impostazioni, validazione e applicazione. Handler SEQ a quattro stati. Schermata principale: MUTE in grigio al posto di ON. MUTE azzerato all'avvio e in `ui_reset`.
- `mixer/engine.c`: `ENG_TANPURA` inoltra a `tanpura2` tutti gli id tranne FIRST, PHASE, EXTRA e MUTE, quindi il FINE è già condiviso. `ENG_TANPURA2` inoltra anche MUTE.
- `tanpura/tanpura.h`, `tanpura.c`: `TANPURA_P_MUTE` e campo `mute`. Il MUTE porta il guadagno a zero con una rampa di 20 ms. Le corde continuano a suonare, così il ciclo resta in fase. Il MUTE non è salvato nelle impostazioni.
- `app.c`, `tools/common/scen.c`, `scen.h`: hook `tan_mute` / `tan2_mute` e comandi `tan.mute` / `tan2.mute`.
- `tools/test/fw_basic.txt`: navigazione e sezioni SEQ aggiornate; rimossa una pressione duplicata.
- `tools/test/regress.c`: `tanpura_mute_checks` verifica il silenzio con MUTE, il ritorno del suono alla riaccensione e la fase del ciclo.
- Documentazione: `docs/MANUAL.md`, `docs/MANUAL.it.md`, `docs/CONTROLS.md`, `docs/CONTROLS.it.md`.

### Verifica (host)
- `tools/test/fw_basic.txt` (build host 4): 190 ok, 0 FAIL.
- `build-host/regress`: 0 falliti; hash golden invariati (il suono di default non cambia); costo peggiore 79,68% di un core.
- `build-host/tanpura_stress quick`: 0 falliti.
- Test MUTE: con il tanpura muto l'uscita è zero dopo la rampa; alla riaccensione torna a suonare.

### Build target, flash e pubblicazione
- `sh tools/fw.sh`: exit 0, nessun warning. Build id `87B33DE2`. App 427.556 B su 581.564; `.data+.bss` 67.920 su 98.304; pool 178.820 su 344.064; `.ram_text` 5.800 su 32.768; nessun soft-double. Pacchetto `build/teentaal.fwsc` 614.938 B.
- Flash con `fm1_install.py --port Felucca --yes --no-resources`: exit 0. `--info`: `FM-1_7700 [running]`. I settaggi della build precedente sono stati scartati, come previsto.
- Commit `58fb7d3`, push su `fork/main` (bansurynth/TeenTaal-FM1).
- Workflow "Browser emulator" run 44890494759: success (deploy alle 09:38:57Z).
- GitHub Pages `https://bansurynth.github.io/TeenTaal-FM1/`: HTTP 200. Il `app.wasm` pubblicato contiene `MUTE`, `2ND: EXTRA STRING` e `FINE: SA (2ND)`, e non contiene `2ND: FINE`.

### Da fare o da verificare
- Ascolto del MUTE e della rampa di 20 ms: non ancora fatto, va verificato con ElectroNick (click, transizione).
- Etichette a 240 px sul dispositivo: "2ND: EXTRA STRING", "FINE: SA (2ND)", "MUTE".
- Prova audio dell'emulatore con `--ms 5000`: non ancora eseguita.
- Nota di intonazione in DECISIONS.md (2026-11-20, +5,92 cent sul Ma alto): non riverificata in questo step.

### Assunzioni da confermare
- "2ND: PHASE" messo dopo le righe FINE: non specificato da ElectroNick.
- Il build id cambia, quindi al primo flash i settaggi precedenti vengono scartati, come da politica (vedi DECISIONS.md).

## Ciclo di pizzico più lungo, FINE e EXTRA STRING (ElectroNick, 2026-11-20)

### Richiesta
- Ciclo fino a 60 s (passo 0,1 s fino a 10 s, poi 1 s); tempi del ciclo invariati, come confermato (no slot uguali).
- FINE per la corda extra; EXTRA STRING spostata subito sotto FIRST STRING.
- Secondo tanpura: opzioni FINE ×5 e CYCLE, oltre a FIRST, PHASE ed EXTRA già presenti; 2ND: EXTRA STRING subito sotto 2ND: FIRST STRING, come nel primo.

### Fatto
- `tanpura/`: cycle 25..600 decimi di secondo; `TANPURA_NFINE` 4 → 5 (la corda 4 è la extra).
- `ui/ui.c`: PLUCK CYCLE è una sola riga, condivisa dai due tanpura, e sta per prima nell'EDIT. Poi il primo tanpura
  con FIRST, EXTRA, FINE×5 (1ST, EXTRA, SA(2ND), SA(3RD), KHARAJ); poi il secondo con FIRST, EXTRA, PHASE, FINE×5.
  Il CYC della schermata principale legge ENG_TANPURA; `ui_edit_step(ROW_CYCLE)` copia il valore su ENG_TANPURA2.
- Impostazioni v4: ciclo a 16 bit (il vecchio campo a 8 bit arrivava a 25,5 s), `fine[5]`, `tan2_fine[5]`,
  e il campo `build` (= `FM1B_BUILD`).
- Nessuna retrocompatibilità (richiesta di ElectroNick): il caricamento accetta solo un record v4 della dimensione
  attesa e con lo stesso `build` di questo firmware. Ogni altro record viene scartato e si parte dai default. Il
  codice di lettura v1–v3 è stato rimosso.
- `tools/common/scen.c`, `scen.h`, `tools/test/tanpura_stress.c`: indici FINE 0..4 e limite 600.

### Verifica
- `build-host/regress`: 0 falliti, hash golden invariati (il suono di default non cambia); costo peggiore 79,68%.
- `build-host/tanpura_stress quick`: 0 falliti; nessun clipping né valore non finito. Caso a 60 s (una corda, un
  pizzico): l'energia non cresce mai, a fine corsa è sotto 1e-25 dell'inizio.
- `tools/fw.sh --host`: compila senza warning; `tools/test/fw_basic.txt`: 180 ok, 0 FAIL.
- Wipe dei settaggi nel simulatore: un'immagine salvata dalla build precedente viene scartata al power-on
  (`loaded 0`, `fine0 0`, `unsaved 0`). Il file di test della migrazione è stato eliminato.
- `tools/test/run_tests.sh` (regress: 0 falliti, costo 79,68%), `tanpura_stress quick`, `tanpura_ref -selftest`,
  `tabla_demo -selftest`, `taal/build_taal.py --check`: tutti ok.

### Build target, flash
- Blocco libraqm risolto (`brew install libraqm`): Pillow con raqm, `gen_font.py` rigenera l'header invariato.
- `tools/fw.sh` (target): exit 0, zero FAIL. App `build/teentaal.bin` 427.408 B su 581.564 B; `.data+.bss` 67.920 B su
  98.304; pool 178.812 B su 344.064; `.ram_text` 5.800 B su 32.768. Nessuna routine soft-double.
- Pacchetto `build/teentaal.fwsc`: 614.938 B, identità `FM-1_7700`, build `43A2407D` (prima `BFE9E738`: il build cambia
  perché i sorgenti sono cambiati).
- Flash con `fm1_install.py build/teentaal.fwsc --port Felucca --yes --no-resources`: exit 0, "done: the FM-1 runs
  FM-1_7700". `--info` dopo il riavvio: `FM-1_7700 [running]`.
- Dopo il flash il dispositivo parte con i default: i settaggi della versione precedente vengono scartati (vedi
  DECISIONS.md). Reflashare un build identico conserva i settaggi.
- Non verificato: prova audio dell'emulatore con `--ms 5000` (mai completata); etichette a 240 px sul dispositivo (le
  più lunghe: "2ND: EXTRA STRING", "2ND: FINE SA(2ND)", "FINE: SA (2ND)").
- Preesistente, non modificato: il parser `tan.vol` accetta solo 0..3. Il ciclo a 60 s è coperto solo dal test a corda
  singola, non da un accordo completo al massimo.

## Iterazione autorizzata (ElectroNick, 2026-11-20) — intonazione del tanpura

### Piano e verifica
1. Verificare come sono state ricavate e applicate le tabelle di correzione, misurando anche il G3 segnalato.
2. Controllare l'intonazione delle singole corde e dell'anteprima, a diversi Sa, registri e valori di jawari;
   correggere le cause degli scostamenti misurati e aggiungere verifiche di regressione.
3. Rigenerare esempi d'ascolto e misurare il costo rispetto al budget; riportare risultati e limiti qui.

Al termine: STOP e ascolto di ElectroNick, senza passare a un altro step.

### Stato delle verifiche
- Rigenerate 5.830 misure con il pizzico reale del ciclo; massimo residuo sui punti della griglia 1,50 cent.
- G3 come Ma alta, quattro pizzichi isolati: prima da −8,11 a −8,16 cent, dopo da −0,15 a −0,16 cent; G3 Sa:
  prima da −0,58 a −0,73 cent, dopo da −0,11 a −0,13 cent. Non è stato riprodotto lo scarto di +30 cent segnalato.
- Verificati tutti i 26 Sa cromatici da F#2 a G4, 18 swara, entrambi i registri e jawari 0/50/100, più valori
  intermedi, fine tuning e La diversi: 5.948 prove, massimo 4,88 cent. La gamma continua non è verificabile per intero.
- Regressione host, stress, autotest, dati tabla/taal e simulatore host: ok. Stima CPU peggiore 79,68% del core contro
  85%; macOS non fornisce `perf_event_open`, quindi non è una misura reale sul dispositivo.
- Build target app-only: immagine 426.968 B su 581.564 B, `.data+.bss` 67.920 B su 98.304 B, pool 178.804 B su
  344.064 B; nessuna routine soft-double. Il pacchetto è stato avviato in fm1-emu e ha rilasciato il secondo core;
  la prova è stata interrotta dopo oltre 9 minuti per la sua durata, prima della verifica audio completa.
- Firmware installato con aggiornamento app-only, senza risorse aggiuntive; al riavvio il dispositivo ha risposto come
  `FM-1_77010001`. Un controllo successivo non ha più rilevato porte MIDI: verificare la connessione se inatteso.
  SHA-256 del pacchetto: `75347de90e86701a079da1d05f68268bfc92c37c9291e0738a8d4feb0c14c6b2`.
- Commit `6cf7c63` pubblicato su `bansurynth/main`; il workflow dell'emulatore GitHub Pages è terminato con successo
  e la pagina pubblicata si avvia nel browser. Resta da ascoltare il ciclo sul dispositivo.

## Iterazione autorizzata (ElectroNick, 2026-11-12) — tanpura

### Piano
1. Anticipare il secondo pizzico e ridistribuire il ciclo a 4 s: attacchi nominali a 0, 0,8, 1,4 e 2,0 s.

### Verifica e STOP
- Al termine aggiornare qui risultati, misure e limiti, poi fermarsi in attesa dell’approvazione di ElectroNick.

## Step corrente: 8 — Integrazione — **completato** (ElectroNick, 2026-11-08: "everything is okay"); pubblicazione preparata

### Risposte di ElectroNick (2026-11-08) e pubblicazione
1. Open source, autore "ElectroNick", GitHub https://github.com/ELENICK97 → licenza **Apache-2.0** con NOTICE (credito
   obbligatorio), `CITATION.cff`; `fm1.toml` completato; **release 1.0** (`release/teentaal-1.0.fwsc`, identità
   FM-1_77010000, sha256 `16270b82…f36068`) provata in fm1-emu realistico con tanpura, tabla, tono e SAVE: ok.
2. All'accensione in silenzio: confermato (già così). 3. Tutto chiaro. 4. Documenti: da rileggere da ElectroNick.
- Verifiche per la pubblicazione: campioni CC0 (ok), fm1-base/felucca-bsp MPL-2.0 (ok, file modificato marcato),
  paper ed esempi degli autori non pubblicati, `refs/` e render esclusi.
- Documentazione in inglese: `README.md` (con disclaimer IA ed esteso), `INSTALL.md`, `docs/MANUAL.md`,
  `docs/CONTROLS.md`, `docs/DEVELOPMENT.md`, `CREDITS.md`, `NOTICE`; versioni italiane in `*.it.md`.
- "Nicola" sostituito con "ElectroNick" in tutti i file del progetto.

## Step 8 — Integrazione (piano e report)

### Piano
1. **Salvataggio** con SAVE (ElectroNick, step 1): un oggetto dello store di fm1-base (A/B, CRC, sicuro contro le
   interruzioni) nell'area dati dell'app (0xDA000/0xDB000, accanto alla calibrazione del pannello a 0xDC000),
   caricato all'accensione; valori controllati al caricamento (fuori gamma → default). Salvati: La, Sa, tanpura
   (prima corda, jawari, ciclo, irregolarità, registro, accordatura fine delle 4 corde), taal, tempo, irregolarità
   dei tabla, tono (swara, ottava), i tre volumi. Un segno sullo schermo quando ci sono modifiche non salvate.
2. **UI finale** (le parti approvate allo step 1 non ancora fatte): **tasto da solo = tono di riferimento su quel
   tasto finché è premuto** (come un harmonium); **tasti illuminati** dal Sa in su (Sa e Pa accesi, gli altri swara
   shuddha tenui); pagina EDIT con **accordatura fine di ogni corda** (scorre: più righe dello schermo).
3. **Budget con tutto acceso** (tanpura, tabla, tono): CPU dei due core in fm1-emu realistico, flash, RAM.
4. **Documenti**: `INSTALL.md` (installazione da Chrome/Edge su Windows con l'installer web di fm1-base servito da
   WSL; ritorno al firmware ufficiale; **senza m-bootloader**, che sostituirebbe il bootloader: CLAUDE.md §3) e
   `docs/MANUAL.md` (manuale d'uso breve).
5. **Firmware finale** (build di release) provato in fm1-emu; nessuna installazione da parte mia.

### Verifica di completamento
- `make test`, scenario del simulatore (salva, spegni e riaccendi, ritrova le impostazioni), fm1-emu con tutto
  acceso; documenti scritti.

### Report step 8 (2026-11-08) — **STOP: in attesa di ElectroNick** (servono alcuni dati per la build di release)

**Fatto**
1. **Salvataggio con SAVE** — oggetto dello store di fm1-base a 0xDA000/0xDB000 (area dati dell'app), caricato
   all'accensione e controllato campo per campo. "UNSAVED" sullo schermo e luce di SAVE finché ci sono modifiche.
   Prima della scrittura il suono sfuma e poi torna: la flash ferma l'audio per ~12 ms, senza sfumatura era un click
   (misurato in fm1-emu, corretto e rimisurato).
2. **UI finale** — tasto da solo = tono su quello swara finché è premuto; tasti illuminati dal Sa in su (Sa e Pa
   accesi, Re Ga Ma Dha Ni tenui); pagina EDIT a scorrimento con l'accordatura fine delle 4 corde.
3. **Prove** — `make test` passa; simulatore: tono da tasto (anche con due tasti), luci, accordatura fine, SAVE,
   spegnimento e riaccensione con le impostazioni ritrovate e tutto spento: tutto ok. fm1-emu realistico, il pacchetto
   consegnato, tanpura + tabla + tono accesi e SAVE: audio continuo salvo la sfumatura voluta, schermo corretto.
4. **Documenti** — `INSTALL.md` (installazione da Chrome/Edge su Windows, ritorno al V15, cosa fare se va male),
   `docs/MANUAL.md` (manuale d'uso), `docs/CONTROLS.md` aggiornato, `tools/site.sh` (prepara e serve la pagina
   d'installazione, **senza m-bootloader**).

**Budget con tutto acceso** (fm1-emu realistico a 240 MHz; l'FM-1 va a 360)
| Voce | Misura (240 MHz) | Stima a 360 MHz | Budget |
|---|---|---|---|
| Primo core: render di tabla, taal, tono e mixer | **5 %** | ~3,3 % | 35 % (+ almeno 20 % di margine) |
| Secondo core: tanpura | **87 %** (max 89 %) | ~58–59 % | 85 % |
| Immagine app | 331.560 B su 581.564 | restano 250 KB | margine ≥ 150 KB |
| RAM `.data+.bss` | 71.412 B su 98.304 (73 %) | | ≥ 25 % libero: 27 % ✓ |
| Pool | 69.124 B su 344.064 | | ✓ |

**Cosa manca / limiti**
- **La build di release non c'è ancora**: la pagina d'installazione di fm1-base accetta solo un pacchetto di
  release, e la release vuole in `fm1.toml` licenza, autore, repository, descrizione, tag, pagina d'installazione e uno
  screenshot. Sono scelte tue (domanda 1). Il firmware consegnato ora è la build di sviluppo provata in fm1-emu.
- Nessuna misura sul dispositivo vero (niente FM-1 a disposizione): CPU, audio dello speaker, tempi reali della flash.
- La UI (disegno dello schermo) non è nella misura della CPU del primo core: gira nel ciclo principale, fuori dal
  render; in fm1-emu il sistema ha retto senza interruzioni dell'audio.

**Domande per ElectroNick**
1. **Dati per la release** (servono per installare): licenza del progetto (es. MPL-2.0 come fm1-base, GPL-3.0, o
   altro), nome dell'autore da mostrare, e il repository: lo pubblicherai su GitHub (quale indirizzo)? Se non vuoi
   pubblicarlo ora, posso fare una release solo locale se mi dici cosa scrivere al posto del repository.
2. **All'accensione** l'FM-1 parte in silenzio (le sorgenti accese non si salvano). Va bene, o vuoi che ricordi anche
   cosa era acceso?
3. Prova nel browser (`tools/web.sh`, http://localhost:8790/): un tasto da solo suona il tono finché lo tieni; le
   luci dei tasti ti sono utili così? SAVE e UNSAVED sono chiari?
4. Il manuale (`docs/MANUAL.md`) e `INSTALL.md`: manca qualcosa?

---

## Step 7 — Tabla e taal su target — **chiuso** (ElectroNick, 2026-11-08)

### Piano
1. **Fili**: i comandi della UI arrivano al taal dal ciclo principale mentre l'audio gira: l'avvio diventa una
   richiesta presa dal render (come per il tanpura), niente scritture concorrenti sulla posizione.
2. **UI dei tabla** (dalla proposta approvata in `docs/CONTROLS.md`, con il cambio di taal a fine ciclo deciso allo
   step 6): PLAY avvia/ferma (LED), KNOB1 tempo (SEL+KNOB1 a passi di 10), KNOB3 volume tabla, SELECT sceglie il taal
   (il prossimo è mostrato finché non parte), pagina EDIT: irregolarità dei tabla. Schermata principale ridisegnata:
   Sa; blocco del taal con nome, tempo, numero della matra grande, il ciclo diviso in vibhag con X (sam) e 0 (khali)
   in colori distinti e la matra corrente accesa; tanpura e tono su una riga ciascuno.
3. **Prove**: simulatore host di fm1-base (scenario `tools/test/fw_basic.txt` esteso ai tabla, schermate), poi il
   `.fwsc` vero in fm1-emu (B): audio dei tabla nel WAV, schermate, costo CPU in modalità realistica con tabla e
   tanpura insieme.
4. **Deliverable**: firmware con i tabla (il tanpura e il tono restano) provato nell'emulatore, istruzioni per provarlo.
   Nessuna installazione sul dispositivo.

### Verifica di completamento
- `make test` e lo scenario del simulatore passano; in fm1-emu i tabla si sentono nel WAV, lo schermo mostra matra e
  vibhag, il costo del primo core resta nel budget.

### Report step 7 (2026-11-08) — **STOP: in attesa della prova di ElectroNick**

**Fatto**
1. **Fili**: l'avvio del taal è una richiesta presa dal render; la UI non tocca la posizione del ciclo.
2. **UI** (`ui/ui.c`, `docs/CONTROLS.md`): PLAY tabla (LED), SELECT taal (il prossimo resta mostrato con ">" fino
   alla fine del ciclo), KNOB1 tempo (SEL+KNOB1 ×10), KNOB3 volume tabla, EDIT → TABLA IRREG. Schermata principale
   nuova: Sa e Sa del tanpura in una riga; blocco del taal con nome, tempo, matra grande (rossa sul sam, blu nel
   khali, con la scritta), il ciclo a celle per vibhag con X rosso e 0 blu; tanpura e tono una riga ciascuno; CPU e
   volume tabla in fondo. La striscia del taal si ridisegna a ogni matra.
3. **Prove**:
   - `make test` passa (host: hash, costo, tempi del taal).
   - Simulatore di fm1-base (`tools/fw.sh --host`, `tools/test/fw_basic.txt` esteso): PLAY, tempo 155, volume, cambio
     a Ektaal che parte alla fine del ciclo, irregolarità, arresto con silenzio finale: tutti ok.
   - **fm1-emu (B), il `.fwsc` vero**: i tabla si sentono; colpi misurati nel WAV ogni 0,500 s (Teentaal a 120:
     atteso 0,5 s); con tanpura e tabla insieme in modalità realistica nessuna interruzione dell'audio.
   - Il pacchetto consegnato (`renders/step-7/teentaal-step7.fwsc`) è stato rifatto girare in fm1-emu così com'è.

**Misure** (fm1-emu realistico, che gira a 240 MHz; l'FM-1 a 360)
| Voce | A 240 MHz (misura) | A 360 MHz (stima) | Budget |
|---|---|---|---|
| Primo core: tabla + taal + tono + mixer (render) | **4 %** | ~2,7 % | 30 % + 5 % |
| Secondo core: tanpura | 87 % (max 89 %) | ~58 % | 85 % |
| Immagine app | 329.592 B su 581.564 (restano 252 KB) | | margine ≥150 KB |
| RAM `.data+.bss` | 71.332 B su 98.304 | | |

**Limiti**
- La misura vera della CPU sul dispositivo manca ancora (ElectroNick non ha l'FM-1): il primo core ha comunque un margine
  enorme. La lettura dei campioni dalla flash (cache) è compresa nella misura dell'emulatore solo se ne modella i tempi.
- Il firmware contiene anche tanpura e tono (già consegnati allo step 3): ho preferito non toglierli per fare un
  firmware "solo tabla"; dimmi se ti serve davvero separato.
- Nessun salvataggio delle impostazioni: arriva allo step 8.

**Da provare (ElectroNick)**, nell'emulatore del browser (`tools/web.sh`, poi http://localhost:8790/):
1. PLAY: partono i tabla dal sam? La matra sullo schermo segue il suono? Si leggono bene sam e khali?
2. KNOB1 / SEL+KNOB1: il tempo cambia senza salti?
3. SELECT mentre suonano: il nuovo taal parte alla fine del ciclo, e lo schermo lo annuncia in modo chiaro?
4. KNOB3: il volume dei tabla, rispetto al tanpura, va bene di default (100)?
5. La schermata è leggibile così, o vuoi spostare/ingrandire qualcosa?

### Risposte di ElectroNick (2026-11-08)
1. I tabla partono dal sam, la matra segue il suono, sam e khali si leggono bene. 2. Il tempo cambia senza salti.
3. Il cambio di taal a fine ciclo è chiaro sullo schermo. 4. Il volume dei tabla di default va bene.
5. La schermata va bene così per ora (da rivedere eventualmente allo step 8).

**Step 7 completo dal mio lato: attendo che ElectroNick lo dichiari chiuso per passare allo step 8.**

---

## Step 6 — Motore dei taal (solo host) — **chiuso** (ElectroNick, 2026-11-08)

### Piano
1. **Formato** `data/taal/*.json` (quello di CLAUDE.md §7, esteso con: `S` = pausa, `"tempo"` consigliato, `"source"`),
   documentato in `data/taal/FORMAT.md`.
2. **Script** `tools/taal_data/build_taal.py`: valida (somma dei vibhag = matra, un segno per vibhag, theka lunga
   quanto le matra, ogni bol presente in `data/tabla/bols.json` → altrimenti errore chiaro) e genera
   `taal/taal_tables.h`. Nessun parser JSON sul dispositivo.
3. **I 10 taal** con le fonti citate nel file; le varianti dubbie segnalate a ElectroNick.
4. **Modulo `taal/`**: posizione nel ciclo in virgola fissa (matra + frazione a 32 bit), eventi al campione esatto
   verso `tabla_trigger`, tempo in matra al minuto (20–600), cambio di tempo senza salti (la posizione resta continua),
   cambio di taal alla matra successiva ripartendo dal sam, accento sul sam, leggera umanizzazione (tempi e dinamica).
   Espone matra corrente, vibhag, segno (X, 0, 2…) per la UI dello step 7.
5. **Prove** (regressione: hash, costo, regolarità dei tempi misurata sugli eventi; cambi di tempo) e **WAV** di ogni
   taal per alcuni cicli a tempo medio, più uno lento e uno veloce, e un cambio di tempo.

### Verifica di completamento
- `make test` passa; WAV in `renders/step-6/` con README; costo nel budget (taal + reftone + mixer ≤ 5 %).

### Report step 6 (2026-11-08) — **STOP: in attesa dell'ascolto di ElectroNick**

**Fatto**
1. **Formato e dati** — `data/taal/FORMAT.md`; 10 file in `data/taal/` con la fonte citata in ognuno (D. Courtney,
   chandrakantha.com; Wikipedia per Jhoomra e Dhamar; NIOS per Chautaal; tablatheka.com). Aggiungere un taal = scrivere
   un file e rigenerare.
2. **Script** `tools/taal_data/build_taal.py`: valida (vibhag che sommano alle matra, segni, lunghezza della theka,
   bol esistenti: altrimenti errore con file, matra e bol disponibili) e genera `taal/taal_tables.h`.
3. **Modulo `taal/`**: posizione in interi esatti (nessuna deriva), eventi al campione verso `tabla_trigger`, tempo
   20–600 matra/min senza salti, cambio di taal alla matra successiva dal sam, accenti, irregolarità. Espone matra
   corrente, segno del vibhag (X, 0, 2…), parti della matra: quello che servirà al display (step 7).
4. **Prove** — ogni evento entro 1 campione dall'istante esatto per tutti i 10 taal a 20, 137 e 600 mpm; cambio di
   tempo a metà matra: il colpo successivo cade dove deve (124609 contro 124608,5); quattro scenari nuovi
   (Teentaal 160, cambi di taal e tempo, Ektaal a 600 a Sa F#4, Teentaal con tanpura). `make test` passa.

**Misure**
| Voce | Misura | Budget |
|---|---|---|
| CPU taal + tabla + mixer (stima, primo core) | **≈3,4 %** (Teentaal 160), 3,2 % (Ektaal a 600) | 30 % + 5 % |
| Flash | +2,1 KB (immagine 340.820 B) | |
| RAM | +48 B | |

**Domande per ElectroNick**
1. **Ascolto** (`renders/step-6/`): i taal suonano giusti? Il passo è regolare, gli accenti (sam più forte) ti piacciono?
2. **Theka con varianti** (ho scelto io; dimmi se la tua scuola le suona diversamente):
   - Keherwa: Dha Ge Na Ti | Na Ka Dhi Na (varianti: "Na Ke Dhi Na", "Dha Ge Na Tin").
   - Dadra: Dha Dhi Na | Dha Ti Na (variante: "Na Ti Na").
   - Ektaal: … Dhin Na in fondo (variante "Dhi Na": qui suonano uguali); Kat = Ke.
   - Rupak: il sam cade sul khali (segni 0, 1, 2).
   - Jhoomra: Dhin S-Dha Ti-Ra-Ki-Ta | Dhin Dhin Dha-Ge Ti-Ra-Ki-Ta | Tin S-Ta Ti-Ra-Ki-Ta | … (Wikipedia).
   - Deepchandi: con le pause (S) alla 3ª, 7ª, 10ª e 14ª matra.
   - Dhamar e Chautaal sono taal da pakhawaj: ho tradotto i bol sul tabla (Ka = Ke, Ga = Ge, Di = Dhin, Ga-Di = Ge + Dhin…).
     Vanno bene così?
3. **Tempo**: 20–600 matra al minuto ti basta? A 40 la theka è suonata nuda, senza riempitivi: va bene per esercitarti?
4. **Cambio di taal mentre suona**: alla matra successiva, ripartendo dal sam del nuovo taal. Oppure preferisci che
   aspetti la fine del ciclo?
5. **Irregolarità**: 30 di default (`3_changes/human_0_then_100.wav` mette a confronto 0 e 100). Va bene?

### Risposte di ElectroNick (2026-11-08)
1. I taal suonano bene. 2. Theka e mappature dei bol: ok. 3. Tempo 20–600, vilambit senza riempitivi: ok.
4. **Cambio di taal: aspettare la fine del ciclo** → fatto (`taal/taal.c`): il nuovo taal parte dal sam successivo;
   regressione aggiornata (hash di `taal_switch_tempo`), `3_changes/taal_changes.wav` rigenerato. 5. Irregolarità 30: ok.

**Step 6 completo dal mio lato: attendo che ElectroNick lo dichiari chiuso per passare allo step 7.**

---

## Step 5 — Tabla, libreria completa di colpi (solo host) — **chiuso** (ElectroNick, 2026-11-08)

### Piano
1. **Dati dei campioni** (`tools/tabla_data/build_samples.py` → `tabla/tabla_samples.h`, generato): dalle registrazioni
   CC0 di mmiron: inizio esatto, coda tagliata (−60 dB o ~1 s con dissolvenza), livello normalizzato per colpo,
   frequenza di memorizzazione, **compressione** (ADPCM IMA 4 bit, confrontata con altre) e **misura della qualità**
   dopo la compressione (rapporto segnale/errore, spettro, ascolto A/B). I campioni stanno nell'immagine dell'app come
   dati costanti (posto: 103 KB usati su 581).
2. **Tabella bol → colpi nei dati** (`data/tabla/bols.json` → `tabla/tabla_bols.h`, generato e validato: un colpo
   sconosciuto è un errore chiaro), con i bol che servono ai 10 taal; le corrispondenze dubbie segnalate a ElectroNick.
3. **Modulo `tabla/`** (stesso codice per host e target, interfaccia comune + un ingresso per gli eventi del taal):
   voci per tamburo (il colpo nuovo spegne il precedente in 8 ms, il bayan continua sotto il dayan), prese a
   rotazione, dinamica (volume e un poco più scuro se piano), dayan accordato sul Sa per ricampionamento (finestra
   d'ottava 190–380 Hz: La → La3), bayan alla sua altezza. Niente allocazioni, niente divisioni per campione.
4. **Prove**: regressione (hash, costo), stress (tutti i bol, tutti i Sa, colpi rapidissimi), costo stimato.
5. **Deliverable**: WAV di ogni colpo e di ogni bol a tre dinamiche e più accordature; A/B originale/compresso.

### Verifica di completamento
- `make test` con gli scenari del tabla; WAV in `renders/step-5/` con README; costo CPU, flash, RAM nel budget.

### Report step 5 (2026-11-08) — **STOP: in attesa dell'ascolto di ElectroNick**

**Fatto**
1. **Dati** — `data/tabla/strokes.json` (12 colpi, 23 prese del pacchetto CC0 di mmiron) e `data/tabla/bols.json`
   (28 bol), convertiti e validati da `tools/tabla_data/build_samples.py` in `tabla/tabla_samples.h`,
   `tabla_bols.h`, `tabla_strokes.h` (generati). Un colpo sconosciuto, due colpi sullo stesso tamburo o un nome
   ripetuto fanno fallire lo script con un errore chiaro.
2. **Memorizzazione** — ADPCM 4 bit; **dayan a 44 kHz, bayan a 22 kHz**: **220 KB** (dayan 150, bayan 70). Tabella del
   confronto fra formati e motivi in `DECISIONS.md`. Errore della compressione, presa per presa: 22–48 dB sotto il
   segnale (dayan), 26–45 dB (bayan); i peggiori sono dhec (22), na_sharp (25), re (26).
3. **Modulo `tabla/`** — 6 voci, il colpo nuovo spegne il precedente sullo stesso tamburo in 8 ms, prese a rotazione,
   dinamica (volume e timbro), ±5 % casuale, dayan accordato sul Sa per ricampionamento (Hermite 4 punti), bayan alla
   sua altezza. Eventi al campione esatto con `tabla_trigger` (per lo step 6). Niente allocazioni né divisioni per
   campione.
4. **Prove** — decoder C identico bit per bit al Python (`tabla_demo -selftest`, in `make test`); uscita del modulo
   uguale a un'interpolazione Hermite indipendente in Python (93,5 dB: solo l'arrotondamento a intero); altezza del
   Tun misurata 220,1 / 196,2 / 261,9 / 370,3 Hz per Sa A3 / G3 / C4 / F#3 (attesi 220,0 / 196,0 / 261,6 / 370,0: lo
   0,1 % è la stima dei 315,2 Hz delle registrazioni). Tre scenari nuovi in regressione (tutti i bol, drut a Sa F#4
   con un colpo ogni 46 ms, stop e riaccordatura): `make test` passa.

**Misure**
| Voce | Misura | Budget |
|---|---|---|
| CPU tabla + mixer (stima, primo core) | **≈2,7–2,9 %** (184–198 istruzioni host/campione, caso drut) | 30 % + 5 % |
| Flash: campioni | 225.596 B | ~160 KB stimati allo step 4 (**superato**: vedi sotto) |
| Flash: immagine app | **338.700 B** (era 108.912) su 581.564 | margine ≥150 KB: restano 243 KB |
| RAM `.data+.bss` | 71.316 B su 98.304 (+0,6 KB) | |

La stima CPU non conta la lettura dei campioni dalla flash sul dispositivo (cache): sono pochi byte al campione, ma
va misurata allo step 7. Il firmware compila con il tabla dentro (solo come prova di dimensione: **nessun `.fwsc` da
installare** in questo step).

**Cosa non va ancora / limiti**
- 220 KB invece di ~160: il dayan a 44 kHz costa il doppio. Alternative pronte se lo spazio servirà (in `DECISIONS.md`).
- I **livelli fra i colpi** li ho messi io a orecchio (Te/Re/Ti/Ne −6 dB, Ke −5, Tas −3…).
- Il dayan su Sa sotto Sol3 (es. Fa#3) salta in cima alla finestra (370 Hz): è una scelta di finestra, vedi domanda 4.
- Le prese del pacchetto sono di un solo tablista e un solo tabla: per Tin ci sono solo una presa, per Re/Ti/Ne una.

**Domande per ElectroNick**
1. **Ascolto dei colpi** (`1_strokes/`, `2_bols/`): qualche colpo suona male, troppo forte o troppo piano rispetto
   agli altri? Qualche presa da togliere (es. una delle 5 del Ge)?
2. **Compressione** (`4_AB_compression/`): senti differenza fra A e B? Se sì, su quali prese?
3. **Bol dubbi** (scelte mie, da confermare): Ta = Na; Dhi/Di = Dhin (Ge + Tin); Ki/Kat/Kit = Ke (bayan chiuso);
   Tit = Te; "Dhet" = il dhec del pacchetto, senza Ge; "Tas" e "Meend" sono nomi di comodo per due colpi del pacchetto
   (tas chiuso; Ge con glissando). Il Ge nel Dha/Dhin è a −1,4 dB rispetto al Ge da solo.
4. **Finestra del dayan**: oggi 190–380 Hz (Sa G3 → 196, Sa F#3 → 370). Ti va bene, o preferisci che sotto un certo Sa
   il dayan resti sotto (es. finestra 175–350)?
5. **Dinamica**: il pianissimo (40) è abbastanza piano e scuro? E il forte (127)?
6. **Spazio**: va bene 220 KB per i campioni, o preferisci risparmiare (meno prese, oppure solo l'attacco del dayan a
   44 kHz)?

### Risposte di ElectroNick (2026-11-08)
1. Colpi e livelli: vanno bene. 2. Nessuna differenza udibile fra originale e compresso. 3. Bol dubbi: ok come sono.
4. Finestra del dayan 190–380 Hz: ok. 5. Dinamica: ok. 6. Spazio: lascia a me la scelta → **restano 220 KB** (dayan
44 kHz, bayan 22 kHz): il margine dello slot (243 KB) supera i 150 richiesti; le alternative restano in
`DECISIONS.md` per lo step 7–8 se la UI ne avesse bisogno.

**Step 5 completo dal mio lato: attendo che ElectroNick lo dichiari chiuso per passare allo step 6.**

---

## Step 4 — Tabla, valutazione dell'approccio — **chiuso** (ElectroNick, 2026-11-08): colpi registrati

### Piano
1. **Fonti**: acustica del tabla (Raman; Rossing & Sykes; descrizioni dei colpi) per rapporti dei modi, decadimenti,
   effetto della posizione del colpo e del dito che smorza, glissando del Ge sul bayan. Le fonti vanno citate.
2. **Prototipi su host** (`tools/tabla_proto/`, Python: è una valutazione, il codice per il firmware arriva allo step 5)
   dei colpi **Na, Tin, Ge, Ke**, in sintesi modale: eccitazione (impulso + breve rumore del contatto, durata e
   brillantezza per colpo) in un banco di modi smorzati; dayan quasi armonico (effetto dello syahi), accordato sul Sa;
   bayan grave con glissando di pitch sul Ge; Ke chiuso e smorzato.
3. **Due livelli di dettaglio** per confrontare costo e suono: semplice (pochi modi) e ricco (più modi, rumore
   modellato). Una variante ibrida (transiente campionato + corpo modale) richiederebbe registrazioni di tabla con
   licenza adatta: la propongo solo se la sintesi non convince.
4. **Stima dei costi**: istruzioni per modo e campione, polifonia necessaria al tempo più veloce, flash e RAM.

### Verifica di completamento
- WAV di confronto in `renders/step-4/`: ogni colpo da solo, a più dinamiche, e brevi frasi (es. Dha Dhin Dhin Dha)
  con il Sa del tanpura; tabella dei costi.
- STOP: la scelta dell'approccio la fa ElectroNick.

### Report step 4 (2026-11-08) — **STOP: la scelta dell'approccio è di ElectroNick**
- **Fatto**: `tools/tabla_proto/tabla_proto.py`; 20 WAV e spettrogrammi in `renders/step-4/` (README con fonti e
  misure): Na, Tin, Ge, Ge con glissando, Ke, Dha, Dhin, una frase con Ke, Teentaal a 120 da solo e con il tanpura;
  ognuno in due livelli di dettaglio (simple, rich) e tre dinamiche.
- **Verifiche**: Na ha la 3ª armonica più forte e la fondamentale −19/−21 dB; Tin la 2ª; Ke −20 dB in 70 ms; il Ge
  con glissando sale da 108 a 140 Hz. Corretto un difetto del primo tentativo (gli zeri spettrali del contatto a coseno
  rialzato cadevano su singole armoniche: Tin h5 a −65 dB).
- **Costo stimato sul firmware** (un modo = risonatore a due poli, ~8 istruzioni per campione; 2 voci per tamburo:
  il colpo nuovo e la coda del precedente; rumore ~12 istruzioni mentre dura; glissando: coefficienti aggiornati a
  ogni sotto-blocco di 64):

| Variante | Modi al massimo | Istruzioni/campione | Core 0 (1,0–1,3 cicli/istr.) | Flash | RAM |
|---|---|---|---|---|---|
| simple | 2×6 + 2×3 = 18 | ~190 | **2,3–3,0 %** | < 10 KB | < 2 KB |
| rich | 2×14 + 2×8 = 44 | ~420 | **5,1–6,7 %** | < 15 KB | < 4 KB |
| rich, 4 voci per tamburo | 88 | ~800 | 10–13 % | < 15 KB | < 6 KB |
| ibrido (transiente campionato ADPCM + corpo modale) | come rich | +~10 per voce | ~6–8 % | +~20 KB di campioni | |

  Tutte nel budget del 30 %: la scelta è di suono, non di costo. L'ibrido richiede registrazioni di tabla con una
  licenza adatta (oggi non ne ho): lo propongo solo se la sintesi non convince.

**Domande per ElectroNick**
1. **Ascolto**: Na, Tin, Ge, Ke (01–05) suonano come tabla? Quale livello preferisci, simple o rich?
2. **Approccio**: la sintesi modale ti convince, o vuoi provare l'ibrido con transienti campionati?
3. **Accordatura del dayan**: con il tuo Sa (La) l'ho messo a La4 (440 Hz), il bayan a La2. Va bene, o preferisci un
   dayan più grave (La3, un dayan grande e raro)?
4. **Ge**: con o senza glissando di default? Quanto (ho messo +4 semitoni)?
5. **Tin**: l'ho fatto con la 2ª armonica dominante (ipotesi). Ti suona giusto?

### Ascolto di ElectroNick (2026-11-08) e nuova direzione
- "Questi suoni non mi convincono per niente, sembrano usciti da un videogioco." ElectroNick non ha un tabla né un
  tablista; chiede campioni liberi e lascia a me l'approccio, senza il vincolo di CLAUDE.md §7 sui campioni
  (DECISIONS.md, 2026-11-08). **Approccio scelto: colpi registrati**, compressi e intonati sul Sa.
- **Fonti verificate**: pacchetto Freesound "tabla bols" di mmiron, **CC0** (26 colpi, 44,1 kHz / 16 bit mono:
  na, na_sharp, na-open, tun ×3, te ×4, tas ×3, re, ke ×3, ghe ×8, dhec; manca il Tin); dataset Four-Way Tabla
  (IIT Bombay, **CC BY 4.0**), scaricato e verificato (md5) in `docs/references/tabla_fourway/`: 237 registrazioni di
  10 tabla, istanti dei colpi in 4 categorie (smorzato, risonante acuto, risonante grave, entrambi), senza il nome del
  bol. Scartato il pacchetto di msarkar ("Sampling+").
- **In attesa**: Freesound richiede un accesso (gratuito) per scaricare gli originali: ElectroNick scarica il pacchetto e
  lo salva in `docs/references/tabla_mmiron/` (da Windows: `\\wsl.localhost\Ubuntu-26.04\home\dox\FM-1\TeenTaal-FM1\docs\references\tabla_mmiron`).
- **Fatto (2026-11-08)**: pacchetto ricevuto e verificato (26 file, tutti CC0 nel file di licenza del pacchetto);
  `tools/tabla_proto/tabla_samples.py`; 33 WAV in `renders/step-4/samples/` (README lì): ogni colpo con tutte le prese
  e tre dinamiche, i due sostituti del Tin, Dha, Dhin, una frase, Teentaal a 120 da solo e col tanpura, con il dayan a
  La4 e a La3. Accordatura verificata: Tun a 440,5 / 220,3 Hz (+2 cents; le prese differiscono tra loro di ±1,5).
- **Costi stimati sul firmware**: CPU trascurabile (decodifica ADPCM e ricampionamento, ~25 istruzioni per campione e
  voce; 4 voci ≈ 100: ~1,5 % del core 0). **Flash**: tutte le 23 prese usate, tagliate a −60 dB: 28,7 s → **309 KB**
  in ADPCM 4 bit a 22 kHz; tagliate a 1 s con dissolvenza → 159 KB; a 0,7 s → 119 KB. L'area dati disponibile è
  292 KB + 16 + 92 KB: il budget di 200 KB della §6 va rivisto se si tengono tutte le prese lunghe.

**Domande per ElectroNick**
1. **Ascolto**: questi suonano come un tabla vero? (Partirei da `16_teentaal_120_TinStandinA_dayanA4_with_tanpura`.)
2. **Dayan La4 o La3?** (440 Hz più piccolo e brillante; 220 Hz più grande e scuro: entrambi a 6 semitoni dall'originale.)
3. **Tin**: A (na-open) o B (tun) è più vicino a ciò che ti aspetti in Dhin? Se nessuno, estraggo Tin veri dal dataset
   Four-Way Tabla (IIT Bombay, CC BY 4.0).
4. **Code lunghe**: i Ge lunghi (fino a 3,6 s) costano flash; tagliarli a ~1 s ti va bene?

### Risposte di ElectroNick (2026-11-08)
1. Suonano come un tabla vero: **sì**. 2. Dayan **La3**. 3. Tin: **A (na-open)**. 4. Code a ~1 s: **ok**.
→ **Approccio scelto: colpi registrati** (DECISIONS.md; budget del tabla aggiornato in CLAUDE.md §6).
**In attesa della chiusura dello step 4.**

---

## Step 3 — Tanpura su target — **chiuso** (ElectroNick, 2026-11-08)
**Punto aperto**: la misura reale della CPU sul dispositivo (ElectroNick non ha un FM-1 ora): alla prima installazione, al
più tardi allo step 8.

### Piano
1. **Secondo core** (`fm1.toml` `cpu2 = true`, `cpu2_fallback = true`): il tanpura del blocco *successivo* è un job del
   core 1 mentre il core 0 suona il blocco corrente (un blocco di latenza, 5,8 ms, irrilevante per un bordone): il
   core 0 non aspetta. Le riaccordature preparate dal ciclo principale si applicano sul core 0 tra un job e l'altro
   (core 1 fermo): i due core non toccano mai gli stessi dati insieme. Se il secondo core manca (fallback), il
   tanpura gira sul core 0 e lo schermo lo dice.
2. **Misura del costo reale**: il job si cronometra da solo con `plat_ticks24` (24 MHz, leggibile da entrambi i
   core): percentuale media e massima del blocco sul core 1, `plat_cpu_pct()` sul core 0, profondità dello stack del
   core 1; tutto sullo schermo.
3. **Registro del tanpura** (il punto aperto dallo step 2a): il Sa resta quello del suonatore; il tanpura può stare
   un'ottava sotto ("grande", default). Default: Sa A3 → tanpura A2, tono madhya A3, tar A4 (il Sa del flauto in La).
   Se l'ottava sotto esce dall'estensione (F#2), il tanpura resta all'altezza del Sa.
4. **UI minima del tanpura**, dalla proposta approvata (`docs/CONTROLS.md`): SEQ avvio/arresto tanpura, ARP tono,
   SCL + tasto = Sa, PRESETS = Sa fine (cents), ALGORITHM = jawari, KNOB2 volume tanpura, KNOB4 volume tono,
   OCT−/+ ottava del tono; EDIT: pagina con prima corda, registro, La, ciclo, irregolarità (SELECT sceglie la riga,
   PRESETS cambia il valore, HOME torna). Niente salvataggio (step 8), niente tabla.
5. Test: simulatore host con scenario, regressione, build target; **prova in fm1-emu (ElectroNick)**; poi, se ElectroNick
   vuole, installazione sul dispositivo per la misura vera (prima: V15 a portata e backup).

### Verifica di completamento
- Simulatore: scenario del firmware che usa i controlli nuovi; regressione e stress ok.
- `.fwsc` provato da ElectroNick in fm1-emu (suono, controlli, indicatore CPU).
- Costo reale misurato sul dispositivo (se ElectroNick installa) e confrontato con la stima 54–79 %.

### Stato (2026-11-06) — **in attesa della prova di ElectroNick in fm1-emu**
- Fatto: `tanpura_take` (unico punto che cambia lo stato delle corde dall'esterno del render) e registro del tanpura
  (`TANPURA_P_REGISTER`, default "un'ottava sotto"); engine diviso per due core (`engine_tanpura_take`,
  `engine_tanpura_render`, `engine_render_with`); `app.c` con la pipeline sul secondo core, il ripiego su un core e la
  misura del job (`plat_ticks24`); `ui/ui.c` nuova (pagina principale e pagina EDIT); `fm1.toml` con `cpu2 = true`,
  `cpu2_fallback = true`.
- Verifiche: autotest, stress, regressione (3 hash del tanpura riscritti: il tanpura non parte più con una
  riaccordatura grande a t = 0; qualità invariata: centroide 75 Hz, inviluppo 1,05 dB, spettro 2,74 dB), simulatore
  (`tools/test/fw_basic.txt`: 25 controlli, 962 job sul secondo core simulato). Firmware: 108 KB, RAM 70,7 KB di 96.
- Da provare: `renders/step-3/teentaal-step3-test.fwsc` (sha256 `beefe51a…ad91fa0`) in fm1-emu.

### Prove (2026-11-06/07)
- **fm1-emu nel browser** (ElectroNick): due core → muto (256 blocchi/s invece di 172), un core (`diag_B`) → suona.
  Riga di diagnostica sullo schermo: il secondo core parte e completa un job per blocco.
- **Emulatori locali in WSL** (approvati da ElectroNick, DECISIONS.md): A = `tools/web.sh` (WebAssembly, localhost:8790),
  B = `tools/emu.sh` (fm1-emu senza finestra, il `.fwsc` vero).
- **B, un core**: tanpura acceso a 2,5 s → audio presente; core 0 nell'interrupt audio il 41,8 % del tempo
  (~5100 istruzioni per campione con il tanpura).
- **B, due core**: core 0 nell'interrupt solo il 5,1 %; 167 blocchi/s (normali); **l'uscita è identica bit per bit a
  quella a un core, ritardata di esattamente un blocco** (la pipeline come progettata). Il silenzio nel browser è un
  limite dell'emulatore nel browser.
- **B, due core, modalità strict** (cicli misurati, a 240 MHz fissi nell'emulatore): 744 render, 743 job tutti sul
  core 1; job del tanpura 121646 tick (ultimo) e 124643 (massimo) su 139264 per blocco = 87–90 % a 240 MHz →
  **≈ 58 % (medio) / 60 % (massimo) a 360 MHz**, dentro la stima (54–70 %) e il budget (85 %). Prudenza: i miss della
  cache della flash costano tempo fisso, quindi a 360 MHz qualche punto in più. Misura vera: sul dispositivo.
- **Difetto da correggere** (screenshot di ElectroNick nell'emulatore A, 2026-11-07): tornando dalla pagina EDIT alla
  principale restano residui della pagina EDIT negli spazi tra le fasce dello schermo (le fasce non coprono tutto):
  pulire lo schermo intero al cambio di pagina. **Corretto** (2026-11-07): schermo pulito al cambio di pagina; scenario del simulatore
  con una schermata dopo il ritorno (`screen_main_after_settings.png`).

### Report step 3 (2026-11-07)
- **Deliverable**: `renders/step-3/teentaal-step3.fwsc` (sha256 `54895f3c…85cd7f35`, 108,9 KB, RAM 70,7 KB di 96).
  Provato in fm1-emu sul pacchetto vero (B: due core, tanpura acceso a 2,5 s, audio presente, livelli identici alla
  prova precedente); controlli e suono provati da ElectroNick nell'emulatore browser locale (A: "come i WAV").
  Test: autotest, stress, regressione, simulatore (26 controlli). I pacchetti di prova e diagnostica sono stati tolti.
- **Costo**: stima in modalità strict ≈ 58–60 % del secondo core a 360 MHz (budget 85 %); primo core ~5 % per l'audio.
- **Non fatto**: la misura reale sul dispositivo — ElectroNick non ha un FM-1 a disposizione per ora. Il firmware la mostra
  sullo schermo (`TANPURA x% MAX y%`) e la riga gialla di diagnostica resta fino ad allora. Da fare alla prima
  installazione (prima: V15 a portata, backup, passaggio per V15 tra firmware diversi).
- **Domanda per ElectroNick**: chiudere lo step 3 con la misura sul dispositivo rimandata (annotata come punto aperto per
  lo step 8, o per quando avrai un FM-1), e passare allo step 4 (tabla, valutazione dell'approccio)?

---

## Step 2b — Tanpura, versione per il target — **chiuso** (ElectroNick, 2026-11-06)

### Piano
1. `tanpura/`: il modello in **float32**, stesso schema del riferimento (modi esatti, contatto in forma chiusa,
   stabilità), con il numero di modi per corda come parametro di configurazione. Vincoli §6: niente allocazione
   dinamica, niente libm (solo `fastmath.h` di fm1-base), niente divisioni o trascendenti per campione:
   - forza al ponte senza divisione: dalla (48) segue F_b = (s_b + u)/θ in tutti e quattro i casi, con 1/θ costante;
   - radice quadrata con `fm_sqrtf`; pizzico da tabella; coefficienti dei modi calcolati con formule stabili in
     float (1−cos e 1−R senza cancellazione).
   Parametri del modulo (§7): Sa e accordatura fine per corda, swara della prima corda, jawari (posizione del filo),
   velocità del ciclo, irregolarità umana, volume per corda, acceso/spento.
2. **Corpo in IIR**: biquad adattati alle risposte misurate del ponte e del capotasto (script Python che genera i
   coefficienti in un header C).
3. **Misure per ogni variante** (numero di modi per corda, eventuali altre riduzioni): costo (istruzioni host per
   campione; istruzioni pi32v2 dal disassemblato del ciclo interno) e differenza dal riferimento
   `REF_sa_A2_large_2x` (spettro di lungo periodo a terzi d'ottava, centroide nel tempo, spettrogrammi affiancati,
   WAV A/B alla stessa accordatura). Tabella costo/qualità.
4. **Robustezza in float**: tutta l'estensione di Sa (F#2–G4), tutte le posizioni del filo, esecuzioni lunghe:
   nessuna instabilità, overflow, click; energia che non cresce.
5. Iterazione all'ascolto con ElectroNick.

### Verifica di completamento
- Test di regressione del tanpura (hash, costo, robustezza) nel `run_tests.sh`.
- WAV ≥ 30 s per Pa, Ma, Ni; Sa diversi; jawari leggero e marcato; confronti A/B; tabella costo/qualità.
- Costo stimato entro il 35 % (o proposta motivata di usare il secondo core, se serve).

### Report step 2b (2026-11-06) — **STOP: in attesa dell'ascolto e di una decisione di ElectroNick**

**Fatto**: `tanpura/tstring.[ch]` (la corda), `tanpura/tanpura.[ch]` (4 corde, ciclo, irregolarità, corpo,
interpolatore, parametri §7), `tanpura/body_coefs.h` e `upsample_coefs.h` (generati da `tools/reference/body_iir.py`
e `upsample_fir.py`). Strumenti: `tools/test/tanpura_var.c`, `tstring_dump.c`, `tanpura_stress.c`,
`tools/reference/compare2b.py`, `rate_test.py`, `level_grid.py`, `deliver2b.py`. `make test`: autotest del
riferimento, stress, regressione (5 scenari del tanpura in più): tutto ok. Il firmware compila (103 KB, RAM 64 KB).

**Riduzioni, una alla volta** (Sa A2; "spettro" = scarto RMS a terzi d'ottava dal riferimento d'oro fino a ~7 kHz)

| Passo | Modi | Aggiornamenti/campione | Costo stimato FM-1 | Qualità |
|---|---|---|---|---|
| float, 44,1 kHz, tutti i modi | 638 | 638 | ~300 % | 2,7 dB (tutte le bande) |
| troncamento a 8 kHz | 323 | 323 | ~155 % | ≈ uguale |
| metà frequenza, 8 kHz | 323 | 162 | ~77 % | uguale sotto 10 kHz |
| troncamento per corda 6/8/8/3 kHz | 252 | 126 | ~67 % | uguale (2,0–2,4 dB) |
| ciclo interno 39 → 31 istruzioni | 252 | 126 | **54–70 %** | identico bit per bit |

**Tabella costo/qualità delle varianti finali** (Sa A2; costo = 31,6 istruzioni per modo e passo + contatto, corpo,
interpolatore, a 1,0–1,3 cicli per istruzione: **da misurare sul dispositivo**)

| Variante | Aggiornamenti/campione | Costo stimato | Spettro (≤7 kHz) | Errore del centroide | Errore dell'inviluppo |
|---|---|---|---|---|---|
| **Q** qualità 6/8/8/3 kHz | 126 (142 con Sa F#2) | **54–70 %** (61–79 % a F#2) | 2,65 dB | 74 Hz | 1,1 dB |
| M intermedio 4/5/5/2 kHz | 84 | 37–48 % | 4,58 dB | 190 Hz | 2,7 dB |
| E economico 3/4/4/1,5 kHz | 66 | **30–39 %** | 5,21 dB | 183 Hz | 2,2 dB |

Q è vicino al riferimento (spettrogrammi affiancati); E ha un fruscio tra 4 e 10 kHz (con pochi modi il contatto col
ponte diventa impulsivo).

**Robustezza** (`tanpura_stress`): Sa da F#2 a G4 × jawari 0/50/100 × prima corda Pa/Ma/Ni (40 s ciascuno),
riaccordature ogni 0,4 s mentre suona, 10 minuti di fila, una corda per 60 s: nessun valore non finito, nessuna
saturazione, energia mai crescente (scende a ~10⁻²⁶), passo massimo tra campioni 0,2 del fondo scala.

**Non va ancora / limiti**
- **Budget**: Q supera il 35 % di un core; E ci sta. I cicli per istruzione dell'FM-1 per questo codice non sono
  noti: la misura vera (`plat_cpu_pct`) richiede il dispositivo (step 3).
- Sopra ~10 kHz il tanpura del firmware non ha contenuto (il riferimento ne ha −43 dB): un po' meno "aria".
- Q è un po' più scuro del riferimento tra 4 e 6 kHz (−4…−6 dB).

**Domande per ElectroNick**
1. **Ascolto**: `AB_reference_then_Q_every_8s.wav` (riferimento e firmware alternati ogni 8 s): senti la differenza?
   E tra Q, M ed E (`01`, `02`, `03`)?
2. **Decisione: secondo core.** Q non entra nel 35 % di un core. Propongo di **far girare il tanpura sul secondo core**
   (oggi inutilizzato; fm1-base lo supporta): il primo core resta libero per tabla, taal, tono e interfaccia. Il costo
   reale si misura allo step 3. In alternativa: E (o M) su un solo core, con il suono più ruvido che senti nei file.
3. Gli altri file (Ma, Ni, Sa diversi, jawari leggero/marcato) vanno bene?

### Decisione di ElectroNick (2026-11-06)
- **Secondo core con Q.** Registrata in DECISIONS.md e CLAUDE.md §6 (budget del tanpura: 85 % del core 1). Il test di
  regressione ora verifica la stima contro questo budget (peggior caso Sa F#2: 61–79 %). L'uso effettivo del secondo
  core si implementa allo step 3.
- Ancora aperti: l'ascolto (domande 1 e 3) e la chiusura dello step.

### Ascolto A/B di ElectroNick (2026-11-06) e correzione
- "Q è piuttosto buono, ma sento bene la differenza: il riferimento è meno scuro e ha alte frequenze molto più pulite."
- **Diagnosi** (`tools/reference/diagnose2b.py`, un fattore alla volta, livelli per terzo d'ottava rispetto al
  riferimento): la causa principale è la **metà frequenza** (−5 dB a 5–6 kHz e +17 dB di sporco vicino a 10 kHz anche
  con tutti i modi); il troncamento dei modi scurisce un po' 5–8 kHz; il corpo IIR non c'entra (±1 dB). Le Sa a
  frequenza piena e le altre corde a metà non risolvono (lo sporco viene anche dalle corde a metà). Tutto a frequenza
  piena con tutti i modi combacia, ma costa ~160 % di un core: fuori portata anche col secondo core.
- **Correzione**: un filtro a campana a 5,5 kHz (+6 dB, Q 1,1) alla metà frequenza, ~5 istruzioni per campione:
  tutte le bande fino a 8 kHz entro ~1,5 dB dal riferimento (prima fino a −5,9 dB). Non toglie la ruvidità residua
  delle alte (che viene dalla metà frequenza). Ora è il default; test aggiornati (cambio voluto del suono).
- File: `AB_1_reference.wav`, `AB_2_Q_as_before.wav`, `AB_3_Q_brighter.wav` (stesso volume), e l'alternanza con pause.

**Domanda per ElectroNick**: AB_3 (corretto) è meglio di AB_2? È abbastanza vicino al riferimento da chiudere lo step 2b,
o vuoi che continui a lavorare sulla pulizia delle alte?

### Risposta di ElectroNick (2026-11-06)
- Non sente differenza tra AB_2 e AB_3 → **correzione spenta per default**, Q resta come al primo ascolto (AB_2).
  Test aggiornati, file rigenerati (01–10 = default). Pulizia delle alte: **proposta rimandata** (DECISIONS.md).
- Domanda sul Sa per flauti diversi: risposta data (vedi sotto, "Punto aperto" dello step 2a sul registro).
- **In attesa della conferma esplicita di chiusura dello step 2b.**

---

## Step 2a — Tanpura, modello di riferimento — **chiuso** (ElectroNick, 2026-11-06)

### Materiale
- Paper: `docs/references/vanwalstijn-dafx16-tanpura.pdf` (letto per intero).
- Dalla pagina degli autori (copia su web.archive.org, 2017-02-13), in `docs/references/dafx16a/`:
  risposte all'impulso **misurate** del corpo al ponte e al capotasto (`hb.wav`, `hn.wav`, 2048 campioni),
  esempi sonori della corda C3 (`ex1` normale x_c = 5 mm, `ex2` senza rigidità, `ex3` senza smorzamento,
  `ex4` senza ponte, `ex5a`/`ex5c` filo a 4 e 8 mm, `ex6` senza filo), segnali `fd fn pd pn`, derivazioni A–C.
  Il drone a 4 corde degli autori è solo su SoundCloud: non scaricato.

### Piano
1. `tools/reference/tanpura_ref.c`: il modello del paper **completo, in double**, separato da `dsp/` e `tanpura/`:
   modi fino a Nyquist (eq. 16–20), coefficienti esatti (33), aggiornamento vettoriale (40–42), forze di contatto
   ponte/filo in forma chiusa (43–48, Fig. 4), pizzico (14–15), forza al capotasto (22), forze motrici (13, 56),
   energia numerica (49) per il controllo di stabilità. Uscita: segnali grezzi (F_d, F_n, y_b) a qualunque fs.
2. `tools/reference/analyze.py` (numpy/scipy/matplotlib, venv `~/.venvs/teentaal`): radiazione con le risposte
   all'impulso misurate (come nel paper; l'IIR è compito dello step 2b), sovracampionamento 2× → decimazione,
   WAV, spettrogrammi, centroide spettrale, confronti con gli esempi degli autori.
3. Verifiche (riprodurre il paper): f1 = 130,81 Hz e 133 modi sotto 20 kHz (C3, Tabella 1); compressione al ponte
   < 3·10⁻⁸ m (§4.1); forme d'onda di y_b come Fig. 7 e di F_d/F_n come Fig. 8; EI = 0 → niente precursore;
   energia mai crescente senza eccitazione; 44,1 kHz contro sovracampionato (Fig. 9); drone G2-C3-C3-C2 con
   pizzichi a 0; 1,2; 1,8; 2,4 s (Fig. 11); confronto con ex1/ex2/ex5a/ex5c/ex6 degli autori.
4. Deliverable in `renders/step-2a/`: Do3 singola (filo a 4, 5, 6, 8 mm; senza rigidità; senza filo), pattern a
   4 corde (quello del paper e uno con Sa A3 per il bansuri di ElectroNick), versioni 2×, spettrogrammi, report.

### Verifica di completamento
- Le verifiche del punto 3 sono riportate con numeri e figure, con gli scostamenti spiegati.
- STOP: ElectroNick ascolta e confronta.

### Report step 2a (2026-11-06) — **STOP: in attesa dell'ascolto di ElectroNick**

**Fatto**: `tools/reference/tanpura_ref.c` (modello completo in double, con autotest `-selftest`),
`tools/reference/analyze.py` (radiazione, WAV, figure, confronti), `renders/step-2a/` (11 WAV, 10 figure,
`results.json`, README). Comandi:
```
gcc -std=c99 -O2 -o build-host/tanpura_ref tools/reference/tanpura_ref.c -lm && build-host/tanpura_ref -selftest
~/.venvs/teentaal/bin/python tools/reference/analyze.py
```

**Verifiche**
| Verifica | Risultato |
|---|---|
| Stabilità: energia senza perdite, con contatto col ponte (8862 passi) | costante a 2·10⁻¹² (eq. 50) |
| Energia con perdite | mai crescente |
| y_b dalla soluzione del contatto vs stato modale | 10⁻¹⁸ m |
| g (eq. 20) vs integrale numerico | 10⁻⁹ |
| Do3, Tabella 1: f1, tensione, EI | 130,811 Hz; 33,08 N (paper 33,1); 6,03·10⁻⁵ |
| Modi sotto 20 kHz (paper: 133) | **133** |
| Compressione massima al ponte (paper: < 3·10⁻⁸ m) | 2,1·10⁻⁸ m |
| Fig. 7 (y_b): arco iniziale, poi pacchetto ad alta frequenza che rallenta | sì, ampiezze 0–20 µm come nel paper |
| Fig. 8: il suono radiato cresce nei primi ~500 ms | sì (polarità di F_d opposta: convenzione, non udibile) |
| Fig. 9: a 44,1 kHz il segnale del ponte è troppo forte sopra 15 kHz | +10,7 dB vs 8×; con 2×: +1,7 dB (il paper: 2× basta) |
| Fig. 11: formanti discendenti, jvari continuo tra le corde | sì |
| Esempi degli autori (spettro di lungo periodo, scarto RMS) | normale 1,2 dB; filo 4 mm 1,2; 8 mm 1,0; senza rigidità 0,9; senza smorzamento 0,8 |
| Tempo di discesa del jvari (centroide al 60 %) | normale 1,38 s (autori 1,40); filo 4 mm 1,26 s (1,30) |

**Scostamenti dal paper** (dettagli in DECISIONS.md)
- "Senza filo" degli autori non riprodotto (ricetta non documentata; non ci riguarda).
- Segnale del capotasto a 44,1 kHz attenuato sopra 15 kHz (effetto della media a n+½, inudibile).
- Parametri delle corde G2, C2 e del pattern in A3: non dati dal paper, scelti da me (DECISIONS.md).
- Il drone degli autori è solo su SoundCloud: confronto diretto non fatto.

**Utile per lo step 2b**: a 44,1 kHz le corde del pattern in A3 hanno 95–147 modi ciascuna (≈455 in tutto);
il budget del tanpura (~2860 cicli/campione) ne permette molti meno: la riduzione sarà il lavoro principale.

**Domande per ElectroNick**
1. **Ascolto**: `03_drone_sa_A3_Pa.wav` (il tuo Sa) e `02_drone_paper_G2_C3_C3_C2.wav`. Ti sembra un tanpura?
   Cosa manca o cosa disturba? (Nota: sinistra = ponte, destra = capotasto; in cuffia il timbro dei due lati è
   diverso, è voluto come nel paper.)
2. **Filo** (jvari): ascolta `01_c3_xc4`, `xc5`, `xc6`, `xc8`. Quale ti piace? È il parametro "jawari" della UI.
3. **Ciclo e corde**: ho messo un ciclo di 4 s e un tanpura femminile (corde di 0,85 m) per il Sa A3. Vuoi un
   ciclo diverso? Vuoi che il pattern in A3 usi corde più lunghe (suono più "maschile", più grave e ricco)?
4. **Sovracampionamento**: senti differenze tra `03_drone_sa_A3_Pa.wav` e la versione `_2x_oversampled`? Se no,
   allo step 2b possiamo puntare direttamente alla versione a 44,1 kHz.

### Primo ascolto di ElectroNick (2026-11-06)
1. "Sembra decisamente un tanpura, ma il suono evolve come se qualcuno girasse il cutoff di un Minimoog, e il timbro
   ricorda un'onda a dente di sega del Minimoog. Il decadimento forse è un po' troppo veloce."
2. Filo: **6 mm**. 3. Suono **più profondo e più ricco**. 4. Il sovracampionato **sembra più ricco** → il riferimento
   per lo step 2b è la versione 2×.

### Analisi e secondo giro (`renders/step-2a/round2/`, README lì)
- Decadimento: il suono radiato scende di 20 dB in ~1 s qualunque sia lo smorzamento: lo determina il jvari stesso
  (il ponte trasferisce energia verso parziali alte che si smorzano presto). La forza del pizzico non conta: con
  la legge di contatto del paper (lineare, ponte a quota 0) il modello è invariante di scala. Allungano il suono:
  pizzico a dito + σ₀ 0,3 + r_c 0,6 → −20 dB in 1,7 s, −30 dB in 2,7 s (prima 0,95 e 1,6 s).
- "Minimoog": il pizzico del paper eccita solo il primo modo; la corda parte da un seno e diventa un dente di sega
  con un formante discendente. Varianti: pizzico a dito, irregolarità umana, Sa leggermente scordati.
- Più profondo: tanpura grande con Sa A2 (variante E).
- Codice: `tanpura_ref` accetta l'ampiezza per singolo pizzico (`-p I:T:A`); il pizzico di default resta identico
  bit per bit; autotest ok. Script: `tools/reference/round2.py`.

### Domande per ElectroNick (secondo giro)
1. Ascolta A → B → C → D: quali modifiche migliorano, quali no? Lo "sweep" è ancora troppo da synth?
2. E (Sa A2, tanpura grande) contro D (Sa A3): quale preferisci come suono di base per il tuo flauto in La?
3. Se lo sweep resta il problema principale, il passo successivo uscirebbe dal modello del paper (contatto
   distribuito sul ponte, le due polarizzazioni della corda: estensioni proposte dagli autori stessi), con un
   costo maggiore anche per il firmware. Vuoi che ci provi, o il carattere attuale è accettabile?

### Secondo ascolto di ElectroNick (2026-11-06)
- A come prima; B meglio (note più lunghe); C decisamente meglio ma forse "troppo forte troppo a lungo"; D piuttosto
  buono; **E molto buono**. Preferenza leggera per E (Sa A2), vanno bene entrambi. **Il carattere attuale è accettabile.**

### Riferimento finale (`renders/step-2a/final/`, README lì)
- Impostazioni: tanpura grande Sa A2 (corde 1,1 m), filo 6 mm, pizzico a dito, σ₀ 0,4 e r_c 0,8 (−20 dB a ~3,3 s,
  tra B e C), irregolarità umana. **Riferimento d'oro per lo step 2b: `REF_sa_A2_large_2x.wav`.**
- Per lo step 2b: a 44,1 kHz il tanpura grande ha ~520 modi in tutto (≈135 per corda), contro un budget di
  ~2860 cicli/campione: la riduzione dei modi sarà decisiva.

### Punto aperto (non urgente: riguarda gli step 3 e 8)
Con il tanpura su A2 e il flauto su A4, il tono di riferimento (oggi ottave −1…+1 attorno al Sa del tanpura)
non arriva al Sa del flauto. Proposta: il Sa resta quello del suonatore (A3/A4) e il tanpura ha un'impostazione
"registro" (normale / grande = un'ottava sotto); oppure si allarga l'ottava del tono a −1…+2. Da decidere allo step 3.

### Domanda per ElectroNick
- **Posso chiudere lo step 2a** con questo riferimento e passare allo step 2b (riduzione per il firmware)?

---

## Step 1 — Scheletro — **chiuso** (ElectroNick, 2026-11-06)

### Risposte di ElectroNick alla chiusura, e cosa è cambiato
1. Timbro: seno puro. — nessun cambiamento.
2. **Temperamento equabile** — `dsp/tuning.c` ora usa 100 cents a semitono; test e hash aggiornati;
   `renders/step-1/05_swaras_equal_temperament_sa_Csharp3.wav` rigenerato (esatto a 0,001 cents).
3. Varianti di re e ni: non più rilevanti con il temperamento equabile.
4–5. **Bansuri in La e in Sol** — Sa di default **A3 (220 Hz)**; estensione del Sa medio F#2–G4 confermata per i
   bansuri. Nuovi WAV 08 (Sa A3 → tar A4 = 440 Hz) e 09 (Sa G3 → tar G4 = 392 Hz). Convenzione assunta, da
   confermare: il Sa del bansuri in La è A4 e tanpura e tono stanno un'ottava sotto (DECISIONS.md).
6. La 415–466 Hz: ok. 7–11. Controlli: risposte in `docs/CONTROLS.md` (PLAY/SEQ/ARP sì; tono solo a tasto premuto;
   cambio di taal subito; salvataggio con SAVE; niente tap tempo).

Firmware: quello provato in fm1-emu (`renders/step-1/teentaal-step1.fwsc`, `a6a91137…`) è precedente a 2 e 4.
La build attuale (`build/teentaal.fwsc`, `fa287da6…`, test e simulatore ok) **non è consegnata**: non è stata
provata nell'emulatore. Il prossimo firmware da provare sarà quello dello step 3.

### Piano originale dello step 1

### Piano
1. **Base**: copia di fm1-base `317cb86` (bsp `5b0879b`) in `platform/fm1-base/` (esportata con `git archive`, nessuna
   operazione git nel progetto). La radice del progetto è la "APP_DIR" di fm1-base: `fm1.toml`, `app.c`, `app.h`,
   `words.tsv`. `app.c` è solo colla tra piattaforma, mixer, moduli e UI.
2. **Moduli** (§6) con l'interfaccia comune `*_init / *_set_param / *_render(int32_t *out, 64)`:
   `tanpura/`, `tabla/` vuoti (rendono silenzio, nessun parametro); `taal/` vuoto (solo l'header degli eventi, nessun
   suono); `reftone/` completo; `mixer/` (somma, volumi con rampa, saturazione Q23, copia stereo, MASTER);
   `dsp/` (tabella del seno, accordatura: riferimento La, Sa in cents, swara, ottava → frequenza).
3. **Tono di riferimento**: seno da tabella con interpolazione, fase a 32 bit; parametri: swara, ottava, volume, on/off;
   accordatura condivisa (La di riferimento, Sa in cents, cents fini). Nessun click: rampa di volume a ogni blocco,
   dissolvenza in entrata e in uscita, fase continua al cambio di nota.
4. **Tool host `tools/render`** (gcc, stesso DSP): scrive WAV a 44117,647 Hz... *nota*: l'header WAV vuole un intero →
   scritto a 44118 Hz (scarto di 0,008 %, 0,1 cents), documentato.
5. **Test di regressione `tools/test/run_tests.sh`**: scenari fissi → hash FNV-1a 64 dei campioni (`golden.txt`),
   istruzioni host per campione (`cpu_baseline.txt`, tolleranza +25 %) con stima del costo sul target rispetto al
   budget; più verifiche numeriche (frequenza misurata del tono, assenza di salti tra campioni, livello).
6. **Firmware**: UI provvisoria minima solo per provare il tono (non è la proposta di UI); build host (simulatore con
   scenario) e target; prova nell'emulatore online di shcherbakov7 (fatta da ElectroNick).
7. **Proposta di mappatura dei controlli**: solo documento, `docs/CONTROLS.md`.

### Verifica di completamento
- `tools/test/run_tests.sh` passa (hash, costo, controlli numerici); scenario del simulatore passa.
- WAV in `renders/step-1/`: Sa a diverse accordature (cents), swara diversi, ottave, cambio di nota e volume senza click.
- `.fwsc` provato da ElectroNick nell'emulatore online.
- `docs/CONTROLS.md` scritto.

### Report step 1 (2026-11-06) — **in attesa della prova nell'emulatore e dell'ascolto di ElectroNick**

Nota: il PC si è spento a metà lavoro. Al riavvio tutti i sorgenti erano integri; solo il binario
`build-host/regress` era vuoto (0 byte) ed è stato ricompilato.

**Fatto**
- Struttura §6: `dsp/` (costanti, accordatura, seno, rampe), `reftone/`, `tanpura/`, `tabla/`, `taal/` (vuoti,
  interfaccia comune), `mixer/` (mixer + `engine`, l'unico percorso audio), `ui/` (schermata di prova), `data/`
  (vuota), `tools/` (`render`, test), `platform/fm1-base/` (copia fissata).
- Tool host: `make` → `build-host/render OUT.wav SECONDI [T:nome=valore ...]` (eventi in `tools/common/scen.h`).
- Test: `tools/test/run_tests.sh` → **regress ok (0 failed)**, stabile su più esecuzioni. 9 scenari: hash,
  costo, frequenza (errore ≤ 0,0003 cents), armoniche (≤ −135 dB), click, silenzio, saturazione.
- Firmware: `tools/fw.sh` → `build/teentaal.fwsc` (copia in `renders/step-1/teentaal-step1.fwsc`, sha256
  `ee052a66…a3b97`). Tutti i controlli di fm1-base ok. Simulatore: `tools/fw.sh --host` → scenario
  `tools/test/fw_basic.txt` ok (PLAY, Sa ±semitono/cent, swara, ottava, volume, La, suono presente e assente).
- WAV: `renders/step-1/` (7 file, elenco e misure nel README). Verifica indipendente con `tools/test/wavcheck.py`:
  passi di cents e intervalli giusti esatti a 0,001 cents.
- Proposta dei controlli: `docs/CONTROLS.md`.
- CLAUDE.md §4: ingressi corretti (7 encoder, 14 pulsanti, MASTER; non 2 encoder e 2 ruote).

**Misure**
| Voce | Valore | Budget |
|---|---|---|
| CPU, tutto il percorso audio (tono + mixer + moduli vuoti) | ~71 istruzioni host/campione → **~1,05 % di un core** (stima) | 5 % (taal, reftone, mixer) |
| CPU a riposo (tutto spento) | ~56 istr./campione → ~0,8 % | |
| Flash: app | 94.652 B (piattaforma ~79 KB + nostro ~16 KB) | slot 581.564 B |
| RAM `.data+.bss` | 29.848 B | 96 KB |

**Emulatore (2026-11-06)**: ElectroNick ha approvato la modifica B e ha provato il firmware in fm1-emu: **suono e
controlli funzionano**. `renders/step-1/teentaal-step1.fwsc` = build del progetto, sha256 `a6a91137…839f5`.

**Non ancora fatto / limiti**
- **Emulatore scelto da ElectroNick (2026-11-06): fm1-emu di joakimeriksson**,
  https://joakimeriksson.github.io/fm1-emu/?fw=local&mhz=240 (non quello di shcherbakov7). Con fm1-base attuale
  resta muto (step 0). Opzioni: (A) fissare fm1-base a `3c4a57e`; (B) modifica locale di una riga in
  `bsp/boards/fm1/fm1_audio.h`: il controllo del PLL audio lascia passare anche il PLL mai impostato (entrambe le
  parole a 0), stato che solo un emulatore senza bootloader produce; sul dispositivo nessun cambiamento.
  **Scelta B, approvata da ElectroNick e applicata** (DECISIONS.md).
- La schermata del firmware è provvisoria; nessun salvataggio delle impostazioni (step 8).

**Rischi dell'emulatore solo online** (domanda di ElectroNick)
1. *Costo CPU*: nessun emulatore online misura i cicli reali. Mitigazione: stima su host con margine ampio
   (oggi 1 % contro 5 %) e, prima dello step 3 (tanpura, il modulo pesante), una misura sul dispositivo.
2. *Differenze dal dispositivo*: un emulatore può mancare pezzi dell'hardware (come il PLL audio) o essere più
   permissivo. Superare l'emulatore non garantisce il dispositivo; è una prova necessaria, non sufficiente.
3. *Le parti rischiose per il brick non sono emulate*: aggiornamento e scrittura in flash vengono da fm1-base, usata
   da altri firmware sui dispositivi; noi non le tocchiamo.
4. *Prova manuale*: ogni prova la fai tu, quindi è più lenta e meno ripetibile. Lo compensano i test automatici
   su host e il simulatore di fm1-base, che girano a ogni build.
5. *Privacy*: i due emulatori dichiarano che il firmware resta nel browser.
Nessuno di questi rischi è grave per gli step 1–2 (quasi tutto su host).

**Domande per ElectroNick**
1. **Ascolto**: i WAV vanno bene come tono di riferimento? Il seno puro su uno speaker piccolo si sente poco nel
   registro grave (Sa ~140 Hz): vuoi provare una variante con qualche armonica leggera, o resta seno puro?
2. **Intonazione degli swara**: giusta (5 limiti, come nei WAV) o temperamento equabile? Per re e ni: 16/15 e 9/5
   (come ora) o 256/243 e 16/9?
3. **Sa di default**: ho messo C#3 (138,6 Hz) provvisoriamente. Qual è il tuo Sa abituale? Estensione prevista per
   il Sa: da F#2 a G4 (92–392 Hz). Va bene?
4. **La di riferimento**: 415–466 Hz a passi di 0,1 Hz. Va bene?
5. **Controlli**: le cinque domande in fondo a `docs/CONTROLS.md`.
6. ~~Emulatore~~: fatto, suono e controlli ok.

---

## Step 0 — Ricognizione — **chiuso** (approvato da ElectroNick il 2026-11-06)
Risposte finali: nessuna segnalazione pubblica (issue) ai progetti esterni; emulatore online preferito.

### Esito finale nell'emulatore (2026-11-06, fm1-emu di joakimeriksson, probe su fm1-base `3c4a57e`)
- Avvio, schermo, K1/SEL: OK. Tono a 440 Hz udibile.
- `RENDERS/S` = **172** (= 44117,6 / 256): percorso audio OK, blocco 256 confermato.
- `FPU MAIN` = `FPU AUDIO` = **5B28687C** = valore host → **FPU verificata**, bit per bit, anche nell'interrupt audio.
- `CPU %` = 2 con 8 oscillatori Q15. È il modello di temporizzazione dell'emulatore (clock emulato di default a 240 MHz),
  non una misura del dispositivo; ordine di grandezza coerente con la stima (8 × 0,2–0,4 % più l'overhead della piattaforma).
- **Causa del silenzio con fm1-base attuale, confermata**: fm1-emu non modella il PLL audio (0x119A0/0x119A4 leggono 0,
  perché li imposta solo il bootloader), e il controllo aggiunto in felucca-bsp il 2026-11-05 rifiuta l'avvio dell'audio
  in silenzio. fm1-emulator di simonjohansson precarica invece i valori stock (`src/hw/pi32v2/fm1-system.c:366`).
  Sull'FM-1 reale il controllo passa.

### Risposte di ElectroNick (2026-11-06)
1. Emulatore: lo prova ElectroNick nell'emulatore online.
2. float32: OK. 3. Interfaccia int32 Q23: OK. 4. Blocco di piattaforma 256.
5. Secondo core: lasciato a me → in riserva, si parte con un core (DECISIONS.md).
6. Nessuna operazione git per ora.

### Prova del probe nell'emulatore (da fare: ElectroNick) — versione 2
**Prima prova (2026-11-06)**: avvio OK, K1 e SEL funzionano, ma `CPU %` resta a 0. Causa: fm1-base misura la CPU
cronometrando il blocco audio con TIMER4 (24 MHz), e l'emulatore browser non fa avanzare quel timer insieme alle
istruzioni eseguite. Non è un errore del firmware, ma la misura non è disponibile nell'emulatore. Il probe ora
mostra due prove che non dipendono dal timer:
- `RENDERS/S` ≈ **172** (44117/256): il percorso audio gira davvero
- `FPU MAIN` e `FPU AUDIO` = **5B28687C** (valore calcolato su PC con lo stesso codice): la FPU esegue correttamente
  i calcoli float, sia nel programma principale sia nell'interrupt audio

**Seconda prova (2026-11-06, emulatore https://joakimeriksson.github.io/fm1-emu/?fw=local&mhz=60)**: le righe FPU
non comparivano (errore mio: la tela di disegno ha al massimo 144 righe, ne avevo chieste 190) e `RENDERS/S` = 0,
quindi il codice audio non girava. Il percorso audio di fm1-base non ha condizioni che lo saltino; ipotesi: il clock
emulato a 60 MHz o l'audio del browser non avviato. Corretti anche due errori del probe: l'uscita float si
arrotondava a zero, e gli oscillatori Q15 leggermente scordati battevano e si cancellavano a vicenda. Ora entrambe
le modalità producono un tono udibile a ~−18 dBFS (440 Hz Q15, ~220 Hz float), verificato su host; la schermata è
in due strisce, con `RENDERS` (contatore grezzo).

Versione attuale: `tools/step0/cpuprobe/build/cpuprobe.fwsc`, sha256 `297852bc…a2821`.

**Terza prova (2026-11-06, senza mhz=60)**: `FPU MAIN` = **5B28687C**, identico all'host → **FPU verificata**
(nel contesto principale). `RENDERS` = 0, `FPU AUDIO` = 0, nessun suono; altri firmware nello stesso emulatore
suonano. Diagnosi: felucca-bsp dal 2026-11-05 (`e7a22e3`, `4d39207`) controlla che il PLL audio (0x119A0/0x119A4)
abbia i valori lasciati dal bootloader stock e altrimenti **rifiuta l'avvio dell'audio in silenzio**, mentre
`main_fm1.c` di fm1-base ignora l'esito. Ipotesi: l'emulatore carica l'app senza bootloader e il PLL non ha quei
valori. I firmware che suonano sono stati compilati prima di quel controllo.
Verifica proposta: `tools/step0/cpuprobe-old.fwsc` (sha256 `98b60971…9ebae`) è lo stesso probe compilato su
fm1-base `3c4a57e` (bsp `41a6e86`, prima del controllo). Se questo suona e l'altro no, l'ipotesi è confermata.
Conseguenze da discutere: il problema riguarda l'emulatore, non l'FM-1 reale (i valori stock sono stati letti da
dispositivi veri), ma noi dobbiamo provare tutto nell'emulatore → serve una soluzione (vedi domande dopo la prova). La misura reale della CPU
resta da fare sul dispositivo, in un momento successivo e solo se ElectroNick lo vuole.

Istruzioni della prima versione (ancora valide per avvio, K1 e SEL):
- File: `tools/step0/cpuprobe/build/cpuprobe.fwsc` (identità FM-1_7700)
- Emulatore: https://shcherbakov7.github.io/m-wave-fm1-browser-emulator/ → pulsante «Свой файл» (il tuo file)
- Cosa controllare:
  1. avvio: splash, poi la schermata con `Q15 TABLE+LERP`, `OSC 8`, `CPU %`, `MHZ`, `BLOCK 256`
  2. K1 cambia il numero di oscillatori (0–128); SEL alterna `Q15 TABLE+LERP` / `FLOAT RESONATOR`
  3. annota `CPU %` con OSC = 0, 32, 64, 128 per entrambi i modi (nell'emulatore il valore riflette le istruzioni
     eseguite, non i cicli reali, ma è utile come confronto)
  4. la modalità FLOAT funziona senza blocchi o crash → conferma che le istruzioni FPU vengono eseguite
  5. (opzionale) la riga «% реального» sotto lo schermo indica la velocità dell'emulatore
- **Non installarlo sull'FM-1**: serve solo a chiudere lo step 0. Se vuoi una misura reale della CPU sul dispositivo,
  ne parliamo prima (backup della flash, V15 a portata).

### Piano (scritto all'inizio dello step)
1. Leggere awesome-fm-1 e individuare fm1-base, felucca-bsp, mvave-fm1, Felucca, FM-1-RE.
2. Clonare fm1-base, verificare licenza e stato.
3. Installare toolchain JieLi e SDK AC79 nella versione indicata dalla base.
4. Compilare host e target.
5. Far girare l'emulatore.
6. Misurare: core, FPU, RAM/flash liberi, frequenza e blocco reali, costo CPU di un oscillatore di prova.
7. Aggiornare §4 e §6 di CLAUDE.md.

Criteri: build host e target riuscite, emulatore avviato, tabella misure con il metodo di ciascun valore,
licenza verificata, nessuna funzione musicale.

---

## Report step 0 (2026-11-06)

### 1. Base: fm1-base — adatta, si consiglia di adottarla
| Voce | Esito |
|---|---|
| Repository | https://github.com/charlesvestal/fm1-base, clonato in `refs/fm1-base` (commit del 2026-11-06, 175 commit) |
| Licenza | **MPL-2.0** file per file. Il nostro codice può avere qualunque licenza; le modifiche ai file di fm1-base vanno pubblicate MPL-2.0. Nessun problema. |
| Stato | **Beta**, molto attivo (ultimo commit oggi). L'interfaccia `include/plat.h` e `fm1.toml` possono cambiare prima della 1.0 → **va fissata a un commit** (submodule). Usata da CTL-1, Radio, LOOM-8, LUOGU, TRIO, DelRio e altri. |
| BSP | felucca-bsp (MPL-2.0) come submodule `bsp/`, commit `5b0879b` |
| Flash nuova (UC25HQ80) | **Supportata**: `device/fm1_flash_ok.h` accetta sia Puya P25Q80 (0x856014) sia UC25HQ80 (0xB36014), con test. Era l'avvertimento principale di awesome-fm-1. |
| Aggiornamento | App-only: il pacchetto contiene app + loader OTA; bootloader e SPL non vengono toccati. Il pacchetto risponde ancora all'update (si può sempre tornare a V15). |

### 2. Toolchain e SDK — installati e verificati
| Voce | Valore |
|---|---|
| Toolchain | JieLi `jieli-linux-toolchains-20260730.1`, clang 4.0.1 pi32v2, in `~/.jieli/toolchain` (da `tools/get_toolchain.sh`), nativo su WSL, niente Docker |
| SDK | `fw-AC79_AIoT_SDK` tag `AC79NN_SDK_V1.2.1_2023-12-13` in `~/fw-AC79_AIoT_SDK`; SHA-256 di `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` **identici** a quelli attesi da `tools/build.py` |
| Python | serve `fontTools` solo per alcuni font (la build del template funziona anche senza) |
| Emscripten | non installato: serve solo per l'emulatore browser di fm1-base (`--web`), non indispensabile |

Comandi (da `refs/fm1-base`):
```
export JIELI_TOOLCHAIN=~/.jieli/toolchain AC79_SDK=~/fw-AC79_AIoT_SDK
python3 tools/build.py APP_DIR --host     # simulatore host
python3 tools/build.py APP_DIR            # APP_DIR/build/NAME.fwsc
```

### 3. Build eseguite
| Build | Esito |
|---|---|
| template, host | OK; scenario `template/tests/basic.txt` superato (13 s simulati, render 0,3% del tempo reale) |
| template, target con BLE | OK, app 225 KB, `.fwsc` 615 KB |
| template, target `--no-ble` | OK, app 87,7 KB |
| probe CPU (`tools/step0/cpuprobe`), host | OK, scenario superato |
| probe CPU, target | OK, app 79 KB, `cpuprobe.fwsc` identità FM-1_7700 (ricompilato con blocco 256: sha256 `ff774ee9…2030c`). **Non provato nell'emulatore → non va installato.** |

Le build target eseguono controlli automatici: nessuna routine soft-double, nessun accesso diretto ai registri fuori da felucca-bsp, limiti di RAM/flash.

### 4. Misure hardware
Legenda metodo: **[M]** misurato da me; **[S]** letto dal sorgente della base, a sua volta misurato su FM-1 dagli autori; **[C]** calcolato.

| Voce | CLAUDE.md diceva | Valore verificato | Metodo |
|---|---|---|---|
| CPU | 240 MHz | **360 MHz** (bootloader M-VAVE); 320 MHz sotto m-bootloader 1.2. La base riporta il clock a 360 MHz all'avvio in ogni caso | [S] `bsp/chip/fm1_clock.h`, misurato su FM-1 il 2026-10-23 |
| Core | da verificare | **2 core**. Il secondo è utilizzabile tramite fm1-base (`cpu2 = true`, `plat_cpu2_run`/`wait`), da avviare solo in `app_init`, con fallback a un core. Usato da Melodee, X0X, Album | [S] `device/cpu2.c`, `plat.h` |
| FPU | probabilmente assente | **Presente, singola precisione.** clang emette istruzioni FPU native (`r4 = r7 * r6 (f)`, `ftoi`) con `-mcpu=r3 -mfprev1`, senza chiamate soft-float; la build di fm1-base verifica "no soft-double routines (single-precision FPU only)". Il firmware stock usa soft-float per scelta del suo compilatore, non per mancanza di hardware | [M] disassemblato di `tools/step0/osc_probe.c`; [S] flag della base. Esecuzione su silicio: da confermare con emulatore/dispositivo |
| Double | — | **Niente double**: solo float a 32 bit (i double sarebbero emulati in software, lentissimi; la build li rifiuta) | [S] |
| Frequenza | 44118 Hz | **44117,647 Hz** = 24 MHz / 544 (non 44100) | [S] `bsp/boards/fm1/fm1_audio.h` |
| Formato uscita | int16 mono | **stereo interleaved, Q23 in int32** (24 bit), via codec I2S esterno | [S] |
| Blocco | 64 campioni | **Configurabile** (`APP_BLOCK`); default di fm1-base **256** (5,8 ms). Il probe gira con 64 | [S], [M] build |
| Flash: slot app | ~580 KB | **581.564 B** (0x8DFBC) | [S] `tools/fm1pkg_make.py` |
| Flash: piattaforma | — | ~79 KB (probe, senza BLE, con audio USB e screen reader) → **~490 KB liberi per la nostra app** | [M] build |
| Flash: area dati | "molto limitata" | **292 KB** (0x97000–0xDFFFF, condivisa con lo store delle impostazioni) + 16 KB (XDATA0) + 92 KB (XDATA1) | [S] `plat.h` |
| RAM `.data+.bss` | da misurare | 96 KB totali, 26,6 KB usati dalla piattaforma → **~70 KB liberi** | [M] build |
| RAM pool (buffer grandi) | — | 336 KB totali, 69 KB usati → **~267 KB liberi** | [M] build |
| RAM per codice veloce | — | 32 KB (`.ram_text`), 5 KB usati | [M] build |
| Cicli per campione | — | 360 MHz / 44117,6 Hz = **8160 cicli per campione per core** | [C] |

### 5. Costo CPU dell'oscillatore di prova
Due oscillatori sinusoidali di prova (`tools/step0/osc_probe.c`, gli stessi nel probe firmware):

| Oscillatore | Istruzioni pi32v2 per campione (ciclo interno, dal disassemblato) | Istruzioni host x86 per campione (contatori del kernel) | Stima su target |
|---|---|---|---|
| Q15, tabella 1024 + interpolazione lineare | 16 | 20,6 | ~16–30 cicli ≈ **0,2–0,4 %** di un core |
| float, risonatore a 2 poli | 9 | 12,4 | ~9–20 cicli ≈ **0,1–0,25 %** |
| float, biquad (filtro del corpo) | 18 | 19,4 | ~18–35 cicli ≈ **0,2–0,4 %** |

- Il passaggio da istruzioni a cicli (1–2 cicli/istruzione, cache della flash XIP) è **una stima**. La misura vera serve dal dispositivo: il probe mostra `plat_cpu_pct()` (quota del tempo di blocco usata dal render) variando il numero di oscillatori con K1 e passando Q15/float con SEL.
- **L'emulatore non misura cicli**: conta 8 ns per istruzione per convenzione (`fm1-emulator/docs/architecture.md`). Dà quindi il numero di istruzioni sul target, ma non il costo reale.
- **Metodo di regressione su host funzionante**: `perf_event_open` (contatore di istruzioni) funziona sotto WSL2 → possiamo copiare il controllo di Felucca (istruzioni per campione, tolleranza +25 %, hash FNV-1a dei render).

Conseguenza per il tanpura (ordine di grandezza): il 35 % di un core sono ~2860 cicli per campione. Con 4 corde che suonano insieme e ~12–20 cicli per modo, stanno ~35–60 modi per corda su un core. Il paper usa tutti i modi fino a Nyquist (per una corda a ~130 Hz, oltre 150). Quindi: riduzione dei modi, oppure secondo core. Lo valuteremo allo step 2b.

### 6. Bloccato: l'emulatore
Il passaggio "far girare l'emulatore" **non è stato fatto**. Il sistema di permessi ha negato lo scaricamento e l'esecuzione del binario precompilato di [fm1-emulator](https://github.com/simonjohansson/fm1-emulator) (emulatore QEMU di pi32v2, con modalità `--headless`). Non ho cercato di aggirare il blocco. Opzioni nella sezione domande.

### 7. Differenze rispetto a CLAUDE.md da decidere (vedi domande)
- **Virgola mobile vs fissa.** CLAUDE.md prevede la virgola fissa "salvo che lo step 0 dimostri una FPU utilizzabile". La FPU c'è (verifica statica completa; manca solo la prova di esecuzione).
- **Interfaccia dei moduli.** La piattaforma chiede `app_render(int32_t *lr, n, master)` stereo Q23. L'interfaccia di §6 (`int16_t *out`, somma in `out`) farebbe saturare la somma a 16 bit.
- **Blocco 64 vs 256.** Per uno strumento di pratica la latenza conta poco.

### Domande per ElectroNick
1. **Emulatore.** Come preferisci? (a) Mi autorizzi a scaricare ed eseguire il binario precompilato di fm1-emulator (Linux x86-64, licenza GPL-3.0) in `~/fm1-emu`. (b) Lo compiliamo dai sorgenti con `mise` (scarica comunque toolchain e QEMU da Internet). (c) Lo provi tu nell'[emulatore browser](https://github.com/shcherbakov7/m-wave-fm1-browser-emulator), che esegue i `.fwsc` senza modifiche. Senza emulatore non posso chiudere lo step 0, né consegnare nessun `.fwsc`.
2. **Float o virgola fissa?** Propongo **float32 nel DSP di tanpura e tabla** (con `-ffp-contract=off` su host e target, come fa fm1-base, per avere gli stessi campioni) e **virgola fissa solo dove conviene** (oscillatori a tabella, mixer). Motivo: il modello del paper con contatto risolto in forma chiusa è molto più robusto in float, e la riduzione dello step 2b si concentra sul numero di modi invece che sulla stabilità numerica. Va bene?
3. **Interfaccia dei moduli.** Propongo `mod_render(m, int32_t *out, n)`, che somma in un buffer mono Q23 a 32 bit (spazio per sommare senza saturare). Il mixer satura e copia sui due canali; `n` = blocco interno di 64, chiamato 4 volte per blocco di piattaforma da 256. Va bene, o preferisci tenere `int16_t`?
4. **Blocco.** 256 di piattaforma (default fm1-base, meno overhead) con sotto-blocchi di 64 per i moduli, oppure 64 anche per la piattaforma?
5. **Secondo core.** Lo teniamo come riserva per il tanpura (step 2b/3) o preferisci restare su un core per semplicità?
6. **Repository e licenza.** Posso inizializzare git in questa cartella, con fm1-base come submodule fissato al commit di oggi? Che licenza vuoi per il nostro codice (es. MPL-2.0 come la base, GPL-3.0, privata)?
7. **Nota di sicurezza**, da ricordare prima di ogni installazione: tieni a portata il V15 ufficiale (`FM-1_015.fwsc`, link in awesome-fm-1) e fai il backup della flash prima del primo firmware custom. Quando cambi firmware custom, passa sempre da V15: farlo direttamente ha già mandato in brick alcuni dispositivi.

### Note
- I repository di riferimento sono in `refs/` (fm1-base, felucca-bsp, Felucca, FM-1-RE, mvave-fm1, fm1-emulator): solo consultazione, da escludere dal nostro git. Le cartelle `IndianMusic-fm1` e `sloop-fm1` non sono state usate, come richiesto.
- In awesome-fm-1 esiste **DelRio** (fm1-base, MPL-2.0), che include un drone di tanpura. Non l'ho guardato né usato; lo segnalo solo perché esiste.
