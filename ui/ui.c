/* ui.c — the interface, from the proposal ElectroNick approved (docs/CONTROLS.md): the tanpura (step 3), the tabla and the
 * taal (step 7), the reference tone (step 1). Included by app.c; talks to the engine only through engine_set_param /
 * get_param. SAVE keeps the settings (step 8): an fm1-base store object, loaded at power-on.
 *
 * Main page                                     EDIT page (rarely used settings)
 *   PLAY       tabla (the taal) on / off          SELECT     the row
 *   SEQ        both, T1, T2, off                  PRESETS    its value
 *   ARP        reference tone on / off            HOME       back to the main page
 *   PRESETS    the taal (while playing: from the  rows: temperament (EQUAL, JUST 7L, JUST PYTH), pluck cycle (both tanpuras), first string, extra string, the cents
 *              end of the cycle; ElectroNick, step 6)        of each string (FINE), the same for the 2ND tanpura,
 *                                                            its phase and delay, tanpura and tabla irregularity,
 *                                                            tone swara, A reference,
 *                                                            bluetooth, tanpura filter, independent thread position
 *   ALGORITHM  Sa to the next semitone up / down (the cents dropped); SEL + ALGORITHM: by a cent
 *   key        the reference tone on that key's swara while held (its octave is the one set with OCT-/+)
 *   FX + key   with both tanpuras off, pluck the key's note, F2..G4 (up to 4 at once), in the tone's octave
 *   SEL + OCT-/+  Sa an octave down / up
 *   SELECT     tempo, 1 matra/min a step (SEL + SELECT: 10)
 *   ENV        the JAWARI menu: KNOB1..4 the jawari of the four string groups of T1 (1 .. 6); ENV again: T2;
 *              HOME or EDIT leaves it
 *   KNOB1      tabla volume, KNOB2 tanpura 1 volume, KNOB3 tanpura 2 volume, KNOB4 tone volume
 *   OCT- / OCT+  the tone's octave, and the pluck's (at most one octave down)
 *   EDIT       the EDIT page
 *   SAVE       keep settings; SEL + SAVE (2 s, HOME) restores defaults
 * The keys light from Sa up: Sa and Pa bright, the other shuddha swaras dim. */
#include <stddef.h>

enum { UI_KEY_C4 = 19 };                /* keys 0..26 are F2 .. G4, one semitone each: C4 is key 19 */
enum { UI_FX_KEY_LO = 0, UI_FX_KEY_HI = 26 };   /* FX plucks F2 .. G4 */

static const char *const UI_SWARA[TANPURA_FIRST_MAX + 1] = {"SA", "RE", "RE", "GA", "GA", "MA", "MA TIVRA", "PA",
                                           "DHA", "DHA", "NI", "NI", "SA'", "RE'", "RE'",
                                           "GA'", "GA'", "MA'"};
/* the komal swaras: their names are underlined (the shuddha ones are not), see ui_swara */
static const uint8_t UI_KOMAL[TANPURA_FIRST_MAX + 1] = {0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0};
enum { ROW_TEMPERAMENT, ROW_CYCLE, ROW_FIRST, ROW_EXTRA, ROW_TAN2_FIRST, ROW_TAN2_EXTRA, ROW_FINE0, ROW_TAN2_FINE0,
       ROW_FINE1, ROW_FINE2,
       ROW_FINE3, ROW_FINE4, ROW_TAN2_PHASE, ROW_TAN2_DELAY, ROW_HUMAN, ROW_TABLA_HUMAN, ROW_TONE, ROW_A4, ROW_BT, ROW_BT_DEV, ROW_BT_LINK,
       ROW_BT_OUT, ROW_FILTER, ROW_PITCHVAR, ROW_THREAD_POS, ROW_TAN2_THREAD_POS, NROWS };
static const char *const UI_TEMPERAMENT[TUNING_TEMPERAMENT_N] = {"EQUAL", "JUST 7L", "JUST PYTH"};
static const char *const ROW_NAME[NROWS] = {"TEMPERAMENT", "PLUCK CYCLE", "FIRST STRING", "EXTRA STRING",
                                            "2ND: FIRST STRING", "2ND: EXTRA STRING", "FINE: 1ST STRING T1",
                                            "FINE: 1ST STRING T2", "FINE: EXTRA",
                                            "FINE: SA (2ND)", "FINE: SA (3RD)", "FINE: KHARAJ",
                                            "2ND: PHASE", "2ND: DELAY", "TANPURA IRREG.", "TABLA IRREG.", "TONE SWARA",
                                            "A REFERENCE", "BLUETOOTH", "BT SPEAKER", "BT LINK", "BT OUTPUT",
                                            "TANPURA FILTER", "TANPURA PITCH VAR", "1ST: THREAD POS", "2ND: THREAD POS"};
/* the FINE rows follow the pluck order; the first string is separate on T1/T2, all other strings remain shared */
static const int UI_FINE_STRING[TANPURA_NFINE] = {0, 4, 1, 2, 3};
static int ui_is_fine(int row) { return row >= ROW_FINE0 && row <= ROW_FINE4; }
static int ui_fine_param(int row)
{
    if (row == ROW_FINE0 || row == ROW_TAN2_FINE0)
        return TANPURA_P_FINE;
    return TANPURA_P_FINE + UI_FINE_STRING[row - ROW_TAN2_FINE0];
}
static int ui_fine_target(int row) { return row == ROW_TAN2_FINE0 ? ENG_TANPURA2 : ENG_TANPURA; }
/* the pluck cycle, in tenths of a second: steps of 0.1 s up to 10 s, then of 1 s, up to 60 s */
static int32_t ui_cycle_step(int32_t v, int32_t d)
{
    int32_t i, n = d < 0 ? -d : d;
    for (i = 0; i < n; i++)
        v = d > 0 ? v + (v < 100 ? 1 : 10) : v - (v <= 100 ? 1 : 10);
    return clamp(v, 25, 600);
}
#define UI_ROWS_SHOWN 7
/* the taal's colours: sam and khali must read at a glance, whatever the theme */
#define UI_C_SAM RGB(255, 96, 64)
#define UI_C_SAM_DIM RGB(80, 34, 26)
#define UI_C_KHALI RGB(90, 170, 255)
#define UI_C_KHALI_DIM RGB(28, 44, 80)

static engine_t *ui_eng;
static uint32_t ui_btn_was, ui_keys_was, ui_frames, ui_msg_until;
static char ui_msg[2][24];
static int ui_dirty = 1, ui_page, ui_row, ui_drawn_page = -1;
static int ui_env_tan;                      /* the jawari menu's tanpura: 0 T1, 1 T2 (ENV alternates them) */
static int32_t ui_drawn_matra = -1, ui_drawn_taal = -1;

static int32_t ui_get(int target, int id) { return engine_get_param(ui_eng, target, id); }
static void ui_set(int target, int id, int32_t v) { engine_set_param(ui_eng, target, id, v); ui_dirty = 1; }

/* ------------------------------------------------------------------ settings (step 8) --- */
/* what SAVE keeps (OBJ_SETTINGS, app.h); the sources' on/off are not kept: the FM-1 starts silent */
#define UI_SET_MAGIC 0x31305454u            /* "TT01" */
typedef struct {
    uint32_t magic;
    uint16_t version, size;
    int32_t a4_dhz, sa_cents;
    int8_t first, tone_swara, tone_oct, fine[TANPURA_NFINE], tan2_fine0;
    uint8_t jawari[TANPURA_NGRP], tan2_jawari[TANPURA_NGRP];   /* one per string group: FIRST, EXTRA, SA (2 strings), KHARAJ */
    uint8_t tan_human, tan_pitchvar, thread_pos, tan2_thread_pos, tabla_human, taal, vol_tanpura, vol_tanpura2,
            vol_tabla, vol_tone;
    int16_t mpm, tan2;                      /* tan2: bit 15 set = valid; bits 7..11 first string, bits 0..6 phase */
    int8_t extra, extra2;
    int8_t temperament;                     /* TUNING_TEMPERAMENT_*: EQUAL, JUST 7-limit, JUST Pythagorean */
    uint32_t tan_filter_hz;
    uint16_t cycle;                         /* tenths of a second, for both tanpuras: 16 bits, up to 60 s */
    uint16_t tan2_delay;                    /* ms, 0..500: the 2ND tanpura's pluck cycle is longer by this */
    uint32_t build;                         /* FM1B_BUILD: a record from another build is not used, so each flash starts from the defaults */
} ui_settings_t;

