/* tanpura.h — the tanpura: four strings (DAFx-16 model, tanpura/tstring.c), the plucking cycle, the body.
 *
 * Strings: 0 the first string (a swara in the mandra octave: Ni by default), 4 the optional extra swara, 1 and 2 Sa,
 * 3 kharaj (Sa an octave below, bronze). The extra is silent by default. The instrument follows Sa: the large
 * tanpura of step 2a (1.1 m, steel 0.16 mm, kharaj bronze
 * 0.25 mm) at Sa A2 and below, the smaller one (0.85 m, 0.13 / 0.18 mm) at A3, interpolated (0.7 m at G4).
 * Finger pluck at 35 % of the string by default, 2 cm wide; the engine configures tanpura 2 at 10 %.
 * Cycle: first string, optional extra, Sa, Sa, kharaj; with the extra off, the original 0, 20, 35 and 50 % timing
 * remains; with it on, the extra plucks after the first string, then Sa, Sa, kharaj.
 * Rates (step 2b): the strings and the body run at half the FM-1's rate (22058.8 Hz; above 11 kHz the reference
 * holds -44 dB of its energy), then a half-band filter brings the output up to 44117.6 Hz.
 *
 * Parameters (tanpura_set_param), besides the shared tuning (DSP_P_A4_DHZ, DSP_P_SA_CENTS, DSP_P_TEMPERAMENT):
 *   TANPURA_P_ON        0 / 1      1 starts the cycle; 0 stops plucking and fades out in 0.3 s
 *   TANPURA_P_MUTE      0 / 1      1: the output fades out in 20 ms, the strings keep plucking (the cycle stays in phase)
 *   TANPURA_P_FIRST     0..17      the first string's swara (SW_PA default; 12..17: the upper Sa .. Ma shuddha)
 *   TANPURA_P_JAWARI + g  1..6  the jawari of group g (TANPURA_G_*): 1..6 = 4..9 mm (T1 default 6/6/6/6, T2 1/1/1/1); the groups
 *                      are the first string, the extra, the two Sa strings together, and the kharaj
 *   TANPURA_P_CYCLE     25..600    the cycle in tenths of a second (default 55: 5.5 s; 600: 60 s)
 *   TANPURA_P_DELAY     0..500     the pause before each cycle is longer by this many ms (default 0; engine sets tanpura 2 to 250)
 *   TANPURA_P_PHASE     0..100     the plucks' offset in % of the cycle (default 0; engine sets tanpura 2 to 50)
 *   TANPURA_P_EXTRA     -1..17     optional extra string: -1 off, otherwise SW_SA..SW_NI and upper Sa..Ma (default off)
 *   TANPURA_P_FILTER    2000..8500 shared low-pass cutoff in Hz (default 7000)
 *   TANPURA_P_HUMAN     0..100     irregularity: 100 = plucks +-50 ms and +-30 % (default 50)
 *   TANPURA_P_PITCHVAR  0..100     per-pluck pitch variation: 100 = +-10 cents (default 0)
 *   TANPURA_P_FINE + j  -50..50    strings 0..4 fine tuning in cents (4: the extra string)
 *   TANPURA_P_VOL + j   0..100     string j's volume (taken at its next pluck: the model is exactly linear in it)
 *   (read only) TANPURA_P_SA_NOW   the tanpura's own Sa in cents above C4 (the player's Sa)
 * Threads (step 3): tanpura_set_param in the main loop; tanpura_take where no render runs (the first core between two
 * of the second core's jobs; the engine before each render on the host); tanpura_render anywhere else. Only
 * tanpura_take changes the strings' state from outside the render.
 * The first string's swara, the fine tuning, the Sa and the jawari retune the strings: the new coefficients are
 * computed in tanpura_set_param (the main loop) and taken by the render at its next sub-block. */
#pragma once
#include <stdint.h>
#include "dsp/dsp.h"
#include "dsp/tuning.h"
#include "tanpura/tstring.h"

