/* tanpura.c — see tanpura.h */
#include "tanpura/tanpura.h"
#include "tanpura/body_coefs.h"
#include "tanpura/parameters.h"
#include "tanpura/pitch_coefs.h"
#include "tanpura/pitch_upper_coefs.h"
#include "tanpura/pitch_jawari2_coefs.h"
#include "tanpura/pitch_jawari4_coefs.h"
#include "tanpura/pitch_thread_pos_coefs.h"
#include "tanpura/upsample_coefs.h"
#include "fastmath.h"

#define TANPURA_LEVEL 0.151f       /* body output -> full scale: RMS about -23.5 dBFS after LEVEL_DB, peaks about -3 to -9 dBFS on the tutti grid */

/* loudness compensation of the whole output (dB to add), measured by tools/reference/level_grid.py (RMS over 4..16 s)
 * at jawari value 4 (7 mm): rows are the string Sa (cents above C4) */
static const float LEVEL_SA[6] = {-1900.0f, -1500.0f, -1000.0f, -500.0f, 0.0f, 700.0f};
static const float LEVEL_DB[6] = {6.4f, 4.9f, 4.9f, 4.0f, 5.5f, 11.7f};

/* loudness per jawari group (dB to add to its strings, against value 4), measured solo by tools/reference/level_grid.py:
 * [group][value 1..6][Sa, as LEVEL_SA] */