#ifndef FM1B_BUILD
#define FM1B_BUILD 0u                       /* (the web build passes none) */
#endif
static ui_settings_t ui_kept;               /* as loaded or last saved */
static int ui_unsaved, ui_kt_key = -1;      /* the key whose tone sounds (-1 none) */
static int32_t ui_kt_on;                    /* the tone's on before a key took it */

static void ui_settings_now(ui_settings_t *p)
{
    int j;
    for (j = 0; j < (int)sizeof *p; j++)
        ((uint8_t *)p)[j] = 0;
    p->magic = UI_SET_MAGIC, p->version = 16, p->size = (uint16_t)sizeof *p, p->build = FM1B_BUILD;
    p->a4_dhz = ui_get(ENG_ALL, DSP_P_A4_DHZ);
    p->sa_cents = ui_get(ENG_ALL, DSP_P_SA_CENTS);
    p->first = (int8_t)ui_get(ENG_TANPURA, TANPURA_P_FIRST);
    for (j = 0; j < TANPURA_NFINE; j++)
        p->fine[j] = (int8_t)ui_get(ENG_TANPURA, TANPURA_P_FINE + j);
    p->tan2_fine0 = (int8_t)ui_get(ENG_TANPURA2, TANPURA_P_FINE);
    for (j = 0; j < TANPURA_NGRP; j++) {
        p->jawari[j] = (uint8_t)ui_get(ENG_TANPURA, TANPURA_P_JAWARI + j);
        p->tan2_jawari[j] = (uint8_t)ui_get(ENG_TANPURA2, TANPURA_P_JAWARI + j);
    }
    p->cycle = (uint16_t)ui_get(ENG_TANPURA, TANPURA_P_CYCLE);
    p->tan2_delay = (uint16_t)ui_get(ENG_TANPURA2, TANPURA_P_DELAY);
    p->tan_human = (uint8_t)ui_get(ENG_TANPURA, TANPURA_P_HUMAN);
    p->tan_pitchvar = (uint8_t)ui_get(ENG_TANPURA, TANPURA_P_PITCHVAR);
    p->tabla_human = (uint8_t)ui_get(ENG_TAAL, TAAL_P_HUMAN);
    p->tan2 = (int16_t)(0x8000 | (ui_get(ENG_TANPURA2, TANPURA_P_FIRST) << 7)
                        | ui_get(ENG_TANPURA2, TANPURA_P_PHASE));
    p->taal = (uint8_t)ui_get(ENG_TAAL, TAAL_P_TAAL);
    p->mpm = (int16_t)ui_get(ENG_TAAL, TAAL_P_MPM);
    p->tone_swara = (int8_t)ui_get(ENG_REFTONE, REFTONE_P_SWARA);
    p->tone_oct = (int8_t)ui_get(ENG_REFTONE, REFTONE_P_OCTAVE);
    p->vol_tanpura = (uint8_t)ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA);
    p->vol_tanpura2 = (uint8_t)ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA2);
    p->vol_tabla = (uint8_t)ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TABLA);
    p->vol_tone = (uint8_t)ui_get(ENG_REFTONE, REFTONE_P_VOLUME);
    p->extra = (int8_t)ui_get(ENG_TANPURA, TANPURA_P_EXTRA);
    p->extra2 = (int8_t)ui_get(ENG_TANPURA2, TANPURA_P_EXTRA);
    p->temperament = (int8_t)ui_get(ENG_ALL, DSP_P_TEMPERAMENT);
    p->tan_filter_hz = (uint16_t)ui_get(ENG_TANPURA, TANPURA_P_FILTER);
    p->thread_pos = (uint8_t)ui_get(ENG_TANPURA, TANPURA_P_THREAD_POS);
    p->tan2_thread_pos = (uint8_t)ui_get(ENG_TANPURA2, TANPURA_P_THREAD_POS);
}

/* Sa on the device: the engine's whole range (tuning.h: F2 .. G4, default E3): the tanpura plays at the note shown */
#define UI_SA_MIN TUNING_SA_MIN
#define UI_SA_MAX TUNING_SA_MAX
#define UI_SA_DEFAULT TUNING_SA_DEFAULT
static void ui_settings_defaults(ui_settings_t *p)
{
    int j;
    for (j = 0; j < (int)sizeof *p; j++)
        ((uint8_t *)p)[j] = 0;
    p->magic = UI_SET_MAGIC, p->version = 16, p->size = (uint16_t)sizeof *p, p->build = FM1B_BUILD;
    p->a4_dhz = TUNING_A4_DHZ_DEFAULT, p->sa_cents = UI_SA_DEFAULT;
    p->first = TANPURA_FIRST_DEF;
    for (j = 0; j < TANPURA_NGRP; j++) {
        p->jawari[j] = TANPURA_JAWARI_DEF;
        p->tan2_jawari[j] = ENGINE_TANPURA2_JAWARI_DEF;
    }
    p->cycle = TANPURA_CYCLE_DEF, p->tan2_delay = ENGINE_TAN2_DELAY, p->tan_human = TANPURA_HUMAN_DEF, p->tabla_human = 30;
    p->tan_pitchvar = TANPURA_PITCHVAR_DEF;
    p->tan2 = (int16_t)(0x8000u | ((uint32_t)ENGINE_TAN2_FIRST << 7) | ENGINE_TAN2_PHASE);
    p->taal = 0, p->mpm = 120;
    p->tone_swara = SW_SA, p->tone_oct = 0;
    p->vol_tanpura = ENGINE_TANPURA_VOLUME_DEF, p->vol_tanpura2 = ENGINE_TANPURA2_VOLUME_DEF;
    p->vol_tabla = ENGINE_TABLA_VOLUME_DEF, p->vol_tone = REFTONE_VOLUME_DEF;
    p->extra = p->extra2 = -1;
    p->temperament = TUNING_TEMPERAMENT_JUST7;
    p->tan_filter_hz = TANPURA_FILTER_DEF_HZ;
    p->thread_pos = 0, p->tan2_thread_pos = ENGINE_TAN2_THREAD_POS;
}

static int32_t ui_sa_clamp(int32_t c) { return c < UI_SA_MIN ? UI_SA_MIN : c > UI_SA_MAX ? UI_SA_MAX : c; }

/* a loaded record: the layout and build of this firmware, and every field inside its range, or the record is not used (defaults) */
static int ui_settings_valid(const ui_settings_t *p)
{
    int j;
    if (p->magic != UI_SET_MAGIC || p->version != 16 || p->size != sizeof *p || p->build != FM1B_BUILD)
        return 0;
    for (j = 0; j < TANPURA_NGRP; j++)
        if (p->jawari[j] < TANPURA_JAWARI_MIN || p->jawari[j] > TANPURA_JAWARI_MAX
            || p->tan2_jawari[j] < TANPURA_JAWARI_MIN || p->tan2_jawari[j] > TANPURA_JAWARI_MAX)
            return 0;
    if (p->a4_dhz < TUNING_A4_DHZ_MIN || p->a4_dhz > TUNING_A4_DHZ_MAX || p->sa_cents < TUNING_SA_MIN
        || p->sa_cents > TUNING_SA_MAX || p->first < 0 || p->first > TANPURA_FIRST_MAX
        || p->cycle < 25 || p->cycle > 600 || p->tan2_delay > TANPURA_DELAY_MAX_MS
        || p->tan_human > 100 || p->tan_pitchvar > 100 || p->tabla_human > 100
        || p->taal >= taal_count() || p->mpm < TAAL_MPM_MIN || p->mpm > TAAL_MPM_MAX || p->tone_swara < 0
        || p->tone_swara >= SW_N         || p->tone_oct < REFTONE_OCT_MIN || p->tone_oct > REFTONE_OCT_MAX || p->vol_tanpura > 100
        || p->vol_tanpura2 > 100 || p->vol_tabla > 100 || p->vol_tone > 100)
        return 0;
    if (p->thread_pos > 1 || p->tan2_thread_pos > 1)
        return 0;
    if ((p->tan2 & 0x8000) && (((p->tan2 >> 7) & 31) > TANPURA_FIRST_MAX || (p->tan2 & 127) > 100))
        return 0;
    for (j = 0; j < TANPURA_NFINE; j++)
        if (p->fine[j] < -50 || p->fine[j] > 50)
            return 0;
    if (p->tan2_fine0 < -50 || p->tan2_fine0 > 50)
        return 0;
    if (p->extra < -1 || p->extra > TANPURA_FIRST_MAX || p->extra2 < -1 || p->extra2 > TANPURA_FIRST_MAX)
        return 0;
    if (p->temperament < 0 || p->temperament >= TUNING_TEMPERAMENT_N)
        return 0;
    if (p->tan_filter_hz < TANPURA_FILTER_MIN_HZ || p->tan_filter_hz > TANPURA_FILTER_MAX_HZ)
        return 0;
    return 1;
}