#define TANPURA_NSTR 5
#define TANPURA_NFINE 5
#define TANPURA_FIRST_MAX 17                     /* the first string: SW_SA..SW_NI, then the upper Sa .. Ma shuddha */
#define TANPURA_OS 2                             /* the strings run at DSP_FS / TANPURA_OS */
#define TANPURA_FS (DSP_FS / (float)TANPURA_OS)
#define TANPURA_NGRP 4                           /* jawari groups (TANPURA_G_*) */
#define TANPURA_JAWARI_MIN 1                     /* the contact distance is 3 mm + the value: 4 .. 9 mm */
#define TANPURA_JAWARI_DEF 6                     /* 9 mm; all groups */
#define TANPURA_JAWARI_MAX 6
#define TANPURA_FIRST_DEF SW_PA
#define TANPURA_CYCLE_DEF 55
#define TANPURA_HUMAN_DEF 50
#define TANPURA_PITCHVAR_DEF 0
#define TANPURA_FILTER_DEF_HZ 7000
enum { TANPURA_G_FIRST, TANPURA_G_EXTRA, TANPURA_G_SA, TANPURA_G_KHARAJ };   /* nota, nota aggiuntiva, SA alto (strings 1, 2), SA basso (string 3) */
#ifndef TANPURA_MAXM                             /* experiment override; the default cap is set in tanpura_default_config */
#define TANPURA_MAXM 80
#endif
#define TANPURA_FILTER_MIN_HZ 2000
#define TANPURA_FILTER_MAX_HZ 8500
#define TANPURA_DELAY_MAX_MS 500
#define TANPURA_PREVIEW_VOICES 4                 /* FX + key: up to four plucked Sa strings at once */

enum {
    TANPURA_P_ON = DSP_P_MODULE,
    TANPURA_P_FIRST,
    TANPURA_P_JAWARI,                            /* + group 0..3 (TANPURA_G_*) */
    TANPURA_P_CYCLE = TANPURA_P_JAWARI + TANPURA_NGRP,
    TANPURA_P_HUMAN,
    TANPURA_P_PITCHVAR,
    TANPURA_P_FINE,                              /* + string 0..4 */
    TANPURA_P_VOL = TANPURA_P_FINE + TANPURA_NFINE,   /* + string 0..4 */
    TANPURA_P_SA_NOW = TANPURA_P_VOL + TANPURA_NSTR,
    TANPURA_P_PHASE,
    TANPURA_P_EXTRA,
    TANPURA_P_FILTER,
    TANPURA_P_MUTE,
    TANPURA_P_DELAY,
    TANPURA_P_END
};

typedef struct {
    tuning_t tuning;
    float fmax[TANPURA_NSTR];                    /* base cutoff, scaled from 1x at C4 to 1.5x at G4 */
    int maxm[TANPURA_NSTR];                      /* and at most this many modes per string */
    float s0, rc;                                /* damping (step 2a final: 0.4 s^-1, 0.8 kg/s) */
    float model_L_m, model_EI_scale;
    float model_s0, model_s1, model_s3;
    float model_xc_offset_m, model_kc, model_xe_ratio;
    uint32_t seed;                               /* the irregularity's random sequence */
    int eq;                                      /* the brightness correction (UPS_EQ): 1 on; off by default (step 2b) */
} tanpura_config_t;

/* one FX pluck: a Sa-model string with its own envelope. req: a new note waits until the voice has faded (tanpura_take
 * starts it). The main loop writes stage, amp and order only while req is 0, and sets req last */
typedef struct {
    tstring_t str;
    tstring_coefs_t stage;
    volatile int32_t req, sounding;
    float amp, gain;                             /* pluck amplitude; the envelope (1 while held) */
    int32_t left, cut;                           /* hold left (output-rate samples); cut: fading out now (20 ms) */
    uint32_t order;                              /* press order: the oldest sounding voice is the one stolen */
} tanpura_voice_t;

