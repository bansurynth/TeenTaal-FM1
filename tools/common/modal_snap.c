#include "tools/common/modal_snap.h"

#include <float.h>
#include <stdlib.h>

#include "fastmath.h"

static float mode_hz(const tstring_t *string, int mode)
{
    return string->m[mode].pad * TANPURA_FS / (2.0f * FM_PI);
}

static float cents_between(float a, float b)
{
    return 1200.0f * fm_log2f(a / b);
}

int modal_snap_apply(engine_t *engine, int max_shift_cents, modal_snap_result_t *result)
{
    float initial_pa[TSTRING_MAXM], initial_ni[TSTRING_MAXM];
    float best_rms = FLT_MAX;
    int best_shift = 0, shift, i, current_pa_fine, current_ni_fine;
    int total_modes = 0;
    float total_shift_sq = 0.0f;
    tstring_t *pa, *ni;

    if (!engine || !result || max_shift_cents < 0 || max_shift_cents > 50 ||
        engine->tanpura.first != SW_PA || engine->tanpura2.first != SW_NI)
        return -1;

    engine_tanpura_take(engine);
    pa = &engine->tanpura.str[0];
    ni = &engine->tanpura2.str[0];
    current_pa_fine = engine->tanpura.fine[0];
    current_ni_fine = engine->tanpura2.fine[0];
    if (current_pa_fine - max_shift_cents < -50 || current_pa_fine + max_shift_cents > 50 ||
        current_ni_fine - max_shift_cents < -50 || current_ni_fine + max_shift_cents > 50)
        return -1;
    for (i = 0; i < pa->c.M; i++)
        initial_pa[i] = mode_hz(pa, i);
    for (i = 0; i < ni->c.M; i++)
        initial_ni[i] = mode_hz(ni, i);

    for (shift = -max_shift_cents; shift <= max_shift_cents; shift++) {
        modal_snap_result_t candidate;
        tanpura_set_param(&engine->tanpura, TANPURA_P_FINE, current_pa_fine + shift);
        tanpura_set_param(&engine->tanpura2, TANPURA_P_FINE, current_ni_fine - shift);
        engine_tanpura_take(engine);
        pa = &engine->tanpura.str[0];
        ni = &engine->tanpura2.str[0];
        if (modal_snap_measure(pa, ni, &candidate))
            return -1;
        if (candidate.rms_pair_error_before_cents < best_rms ||
            (candidate.rms_pair_error_before_cents == best_rms && abs(shift) < abs(best_shift))) {
            best_rms = candidate.rms_pair_error_before_cents;
            best_shift = shift;
        }
    }

    if (current_pa_fine + best_shift < -50 || current_pa_fine + best_shift > 50 ||
        current_ni_fine - best_shift < -50 || current_ni_fine - best_shift > 50)
        return -1;
    tanpura_set_param(&engine->tanpura, TANPURA_P_FINE, current_pa_fine + best_shift);
    tanpura_set_param(&engine->tanpura2, TANPURA_P_FINE, current_ni_fine - best_shift);
    engine_tanpura_take(engine);
    pa = &engine->tanpura.str[0];
    ni = &engine->tanpura2.str[0];
    if (modal_snap_apply_current(pa, ni, result))
        return -1;
    result->pa_shift_cents = best_shift;
    result->ni_shift_cents = -best_shift;

    result->rms_total_mode_shift_cents = 0.0f;
    result->max_total_mode_shift_cents = 0.0f;
    for (i = 0; i < pa->c.M; i++) {
        float shift_cents = fm_fabsf(cents_between(mode_hz(pa, i), initial_pa[i]));
        total_shift_sq += shift_cents * shift_cents;
        total_modes++;
        if (shift_cents > result->max_total_mode_shift_cents)
            result->max_total_mode_shift_cents = shift_cents;
    }
    for (i = 0; i < ni->c.M; i++) {
        float shift_cents = fm_fabsf(cents_between(mode_hz(ni, i), initial_ni[i]));
        total_shift_sq += shift_cents * shift_cents;
        total_modes++;
        if (shift_cents > result->max_total_mode_shift_cents)
            result->max_total_mode_shift_cents = shift_cents;
    }
    result->rms_total_mode_shift_cents = fm_sqrtf(total_shift_sq / (float)total_modes);
    return 0;
}