static void ui_settings_apply(const ui_settings_t *p)
{
    int j;
    engine_set_param(ui_eng, ENG_ALL, DSP_P_A4_DHZ, p->a4_dhz);
    engine_set_param(ui_eng, ENG_ALL, DSP_P_SA_CENTS, p->sa_cents);
    engine_set_param(ui_eng, ENG_ALL, DSP_P_TEMPERAMENT, p->temperament);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_FIRST, p->first);
    for (j = 0; j < TANPURA_NFINE; j++)
        engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_FINE + j, p->fine[j]);
    engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_FINE, p->tan2_fine0);
    for (j = 0; j < TANPURA_NGRP; j++) {
        engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_JAWARI + j, p->jawari[j]);
        engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_JAWARI + j, p->tan2_jawari[j]);
    }
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_CYCLE, p->cycle);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_HUMAN, p->tan_human);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_PITCHVAR, p->tan_pitchvar);
    if (p->tan2 & 0x8000) {                 /* (a record from 1.0 has none: the defaults stay) */
        engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_FIRST, (p->tan2 >> 7) & 31);
        engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_PHASE, p->tan2 & 127);
    }
    engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_CYCLE, p->cycle);
    engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_DELAY, p->tan2_delay);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_EXTRA, p->extra);
    engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_EXTRA, p->extra2);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_FILTER, p->tan_filter_hz);
    engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_THREAD_POS, p->thread_pos);
    engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_THREAD_POS, p->tan2_thread_pos);
    engine_set_param(ui_eng, ENG_TAAL, TAAL_P_HUMAN, p->tabla_human);
    engine_set_param(ui_eng, ENG_TAAL, TAAL_P_TAAL, p->taal);
    engine_set_param(ui_eng, ENG_TAAL, TAAL_P_MPM, p->mpm);
    engine_set_param(ui_eng, ENG_REFTONE, REFTONE_P_SWARA, p->tone_swara);
    engine_set_param(ui_eng, ENG_REFTONE, REFTONE_P_OCTAVE, p->tone_oct);
    engine_set_param(ui_eng, ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA, p->vol_tanpura);
    engine_set_param(ui_eng, ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA2, p->vol_tanpura2);
    engine_set_param(ui_eng, ENG_MIXER, MIX_P_LEVEL + MIX_TABLA, p->vol_tabla);
    engine_set_param(ui_eng, ENG_REFTONE, REFTONE_P_VOLUME, p->vol_tone);
}

static int ui_same(const ui_settings_t *a, const ui_settings_t *b)
{
    const uint8_t *x = (const uint8_t *)a, *y = (const uint8_t *)b;
    uint32_t j;
    for (j = 0; j < sizeof *a; j++)
        if (x[j] != y[j])
            return 0;
    return 1;
}

static int ui_loaded;                       /* 1: the settings came from the flash; 0: defaults (none, or bad) */
static void ui_init_state(engine_t *e)
{
    ui_settings_t s = {0};
    int n, ok = 0;
    ui_eng = e;
    engine_set_param(e, ENG_ALL, DSP_P_A4_DHZ, TUNING_A4_DHZ_DEFAULT);
    engine_set_param(e, ENG_ALL, DSP_P_SA_CENTS, UI_SA_DEFAULT);
    engine_set_param(e, ENG_ALL, DSP_P_TEMPERAMENT, TUNING_TEMPERAMENT_JUST7);
    engine_set_param(e, ENG_TANPURA2, TANPURA_P_ON, 0);
    engine_set_param(e, ENG_TANPURA, TANPURA_P_MUTE, 0);
    engine_set_param(e, ENG_TANPURA2, TANPURA_P_MUTE, 0);
    n = plat_store_size(OBJ_SETTINGS);
        ok = plat_store_load(OBJ_SETTINGS, &s, sizeof s) == n;
    if (ok && ui_settings_valid(&s)) {
        ui_settings_apply(&s);
        ui_loaded = 1;
    }
    ui_settings_now(&ui_kept);              /* (defaults count as kept: UNSAVED only after a change) */
}

