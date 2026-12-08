/* engine.c — see engine.h */
#include "mixer/engine.h"
#include "mixer/modal_snap.h"
#include "dsp/sine.h"

void engine_init(engine_t *e)
{
    int j;
    sine_init();
    tanpura_config_t cfg;
    tanpura_init(&e->tanpura, 0);
    tanpura_attach_preview(&e->tanpura, &e->preview);
    tanpura_default_config(&cfg);
    cfg.seed ^= 0x9E3779B9u;                     /* its own irregularity */
    cfg.model_kc = ENGINE_TAN2_THREAD_STIFFNESS_N_M;
    tanpura_init(&e->tanpura2, &cfg);
    for (j = 0; j < TANPURA_NGRP; j++)
        tanpura_set_param(&e->tanpura2, TANPURA_P_JAWARI + j,
                          ENGINE_TANPURA2_JAWARI_DEF);
    tanpura_set_param(&e->tanpura2, TANPURA_P_FIRST, ENGINE_TAN2_FIRST);
    tanpura_set_param(&e->tanpura2, TANPURA_P_PHASE, ENGINE_TAN2_PHASE);
    tanpura_set_param(&e->tanpura2, TANPURA_P_DELAY, ENGINE_TAN2_DELAY);
    e->tan_on = 0, e->tan2_on = 0;
    tabla_init(&e->tabla, 0);
    taal_init(&e->taal, 0);
    reftone_init(&e->reftone, 0);
    mixer_init(&e->mixer);
    mixer_set_param(&e->mixer, MIX_P_LEVEL + MIX_TANPURA, ENGINE_TANPURA_VOLUME_DEF);
    mixer_set_param(&e->mixer, MIX_P_LEVEL + MIX_TANPURA2, ENGINE_TANPURA2_VOLUME_DEF);
    e->muted = 0;
    e->modal_lock_enabled = e->modal_lock_dirty = e->modal_lock_active = e->modal_lock_error = 0;
}

/* the jawari of each tanpura is its own: TANPURA_P_JAWARI + group, never forwarded between the two */
static int is_jawari(int id)
{
    return id >= TANPURA_P_JAWARI && id < TANPURA_P_JAWARI + TANPURA_NGRP;
}

static void modal_lock_mark_dirty(engine_t *e, int target, int id)
{
    int tanpura_param = id == TANPURA_P_FIRST || id == TANPURA_P_FINE ||
                        id == TANPURA_P_EXTRA || is_jawari(id);
    if (!e->modal_lock_enabled)
        return;
    if ((target == ENG_ALL && (id == DSP_P_SA_CENTS || id == DSP_P_A4_DHZ)) ||
        ((target == ENG_ALL || target == ENG_TANPURA || target == ENG_TANPURA2) && tanpura_param))
        e->modal_lock_dirty = 1;
}

static int modal_lock_profile_matches(const engine_t *e)
{
    return e->tanpura.tuning.sa_cents == -800 && e->tanpura.tuning.a4_dhz == 4400 &&
           e->tanpura.first == SW_PA && e->tanpura2.first == SW_NI &&
           e->tanpura.fine[0] == 0 && e->tanpura2.fine[0] == 0 &&
           e->tanpura.extra == -1 && e->tanpura2.extra == -1 &&
           e->tanpura.jawari[TANPURA_G_FIRST] == 6 &&
           e->tanpura2.jawari[TANPURA_G_FIRST] == 1;
}

void engine_modal_lock_enable_10c(engine_t *e)
{
    if (e) {
        e->modal_lock_enabled = 1;
        e->modal_lock_dirty = 1;
    }
}

void engine_set_param(engine_t *e, int target, int id, int32_t v)
{
    modal_lock_mark_dirty(e, target, id);
    if (target == ENG_ALL || target == ENG_TANPURA) {
        tanpura_set_param(&e->tanpura, id, v);
        if (id == TANPURA_P_ON) {
            e->tan_on = v != 0;
        } else if (id != TANPURA_P_FIRST && id != TANPURA_P_PHASE && id != TANPURA_P_EXTRA && id != TANPURA_P_MUTE
                   && id != TANPURA_P_DELAY && id != TANPURA_P_FINE && !is_jawari(id)) {
            tanpura_set_param(&e->tanpura2, id, v);
        }
    }
    if (target == ENG_TANPURA2) {
        if (id == TANPURA_P_ON) {
            e->tan2_on = v != 0;
            tanpura_set_param(&e->tanpura2, id, e->tan2_on);
        } else if (id == TANPURA_P_FIRST || id == TANPURA_P_PHASE || id == TANPURA_P_EXTRA || id == TANPURA_P_MUTE
                   || id == TANPURA_P_DELAY || id == TANPURA_P_FINE || is_jawari(id))
            tanpura_set_param(&e->tanpura2, id, v);
    }
    if (target == ENG_ALL || target == ENG_TABLA)
        tabla_set_param(&e->tabla, id, v);
    if (target == ENG_ALL || target == ENG_REFTONE)
        reftone_set_param(&e->reftone, id, v);
    if (target == ENG_MIXER)
        mixer_set_param(&e->mixer, id, v);
    if (target == ENG_TAAL)
        taal_set_param(&e->taal, id, v);
}

