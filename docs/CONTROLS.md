# Controls (design)

The control mapping as implemented in `ui/ui.c`. For using the instrument, read the [manual](MANUAL.md); the history
of the design (the proposal of step 1 and ElectroNick's answers) is in Italian in [CONTROLS.it.md](CONTROLS.it.md).

Principle: **everything is played from one screen**. Daily functions have a fixed control and no menu; rarely used
settings live on one separate page (EDIT), and the jawari of the strings on another one (ENV).

| Control | Main page | EDIT page |
|---|---|---|
| PLAY | tabla (taal) on / off, from the sam; green light | — |
| SEQ | cycle: both tanpuras on, 2nd muted, 1st muted, both off | — |
| ARP | reference tone on / off | — |
| key | the tone on that key's note (F2 to G4, equal temperament, independent of Sa) while held; OCT− / OCT+ shift it by octaves (the last key pressed wins); SEL does not change it | — |
| FX + a key (all 27 keys, F2 to G4) | with both tanpuras off, pluck the key's note (up to four at once) without changing Sa; the octave is the tone's (OCT), at most one octave down | — |
| SEL + OCT− / OCT+ | Sa an octave down / up | — |
| OCT− / OCT+ | the tone's octave, from three below to three above Sa; with a key held, shifts that key's note by octaves; also sets the FX pluck's octave (at most one octave down) | — |
| SELECT | tempo, 1 matra a minute per click (SEL + SELECT: 10) | the row |
| PRESETS | the taal (round the list); while playing, the change waits for the end of the cycle | the row's value |
| ENV | jawari page: KNOB1–4 set the four string groups of tanpura 1 (values 1–6); ENV again switches to tanpura 2 | — |
| ALGORITHM | Sa to the next semitone up or down per click (the cents are dropped); SEL + ALGORITHM: by a cent | the same |
| KNOB1 | volume of tabla | the same |
| KNOB2, KNOB3 | volume of tanpura 1, tanpura 2 | the same |
| KNOB4 | volume of tone | the same |
| EDIT / HOME | to the EDIT page / back | temperament, cycle, first string, tuning, irregularity, shared tanpura low-pass cutoff (2.0-8.5 kHz), independent thread positions for T1/T2 (0 or +0.5 mm on first/extra swara strings only), and other settings |
| SAVE | save settings; hold SEL+SAVE for 2 s to restore TeenTaal defaults and stop playback | save settings |
| LFO, GLO, REC | not used | |

Lights: SEQ, ARP, PLAY (green), EDIT or ENV when their page is open or function is on; SAVE while there are unsaved
changes; keys from Sa up, Sa and Pa bright, Re Ga Ma Dha Ni dim, a held key bright.

Swara names on the screen (home and EDIT): komal underlined, an apostrophe for the upper octave (SA', MA'), MA TIVRA
for the sharp Ma. A tanpura's extra string follows its first string after ` + ` on the same line.