static void ui_cat(char *d, const char *s) { while (*d) d++; while ((*d++ = *s++)) ; }
static void ui_num(char *b, int32_t v, int plus)
{
    char t[12];
    int i = 0, k = 0;
    if (v < 0) { b[k++] = '-'; v = -v; } else if (plus) b[k++] = '+';
    do { t[i++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (i) b[k++] = t[--i];
    b[k] = 0;
}
static void ui_dec1(char *b, int32_t v)           /* tenths: 4400 -> "440.0" */
{
    char u[12];
    b[0] = 0;
    ui_num(b, v / 10, 0);
    ui_cat(b, ".");
    ui_num(u, v % 10, 0);
    ui_cat(b, u);
}

/* a pitch in cents above C4 as the nearest note and its offset: -1063 -> "C#3 +37" */
static void ui_note(char *b, int32_t c, int cents)
{
    static const char *const N[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    int32_t semi = (c >= 0 ? c + 50 : c - 49) / 100, off = c - 100 * semi, n = semi + 48;   /* 48: C4 */
    int32_t oct = n >= 0 ? n / 12 : -((11 - n) / 12);   /* floor(n / 12): below C0 too */
    char t[12];
    b[0] = 0;
    ui_cat(b, N[(n % 12 + 12) % 12]);
    ui_num(t, oct, 0);
    ui_cat(b, t);
    if (cents && off) {
        ui_cat(b, " ");
        ui_num(t, off, 1);
        ui_cat(b, t);
    }
}

/* a swara's name in a font, underlined when komal; returns the end x */
static int32_t ui_swara(int32_t x, int y, const felucca_font_t *f, int sw, uint16_t c)
{
    int32_t x1 = cv_text(x, y, f, UI_SWARA[sw], c);
    if (UI_KOMAL[sw])
        cv_rect(x, y + f->h, x1 - x, 1, c);
    return x1;
}

static void ui_say(const char *a, const char *b)
{
    ui_msg[0][0] = ui_msg[1][0] = 0;
    ui_cat(ui_msg[0], a);
    ui_cat(ui_msg[1], b);
    ui_msg_until = plat_ms() + 1500u;
    ui_dirty = 1;
}

static void ui_header(void)
{
    cv_begin(240, 30, C_BLACK);
    if (plat_ms() < ui_msg_until) {
        int32_t x = cv_text(10, 7, &FONT_B, ui_msg[0], C_WHITE);
        cv_text(x + 8, 7, &FONT_B, ui_msg[1], C_HI);
    } else {
        cv_text(10, 7, &FONT_B, ui_page == 2 ? "JAWARI" : ui_page ? "SETTINGS" : APP_NAME, C_WHITE);
        if (!(cpu2_started && app_cpu2_on()))
            cv_text(118, 9, &FONT_XS, "1 CORE", C_HI);
        if (ui_unsaved)
            cv_text(172, 9, &FONT_XS, "UNSAVED", C_HI);
    }
    cv_blit(0, 0);
}

/* the CPU line: the first core's render, the tanpura job's mean (last) and worst, in tenths of a percent */
static void ui_cpu(char *t)
{
    char u[12];
    uint32_t a = job_permille(job_ticks), w = job_permille(job_ticks_max);
    t[0] = 0;
    ui_cat(t, "CPU0 ");
    ui_num(u, (int32_t)plat_cpu_pct(), 0); ui_cat(t, u); ui_cat(t, "%  TANPURA ");
    ui_num(u, (int32_t)(a / 10), 0); ui_cat(t, u); ui_cat(t, "% MAX ");
    ui_num(u, (int32_t)(w / 10), 0); ui_cat(t, u); ui_cat(t, "%");
}

/* the taal: name (and the next one, chosen while playing), tempo, the matra now, the cycle in vibhags */
static void ui_taal(void)
{
    char t[40], u[16];
    int32_t on = ui_get(ENG_TAAL, TAAL_P_ON), tl = ui_get(ENG_TAAL, TAAL_P_NOW), next = ui_get(ENG_TAAL, TAAL_P_TAAL);
    int32_t mt = on ? ui_get(ENG_TAAL, TAAL_P_MATRA) : -1, nm = taal_matras(tl), x, k, v, w, gap = 4;
    int32_t vstart = 0, vk = 0, khali = 0;
    char mark = 0;
    cv_begin(240, 100, C_BLACK);
    t[0] = 0;
    ui_cat(t, taal_name(tl));
    x = cv_text(10, 0, &FONT_B, t, C_WHITE);
    if (next != tl) {
        t[0] = 0; ui_cat(t, "> "); ui_cat(t, taal_name(next));
        cv_text(x + 8, 0, &FONT_B, t, C_HI);
    }
    t[0] = 0; ui_num(t, ui_get(ENG_TAAL, TAAL_P_MPM), 0); ui_cat(t, " /MIN");
    cv_text(178, 2, &FONT_S, t, C_WHITE);
    t[0] = 0; ui_cat(t, "TABLA V"); ui_num(u, ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TABLA), 0); ui_cat(t, u);
    cv_text(178, 18, &FONT_XS, t, C_WHITE);
    /* the matra now: big, with "/16", SAM or KHALI */
    for (k = 0; k <= (mt < 0 ? 0 : mt); k++)        /* the vibhag holding matra mt */
        if (taal_mark(tl, k))
            mark = taal_mark(tl, k);
    if (on) {
        ui_num(t, mt + 1, 0);
        x = cv_text(10, 24, &FONT_L, t, mt == 0 ? UI_C_SAM : mark == '0' ? UI_C_KHALI : C_HI);
        t[0] = 0; ui_cat(t, "/"); ui_num(u, nm, 0); ui_cat(t, u);
        cv_text(x + 4, 44, &FONT_S, t, C_GRAY);
        if (mt == 0)
            cv_text(120, 34, &FONT_B, "SAM", UI_C_SAM);
        else if (mark == '0')
            cv_text(120, 34, &FONT_B, "KHALI", UI_C_KHALI);
    } else {
        cv_text(10, 34, &FONT_B, "TABLA OFF", C_DIM);
        cv_text(120, 38, &FONT_XS, "PLAY TO START", C_DIM);
    }
    /* the cycle: a cell a matra, vibhags apart, the mark over each vibhag */
    for (k = 1, v = 0; k < nm; k++)
        v += taal_mark(tl, k) != 0;                  /* (vibhags - 1: the gaps) */
    w = (220 - gap * v) / nm;
    if (w > 24)
        w = 24;
    x = 10;
    for (k = 0; k < nm; k++) {
        uint16_t c;
        if (taal_mark(tl, k)) {
            if (k)
                x += gap;
            vstart = k, vk = taal_mark(tl, k), khali = vk == '0';
            u[0] = (char)vk, u[1] = 0;
            cv_text(x + 1, 66, &FONT_XS, u, k == 0 && vk != '0' ? UI_C_SAM : khali ? UI_C_KHALI : C_GRAY);
        }
        (void)vstart;
        if (k == mt)
            c = k == 0 ? UI_C_SAM : khali ? UI_C_KHALI : C_HI;
        else
            c = k == 0 ? UI_C_SAM_DIM : khali ? UI_C_KHALI_DIM : C_LINE;
        cv_rect(x, 82, w - 2, 16, c);
        x += w;
    }
    cv_blit(0, 60);
    ui_drawn_matra = mt, ui_drawn_taal = tl * 64 + next;
}

/* a line's volume, "V80", right-aligned at x=230 */
static void ui_vol_right(int y, int32_t v)
{
    char t[12], u[12];
    t[0] = 0;
    ui_cat(t, "V"); ui_num(u, v, 0); ui_cat(t, u);
    cv_text(230 - text_w(&FONT_XS, t), y, &FONT_XS, t, C_WHITE);
}

/* a tanpura's line: its state, its first string, then its extra string when on, and its volume */
static void ui_main_tan(int y, const char *name, int target, int mix)
{
    int32_t on = ui_get(target, TANPURA_P_ON), mute = ui_get(target, TANPURA_P_MUTE);
    int32_t extra = ui_get(target, TANPURA_P_EXTRA), x;
    cv_text(10, y, &FONT_XS, name, C_GRAY);
    cv_text(84, y, &FONT_XS, on ? (mute ? "MUTE" : "ON") : "OFF", on && !mute ? C_HI : on ? C_GRAY : C_DIM);
    x = ui_swara(120, y, &FONT_XS, ui_get(target, TANPURA_P_FIRST), C_WHITE);
    if (extra >= 0) {
        x = cv_text(x, y, &FONT_XS, " + ", C_WHITE);
        ui_swara(x, y, &FONT_XS, extra, C_WHITE);
    }
    ui_vol_right(y, ui_get(ENG_MIXER, MIX_P_LEVEL + mix));
}

static void ui_main(void)
{
    char t[48];
    int32_t tsa = ui_get(ENG_TANPURA, TANPURA_P_SA_NOW);
    int32_t on = ui_get(ENG_REFTONE, REFTONE_P_ON), sw = ui_get(ENG_REFTONE, REFTONE_P_SWARA);
    int32_t oct = ui_get(ENG_REFTONE, REFTONE_P_OCTAVE), x;
    /* Sa */
    cv_begin(240, 26, C_BLACK);
    x = cv_text(10, 6, &FONT_XS, "TANPURA", C_GRAY);
    ui_note(t, tsa, 1);
    cv_text(x + 6, 0, &FONT_B, t, C_HI);
    cv_blit(0, 32);
    ui_taal();
    /* the two tanpuras and the tone: a line each, the volume at the right */
    cv_begin(240, 46, C_BLACK);
    ui_main_tan(0, "TANPURA", ENG_TANPURA, MIX_TANPURA);
    ui_main_tan(15, "TANPURA 2", ENG_TANPURA2, MIX_TANPURA2);
    cv_text(10, 30, &FONT_XS, "TONE", C_GRAY);
    cv_text(84, 30, &FONT_XS, on ? "ON" : "OFF", on ? C_HI : C_DIM);
    if (ui_kt_key >= 0) {                   /* a key sounds its own note: the name, the octave in the number */
        ui_note(t, (ui_kt_key - UI_KEY_C4) * 100 + 1200 * oct, 0);
        cv_text(120, 30, &FONT_XS, t, C_WHITE);
    } else {
        x = ui_swara(120, 30, &FONT_XS, sw < 0 || sw >= SW_N ? 0 : sw, C_WHITE);
        cv_text(x, 30, &FONT_XS, oct < 0 ? " MANDRA" : oct > 0 ? " TAR" : "", C_WHITE);
    }
    ui_vol_right(30, ui_get(ENG_REFTONE, REFTONE_P_VOLUME));
    cv_blit(0, 162);
    cv_begin(240, 14, C_BLACK);
    ui_cpu(t);
    cv_text(10, 0, &FONT_XS, t, C_GRAY);
    cv_blit(0, 226);
}

/* Bluetooth audio (the platform's A2DP source): ui_bt_on, the picked speaker (the remembered ones first, then the ones
 * found: ui_bt_dev counts through both), and what the radio says */
static int ui_bt_on, ui_bt_dev;
static int ui_bt_count(int *known)
{
    char nm[17];
    int nk = 0, nf = 0;
    while (nk < 4 && plat_bta_known(nk, nm))
        nk++;
    while (nf < 8 && plat_bta_found(nf, nm))
        nf++;
    *known = nk;
    return nk + nf;
}

static void ui_bt_name(char *t, int i)
{
    char nm[17];
    int nk, n = ui_bt_count(&nk);
    if (i >= n)
        ui_cat(t, "NONE");
    else if (i < nk && plat_bta_known(i, nm))
        ui_cat(t, nm);
    else if (plat_bta_found(i - nk, nm))
        ui_cat(t, nm);
}

static void ui_bt_state(char *t)
{
    static const char *const S[] = {"OFF", "SCANNING", "FOUND", "NONE FOUND", "CONNECTING", "LINKED", "SETUP", "STREAMING",
                                    "REFUSED", "NO LAST", "FAILED", "READY"};
    static const char *const W[] = {"", "LINK", "PAIRING", "ENCRYPTION", "SETUP", "STREAM", "REFUSED"};
    static int lost;
    int s = plat_bta_state(), w = plat_bta_lost();
    if (w != PLAT_BTA_LOST_NONE)
        lost = w;                                /* (said once by the platform: kept to show what ended the last try) */
    if (s == PLAT_BTA_REFUSED || s == PLAT_BTA_FAILED) {
        ui_cat(t, plat_bta_timed_out() ? "TIMEOUT " : "NO ");
        ui_cat(t, lost > 0 && lost < 7 ? W[lost] : "?");
        return;
    }
    ui_cat(t, s >= 0 && s < (int)(sizeof S / sizeof S[0]) ? S[s] : "?");
}

static void ui_bt_step(int row, int32_t d)
{
    int nk, n;
    switch (row) {
    case ROW_BT:
        if (d > 0) {
            plat_bta_on(1);
            plat_bta_scan(ui_bt_on ? 2 : 1);     /* (on already: look again, the list kept) */
            ui_bt_on = 1;
        } else {
            plat_bta_hangup();
            plat_bta_scan(0);
            plat_bta_on(0);
            ui_bt_on = 0;
        }
        break;
    case ROW_BT_DEV:
        n = ui_bt_count(&nk);
        ui_bt_dev = clamp(ui_bt_dev + d, 0, n > 0 ? n - 1 : 0);
        break;
    case ROW_BT_LINK:
        if (d > 0 && ui_bt_on) {
            n = ui_bt_count(&nk);
            if (ui_bt_dev < nk)
                (void)plat_bta_reconnect(ui_bt_dev);
            else if (ui_bt_dev < n)
                plat_bta_pick(ui_bt_dev - nk);
        } else if (d < 0)
            plat_bta_hangup();
        break;
    case ROW_BT_OUT: plat_bta_output(d > 0); break;
    default: break;
    }
}

/* the swara a row shows by name (komal underlined, see ui_swara); -1: a value row, or an extra string that is OFF */
static int ui_row_swara(int row)
{
    switch (row) {
    case ROW_FIRST:      return ui_get(ENG_TANPURA, TANPURA_P_FIRST);
    case ROW_EXTRA:      return ui_get(ENG_TANPURA, TANPURA_P_EXTRA);
    case ROW_TAN2_FIRST: return ui_get(ENG_TANPURA2, TANPURA_P_FIRST);
    case ROW_TAN2_EXTRA: return ui_get(ENG_TANPURA2, TANPURA_P_EXTRA);
    case ROW_TONE:       return ui_get(ENG_REFTONE, REFTONE_P_SWARA);
    default:             return -1;
    }
}

static void ui_row_value(char *t, int row)
{
    char u[16];
    t[0] = 0;
    switch (row) {
    case ROW_TEMPERAMENT: ui_cat(t, UI_TEMPERAMENT[ui_get(ENG_ALL, DSP_P_TEMPERAMENT)]); break;
    case ROW_A4:       ui_dec1(t, ui_get(ENG_ALL, DSP_P_A4_DHZ)); ui_cat(t, " HZ"); break;
    case ROW_CYCLE:
        ui_dec1(t, ui_get(ENG_TANPURA, TANPURA_P_CYCLE)); ui_cat(t, " S"); break;
    case ROW_TAN2_PHASE: ui_num(u, ui_get(ENG_TANPURA2, TANPURA_P_PHASE), 0); ui_cat(t, u); ui_cat(t, " %"); break;
    case ROW_TAN2_DELAY: ui_num(u, ui_get(ENG_TANPURA2, TANPURA_P_DELAY), 0); ui_cat(t, u); ui_cat(t, " MS"); break;
    case ROW_HUMAN:    ui_num(u, ui_get(ENG_TANPURA, TANPURA_P_HUMAN), 0); ui_cat(t, u); ui_cat(t, " %"); break;
    case ROW_PITCHVAR: ui_num(u, ui_get(ENG_TANPURA, TANPURA_P_PITCHVAR), 0); ui_cat(t, u); ui_cat(t, " %"); break;
    case ROW_THREAD_POS: ui_cat(t, ui_get(ENG_TANPURA, TANPURA_P_THREAD_POS) ? "0.5 MM" : "0 MM"); break;
    case ROW_TAN2_THREAD_POS: ui_cat(t, ui_get(ENG_TANPURA2, TANPURA_P_THREAD_POS) ? "0.5 MM" : "0 MM"); break;
    case ROW_BT:       ui_cat(t, ui_bt_on ? "ON" : "OFF"); break;
    case ROW_BT_DEV:   ui_bt_name(t, ui_bt_dev); break;
    case ROW_BT_LINK:  ui_bt_state(t); break;
    case ROW_BT_OUT:   ui_cat(t, plat_bta_out_device() ? "SPEAKER" : "FM-1"); break;
    case ROW_EXTRA: case ROW_TAN2_EXTRA: ui_cat(t, "OFF"); break;   /* (on: ui_row_swara) */
    case ROW_FILTER:
        ui_dec1(t, ui_get(ENG_TANPURA, TANPURA_P_FILTER) / 100);
        ui_cat(t, " KHZ");
        break;
    case ROW_TABLA_HUMAN: ui_num(u, ui_get(ENG_TAAL, TAAL_P_HUMAN), 0); ui_cat(t, u); ui_cat(t, " %"); break;
    default:
        if (ui_is_fine(row)) {
            ui_num(u, ui_get(ui_fine_target(row), ui_fine_param(row)), 1);
            ui_cat(t, u); ui_cat(t, " CENTS");
        }
        break;
    }
}

static void ui_edit(void)
{
    char t[24];
    int r, part, top = clamp(ui_row - UI_ROWS_SHOWN / 2, 0, NROWS - UI_ROWS_SHOWN), half = (UI_ROWS_SHOWN + 1) / 2;
    for (part = 0; part < 2; part++) {               /* (two strips: a canvas holds at most 144 rows) */
        int r0 = top + (part ? half : 0), r1 = top + (part ? UI_ROWS_SHOWN : half);
        cv_begin(240, (uint32_t)(24 * (r1 - r0)), C_BLACK);
        for (r = r0; r < r1; r++) {
            int sel = r == ui_row, y = (r - r0) * 24, sw = ui_row_swara(r);
            if (sel)
                cv_rect(4, y, 232, 22, C_DIM);
            cv_text(10, y + 4, &FONT_S, ROW_NAME[r], sel ? C_WHITE : C_GRAY);
            if (sw >= 0) {
                ui_swara(150, y + 4, &FONT_S, sw, sel ? C_HI : C_WHITE);
            } else {
                ui_row_value(t, r);
                cv_text(150, y + 4, &FONT_S, t, sel ? C_HI : C_WHITE);
            }
        }
        cv_blit(0, (uint32_t)(34 + 24 * (r0 - top)));
    }
    cv_begin(240, 30, C_BLACK);
    {   /* where the list is: a row of dots */
        int32_t x = 10;
        for (r = 0; r < NROWS; r++, x += 6)
            cv_rect(x, 2, 4, 4, r == ui_row ? C_HI : r >= top && r < top + UI_ROWS_SHOWN ? C_GRAY : C_DIM);
    }
    cv_text(10, 12, &FONT_XS, "SELECT ROW   PRESET VALUE   HOME BACK", C_DIM);
    cv_blit(0, 206);
}

/* the jawari menu (ENV): K1..K4 set the four string groups of the tanpura ENV shows (T1, then T2 with each press) */
static const char *const UI_JAWARI_NAME[TANPURA_NGRP] = {
    [TANPURA_G_FIRST] = "FIRST NOTE", [TANPURA_G_EXTRA] = "EXTRA NOTE",
    [TANPURA_G_SA] = "SA HIGH (2 STRINGS)", [TANPURA_G_KHARAJ] = "SA LOW",
};

static void ui_jawari_knob(int g, int32_t d)
{
    int target = ui_env_tan ? ENG_TANPURA2 : ENG_TANPURA;
    if (d) {
        int32_t v = ui_get(target, TANPURA_P_JAWARI + g) + d;
        ui_set(target, TANPURA_P_JAWARI + g, clamp(v, TANPURA_JAWARI_MIN, TANPURA_JAWARI_MAX));
    }
}

static void ui_jawari(void)
{
    char t[8];
    int g, target = ui_env_tan ? ENG_TANPURA2 : ENG_TANPURA;
    cv_begin(240, 30, C_BLACK);
    cv_text(10, 8, &FONT_S, "TANPURA 1", ui_env_tan ? C_GRAY : C_HI);
    cv_text(130, 8, &FONT_S, "TANPURA 2", ui_env_tan ? C_HI : C_GRAY);
    cv_blit(0, 34);
    cv_begin(240, 136, C_BLACK);
    for (g = 0; g < TANPURA_NGRP; g++) {
        int32_t v = ui_get(target, TANPURA_P_JAWARI + g), i, y = g * 34;
        t[0] = 'K'; t[1] = (char)('1' + g); t[2] = 0;
        cv_text(10, y + 10, &FONT_XS, t, C_DIM);
        cv_text(28, y + 4, &FONT_S, UI_JAWARI_NAME[g], C_WHITE);
        ui_num(t, v, 0);
        cv_text(166, y + 2, &FONT_B, t, C_HI);
        for (i = 0; i < TANPURA_JAWARI_MAX; i++)
            cv_rect(186 + 8 * i, y + 12, 6, 12, i < v ? C_HI : C_LINE);
    }
    cv_blit(0, 70);
    cv_begin(240, 30, C_BLACK);
    cv_text(10, 12, &FONT_XS, "KNOB1-4 JAWARI  ENV T1/T2  HOME BACK", C_DIM);
    cv_blit(0, 206);
}

static void ui_draw_all(void)
{
    if (ui_page != ui_drawn_page) {         /* a new page: the whole screen black first (its strips leave gaps) */
        lcd_fill(0, 0, 240, 240, C_BLACK);
        ui_drawn_page = ui_page;
    }
    ui_header();
    if (ui_page == 2)
        ui_jawari();
    else if (ui_page)
        ui_edit();
    else
        ui_main();
    ui_dirty = 0;
}

static void ui_edit_step(int row, int32_t d)
{
    switch (row) {
    case ROW_TEMPERAMENT:
        ui_set(ENG_ALL, DSP_P_TEMPERAMENT, clamp(ui_get(ENG_ALL, DSP_P_TEMPERAMENT) + d, 0, TUNING_TEMPERAMENT_N - 1));
        break;
    case ROW_FIRST:
        ui_set(ENG_TANPURA, TANPURA_P_FIRST, clamp(ui_get(ENG_TANPURA, TANPURA_P_FIRST) + d, 0, TANPURA_FIRST_MAX));
        break;
    case ROW_A4:       ui_set(ENG_ALL, DSP_P_A4_DHZ, ui_get(ENG_ALL, DSP_P_A4_DHZ) + d); break;
    case ROW_CYCLE:                         /* (one cycle for both tanpuras: the second one follows the first) */
        ui_set(ENG_TANPURA, TANPURA_P_CYCLE, ui_cycle_step(ui_get(ENG_TANPURA, TANPURA_P_CYCLE), d));
        ui_set(ENG_TANPURA2, TANPURA_P_CYCLE, ui_get(ENG_TANPURA, TANPURA_P_CYCLE));
        break;
    case ROW_TAN2_FIRST:
        ui_set(ENG_TANPURA2, TANPURA_P_FIRST, clamp(ui_get(ENG_TANPURA2, TANPURA_P_FIRST) + d, 0, TANPURA_FIRST_MAX));
        break;
    case ROW_TAN2_PHASE: ui_set(ENG_TANPURA2, TANPURA_P_PHASE, ui_get(ENG_TANPURA2, TANPURA_P_PHASE) + 5 * d); break;
    case ROW_TAN2_DELAY: ui_set(ENG_TANPURA2, TANPURA_P_DELAY, ui_get(ENG_TANPURA2, TANPURA_P_DELAY) + 250 * d); break;
    case ROW_HUMAN:    ui_set(ENG_TANPURA, TANPURA_P_HUMAN, ui_get(ENG_TANPURA, TANPURA_P_HUMAN) + 5 * d); break;
    case ROW_PITCHVAR: ui_set(ENG_TANPURA, TANPURA_P_PITCHVAR, ui_get(ENG_TANPURA, TANPURA_P_PITCHVAR) + 5 * d); break;
    case ROW_TONE:
        ui_set(ENG_REFTONE, REFTONE_P_SWARA, clamp(ui_get(ENG_REFTONE, REFTONE_P_SWARA) + d, 0, SW_N - 1));
        break;
    case ROW_TABLA_HUMAN: ui_set(ENG_TAAL, TAAL_P_HUMAN, ui_get(ENG_TAAL, TAAL_P_HUMAN) + 5 * d); break;
    case ROW_BT: case ROW_BT_DEV: case ROW_BT_LINK: case ROW_BT_OUT: ui_bt_step(row, d); break;
    case ROW_EXTRA:
        ui_set(ENG_TANPURA, TANPURA_P_EXTRA,
               clamp(ui_get(ENG_TANPURA, TANPURA_P_EXTRA) + d, -1, TANPURA_FIRST_MAX));
        break;
    case ROW_TAN2_EXTRA:
        ui_set(ENG_TANPURA2, TANPURA_P_EXTRA,
               clamp(ui_get(ENG_TANPURA2, TANPURA_P_EXTRA) + d, -1, TANPURA_FIRST_MAX));
        break;
    case ROW_FILTER:
        ui_set(ENG_TANPURA, TANPURA_P_FILTER,
               clamp(ui_get(ENG_TANPURA, TANPURA_P_FILTER) + 100 * d,
                     TANPURA_FILTER_MIN_HZ, TANPURA_FILTER_MAX_HZ));
        break;
    case ROW_THREAD_POS:
        ui_set(ENG_TANPURA, TANPURA_P_THREAD_POS,
               clamp(ui_get(ENG_TANPURA, TANPURA_P_THREAD_POS) + d, 0, 1));
        break;
    case ROW_TAN2_THREAD_POS:
        ui_set(ENG_TANPURA2, TANPURA_P_THREAD_POS,
               clamp(ui_get(ENG_TANPURA2, TANPURA_P_THREAD_POS) + d, 0, 1));
        break;
    default:
        if (ui_is_fine(row)) {
            int id = ui_fine_param(row);
            int target = ui_fine_target(row);
            ui_set(target, id, clamp(ui_get(target, id) + d, -50, 50));
        }
        break;
    }
}

static int ui_preview_keys(uint32_t keys)
{
    int k;
    for (k = UI_FX_KEY_LO; k <= UI_FX_KEY_HI; k++)
        if (keys >> k & 1u)
            return 1;
    return 0;
}

/* the pluck's octave, in cents: the tone's octave (OCT). PITCH_PREVIEW covers -3100 .. +700 cents from C4, so the pluck
 * of F2 .. G4 stays inside it only from one octave down (-1200) up to C4 (0); beyond that the tone moves and the pluck does not */
static int32_t ui_pluck_cents(void)
{
    return clamp(1200 * ui_get(ENG_REFTONE, REFTONE_P_OCTAVE), -1200, 0);
}

/* the semitone of Sa (middle), nearest */
static int32_t ui_sa_semi(void)
{
    int32_t sa = ui_get(ENG_ALL, DSP_P_SA_CENTS);
    return (sa >= 0 ? sa + 50 : sa - 49) / 100;
}

/* a turn of ALGORITHM alone: each detent moves Sa to the next semitone up or down (the cents above it are dropped) */
static void ui_sa_semitones(int32_t d)
{
    int32_t i, dir = d > 0 ? 1 : -1, n = d > 0 ? d : -d;
    for (i = 0; i < n; i++) {
        int32_t sa = ui_get(ENG_ALL, DSP_P_SA_CENTS);
        ui_set(ENG_ALL, DSP_P_SA_CENTS, ui_sa_clamp(dir > 0 ? 100 * ((sa >= 0 ? sa : sa - 99) / 100) + 100
                                                             : 100 * ((sa <= 0 ? sa : sa + 99) / 100) - 100));
    }
}

/* a key: the tone on that key's note while it is held (the octave is the one set with OCT); then the tone as it was */
static void ui_key_tone(int k)
{
    if (ui_kt_key < 0)
        ui_kt_on = ui_get(ENG_REFTONE, REFTONE_P_ON);
    ui_kt_key = k;
    ui_set(ENG_REFTONE, REFTONE_P_NOTE, (k - UI_KEY_C4) * 100);
    ui_set(ENG_REFTONE, REFTONE_P_ON, 1);
}

static void ui_key_tone_end(void)
{
    ui_set(ENG_REFTONE, REFTONE_P_ON, ui_kt_on);
    ui_set(ENG_REFTONE, REFTONE_P_NOTE, REFTONE_NOTE_SWARA);
    ui_kt_key = -1;
}

/* the keys from Sa up: Sa and Pa lit, Re Ga Ma Dha Ni dim; a key held lit */
static void ui_lights(uint32_t buttons, uint32_t held)
{
    uint32_t lit = held, dim = 0;
    int32_t sa = ui_sa_semi(), k;
    for (k = 0; k < NKEYS; k++) {
        int32_t rel = (k - UI_KEY_C4) - sa, sw = (rel % 12 + 12) % 12;
        if (rel < 0)
            continue;
        if (sw == SW_SA || sw == SW_PA)
            lit |= 1u << k;
        else if (sw == SW_RE || sw == SW_GA || sw == SW_MA || sw == SW_DHA || sw == SW_NI)
            dim |= 1u << k;
    }
    plat_lights(buttons, lit, 0u, dim, 1);
}

/* SAVE: the sound fades out first (the flash write stops it for ~12 ms: a click otherwise), then the write, then
 * the sound fades back in */
static uint32_t ui_save_at;                 /* when the fade has ended: write then (0: no save pending) */
static uint32_t ui_reset_hold_at;
static int ui_reset_pending, ui_reset_fired;
static void ui_save_request(void)
{
    app_hush = 1;
    ui_save_at = plat_ms() + 30u;
    if (!ui_save_at)
        ui_save_at = 1;
}

static void ui_reset_request(void)
{
    app_hush = 1;
    ui_reset_pending = 1;
    ui_save_at = plat_ms() + 30u;
    if (!ui_save_at)
        ui_save_at = 1;
    ui_say("RESET", "SAVING");
}

static void ui_save(void)
{
    ui_settings_t s;
    ui_save_at = 0;
    ui_settings_now(&s);
    if (plat_store_save(OBJ_SETTINGS, &s, sizeof s) == 0) {
        ui_kept = s;
        ui_say("SAVED", "");
    } else {
        ui_say("SAVE", "FAILED");
    }
    app_hush = 0;
}

static void ui_reset(void)
{
    ui_settings_t defaults;
    ui_save_at = 0;
    ui_reset_pending = 0;
    ui_settings_defaults(&defaults);
    if (plat_store_save(OBJ_SETTINGS, &defaults, sizeof defaults) == 0) {
        engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_ON, 0);
        engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_ON, 0);
        engine_set_param(ui_eng, ENG_TANPURA, TANPURA_P_MUTE, 0);
        engine_set_param(ui_eng, ENG_TANPURA2, TANPURA_P_MUTE, 0);
        engine_set_param(ui_eng, ENG_TAAL, TAAL_P_ON, 0);
        engine_set_param(ui_eng, ENG_TABLA, TABLA_P_STOP, 0);
        engine_set_param(ui_eng, ENG_REFTONE, REFTONE_P_ON, 0);
        ui_kt_key = -1;
        engine_set_param(ui_eng, ENG_REFTONE, REFTONE_P_NOTE, REFTONE_NOTE_SWARA);
        ui_settings_apply(&defaults);
        ui_kept = defaults;
        ui_unsaved = 0;
        ui_say("DEFAULTS", "RESTORED");
    } else {
        ui_say("RESET", "FAILED");
    }
    app_hush = 0;
    ui_dirty = 1;
}