typedef struct {
    tanpura_voice_t v[TANPURA_PREVIEW_VOICES];
    uint32_t presses;
    volatile int32_t cancel;                     /* the tanpura was switched on: every voice fades (tanpura_take) */
    float sfd[DSP_BLOCK / TANPURA_OS], sfn[DSP_BLOCK / TANPURA_OS];   /* one voice's forces, before its envelope */
} tanpura_preview_t;

typedef struct tanpura tanpura_t;

struct tanpura {
    tanpura_config_t cfg;
    tuning_t tuning;
    int32_t on, mute, first, extra, cycle, delay, human, pitchvar, phase, phase_done, filter_hz;
    int32_t jawari[TANPURA_NGRP];
    int32_t fine[TANPURA_NFINE], vol[TANPURA_NSTR];
    int32_t modal_pitch_offset_cents;             /* internal audition offset, added before pitch compensation */
    volatile int32_t start_req, extra_silence_req; /* main-loop changes taken between render blocks */
    tstring_t str[TANPURA_NSTR];
    tstring_coefs_t stage[TANPURA_NSTR];         /* retunes prepared by set_param, taken by render */
    volatile int32_t stage_ready[TANPURA_NSTR];
    tanpura_preview_t *pv;                       /* the FX voices (tanpura_attach_preview); NULL: none */
    volatile int32_t strings_live;               /* the strings are computed (on, or fading out): set by set_param, cleared by render */
    int32_t preview_cents_above_c4;
    int32_t due[TANPURA_NSTR], nominal[TANPURA_NSTR];   /* samples to the next pluck: actual, on the grid */
    uint32_t rng;
    float gain;                                  /* output fade (on/off, large retunes) */
    float f1_now[TANPURA_NSTR];                  /* each string's pitch as last staged */
    volatile int32_t restart;                    /* a retune beyond a semitone: fade, silence, start the cycle again */
    float comp, comp_target;                     /* loudness compensation for Sa, on the whole output (now, wanted) */
    float group_gain[TANPURA_NGRP], group_target[TANPURA_NGRP];   /* per jawari group, on its strings before the body (now, wanted) */
    int32_t active;                              /* the strings are being computed */
    float bw1[32], bw2[32], xd1, xn1;            /* body filter state (BODY_NSEC <= 32) */
    float fd[DSP_BLOCK / TANPURA_OS], fn[DSP_BLOCK / TANPURA_OS];
    float sd[DSP_BLOCK / TANPURA_OS], sn[DSP_BLOCK / TANPURA_OS];   /* one source's forces, before its group's gain */
    float up[DSP_BLOCK / TANPURA_OS + 64];       /* the upsampler's input: its history, then this block's */
    float lp[2][2], lp_coef[2][5], lp_stage[2][5];
    volatile int32_t lp_stage_ready;
    float eqs[2];                                /* the brightness correction's state */
};

void tanpura_default_config(tanpura_config_t *cfg);
void tanpura_init(tanpura_t *m, const tanpura_config_t *cfg);   /* cfg NULL: the defaults */
void tanpura_set_param(tanpura_t *m, int param_id, int32_t value);
void tanpura_set_modal_pitch_offset(tanpura_t *m, int32_t cents);
int32_t tanpura_get_param(const tanpura_t *m, int param_id);
void tanpura_attach_preview(tanpura_t *m, tanpura_preview_t *pv);   /* the FX voices' pool: once, after tanpura_init */
void tanpura_preview(tanpura_t *m, int32_t cents_above_c4);    /* an FX pluck (a Sa-model string at this pitch): a free voice, else the oldest; dropped while the tanpura plays or fades */
int32_t tanpura_preview_count(const tanpura_t *m);             /* the FX voices sounding or waiting */
void tanpura_take(tanpura_t *m);                /* pending starts and retunes in: where no render runs (see above) */
void tanpura_render(tanpura_t *m, int32_t *out, int n_samples);   /* adds into out; n even, <= DSP_BLOCK */
