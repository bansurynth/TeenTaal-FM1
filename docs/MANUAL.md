# TeenTaal — user manual

TeenTaal turns the FM-1 into a practice instrument for Indian classical music: a **tanpura**, **tabla** playing ten
taals, and a **reference tone** for intonation. Everything is played from one screen. At power-on everything is
silent; the saved settings come back as you left them.

> Version 1.1, AI-generated, tested only in emulators: see the [Disclaimer](../README.md#disclaimer). Updates may
> follow soon.

## The screen

```
 TEENTAAL                    UNSAVED     <- name; UNSAVED when there are changes not saved yet
 SA A3         TANPURA A2                <- your Sa; the tanpura's Sa
 Teentaal > Ektaal          120 /MIN     <- the taal (and the next one, when you changed it); the tempo
                            TABLA V100   <- the tabla's volume, under the tempo
 9 /16         KHALI                     <- the matra playing now: red on sam, blue in khali
 X       2       0       3               <- the cycle: a cell for each matra, grouped by vibhag
 # . . . . . . . # . . . . . . .
 TANPURA ON    PA V50                    <- tanpura 1: first string and volume (50% by default)
 TANPURA 2 ON  NI V50                    <- tanpura 2: first string and volume (50% by default)
 TONE    OFF   SA V15                    <- the tone's swara, octave, volume (the note's name while a key is held)
 CPU ...
```

Swara names use the Indian notation: a **komal** swara (RE, GA, DHA, NI) is underlined on the screen; the apostrophe
marks the upper octave (SA', MA'); MA TIVRA is the sharp Ma. The extra string, set with EXTRA STRING (off by default),
follows the first one after ` + `.

## Controls

| Control | What it does |
|---|---|
| **SEQ** | tanpura: both on / 2nd muted / 1st muted / both off |
| **PLAY** | tabla: start from the sam / stop (green light while playing) |
| **ARP** | reference tone on / off |
| **a key** | the tone on that key's note (F2 to G4, equal temperament, independent of Sa) **while you hold it** (like an harmonium); OCT− / OCT+ shift it by octaves; SEL does not change it |
| **FX + a key** (any of the 27 keys, F2 to G4) | with both tanpuras off, pluck a string at the key's own note, up to four at once, without changing Sa; its octave is the tone's (OCT− / OCT+), at most one octave down |
| **SEL + OCT− / OCT+** | Sa an octave down / up |
| **PRESETS** | the taal; while the tabla plays, the new taal starts **at the end of the cycle** |
| **SELECT** | tempo, 1 matra a minute per click (**SEL + SELECT**: 10) |
| **ALGORITHM** | Sa to the next semitone up or down per click (the cents are dropped); **SEL + ALGORITHM**: by a cent |
| **KNOB1** | volume of tabla |
| **KNOB2 / KNOB3** | volume of tanpura 1 / tanpura 2 (defaults 40% / 50%) |
| **KNOB4** | volume of tone |
| **ENV** | the jawari menu (below): KNOB1–4 set the four string groups of tanpura 1; ENV again switches to tanpura 2 |
| **OCT− / OCT+** | the tone's octave, from three below to three above Sa (mandra, madhya, tar); with a key held, it shifts that key's note by octaves; it sets the FX pluck's octave too (see FX + a key) |
| **MASTER** | overall volume |
| **EDIT** | the settings page (below); **HOME** goes back |
| **SAVE** | saves the settings (UNSAVED disappears) |

The keys light from your Sa upwards: **Sa and Pa bright**, the other shuddha swaras (Re, Ga, Ma, Dha, Ni) dim, so the
keyboard shows where the swaras are for the Sa you chose.

## Sa

The default Sa is **E3 (about 164.81 Hz)**. Use **ALGORITHM** to choose another tonic, such as G3 (196 Hz) for a bansuri in G. The 27 keys play F2 to G4, one note each. SEL + OCT− / OCT+ moves Sa by an octave; the cents are kept. The tanpura plays at the note shown (default E3). The dayan of the tabla tunes itself to Sa (to the octave between 190 and 380 Hz).

With both tanpuras off, hold FX and press any of the 27 keys (F2 to G4) to pluck a string on the first tanpura at
that key's note, without changing Sa. Up to four notes sound together; a fifth press replaces the oldest. Each note
holds about 5 seconds, then fades out over 0.3 seconds. If either tanpura is on, the FX chord does not pluck and the
keys stay silent; Sa is set only with ALGORITHM (SEL + a key does not set it). The pluck's octave follows OCT− / OCT+, but stays between the key's note and one octave below: OCT− drops it one
octave (no further), and OCT+ does not raise it above the key's note. SEL does not change the pluck.

The default tanpura cycle (5 seconds) plucks its first string, Sa, Sa and the lower kharaj at 0, 1.0, 1.75 and 2.5 seconds,
then pauses. With EXTRA STRING enabled, it plucks after the first string; the two Sa strings and kharaj follow at 1.75,
2.5 and 3.25 seconds. Both tanpuras start off. Each SEQ press moves to the next state: both tanpuras on; the second
muted (the first plays); the first muted (the second plays); both off. A muted tanpura keeps its cycle running, so it
comes back in time. While a tanpura is muted, the main page shows MUTE instead of ON. Tanpura 1 starts with PA as its first string and volume 50%; tanpura 2 starts with NI, phase 50%, THREAD POS at +0.5 mm,
and volume 50%. Tanpura irregularity starts at 50%; the shared filter defaults to 7.0 kHz. The second tanpura has its own first string, phase, first-string fine tuning and optional extra
string; the pluck cycle and the other fine tunings are shared with the first tanpura, except 2ND: DELAY, which lengthens only the second tanpura's cycle.
Each tanpura has its own jawari (the buzz of the string on the bridge), set in the jawari menu. **ENV** opens it on
tanpura 1; **ENV** again switches to tanpura 2. Its four rows are the string groups: **KNOB1** FIRST NOTE, **KNOB2**
EXTRA NOTE (the extra string, when EXTRA STRING is on), **KNOB3** SA HIGH (the two higher Sa strings, moved together)
and **KNOB4** SA LOW. Each value goes from 1 to 6, which is the contact distance on the bridge from 4 to 9 mm; the
defaults are 6 (9 mm) for T1 and 1 (4 mm) for T2, for all groups. **HOME** goes back. The main screen does not show the jawari values.

## Settings (EDIT)

SELECT picks the row, PRESETS changes the value, ALGORITHM sets Sa, HOME goes back. The dots at the bottom show where you are in the list.

| Row | What it sets |
|---|---|
| TEMPERAMENT | the tuning of the swaras: JUST 7L (default), EQUAL (equal temperament) or JUST PYTH (Pythagorean just intonation). JUST 7L uses 1/1, 9/8, 5/4, 4/3, 3/2, 5/3, 15/8 for Sa, Re, Ga, Ma, Pa, Dha and Ni; the five chromatic swaras retain their existing 7-limit ratios, including 7/5 for tivra Ma and 7/4 for komal Ni. Sa itself does not change; the first and extra strings of both tanpuras and the reference tone follow the choice; the keyboard pluck (FX) stays equal |
| PLUCK CYCLE | the length of the plucking cycle, shared by both tanpuras: 2.5–60 s (steps of 0.1 s up to 10 s, then 1 s) |
| FIRST STRING | the tanpura's first string: Pa (default), Ni, Ma or any swara |
| EXTRA STRING | OFF by default; select a swara to add a string after the first string and before the two Sa strings and kharaj |
| 2ND: FIRST STRING, 2ND: EXTRA STRING | the second tanpura's first string (Ni by default) and its independent optional string, OFF by default |
| FINE: 1ST STRING T1 | fine tuning of tanpura 1's first string, ±50 cents |
| FINE: 1ST STRING T2 | fine tuning of tanpura 2's first string, ±50 cents |
| FINE: EXTRA, SA (2ND), SA (3RD), KHARAJ | shared fine tuning of the other four strings, ±50 cents |
| 2ND: PHASE | the phase of the second tanpura (50% by default) |
| 2ND: DELAY | 0, 250 or 500 ms added to the second tanpura's pluck cycle (250 ms by default): the two tanpuras slowly drift out of phase |
| TANPURA IRREG. | how irregular the plucking is, like a real hand (50% by default; applies to both) |
| TANPURA PITCH VAR | per-pluck random pitch variation, default 10% (about ±1 cent); 100% reaches about ±10 cents. It does not change the FINE settings or the reference tone |
| THREAD POS (1ST / 2ND) | independent for each tanpura; defaults are 0 mm for T1 and +0.5 mm for T2, on the first and optional extra swara strings only. The two high Sa strings and kharaj are unchanged |
| TANPURA FILTER | shared low-pass filter, 2.0–8.5 kHz (7.0 kHz by default) |
| TABLA IRREG. | the same for the tabla (timing and strength of the strokes) |
| TONE SWARA | the swara of the tone switched on with ARP |
| A REFERENCE | the reference A, 415–466 Hz (default 440) |
| BLUETOOTH | ON: the radio is up and looks for speakers or headphones (turn right again: look again); OFF |
| BT SPEAKER | the speaker to connect: the remembered ones first (four are kept), then the ones just found |
| BT LINK | its state; turn right to connect the picked speaker (pairing if it is new), left to disconnect |
| BT OUTPUT | SPEAKER (the sound goes to Bluetooth) or FM-1 (its own output, the link kept) |

## The taals

| Taal | Matras | Vibhags | Theka |
|---|---|---|---|
| Teentaal | 16 | 4+4+4+4 | Dha Dhin Dhin Dha, Dha Dhin Dhin Dha, Dha Tin Tin Ta, Ta Dhin Dhin Dha |
| Ektaal | 12 | 2×6 | Dhin Dhin, DhaGe TiRaKiTa, Tu Na, Kat Ta, DhaGe TiRaKiTa, Dhin Na |
| Jhaptaal | 10 | 2+3+2+3 | Dhi Na, Dhi Dhi Na, Ti Na, Dhi Dhi Na |
| Rupak | 7 | 3+2+2 | Tin Tin Na, Dhi Na, Dhi Na (sam on khali) |
| Keherwa | 8 | 4+4 | Dha Ge Na Ti, Na Ka Dhi Na |
| Dadra | 6 | 3+3 | Dha Dhi Na, Dha Ti Na |
| Jhoomra | 14 | 3+4+3+4 | Dhin –Dha TiRaKiTa, Dhin Dhin DhaGe TiRaKiTa, Tin –Ta TiRaKiTa, Dhin Dhin DhaGe TiRaKiTa |
| Deepchandi | 14 | 3+4+3+4 | Dha Dhin –, Dha Dha Tin –, Ta Tin –, Dha Dha Dhin – |
| Dhamar | 14 | 5+2+3+4 | Ka Dhi Te Dhi Te, Dha –, Ga Ti Te, Ti Te Ta – |
| Chautaal | 12 | 2×6 | Dha Dha, Din Ta, KiTa Dha, Din Ta, TiTa KaTa, GaDi GaNa |
| Addha | 16 | 4+4+4+4 | Dha TiRaKiTa Dhin Na, Ta TiRaKiTa Dhin Na, Dha TiRaKiTa Dhin Na, Dha-Dha TiRaKiTa Dhin Na (Punjabi theka; variants exist) |
Tempo: 20 to 600 matras a minute. At slow (vilambit) tempos the theka is played as it is, without the fillers a tabla
player would add. Thekas vary between schools; the sources are in each file of `data/taal/`. To add a taal, write a
new file there (format: [data/taal/FORMAT.md](../data/taal/FORMAT.md)) and rebuild the firmware.

## Saving

**SAVE** keeps: Sa, the reference A, the taal and tempo, the four volumes (both tanpuras, tabla, tone), the jawari of the four groups of both tanpuras, the independent thread position of each tanpura, first string, the strings' fine
tuning, the tanpura's cycle, both irregularities, the tone's swara and octave. Which sounds are on is not
saved: the FM-1 always starts silent. While it saves, the sound dips for a moment (under a tenth of a second): writing
the flash stops the audio for about 12 ms, and the firmware fades out and in around it to avoid a click.

On the HOME page, hold **SEL + SAVE** for 2 seconds to restore TeenTaal's default settings. This stops the tanpuras,
tabla, and reference tone, then saves the defaults with every source off. Releasing before the 2-second hold completes
cancels the reset. FM-1 calibration and Bluetooth pairings are not changed.

## Credits

The tabla strokes are recordings from the Freesound pack "tabla bols" by **mmiron** (CC0). The tanpura follows the
model by van Walstijn, Bridges and Mehes (DAFx-16). Platform: **fm1-base** by Charles Vestal and **felucca-bsp**
by Leo Kuroshita (MPL-2.0). TeenTaal-FM1 is by **ElectroNick** (<https://github.com/ELENICK97>). See
[CREDITS.md](../CREDITS.md).