int32_t engine_get_param(const engine_t *e, int target, int id)
{
    if (target == ENG_MIXER)
        return id >= MIX_P_LEVEL && id < MIX_P_LEVEL + MIX_NSRC ? e->mixer.level[id - MIX_P_LEVEL] : 0;
    if (target == ENG_TANPURA)
        return tanpura_get_param(&e->tanpura, id);
    if (target == ENG_TANPURA2)
        return id == TANPURA_P_ON ? e->tan2_on : tanpura_get_param(&e->tanpura2, id);
    if (target == ENG_TABLA)
        return tabla_get_param(&e->tabla, id);
    if (target == ENG_TAAL)
        return taal_get_param(&e->taal, id);
    return reftone_get_param(&e->reftone, id);   /* the shared tuning (the same in every module) and the tone */
}

void engine_tanpura_take(engine_t *e)
{
    if (e->modal_lock_enabled && e->modal_lock_dirty) {
        modal_snap_result_t result;
        tanpura_set_modal_pitch_offset(&e->tanpura, 0);
        tanpura_set_modal_pitch_offset(&e->tanpura2, 0);
        tanpura_take(&e->tanpura);
        tanpura_take(&e->tanpura2);
        e->modal_lock_active = 0;
        e->modal_lock_error = 0;
        if (modal_lock_profile_matches(e)) {
            tanpura_set_modal_pitch_offset(&e->tanpura, 5);
            tanpura_set_modal_pitch_offset(&e->tanpura2, -5);
            tanpura_take(&e->tanpura);
            tanpura_take(&e->tanpura2);
            if (modal_snap_apply_current(&e->tanpura.str[0], &e->tanpura2.str[0], &result) == 0)
                e->modal_lock_active = 1;
            else {
                e->modal_lock_error = 1;
                tanpura_set_modal_pitch_offset(&e->tanpura, 0);
                tanpura_set_modal_pitch_offset(&e->tanpura2, 0);
                tanpura_take(&e->tanpura);
                tanpura_take(&e->tanpura2);
            }
        }
        e->modal_lock_dirty = 0;
        return;
    }
    tanpura_take(&e->tanpura);
    tanpura_take(&e->tanpura2);
}

void engine_tanpura_preview(engine_t *e, int32_t cents_above_c4)
{
    if (!e->tan_on && !e->tan2_on)
        tanpura_preview(&e->tanpura, cents_above_c4);
}

void engine_tanpura_render(engine_t *e, int32_t *tan, uint32_t n)
{
    uint32_t k;
    for (k = 0; k < n; k++)
        tan[k] = 0;
    for (k = 0; k + DSP_BLOCK <= n; k += DSP_BLOCK)
        tanpura_render(&e->tanpura, tan + k, DSP_BLOCK);
}

void engine_tanpura2_render(engine_t *e, int32_t *tan2, uint32_t n)
{
    uint32_t k;
    for (k = 0; k < n; k++)
        tan2[k] = 0;
    for (k = 0; k + DSP_BLOCK <= n; k += DSP_BLOCK)
        tanpura_render(&e->tanpura2, tan2 + k, DSP_BLOCK);
}

void engine_render_with(engine_t *e, int32_t *lr, uint32_t n, uint32_t master_q12, const int32_t *tan, const int32_t *tan2)
{
    int32_t *const src[MIX_NSRC] = {e->buf[MIX_TANPURA], e->buf[MIX_TABLA], e->buf[MIX_REFTONE], e->buf[MIX_TANPURA2]};
    uint32_t k;
    int i, s;
    if (e->muted) {
        for (k = 0; k < 2u * n; k++)
            lr[k] = 0;
        return;
    }
    for (k = 0; k + DSP_BLOCK <= n; k += DSP_BLOCK) {
        for (s = 0; s < MIX_NSRC; s++)
            for (i = 0; i < DSP_BLOCK; i++)
                e->buf[s][i] = 0;
        for (i = 0; i < DSP_BLOCK; i++) {
            e->buf[MIX_TANPURA][i] = tan[k + (uint32_t)i] * 3 / 4;
            e->buf[MIX_TANPURA2][i] = tan2[k + (uint32_t)i] * 3 / 4;
        }
        {
            taal_event_t ev[16];
            int ne = taal_advance(&e->taal, DSP_BLOCK, ev, 16), j;
            for (j = 0; j < ne; j++)
                tabla_trigger(&e->tabla, ev[j].stroke, ev[j].dynamic, ev[j].offset);
        }
        tabla_render(&e->tabla, e->buf[MIX_TABLA], DSP_BLOCK);
        reftone_render(&e->reftone, e->buf[MIX_REFTONE], DSP_BLOCK);
        mixer_render(&e->mixer, src, lr + 2u * k, DSP_BLOCK, master_q12);
    }
    for (; k < n; k++)             /* (n not a multiple of DSP_BLOCK: the rest silent; never on the FM-1) */
        lr[2u * k] = lr[2u * k + 1] = 0;
}

void engine_render(engine_t *e, int32_t *lr, uint32_t n, uint32_t master_q12)
{
    if (e->muted) {
        engine_render_with(e, lr, n, master_q12, e->tan, e->tan2);
        return;
    }
    engine_tanpura_take(e);
    engine_tanpura_render(e, e->tan, n);
    engine_tanpura2_render(e, e->tan2, n);
    engine_render_with(e, lr, n, master_q12, e->tan, e->tan2);
}

void engine_panic(engine_t *e)
{
    e->muted = 1;
}
