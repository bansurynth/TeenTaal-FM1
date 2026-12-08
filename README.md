# TeenTaal-FM1

**An Indian classical music practice firmware for the M-VAVE FM-1 pocket synth**: a tanpura, tabla that play ten
taals, and a reference tone for intonation. Made for practising with a bansuri (or voice, or any instrument): sober,
one screen, no menus to dig through.

## Try it online

**[Open the online emulator](https://bansurynth.github.io/TeenTaal-FM1/)** to try the firmware controls in your
browser without an FM-1 or installing anything. It is a preview; sound and behavior may differ from the real device.

By **bansurynth** — <https://github.com/bansurynth/TeenTaal-FM1>

Forked from: -  <https://github.com/ELENICK97> By **ElectroNick** 


![The main screen](docs/img/screen.png)

> [!WARNING]
> **This firmware was generated with AI and has had limited testing on a real FM-1.** It was written by an AI coding
> assistant (Claude, by Anthropic) under ElectroNick's direction. Hardware testing is incomplete, and installing any
> unofficial firmware can leave an FM-1 unable to start. **Use it at your own risk.** Read the
> [Disclaimer](#disclaimer) before installing.

**Status: version 1.1, still to be fully tested.** The firmware has started on a real device, but CPU load, speaker
sound and real flash timings have not been comprehensively verified. Updates are likely in the near future: watch the
repository or check the [Releases](https://github.com/bansurynth/TeenTaal-FM1/releases).

## What it does

- **Tanpura** — a physical model of the instrument (after van Walstijn, Bridges and Mehes, DAFx-16): four standard strings
  (first string on Pa, Ma, Ni or any swara; two Sa; kharaj) plus an optional, independently tuned fifth string on each tanpura,
  the **jawari** buzz modelled from the string's contact
  with the bridge, the slow swell of the body, a plucking cycle with a human irregularity. Sa tunable in cents, A
  reference 415–466 Hz, fine tuning of every string.
- **Tabla** — recorded strokes (dayan tuned to your Sa, bayan at its own pitch), played by a **taal engine** with ten
  taals: Teentaal, Ektaal, Jhaptaal, Rupak, Keherwa, Dadra, Jhoomra, Deepchandi, Dhamar, Chautaal, Addha. Tempo from 20 to
  600 matras a minute, changed without jumps; the screen shows the matra, **sam (X)** and **khali (0)**. New taals
  can be added by writing a small text file ([data/taal/FORMAT.md](data/taal/FORMAT.md)).
- **Reference tone** — a clean sine on any swara, in three octaves; hold a key to hear its swara, like an harmonium.
- **Settings saved** with the SAVE button; the FM-1 starts silent.

Listen: [docs/audio/](docs/audio/) has short recordings made by the firmware's own audio code.

## Documentation

| Document | What it is |
|---|---|
| [INSTALL.md](INSTALL.md) | how to install it, and how to go back to the official firmware |
| [docs/MANUAL.md](docs/MANUAL.md) | the user manual: screen, controls, settings |
| [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md) | how it is built: architecture, the sound engines, tests, measurements, known limits |
| [CREDITS.md](CREDITS.md) | who made what: the base firmware, the tabla samples, the tanpura paper, the theka sources |
| Italian | [INSTALL.it.md](INSTALL.it.md), [docs/MANUAL.it.md](docs/MANUAL.it.md), [docs/CONTROLS.it.md](docs/CONTROLS.it.md), and the development logs [PROGRESS.md](PROGRESS.md), [DECISIONS.md](DECISIONS.md), [CLAUDE.md](CLAUDE.md) (the instructions the AI followed) |

## Quick start

1. Read the [Disclaimer](#disclaimer) and [INSTALL.md](INSTALL.md); keep the official V15 firmware at hand.
2. Install the firmware (the package is in the [Releases](https://github.com/bansurynth/TeenTaal-FM1/releases)).
3. On the FM-1: **SEQ** starts the tanpura, **PLAY** the tabla, **ARP** the reference tone. **ALGORITHM** sets your
   Sa (default E3, about 164.81 Hz); **PRESETS** picks the taal, **SELECT** the tempo. More in the
   [manual](docs/MANUAL.md).

To build and run it from source, see [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

## Local tanpura lab

The four-tanpura browser lab lets you choose between the firmware DSP and the full, double-precision DAFx-16 reference model. Both renderers use JUST 7L by default: the seven shuddha swaras follow 1/1, 9/8, 5/4, 4/3, 3/2, 5/3 and 15/8, while chromatic swaras retain their existing 7-limit ratios. Each tanpura can be auditioned independently; enable **Synch** to share a cycle period within the A/B and C/D pairs, while keeping independent stop buttons. Every tanpura has an optional live Web Audio filter (low-pass, band-pass or high-pass) with adjustable cutoff and resonance; it is bypassed by default and affects only that tanpura's playback, not the renderer or firmware. The reference mode exposes the model's string, thread and bridge parameters; its sound is normalized for safe browser playback. From the repository root, run `bash tools/tanpura-web.sh` and open <http://127.0.0.1:8792/>. If that port is in use, start it with `TEENTAAL_TANPURA_PORT=8793 bash tools/tanpura-web.sh` and open port 8793 instead. It needs a C compiler and Python 3; it binds to localhost and uses no external services.

## Licence and credit

TeenTaal-FM1 is open source under the [Apache License 2.0](LICENSE). You may use, change and share it, also in your
own projects, as long as you **keep the [NOTICE](NOTICE) file and credit ElectroNick, linking the original repository:
<https://github.com/ELENICK97/TeenTaal-FM1>**. This fork is at <https://github.com/bansurynth/TeenTaal-FM1>
([CITATION.cff](CITATION.cff) gives the citation).

It is built on **fm1-base** by Charles Vestal and **felucca-bsp** by Leo Kuroshita (MPL-2.0, in `platform/`), uses
the tabla recordings of the Freesound pack *"tabla bols"* by **mmiron** (CC0), and its tanpura follows the paper by
**M. van Walstijn, J. Bridges and S. Mehes**, *A Real-Time Synthesis Oriented Tanpura Model*, DAFx-16 (2016). Details
and the other sources: [CREDITS.md](CREDITS.md).

## Disclaimer

- **AI-generated.** The code, data processing and documents were produced by an AI coding assistant (Claude, by
  Anthropic), under the direction and review of ElectroNick, who knows how to write and read firmware. Even so,
  AI-written code can contain mistakes that the tests did not catch.
- **Limited hardware testing.** The firmware has started and responded over USB-MIDI on an FM-1, but not every package
  or feature has been tested on hardware. Emulators do not reproduce the FM-1 exactly.
- **Risk to your device.** The FM-1 has a single flash bank and no debug port. A failed or interrupted update, a
  power loss during the write, or a firmware bug at start-up can leave it unable to start; recovering it may need a
  hardware adapter. Installing an unofficial firmware may also void your warranty, and erases what other firmwares saved.
- **No warranty, no liability.** This software is provided "AS IS", without warranty of any kind, express or implied
  (Apache License 2.0, sections 7 and 8). The authors are not liable for any damage to your device, data or anything
  else arising from its use. **You install and use it entirely at your own risk.**
- **Hearing.** Check the volume (MASTER) before you start, especially with headphones.
- **Not affiliated** with M-VAVE. M-VAVE and FM-1 are trademarks of their owners. The tabla thekas follow published
  sources; schools differ, and nothing here is a teaching authority.
- **Updates.** Version 1.1 follows the first release (1.0). Expect fixes and changes; feedback from tests on real FM-1s is welcome
  through the repository's Issues.