static const float GROUP_DB[TANPURA_NGRP][TANPURA_JAWARI_MAX][6] = {
    {   /* FIRST */
        {-7.1f, -3.0f, -5.5f, -0.5f, 1.8f, -0.3f},
        {-5.4f, -1.8f, -3.7f, -0.7f, 1.1f, 0.2f},
        {-3.3f, -1.0f, -1.9f, -0.1f, 0.6f, 0.4f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {3.5f, 3.1f, 1.7f, 0.9f, -0.3f, -0.9f},
        {7.9f, 11.4f, 4.3f, 4.5f, 0.2f, -2.0f},
    },
    {   /* EXTRA */
        {-6.8f, -2.5f, -4.7f, 0.3f, 2.3f, -0.1f},
        {-5.1f, -1.4f, -3.1f, -0.3f, 1.6f, 0.4f},
        {-2.8f, -0.7f, -1.5f, 0.1f, 0.9f, 0.5f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {3.3f, 2.9f, 1.2f, 0.6f, -0.6f, -0.9f},
        {7.6f, 11.6f, 3.3f, 4.1f, -0.6f, -2.0f},
    },
    {   /* SA */
        {-2.3f, -2.8f, 2.5f, 1.1f, -0.6f, 0.3f},
        {-1.4f, -2.6f, 1.4f, 0.9f, -0.5f, 0.6f},
        {-0.7f, -1.6f, 0.2f, 0.6f, -0.1f, 0.2f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {1.0f, 2.3f, 0.1f, -0.6f, -0.2f, -0.6f},
        {8.8f, 4.5f, 0.8f, -1.4f, -0.8f, -1.0f},
    },
    {   /* KHARAJ */
        {-3.4f, -7.2f, -9.3f, -2.5f, -3.3f, 1.5f},
        {-1.7f, -4.0f, -5.8f, -1.9f, -2.4f, 1.3f},
        {-0.5f, -1.6f, -3.0f, -1.2f, -1.2f, 1.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {-0.2f, 0.9f, 3.3f, 2.9f, 0.7f, -1.5f},
        {-0.7f, 1.1f, 7.2f, 8.1f, 1.7f, -2.4f},
    },
};

static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

/* the value 1..6 as a column of the calibrated pitch tables: each value has its own column */
static int jawari_column(int32_t v)
{
    return (int)(v - TANPURA_JAWARI_MIN);
}

/* a loudness row (over LEVEL_SA) at Sa: linear in Sa */
static float level_db_at_sa(const float *db, float sa)
{
    int i = 0;
    float fs;
    sa = fm_clampf(sa, LEVEL_SA[0], LEVEL_SA[5]);
    while (i < 4 && sa > LEVEL_SA[i + 1])
        i++;
    fs = (sa - LEVEL_SA[i]) / (LEVEL_SA[i + 1] - LEVEL_SA[i]);
    return (1.0f - fs) * db[i] + fs * db[i + 1];
}

/* a pitch column at Sa, in cents: linear in Sa (the tables hold 0.01 cent) */
static float pitch_at_sa(const float *axis, int n, const int16_t table[][PITCH_JAWARI_N], float sa, int column)
{
    int i = 0;
    float fs;
    sa = fm_clampf(sa, axis[0], axis[n - 1]);
    while (i < n - 2 && sa > axis[i + 1])
        i++;
    fs = (sa - axis[i]) / (axis[i + 1] - axis[i]);
    return 0.01f * ((1.0f - fs) * (float)table[i][column] + fs * (float)table[i + 1][column]);
}

static float pitch_at_sa_overlay(const int32_t table[PITCH_STANDARD_SA_N], float sa, int32_t scale)
{
    int i = 0;
    float fs;
    sa = fm_clampf(sa, PITCH_STANDARD_SA[0], PITCH_STANDARD_SA[PITCH_STANDARD_SA_N - 1]);
    while (i < PITCH_STANDARD_SA_N - 2 && sa > PITCH_STANDARD_SA[i + 1])
        i++;
    fs = (sa - PITCH_STANDARD_SA[i]) / (PITCH_STANDARD_SA[i + 1] - PITCH_STANDARD_SA[i]);
    return (1.0f / (float)scale) *
           ((1.0f - fs) * (float)table[i] + fs * (float)table[i + 1]);
}

static float pitch_at_sa_thread_pos(const int32_t table[PITCH_STANDARD_SA_N][PITCH_JAWARI_N],
                                    float sa, int column)
{
    int i = 0;
    float fs;
    sa = fm_clampf(sa, PITCH_STANDARD_SA[0], PITCH_STANDARD_SA[PITCH_STANDARD_SA_N - 1]);
    while (i < PITCH_STANDARD_SA_N - 2 && sa > PITCH_STANDARD_SA[i + 1])
        i++;
    fs = (sa - PITCH_STANDARD_SA[i]) / (PITCH_STANDARD_SA[i + 1] - PITCH_STANDARD_SA[i]);
    return (1.0f / (float)PITCH_THREAD_POS_SCALE) *
           ((1.0f - fs) * (float)table[i][column] + fs * (float)table[i + 1][column]);
}

static float pitch_first_thread_pos_position(const tanpura_t *m, float note)
{
    tuning_t reference = m->tuning;
    float low, high;
    int i;
    reference.temperament = TUNING_TEMPERAMENT_JUST7;
    low = tuning_swara_cents(&reference, 0);
    if (note <= low)
        return 0.0f;
    for (i = 0; i < PITCH_FIRST_N - 1; i++) {
        high = tuning_swara_cents(&reference, i + 1);
        if (note <= high)
            return (float)i + (note - low) / (high - low);
        low = high;
    }
    return (float)(PITCH_FIRST_N - 1);
}

enum { PITCH_PROFILE_FIRST, PITCH_PROFILE_STEEL, PITCH_PROFILE_KHARAJ, PITCH_PROFILE_PREVIEW };

static float pitch_compensation(const tanpura_t *m, int profile, float note, int swara, int32_t jawari)
{
    const float *axis = PITCH_STANDARD_SA;
    int n = PITCH_STANDARD_SA_N, rows, i;
    float sa = (float)m->tuning.sa_cents;
    float ref = 1200.0f * fm_log2f((float)m->tuning.a4_dhz * (1.0f / 4400.0f));
    float position, fraction, a, b;
    int column = jawari_column(jawari);
    const int16_t (*row0)[PITCH_JAWARI_N], (*row1)[PITCH_JAWARI_N];
    const int32_t (*tp05row0)[PITCH_JAWARI_N], (*tp05row1)[PITCH_JAWARI_N];
    const int32_t *j2row0, *j2row1, *j4row0, *j4row1;
    if (profile == PITCH_PROFILE_FIRST && swara >= PITCH_FIRST_SHIFT_START) {
        int index = swara - PITCH_FIRST_SHIFT_START;
        float shift;
        if (m->thread_pos) {
            tuning_t reference = m->tuning;
            reference.temperament = TUNING_TEMPERAMENT_JUST7;
            shift = note - tuning_swara_cents(&reference, swara) + ref;
        } else {
            shift = note - 100.0f * (float)swara + ref;
        }
        shift = fm_clampf(shift, -200.0f, 200.0f);
        if (m->thread_pos && profile == PITCH_PROFILE_FIRST) {
            tp05row0 = PITCH_FIRST_TP05[swara];
            tp05row1 = shift < 0.0f ? PITCH_FIRST_FLAT_TP05[index] : PITCH_FIRST_SHARP_TP05[index];
            a = pitch_at_sa_thread_pos(tp05row0, sa, column);
            b = pitch_at_sa_thread_pos(tp05row1, sa, column);
            a += (shift < 0.0f ? -shift : shift) * (1.0f / 200.0f) * (b - a);
            return a;
        }
        row0 = PITCH_FIRST[swara];
        if (shift < 0.0f)
            row1 = PITCH_FIRST_FLAT[index];
        else
            row1 = PITCH_FIRST_SHARP[index];
        if (jawari == 2) {
            a = pitch_at_sa_overlay(PITCH_FIRST_J2[swara], sa, PITCH_JAWARI2_SCALE);
            b = pitch_at_sa_overlay(shift < 0.0f ? PITCH_FIRST_FLAT_J2[index] : PITCH_FIRST_SHARP_J2[index],
                                    sa, PITCH_JAWARI2_SCALE);
        } else if (jawari == 4) {
            a = pitch_at_sa_overlay(PITCH_FIRST_J4[swara], sa, PITCH_JAWARI4_SCALE);
            b = pitch_at_sa_overlay(shift < 0.0f ? PITCH_FIRST_FLAT_J4[index] : PITCH_FIRST_SHARP_J4[index],
                                    sa, PITCH_JAWARI4_SCALE);
        } else {
            a = pitch_at_sa(axis, n, row0, sa, column);
            b = pitch_at_sa(axis, n, row1, sa, column);
        }
        a += (shift < 0.0f ? -shift : shift) * (1.0f / 200.0f) * (b - a);
        return a;
    }
    if (profile == PITCH_PROFILE_FIRST) {
        rows = PITCH_FIRST_N;
        position = m->thread_pos ? pitch_first_thread_pos_position(m, note + ref) :
                    (note + ref) * (1.0f / 100.0f);
    } else if (profile == PITCH_PROFILE_PREVIEW) {
        rows = PITCH_PREVIEW_N;
        /* row 0 of PITCH_PREVIEW sits at -3100 cents above C4 */
        position = (note + ref + 3100.0f) * (1.0f / 100.0f);
    } else {
        rows = PITCH_SHIFT_N;
        position = (note + ref + 200.0f) * (1.0f / 200.0f);
    }
    position = fm_clampf(position, 0.0f, (float)(rows - 1));
    i = (int)position;
    if (i >= rows - 1)
        i = rows - 2;
    fraction = position - (float)i;
    if (m->thread_pos && profile == PITCH_PROFILE_FIRST) {
        tp05row0 = PITCH_FIRST_TP05[i];
        tp05row1 = PITCH_FIRST_TP05[i + 1];
        a = pitch_at_sa_thread_pos(tp05row0, sa, column);
        b = pitch_at_sa_thread_pos(tp05row1, sa, column);
        return a + fraction * (b - a);
    }
    if (profile == PITCH_PROFILE_FIRST) {
        row0 = PITCH_FIRST[i];
        row1 = PITCH_FIRST[i + 1];
        j2row0 = PITCH_FIRST_J2[i];
        j2row1 = PITCH_FIRST_J2[i + 1];
        j4row0 = PITCH_FIRST_J4[i];
        j4row1 = PITCH_FIRST_J4[i + 1];
    } else if (profile == PITCH_PROFILE_PREVIEW) {
        row0 = PITCH_PREVIEW[i];
        row1 = PITCH_PREVIEW[i + 1];
        j2row0 = PITCH_PREVIEW_J2[i];
        j2row1 = PITCH_PREVIEW_J2[i + 1];
        j4row0 = PITCH_PREVIEW_J4[i];
        j4row1 = PITCH_PREVIEW_J4[i + 1];
    } else if (profile == PITCH_PROFILE_KHARAJ) {
        row0 = PITCH_KHARAJ[i];
        row1 = PITCH_KHARAJ[i + 1];
        j2row0 = PITCH_KHARAJ_J2[i];
        j2row1 = PITCH_KHARAJ_J2[i + 1];
        j4row0 = PITCH_KHARAJ_J4[i];
        j4row1 = PITCH_KHARAJ_J4[i + 1];
    } else {
        row0 = PITCH_STEEL[i];
        row1 = PITCH_STEEL[i + 1];
        j2row0 = PITCH_STEEL_J2[i];
        j2row1 = PITCH_STEEL_J2[i + 1];
        j4row0 = PITCH_STEEL_J4[i];
        j4row1 = PITCH_STEEL_J4[i + 1];
    }
    if (jawari == 2) {
        a = pitch_at_sa_overlay(j2row0, sa, PITCH_JAWARI2_SCALE);
        b = pitch_at_sa_overlay(j2row1, sa, PITCH_JAWARI2_SCALE);
    } else if (jawari == 4) {
        a = pitch_at_sa_overlay(j4row0, sa, PITCH_JAWARI4_SCALE);
        b = pitch_at_sa_overlay(j4row1, sa, PITCH_JAWARI4_SCALE);
    } else {
        a = pitch_at_sa(axis, n, row0, sa, column);
        b = pitch_at_sa(axis, n, row1, sa, column);
    }
    a += fraction * (b - a);
    return a;
}

/* the jawari group of string j */
static int group_of(int j)
{
    return j == 0 ? TANPURA_G_FIRST : j == TANPURA_NSTR - 1 ? TANPURA_G_EXTRA : j == 3 ? TANPURA_G_KHARAJ : TANPURA_G_SA;
}

/* the loudness targets for Sa and the jawari groups: linear in Sa (main loop, not per sample) */
static void level_targets(tanpura_t *m)
{
    float sa = (float)m->tuning.sa_cents;
    int g;
    m->comp_target = fm_exp2f(level_db_at_sa(LEVEL_DB, sa) * 0.166096405f);          /* 10^(db/20) */
    for (g = 0; g < TANPURA_NGRP; g++)
        m->group_target[g] = fm_exp2f(level_db_at_sa(GROUP_DB[g][m->jawari[g] - TANPURA_JAWARI_MIN], sa) * 0.166096405f);
}
#define PLUCK_AMP (-0.4f)          /* N, toward the bridge (the paper's) */
#define PLUCK_TAU 0.05f            /* s */
#define FADE_OUT_S 0.3f
#define PREVIEW_HOLD_S 5.0f
/* g moved toward target over a secs-long fade, by the n output samples of a block */
static float gain_ramp(float g, float target, float secs, int n)
{
    float step = (float)n / (secs * DSP_FS);
    if (g < target)
        return g + step > target ? target : g + step;
    return g - step < target ? target : g - step;
}
static float cycle_at(const tanpura_t *m, int j)
{
    if (m->extra < 0)
        return j == 0 ? 0.0f : j == 1 ? 0.20f : j == 2 ? 0.35f : j == 3 ? 0.50f : 0.65f;
    return j == 0 ? 0.0f : j == 4 ? 0.20f : j == 1 ? 0.35f : j == 2 ? 0.50f : 0.65f;
}

static void lowpass_coefficients(float c[2][5], int32_t cutoff)
{
    static const float q[2] = {0.5411961f, 1.3065630f};
    float w, cw, sw;
    int k;
    if (cutoff >= TANPURA_FILTER_MAX_HZ) {
        for (k = 0; k < 2; k++) {
            int j;
            for (j = 0; j < 5; j++)
                c[k][j] = UPS_LP[k][j];
        }
        return;
    }
    w = 2.0f * FM_PI * (float)cutoff / TANPURA_FS;
    cw = fm_cosf(w), sw = fm_sinf(w);
    for (k = 0; k < 2; k++) {
        float alpha = sw / (2.0f * q[k]), a0 = 1.0f + alpha;
        c[k][0] = (1.0f - cw) / (2.0f * a0);
        c[k][1] = (1.0f - cw) / a0;
        c[k][2] = c[k][0];
        c[k][3] = -2.0f * cw / a0;
        c[k][4] = (1.0f - alpha) / a0;
    }
}

void tanpura_default_config(tanpura_config_t *cfg)
{
    int j;
    tuning_default(&cfg->tuning);
    cfg->fmax[0] = cfg->fmax[4] = 6000.0f, cfg->fmax[1] = cfg->fmax[2] = 8000.0f, cfg->fmax[3] = 3000.0f;   /* step 2b */
    for (j = 0; j < TANPURA_NSTR; j++)
        cfg->maxm[j] = TANPURA_MAXM;
    cfg->s0 = 0.4f;
    cfg->rc = 0.8f;
    cfg->model_L_m = 0.0f;
    cfg->model_EI_scale = 1.0f;
    cfg->model_s0 = -1.0f;
    cfg->model_s1 = -1.0f;
    cfg->model_s3 = -1.0f;
    cfg->model_xc_offset_m = 0.0f;
    cfg->model_kc = 3.0e5f;
    cfg->model_xe_ratio = 0.0f;
    cfg->seed = 0x2545F491u;
    cfg->eq = 0;                                 /* off: ElectroNick heard no difference (step 2b) */
}

/* the string parameters for string j at the current settings */
static void tanpura_string_par_base(const tanpura_t *m, int j, tstring_par_t *p)
{
    int32_t fine = j < TANPURA_NFINE ? m->fine[j] : 0;
    float cents = (float)fine, pitch_note = (float)fine, r, rho, E, k = 1.0f;
    int profile = PITCH_PROFILE_STEEL, swara = 0, group = group_of(j);
    int thread_pos_active = m->thread_pos && (group == TANPURA_G_FIRST || group == TANPURA_G_EXTRA);
    float high_sa = fm_clampf((float)m->tuning.sa_cents * (1.0f / 700.0f), 0.0f, 1.0f);
    p->harmonic_modes = 0;
    if (j == 0 || j == TANPURA_NSTR - 1) {
        swara = j == 0 ? m->first : m->extra >= 0 ? m->extra : SW_NI;
        float interval = tuning_swara_cents(&m->tuning, swara) - 1200.0f;
        cents += interval;                             /* 12..17: the upper Sa .. Ma, above the player's Sa */
        pitch_note += tuning_swara_cents(&m->tuning, swara);
        profile = PITCH_PROFILE_FIRST;
        if (swara > SW_NI) {
            k = fm_exp2f(-interval * (1.0f / 1200.0f));
        }
    }
    if (j == 3) {
        cents -= 1200.0f;
        profile = PITCH_PROFILE_KHARAJ;
    }
    /* the instrument follows Sa (step 2b): the large tanpura (1.1 m, steel 0.16 mm, kharaj bronze 0.25 mm) at Sa A2
     * and below, the smaller one (0.85 m, 0.13 / 0.18 mm) at Sa A3, both heard and liked by ElectroNick at step 2a;
     * in between and above (to 0.7 m at G4) by interpolation in cents, so the tension stays realistic */
    {
        float t = fm_clampf(((float)m->tuning.sa_cents + 1500.0f) * (1.0f / 1200.0f), 0.0f, 1.83f);
        p->L = m->cfg.model_L_m > 0.0f ? m->cfg.model_L_m : 1.1f - 0.25f * t;
        if (k < 1.0f)                             /* an upper swara note shortens in step with the pitch */
        {                                        /* (the thread moves out by 1/k too: measured, the same jawari and highs as the lower notes; at the old distance the highs were 10 dB up and the jawari short) */
            p->L *= k;
        }
        if (j == 3)
            r = (0.25f - 0.07f * t) * 1e-3f, rho = 8800.0f, E = 1.1e11f;   /* kharaj: bronze */
        else
            r = (0.16f - 0.03f * t) * 1e-3f, rho = 7850.0f, E = 2.0e11f;   /* steel */
    }
    p->rhoA = rho * FM_PI * r * r;
    p->EI = E * 0.25f * FM_PI * r * r * r * r * m->cfg.model_EI_scale;
    p->f1 = tuning_hz(&m->tuning, cents - pitch_compensation(m, profile, pitch_note, swara, m->jawari[group]));
    p->s0 = m->cfg.s0, p->s1 = 6.5e-3f, p->s3 = 5.0e-6f;     /* Table 1, s0 from step 2a */
    if (k < 1.0f)
        p->s0 = 0.20f;                          /* reduce decay for shortened upper swara strings */
    if (m->cfg.model_s0 >= 0.0f) p->s0 = m->cfg.model_s0;
    if (m->cfg.model_s1 >= 0.0f) p->s1 = m->cfg.model_s1;
    if (m->cfg.model_s3 >= 0.0f) p->s3 = m->cfg.model_s3;
    p->xb = 10e-3f, p->wb = 2.0e-3f, p->kb = 4.39e8f;
    p->xc = (3e-3f + 1e-3f * (float)m->jawari[group]) / k + m->cfg.model_xc_offset_m;
    if (thread_pos_active)
        p->xc += 0.5e-3f;
    p->wc = 1.2e-3f, p->kc = m->cfg.model_kc, p->rc = m->cfg.rc;
    if (p->xc > (thread_pos_active ? 9.5e-3f : 9.1e-3f))
        p->xc = thread_pos_active ? 9.5e-3f : 9.1e-3f; /* keep at least 0.5 mm from the bridge at +0.5 mm */
    p->xe = (m->cfg.model_xe_ratio > 0.0f ? m->cfg.model_xe_ratio : 0.35f) * p->L, p->we = 0.02f;
    p->fmax = m->cfg.fmax[j] * (1.0f + high_sa);
    p->maxm = m->cfg.maxm[j];
    p->harmonic_modes = profile == PITCH_PROFILE_FIRST && (swara == SW_PA || swara == SW_NI);
}

void tanpura_string_par(const tanpura_t *m, int j, tstring_par_t *p)
{
    tanpura_string_par_base(m, j, p);
}

/* prepare string j's coefficients for tanpura_take (main loop). A retune within a semitone keeps the string
 * sounding (tuning by ear while the drone plays); a larger one would change its stiffness, and so the energy its
 * state holds, too much: the render fades out, then tanpura_take silences the strings, takes it, and starts the cycle
 * again */
static void stage_build(tanpura_t *m, int j);

static void stage(tanpura_t *m, int j)
{
    m->stage_ready[j] = 0;
    stage_build(m, j);
    m->stage_ready[j] = 1;
}

static void stage_build(tanpura_t *m, int j)
{
    tstring_par_t p;
    float r;
    tanpura_string_par(m, j, &p);
    tstring_coefs(&m->stage[j], &p, TANPURA_FS);
    r = p.f1 / (m->f1_now[j] > 0.0f ? m->f1_now[j] : p.f1);
    if (r > 1.0595f || r < 0.9439f)
        m->restart = 1;
    m->f1_now[j] = p.f1;
    level_targets(m);
}

static uint32_t rnd(tanpura_t *m)                /* xorshift32 */
{
    uint32_t x = m->rng;
    x ^= x << 13, x ^= x >> 17, x ^= x << 5;
    return m->rng = x;
}
static float rnd_pm1(tanpura_t *m) { return (float)(int32_t)(rnd(m) >> 8) * (1.0f / 8388608.0f) - 1.0f; }

static int32_t jitter(tanpura_t *m)
{
    return (int32_t)(rnd_pm1(m) * (float)m->human * 0.01f * 0.05f * TANPURA_FS);
}

static int32_t cycle_samples(const tanpura_t *m) { return (int32_t)((float)m->cycle * 0.1f * TANPURA_FS); }

/* the time from one cycle's start to the next: the cycle plus the delay (the pattern inside a cycle keeps cycle_samples) */
static int32_t period_samples(const tanpura_t *m) { return cycle_samples(m) + (int32_t)((float)m->delay * 0.001f * TANPURA_FS); }

static void start_cycle(tanpura_t *m)
{
    int j;
    m->phase_done = m->phase;
    for (j = 0; j < TANPURA_NSTR; j++) {
        m->nominal[j] = (int32_t)(cycle_at(m, j) * (float)cycle_samples(m)) + (int32_t)(0.02f * TANPURA_FS)
                        + cycle_samples(m) / 100 * m->phase;
        m->due[j] = m->nominal[j] + (j == TANPURA_NSTR - 1 && m->extra < 0 ? 0 : jitter(m));
    }
}

void tanpura_init(tanpura_t *m, const tanpura_config_t *cfg)
{
    int j, k;
    if (cfg)
        m->cfg = *cfg;
    else
        tanpura_default_config(&m->cfg);
    m->tuning = m->cfg.tuning;
    m->on = 0, m->mute = 0, m->first = TANPURA_FIRST_DEF, m->extra = -1;
    m->thread_pos = 0;
    for (j = 0; j < TANPURA_NGRP; j++)
        m->jawari[j] = TANPURA_JAWARI_DEF;
    m->cycle = TANPURA_CYCLE_DEF, m->delay = 0, m->human = TANPURA_HUMAN_DEF;
    m->pitchvar = TANPURA_PITCHVAR_DEF;
    m->filter_hz = TANPURA_FILTER_DEF_HZ, m->lp_stage_ready = 0;
    lowpass_coefficients(m->lp_coef, m->filter_hz);
    m->start_req = m->extra_silence_req = 0;
    m->pv = 0, m->strings_live = 0, m->preview_cents_above_c4 = 0;
    m->phase = m->phase_done = 0;
    for (j = 0; j < TANPURA_NFINE; j++)
        m->fine[j] = 0;
    for (j = 0; j < TANPURA_NSTR; j++)
        m->vol[j] = 100;
    m->rng = m->cfg.seed ? m->cfg.seed : 1u;
    for (j = 0; j < TANPURA_NSTR; j++)
        m->f1_now[j] = 0.0f;
    for (j = 0; j < TANPURA_NSTR; j++) {
        stage(m, j);
        tstring_init(&m->str[j], &m->stage[j]);
        m->stage_ready[j] = 0;
    }
    for (k = 0; k < 32; k++)
        m->bw1[k] = m->bw2[k] = 0.0f;
    m->xd1 = m->xn1 = 0.0f;
    for (k = 0; k < (int)(sizeof m->up / sizeof m->up[0]); k++)
        m->up[k] = 0.0f;
    m->lp[0][0] = m->lp[0][1] = m->lp[1][0] = m->lp[1][1] = 0.0f;
    m->eqs[0] = m->eqs[1] = 0.0f;
    m->gain = 0.0f;
    m->active = 0;
    m->restart = 0;
    m->comp = m->comp_target;
    for (j = 0; j < TANPURA_NGRP; j++)
        m->group_gain[j] = m->group_target[j];
    start_cycle(m);
}

void tanpura_set_param(tanpura_t *m, int id, int32_t v)
{
    int j;
    if (tuning_set_param(&m->tuning, id, v)) {
        for (j = 0; j < TANPURA_NSTR; j++)
            stage(m, j);
        return;
    }
    if (id >= TANPURA_P_FINE && id < TANPURA_P_FINE + TANPURA_NFINE) {
        m->fine[id - TANPURA_P_FINE] = clampi(v, -50, 50);
        stage(m, id - TANPURA_P_FINE);
        return;
    }
    if (id >= TANPURA_P_VOL && id < TANPURA_P_VOL + TANPURA_NSTR) {
        m->vol[id - TANPURA_P_VOL] = clampi(v, 0, 100);
        return;
    }
    if (id >= TANPURA_P_JAWARI && id < TANPURA_P_JAWARI + TANPURA_NGRP) {
        m->jawari[id - TANPURA_P_JAWARI] = clampi(v, TANPURA_JAWARI_MIN, TANPURA_JAWARI_MAX);
        for (j = 0; j < TANPURA_NSTR; j++)
            stage(m, j);
        return;
    }
    switch (id) {
    case TANPURA_P_ON:
        v = v != 0;
        if (v && !m->on) {
            m->start_req = 1;                    /* (tanpura_take starts the cycle: the render may be running) */
            if (m->pv)
                m->pv->cancel = 1;               /* and fades out the FX voices */
        }
        m->on = v;
        break;
    case TANPURA_P_MUTE:
        m->mute = v != 0;
        break;
    case TANPURA_P_FIRST:  m->first = clampi(v, 0, TANPURA_FIRST_MAX); stage(m, 0); break;
    case TANPURA_P_CYCLE:  m->cycle = clampi(v, 25, 600); break;
    case TANPURA_P_DELAY:  m->delay = clampi(v, 0, TANPURA_DELAY_MAX_MS); break;
    case TANPURA_P_THREAD_POS:
        v = clampi(v, 0, 1);
        if (v != m->thread_pos) {
            m->thread_pos = v;
            for (j = 0; j < TANPURA_NSTR; j++)
                stage(m, j);
        }
        break;
    case TANPURA_P_HUMAN:  m->human = clampi(v, 0, 100); break;
    case TANPURA_P_PITCHVAR: m->pitchvar = clampi(v, 0, 100); break;
    case TANPURA_P_PHASE:  m->phase = clampi(v, 0, 100); break;
    case TANPURA_P_EXTRA:
        v = clampi(v, -1, TANPURA_FIRST_MAX);
        if (v != m->extra) {
            m->extra = v;
            stage(m, TANPURA_NSTR - 1);
            m->extra_silence_req = v < 0;
            m->start_req = 1;
        }
        break;
    case TANPURA_P_FILTER:
        v = clampi(v, TANPURA_FILTER_MIN_HZ, TANPURA_FILTER_MAX_HZ);
        if (v != m->filter_hz) {
            m->filter_hz = v;
            lowpass_coefficients(m->lp_stage, v);
            m->lp_stage_ready = 1;
        }
        break;
    default: break;
    }
}

void tanpura_preview_par(const tanpura_t *m, int32_t cents_above_c4, tstring_par_t *p)
{
    tanpura_string_par(m, 1, p);
    p->f1 = tuning_hz(&m->tuning, (float)cents_above_c4 - (float)m->tuning.sa_cents
                      - pitch_compensation(m, PITCH_PROFILE_PREVIEW, (float)cents_above_c4, 0, m->jawari[TANPURA_G_SA]));
}

void tanpura_attach_preview(tanpura_t *m, tanpura_preview_t *pv)
{
    int v;
    m->pv = pv;
    if (!pv)
        return;
    pv->presses = 0;
    pv->cancel = 0;
    for (v = 0; v < TANPURA_PREVIEW_VOICES; v++) {
        tanpura_voice_t *a = &pv->v[v];
        tstring_silence(&a->str);
        a->req = a->sounding = 0;
        a->amp = a->gain = 0.0f;
        a->left = a->cut = 0;
        a->order = 0;
    }
}

void tanpura_preview(tanpura_t *m, int32_t cents_above_c4)
{
    tanpura_preview_t *pv = m->pv;
    tanpura_voice_t *a = 0, *oldest = 0;
    tstring_par_t p;
    int v;
    if (!pv || m->on || m->strings_live)         /* the FX plucks need the tanpura off and its strings silent */
        return;
    for (v = 0; v < TANPURA_PREVIEW_VOICES; v++) {
        tanpura_voice_t *c = &pv->v[v];
        if (c->req)
            continue;
        if (!c->sounding) {
            a = c;
            break;
        }
        if (!oldest || c->order < oldest->order)
            oldest = c;
    }
    if (!a)
        a = oldest;
    if (!a)                                      /* all four are waiting to start: drop the press */
        return;
    tanpura_preview_par(m, cents_above_c4, &p);
    tstring_coefs(&a->stage, &p, TANPURA_FS);
    a->amp = PLUCK_AMP * (float)m->vol[1] * 0.01f;
    a->order = ++pv->presses;
    m->preview_cents_above_c4 = cents_above_c4;
    a->req = 1;
}

int32_t tanpura_preview_count(const tanpura_t *m)
{
    int32_t n = 0;
    int v;
    if (!m->pv)
        return 0;
    for (v = 0; v < TANPURA_PREVIEW_VOICES; v++)
        n += (m->pv->v[v].req || m->pv->v[v].sounding) != 0;
    return n;
}

int32_t tanpura_get_param(const tanpura_t *m, int id)
{
    if (id == DSP_P_A4_DHZ) return m->tuning.a4_dhz;
    if (id == DSP_P_SA_CENTS) return m->tuning.sa_cents;
    if (id == DSP_P_TEMPERAMENT) return m->tuning.temperament;
    if (id >= TANPURA_P_FINE && id < TANPURA_P_FINE + TANPURA_NFINE) return m->fine[id - TANPURA_P_FINE];
    if (id >= TANPURA_P_VOL && id < TANPURA_P_VOL + TANPURA_NSTR) return m->vol[id - TANPURA_P_VOL];
    if (id >= TANPURA_P_JAWARI && id < TANPURA_P_JAWARI + TANPURA_NGRP) return m->jawari[id - TANPURA_P_JAWARI];
    switch (id) {
    case TANPURA_P_ON:     return m->on;
    case TANPURA_P_MUTE:   return m->mute;
    case TANPURA_P_FIRST:  return m->first;
    case TANPURA_P_CYCLE:  return m->cycle;
    case TANPURA_P_DELAY:  return m->delay;
    case TANPURA_P_HUMAN:  return m->human;
    case TANPURA_P_PITCHVAR: return m->pitchvar;
    case TANPURA_P_SA_NOW: return m->tuning.sa_cents;
    case TANPURA_P_PHASE:  return m->phase;
    case TANPURA_P_EXTRA:  return m->extra;
    case TANPURA_P_FILTER: return m->filter_hz;
    case TANPURA_P_THREAD_POS: return m->thread_pos;
    default:               return 0;
    }
}

void tanpura_take(tanpura_t *m)
{
    int j, v;
    if (m->lp_stage_ready) {
        int k, i;
        for (k = 0; k < 2; k++)
            for (i = 0; i < 5; i++)
                m->lp_coef[k][i] = m->lp_stage[k][i];
        m->lp_stage_ready = 0;
    }
    if (m->restart && (m->gain == 0.0f || !m->active || !m->strings_live)) {   /* a large retune, faded out or silent: afresh */
        for (j = 0; j < TANPURA_NSTR; j++)
            tstring_silence(&m->str[j]);
        start_cycle(m);
        m->restart = 0;
    }
    if (!m->restart)
        for (j = 0; j < TANPURA_NSTR; j++)
            if (m->stage_ready[j]) {
                tstring_take(&m->str[j], &m->stage[j]);
                m->stage_ready[j] = 0;
            }
    if (m->extra_silence_req) {
        tstring_silence(&m->str[TANPURA_NSTR - 1]);
        m->extra_silence_req = 0;
    }
    if (m->phase != m->phase_done) {             /* a running cycle follows the new offset */
        int32_t d = cycle_samples(m) / 100 * (m->phase - m->phase_done);
        for (j = 0; j < TANPURA_NSTR; j++)
            m->nominal[j] += d, m->due[j] += d;
        m->phase_done = m->phase;
    }
    if (m->start_req) {
        start_cycle(m);
        m->active = 1;
        m->start_req = 0;
    }
    if (m->on)                                   /* (here, not in set_param: the render must not pluck a stale cycle) */
        m->strings_live = 1;
    if (m->pv) {
        tanpura_preview_t *pv = m->pv;
        if (pv->cancel) {                        /* the tanpura was switched on: the FX voices fade out (20 ms) */
            for (v = 0; v < TANPURA_PREVIEW_VOICES; v++)
                pv->v[v].req = 0, pv->v[v].left = 0, pv->v[v].cut = 1;
            pv->cancel = 0;
        }
        for (v = 0; v < TANPURA_PREVIEW_VOICES; v++) {
            tanpura_voice_t *a = &pv->v[v];
            if (a->req && a->gain <= 0.0f) {     /* a voice that has faded (or was free): plucked now */
                tstring_init(&a->str, &a->stage);
                tstring_pluck(&a->str, a->amp, PLUCK_TAU, TANPURA_FS);
                a->gain = 1.0f, a->sounding = 1, a->cut = 0, a->req = 0;
                a->left = (int32_t)(PREVIEW_HOLD_S * DSP_FS);
                m->active = 1;
            }
        }
    }
}

/* string j for n samples from offset `at` of the block, its plucks at their sample; its forces accumulate into bd, bn */
static void run_string(tanpura_t *m, int j, int n, float *bd, float *bn)
{
    tstring_t *s = &m->str[j];
    int at = 0;
    while (at < n) {
        int len = n - at;
        if (m->on && m->due[j] < len)
            len = m->due[j] < 0 ? 0 : m->due[j];
        if (len > 0) {
            tstring_run(s, bd + at, bn + at, len);
            at += len;
            m->due[j] -= len;
            m->nominal[j] -= len;
        }
        if (m->on && m->due[j] <= 0 && at < n) {
            float a = PLUCK_AMP * (float)m->vol[j] * 0.01f * (1.0f + 0.003f * (float)m->human * rnd_pm1(m));
            tstring_set_pitch(s, m->pitchvar ? rnd_pm1(m) * (float)m->pitchvar * 0.1f : 0.0f);
            tstring_pluck(s, a, PLUCK_TAU, TANPURA_FS);
            m->nominal[j] += period_samples(m);
            m->due[j] = m->nominal[j] + jitter(m);
        }
    }
}

/* the FX voices, accumulated into the forces (bd, bn) before the body. n output samples, ns string-rate. Returns the voices still sounding */
static int32_t voices_run(tanpura_t *m, int ns, int n, float *bd, float *bn)
{
    tanpura_preview_t *pv = m->pv;
    int32_t live = 0;
    int v, i;
    if (!pv)
        return 0;
    for (v = 0; v < TANPURA_PREVIEW_VOICES; v++) {
        tanpura_voice_t *a = &pv->v[v];
        float g0 = a->gain, g1, dg, e;
        if (!a->sounding)
            continue;
        if (!a->req && !a->cut && a->left > 0) {  /* holding the note */
            g1 = 1.0f;
            a->left = a->left > n ? a->left - n : 0;
        } else
            g1 = gain_ramp(g0, 0.0f, (a->req || a->cut) ? 0.02f : FADE_OUT_S, n);
        for (i = 0; i < ns; i++)
            pv->sfd[i] = pv->sfn[i] = 0.0f;
        tstring_run(&a->str, pv->sfd, pv->sfn, ns);
        dg = (g1 - g0) / (float)ns;
        for (i = 0; i < ns; i++) {
            e = g0 + dg * (float)(i + 1);
            bd[i] += pv->sfd[i] * e;
            bn[i] += pv->sfn[i] * e;
        }
        a->gain = g1;
        a->sounding = g1 > 0.0f;
        live += a->sounding;
    }
    return live;
}

/* a source's forces (sd, sn) into the body's, at its jawari group's gain, ramped from the block's start to its target */
static void add_forces(tanpura_t *m, int g, const float *sd, const float *sn, int ns)
{
    float g0 = m->group_gain[g], dg = (m->group_target[g] - g0) / (float)ns;
    int i;
    for (i = 0; i < ns; i++) {
        float e = g0 + dg * (float)(i + 1);
        m->fd[i] += sd[i] * e;
        m->fn[i] += sn[i] * e;
    }
}

void tanpura_render(tanpura_t *m, int32_t *out, int n)
{
    float g0 = m->gain, g1, dg, *x = m->up + 2 * UPS_K;   /* x[-2K..-1]: the history, x[0..ns-1]: this block */
    float c0 = m->comp, c1 = m->comp_target, dc;
    int i, j, k, g, ns = n / TANPURA_OS;
    int32_t live;
    dc = (c1 - c0) / (float)ns;
    if (!m->active)
        return;
    for (i = 0; i < ns; i++)
        m->fd[i] = m->fn[i] = 0.0f;
    if (m->strings_live)
        for (j = 0; j < TANPURA_NSTR; j++)
            if (j != TANPURA_NSTR - 1 || m->extra >= 0) {
                for (i = 0; i < ns; i++)
                    m->sd[i] = m->sn[i] = 0.0f;
                run_string(m, j, ns, m->sd, m->sn);
                add_forces(m, group_of(j), m->sd, m->sn, ns);
            }
    for (i = 0; i < ns; i++)
        m->sd[i] = m->sn[i] = 0.0f;
    live = voices_run(m, ns, n, m->sd, m->sn);
    add_forces(m, TANPURA_G_SA, m->sd, m->sn, ns);
    for (g = 0; g < TANPURA_NGRP; g++)
        m->group_gain[g] = m->group_target[g];
    /* the body at the strings' rate: parallel sections with shared poles, the bridge and nut forces in */
    for (i = 0; i < ns; i++) {
        float xd = m->fd[i], xn = m->fn[i], p = BODY_D_BRIDGE * xd + BODY_D_NUT * xn;
        for (k = 0; k < BODY_NSEC; k++) {
            float w = BODY_B0_BRIDGE[k] * xd + BODY_B1_BRIDGE[k] * m->xd1 + BODY_B0_NUT[k] * xn
                      + BODY_B1_NUT[k] * m->xn1 - BODY_A1[k] * m->bw1[k] - BODY_A2[k] * m->bw2[k];
            m->bw2[k] = m->bw1[k];
            m->bw1[k] = w;
            p += w;
        }
        m->xd1 = xd, m->xn1 = xn;
        if (m->cfg.eq) {                         /* the brightness correction (upsample_coefs.h) */
            float yv = UPS_EQ[0] * p + m->eqs[0];
            m->eqs[0] = UPS_EQ[1] * p - UPS_EQ[3] * yv + m->eqs[1];
            m->eqs[1] = UPS_EQ[2] * p - UPS_EQ[4] * yv;
            p = yv;
        }
        for (k = 0; k < UPS_LP_N; k++) {
            float yv = m->lp_coef[k][0] * p + m->lp[k][0];
            m->lp[k][0] = m->lp_coef[k][1] * p - m->lp_coef[k][3] * yv + m->lp[k][1];
            m->lp[k][1] = m->lp_coef[k][2] * p - m->lp_coef[k][4] * yv;
            p = yv;
        }
        x[i] = p * TANPURA_LEVEL * (c0 + dc * (float)(i + 1));
    }
    m->comp = c1;
    /* up to the FM-1's rate (upsample_coefs.h), with the on/off fade */
    if (m->restart && m->strings_live)           /* a large retune: out in 20 ms */
        g1 = gain_ramp(g0, 0.0f, 0.02f, n);
    else if (m->on)                              /* muted: out in 20 ms, the strings keep plucking */
        g1 = gain_ramp(g0, m->mute ? 0.0f : 1.0f, 0.02f, n);
    else if (live > 0)                           /* the FX voices sound: in 20 ms */
        g1 = gain_ramp(g0, 1.0f, 0.02f, n);
    else
        g1 = gain_ramp(g0, 0.0f, FADE_OUT_S, n);
    dg = (g1 - g0) / (float)n;
    for (i = 0; i < ns; i++) {
        const float *c = x + i - UPS_K;           /* the centre: out[2i] = c[0] */
        float odd = 0.0f, e = c[0], o;
        for (k = 0; k < UPS_K; k++)
            odd += UPS_H[k] * (c[-k] + c[1 + k]);
        o = odd;
        e = fm_clampf(e * (g0 + dg * (float)(2 * i + 1)), -1.0f, 1.0f);
        o = fm_clampf(o * (g0 + dg * (float)(2 * i + 2)), -1.0f, 1.0f);
        out[2 * i] += (int32_t)(e * DSP_Q23_F);
        out[2 * i + 1] += (int32_t)(o * DSP_Q23_F);
    }
    for (k = 0; k < 2 * UPS_K; k++)              /* keep the last 2K inputs as the next block's history */
        m->up[k] = x[ns - 2 * UPS_K + k];
    m->gain = g1;
    if (!m->on && g1 == 0.0f) {                  /* faded out: the strings stop computing */
        for (j = 0; j < TANPURA_NSTR; j++)
            tstring_silence(&m->str[j]);
        m->strings_live = 0;
        if (!live) {                             /* and the body, once no FX voice sounds */
            for (k = 0; k < 32; k++)
                m->bw1[k] = m->bw2[k] = 0.0f;
            m->xd1 = m->xn1 = 0.0f;
            for (k = 0; k < (int)(sizeof m->up / sizeof m->up[0]); k++)
                m->up[k] = 0.0f;
            m->lp[0][0] = m->lp[0][1] = m->lp[1][0] = m->lp[1][1] = 0.0f;
            m->eqs[0] = m->eqs[1] = 0.0f;
            m->active = 0;
        }
    }
}