static void ui_frame(void)
{
    uint32_t btn = plat_buttons(), pressed = btn & ~ui_btn_was, keys = plat_keys(), kp = keys & ~ui_keys_was;
    int sel = (btn >> B_SEL) & 1u, fx = (btn >> B_FX) & 1u, k;
    int reset_combo, preview_chord, preview_held;
    int32_t dsel, dalg, dpre, dk1, dk2, dk3, dk4;
    ui_btn_was = btn;
    ui_keys_was = keys;
    preview_chord = fx && ui_preview_keys(kp);
    preview_held = fx && ui_preview_keys(keys);
    ui_frames++;
    if (pressed & (1u << B_EDIT))
        ui_page = 1, ui_dirty = 1;
    if (pressed & (1u << B_HOME))
        ui_page = 0, ui_dirty = 1;
    if (pressed & (1u << B_ENV)) {              /* ENV: the jawari menu on T1, then T2 with each further press */
        if (ui_page == 2)
            ui_env_tan = !ui_env_tan;
        else
            ui_page = 2, ui_env_tan = 0;
        ui_dirty = 1;
    }
    reset_combo = !ui_page && (btn & ((1u << B_SEL) | (1u << B_SAVE))) == ((1u << B_SEL) | (1u << B_SAVE));
    if (reset_combo) {
        if (!ui_reset_hold_at) {
            ui_reset_hold_at = plat_ms();
            if (!ui_reset_hold_at)
                ui_reset_hold_at = 1u;
            ui_say("HOLD", "TO RESET");
        } else if (!ui_reset_fired && (int32_t)(plat_ms() - ui_reset_hold_at) >= 2000) {
            ui_reset_fired = 1;
            ui_reset_request();
        }
        if (ui_save_at && !ui_reset_pending)
            ui_save_at = 0, app_hush = 0;
    } else {
        if (ui_reset_hold_at && !ui_reset_fired)
            ui_say("RESET", "CANCELLED");
        ui_reset_hold_at = 0, ui_reset_fired = 0;
    }
    if ((pressed & (1u << B_SAVE)) && !ui_save_at && !reset_combo)
        ui_save_request();
    if (ui_save_at && (int32_t)(plat_ms() - ui_save_at) >= 0) {
        if (ui_reset_pending)
            ui_reset();
        else
            ui_save();
    }
    if (pressed & (1u << B_PLAY))
        ui_set(ENG_TAAL, TAAL_P_ON, !ui_get(ENG_TAAL, TAAL_P_ON));
    if (pressed & (1u << B_SEQ)) {               /* off, both, 2nd muted, 1st muted, off */
        int32_t tan_on = ui_get(ENG_TANPURA, TANPURA_P_ON);
        int32_t tan2_on = ui_get(ENG_TANPURA2, TANPURA_P_ON);
        int32_t mute1 = ui_get(ENG_TANPURA, TANPURA_P_MUTE), mute2 = ui_get(ENG_TANPURA2, TANPURA_P_MUTE);
        if (!tan_on || !tan2_on) {
            ui_set(ENG_TANPURA, TANPURA_P_ON, 1);
            ui_set(ENG_TANPURA2, TANPURA_P_ON, 1);
            ui_set(ENG_TANPURA, TANPURA_P_MUTE, 0);
            ui_set(ENG_TANPURA2, TANPURA_P_MUTE, 0);
        } else if (!mute1 && !mute2) {           /* both play: the 2nd muted */
            ui_set(ENG_TANPURA2, TANPURA_P_MUTE, 1);
        } else if (mute2 && !mute1) {            /* the 2nd plays again, the 1st muted */
            ui_set(ENG_TANPURA2, TANPURA_P_MUTE, 0);
            ui_set(ENG_TANPURA, TANPURA_P_MUTE, 1);
        } else {                                 /* the 1st muted, the 2nd playing: both off */
            ui_set(ENG_TANPURA, TANPURA_P_ON, 0);
            ui_set(ENG_TANPURA2, TANPURA_P_ON, 0);
            ui_set(ENG_TANPURA, TANPURA_P_MUTE, 0);
            ui_set(ENG_TANPURA2, TANPURA_P_MUTE, 0);
        }
    }
    if (pressed & (1u << B_ARP))
        ui_set(ENG_REFTONE, REFTONE_P_ON, !ui_get(ENG_REFTONE, REFTONE_P_ON));
    if (pressed & (1u << B_OCTDN)) {
        if (sel)
            ui_set(ENG_ALL, DSP_P_SA_CENTS, ui_sa_clamp(ui_get(ENG_ALL, DSP_P_SA_CENTS) - 1200));
        else if (ui_get(ENG_REFTONE, REFTONE_P_OCTAVE) > REFTONE_OCT_MIN)
            ui_set(ENG_REFTONE, REFTONE_P_OCTAVE, ui_get(ENG_REFTONE, REFTONE_P_OCTAVE) - 1);
    }
    if (pressed & (1u << B_OCTUP)) {
        if (sel)
            ui_set(ENG_ALL, DSP_P_SA_CENTS, ui_sa_clamp(ui_get(ENG_ALL, DSP_P_SA_CENTS) + 1200));
        else if (ui_get(ENG_REFTONE, REFTONE_P_OCTAVE) < REFTONE_OCT_MAX)
            ui_set(ENG_REFTONE, REFTONE_P_OCTAVE, ui_get(ENG_REFTONE, REFTONE_P_OCTAVE) + 1);
    }
    if (preview_chord) {
        int32_t oct = ui_pluck_cents();
        for (k = UI_FX_KEY_LO; k <= UI_FX_KEY_HI; k++)
            if ((kp >> k & 1u) && !ui_get(ENG_TANPURA, TANPURA_P_ON) && !ui_get(ENG_TANPURA2, TANPURA_P_ON))
                engine_tanpura_preview(ui_eng, (k - UI_KEY_C4) * 100 + oct);
    }
    if (kp && !preview_chord) {                  /* a key: the tone there, SEL or not (the last key pressed wins) */
        for (k = NKEYS - 1; k >= 0; k--)
            if (kp >> k & 1u)
                break;
        ui_key_tone(k);
    } else if (ui_kt_key >= 0 && !(keys >> ui_kt_key & 1u)) {
        if (keys && !preview_held) {            /* released, another still held: the tone goes there */
            for (k = 0; k < NKEYS && !(keys >> k & 1u); k++)
                ;
            ui_key_tone(k);
        } else
            ui_key_tone_end();
    }
    /* every encoder is read on every frame: plat_enc counts the turns since the last read */
    dsel = plat_enc(EN_SELECT), dalg = plat_enc(EN_ALGO), dpre = plat_enc(EN_PRESET);
    dk1 = plat_enc(EN_K1), dk2 = plat_enc(EN_K2), dk3 = plat_enc(EN_K3), dk4 = plat_enc(EN_K4);
    if (ui_page == 1) {
        if (dsel)
            ui_row = clamp(ui_row + dsel, 0, NROWS - 1), ui_dirty = 1;
        if (dpre)
            ui_edit_step(ui_row, dpre);
    } else if (ui_page == 0) {
        if (dsel)
            ui_set(ENG_TAAL, TAAL_P_MPM, ui_get(ENG_TAAL, TAAL_P_MPM) + (sel ? 10 : 1) * dsel);
        if (dpre)                               /* the taal, round the list */
            ui_set(ENG_TAAL, TAAL_P_TAAL, ((ui_get(ENG_TAAL, TAAL_P_TAAL) + dpre) % taal_count() + taal_count()) % taal_count());
    }
    if (ui_page == 2) {                         /* the jawari menu: K1..K4 are the four string groups */
        ui_jawari_knob(TANPURA_G_FIRST, dk1);
        ui_jawari_knob(TANPURA_G_EXTRA, dk2);
        ui_jawari_knob(TANPURA_G_SA, dk3);
        ui_jawari_knob(TANPURA_G_KHARAJ, dk4);
    } else {
        if (dk1)
            ui_set(ENG_MIXER, MIX_P_LEVEL + MIX_TABLA, clamp(ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TABLA) + 5 * dk1, 0, 100));
        if (dk2)
            ui_set(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA, clamp(ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA) + 5 * dk2, 0, 100));
        if (dk3)
            ui_set(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA2, clamp(ui_get(ENG_MIXER, MIX_P_LEVEL + MIX_TANPURA2) + 5 * dk3, 0, 100));
        if (dk4)
            ui_set(ENG_REFTONE, REFTONE_P_VOLUME, ui_get(ENG_REFTONE, REFTONE_P_VOLUME) + 5 * dk4);
        if (dalg) {                             /* Sa, on EDIT too (there SELECT moves the rows) */
            if (sel)
                ui_set(ENG_ALL, DSP_P_SA_CENTS, ui_sa_clamp(ui_get(ENG_ALL, DSP_P_SA_CENTS) + dalg));
            else
                ui_sa_semitones(dalg);
        }
    }
    {
        ui_settings_t now;
        int u;
        ui_settings_now(&now);
        u = !ui_same(&now, &ui_kept);
        if (u != ui_unsaved)
            ui_unsaved = u, ui_dirty = 1;
    }
    ui_lights(((ui_get(ENG_TANPURA, TANPURA_P_ON) || ui_get(ENG_TANPURA2, TANPURA_P_ON)) ? 1u << B_SEQ : 0u)
              | (ui_get(ENG_REFTONE, REFTONE_P_ON) && ui_kt_key < 0 ? 1u << B_ARP : 0u)
              | (ui_get(ENG_TAAL, TAAL_P_ON) ? LED_PLAY_GREEN : 0u) | (ui_page == 1 ? 1u << B_EDIT : 0u)
              | (ui_page == 2 ? 1u << B_ENV : 0u)
              | (ui_unsaved ? 1u << B_SAVE : 0u), keys);
    if (ui_dirty || ui_frames % 30u == 0 || (ui_msg_until && plat_ms() >= ui_msg_until)) {
        if (ui_msg_until && plat_ms() >= ui_msg_until)
            ui_msg_until = 0;
        ui_draw_all();
    } else if (!ui_page && (ui_get(ENG_TAAL, TAAL_P_ON) ? ui_get(ENG_TAAL, TAAL_P_MATRA) : -1) != ui_drawn_matra) {
        ui_taal();                               /* a new matra: the taal's strip alone, at once */
    }
}
