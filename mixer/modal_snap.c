#include "mixer/modal_snap.h"

#include <float.h>
#include "fastmath.h"
#include "tanpura/tanpura.h"

typedef struct {
    int pa_mode;
    int ni_mode;
    float error_cents;
} mode_pair_t;

typedef struct {
    int pa_num;
    int ni_num;
} mode_family_t;

enum { MAX_CANDIDATES = TSTRING_MAXM };

static const mode_family_t families[] = {
    {5, 4}, {19, 15}, {24, 19}, {43, 34}, {67, 53}
};

static int finite_float(float x)
{
    return x == x && x <= FLT_MAX && x >= -FLT_MAX;
}

static void result_clear(modal_snap_result_t *result)
{
    result->pa_shift_cents = 0;
    result->ni_shift_cents = 0;
    result->candidate_pairs = 0;
    result->matched_pairs = 0;
    result->rms_pair_error_before_cents = 0.0f;
    result->max_pair_error_before_cents = 0.0f;
    result->max_pair_error_after_cents = 0.0f;
    result->max_mode_shift_cents = 0.0f;
    result->rms_total_mode_shift_cents = 0.0f;
    result->max_total_mode_shift_cents = 0.0f;
}

static float mode_hz(const tstring_t *string, int mode)
{
    return string->m[mode].pad * TANPURA_FS / (2.0f * FM_PI);
}

static float cents_between(float a, float b)
{
    return 1200.0f * fm_log2f(a / b);
}

static int candidate_pairs(const tstring_t *pa, const tstring_t *ni, mode_pair_t *candidates,
                           int *candidate_count, int *matched, float *rms_error, float *max_error)
{
    uint8_t used_pa[TSTRING_MAXM] = {0}, used_ni[TSTRING_MAXM] = {0};
    int count = 0, selected = 0, family;
    float sum_sq = 0.0f, max_abs = 0.0f;

    if (!pa || !ni || pa->c.M <= 0 || ni->c.M <= 0 ||
        pa->c.M > TSTRING_MAXM || ni->c.M > TSTRING_MAXM)
        return -1;

    for (family = 0; family < (int)(sizeof families / sizeof families[0]); family++) {
        int q, max_q = pa->c.M / families[family].pa_num;
        int ni_max_q = ni->c.M / families[family].ni_num;
        if (ni_max_q < max_q)
            max_q = ni_max_q;
        for (q = 1; q <= max_q; q++) {
            mode_pair_t *pair;
            if (count >= MAX_CANDIDATES)
                return -1;
            pair = &candidates[count++];
            pair->pa_mode = families[family].pa_num * q - 1;
            pair->ni_mode = families[family].ni_num * q - 1;
            pair->error_cents = cents_between(mode_hz(pa, pair->pa_mode),
                                              mode_hz(ni, pair->ni_mode));
            if (!finite_float(pair->error_cents))
                return -1;
        }
    }

    {
        int i, j;
        for (i = 0; i < count; i++)
            for (j = i + 1; j < count; j++)
                if (fm_fabsf(candidates[j].error_cents) < fm_fabsf(candidates[i].error_cents)) {
                    mode_pair_t tmp = candidates[i];
                    candidates[i] = candidates[j];
                    candidates[j] = tmp;
                }
    }

    {
        int i;
        for (i = 0; i < count; i++) {
            mode_pair_t *pair = &candidates[i];
            float abs_error = fm_fabsf(pair->error_cents);
            if (used_pa[pair->pa_mode] || used_ni[pair->ni_mode])
                continue;
            used_pa[pair->pa_mode] = 1;
            used_ni[pair->ni_mode] = 1;
            sum_sq += pair->error_cents * pair->error_cents;
            if (abs_error > max_abs)
                max_abs = abs_error;
            candidates[selected++] = *pair;
        }
    }

    *candidate_count = count;
    *matched = selected;
    *rms_error = selected ? fm_sqrtf(sum_sq / (float)selected) : FLT_MAX;
    *max_error = max_abs;
    return 0;
}

int modal_snap_measure(const tstring_t *pa, const tstring_t *ni, modal_snap_result_t *result)
{
    mode_pair_t pairs[MAX_CANDIDATES];
    int candidate_count, matched;

    if (!result)
        return -1;
    result_clear(result);
    if (candidate_pairs(pa, ni, pairs, &candidate_count, &matched,
                        &result->rms_pair_error_before_cents,
                        &result->max_pair_error_before_cents) || !matched)
        return -1;
    result->candidate_pairs = candidate_count;
    result->matched_pairs = matched;
    return 0;
}

static int retune_mode(tmode_t *mode, float theta)
{
    float h = fm_sinf(0.5f * theta);
    float g = fm_sinf(0.5f * (FM_PI - theta));
    float bh = mode->b * h * g, q = bh * bh, sq = q < 1.0f ? fm_sqrtf(1.0f - q) : 0.0f;
    float t = q < 1.0f ? 2.0f * q / (1.0f + sq) : 2.0f;
    float omR = (2.0f * mode->b * g * g + t) / (mode->b + 2.0f), R = 1.0f - omR;
    float omR2 = omR * omR, den = omR2 + 4.0f * R * g * g;
    float a = (omR2 + 4.0f * R * h * h) / den;
    float c2j = 2.0f / (1.0f + a + mode->b), scale;
    if (!finite_float(c2j) || c2j <= 0.0f || !finite_float(mode->c2j) || mode->c2j <= 0.0f)
        return -1;
    scale = c2j / mode->c2j;
    mode->a = a;
    mode->c2j = c2j;
    mode->eb *= scale;
    mode->ec *= scale;
    mode->gej *= scale;
    mode->pad = theta;
    return 0;
}

static int retune_string(tstring_t *string)
{
    float thbb = 0.0f, thbc = 0.0f, thcc = 0.0f, gbe = 0.0f, gce = 0.0f, th;
    int i;
    for (i = 0; i < string->c.M; i++) {
        const tmode_t *mode = &string->m[i];
        thbb += mode->gb * mode->eb;
        thbc += mode->gb * mode->ec;
        thcc += mode->gc * mode->ec;
        gbe += mode->gb * mode->gej;
        gce += mode->gc * mode->gej;
        if (!finite_float(mode->a) || !finite_float(mode->c2j) || !finite_float(mode->pad))
            return -1;
        if (i > 0 && mode->pad <= string->m[i - 1].pad)
            return -1;
    }
    string->c.thbc = thbc;
    string->c.thcc = thcc;
    string->c.vden = 1.0f / (1.0f + string->c.phic * thcc);
    string->c.bc = string->c.phic * thbc * string->c.vden;
    string->c.gbe = gbe;
    string->c.gce = gce;
    th = thbb - string->c.bc * thbc;
    string->c.ph = 0.5f * th * string->c.kb;
    string->c.inv1ph = 1.0f / (1.0f + string->c.ph);
    string->c.inv21ph = 0.5f * string->c.inv1ph;
    string->c.invth = 1.0f / th;
    return finite_float(string->c.invth) ? 0 : -1;
}

int modal_snap_apply_current(tstring_t *pa, tstring_t *ni, modal_snap_result_t *result)
{
    mode_pair_t pairs[MAX_CANDIDATES];
    float initial_pa[TSTRING_MAXM], initial_ni[TSTRING_MAXM];
    float pa_target[TSTRING_MAXM], ni_target[TSTRING_MAXM];
    uint8_t pa_changed[TSTRING_MAXM] = {0}, ni_changed[TSTRING_MAXM] = {0};
    int candidate_count, matched, i, total_modes = 0;
    float total_shift_sq = 0.0f;

    if (!result)
        return -1;
    result_clear(result);
    if (!pa || !ni || pa->c.M <= 0 || ni->c.M <= 0 ||
        pa->c.M > TSTRING_MAXM || ni->c.M > TSTRING_MAXM ||
        candidate_pairs(pa, ni, pairs, &candidate_count, &matched,
                        &result->rms_pair_error_before_cents,
                        &result->max_pair_error_before_cents) || !matched)
        return -1;

    result->candidate_pairs = candidate_count;
    result->matched_pairs = matched;
    for (i = 0; i < pa->c.M; i++)
        initial_pa[i] = pa_target[i] = pa->m[i].pad;
    for (i = 0; i < ni->c.M; i++)
        initial_ni[i] = ni_target[i] = ni->m[i].pad;

    for (i = 0; i < matched; i++) {
        mode_pair_t pair = pairs[i];
        float pa_hz = mode_hz(pa, pair.pa_mode), ni_hz = mode_hz(ni, pair.ni_mode);
        float target_hz = fm_sqrtf(pa_hz * ni_hz);
        float target_theta = target_hz * (2.0f * FM_PI / TANPURA_FS);
        float pa_shift = fm_fabsf(cents_between(target_hz, pa_hz));
        float ni_shift = fm_fabsf(cents_between(target_hz, ni_hz));
        if (pa_changed[pair.pa_mode] || ni_changed[pair.ni_mode] ||
            !finite_float(target_theta) || target_theta <= 0.0f)
            return -1;
        pa_changed[pair.pa_mode] = ni_changed[pair.ni_mode] = 1;
        pa_target[pair.pa_mode] = ni_target[pair.ni_mode] = target_theta;
        if (pa_shift > result->max_mode_shift_cents)
            result->max_mode_shift_cents = pa_shift;
        if (ni_shift > result->max_mode_shift_cents)
            result->max_mode_shift_cents = ni_shift;
    }

    for (i = 1; i < pa->c.M; i++)
        if (pa_target[i] <= pa_target[i - 1])
            return -1;
    for (i = 1; i < ni->c.M; i++)
        if (ni_target[i] <= ni_target[i - 1])
            return -1;

    for (i = 0; i < pa->c.M; i++)
        if (pa_changed[i] && retune_mode(&pa->m[i], pa_target[i]))
            return -1;
    for (i = 0; i < ni->c.M; i++)
        if (ni_changed[i] && retune_mode(&ni->m[i], ni_target[i]))
            return -1;
    if (retune_string(pa) || retune_string(ni))
        return -1;

    for (i = 0; i < matched; i++) {
        float error = fm_fabsf(cents_between(mode_hz(pa, pairs[i].pa_mode),
                                             mode_hz(ni, pairs[i].ni_mode)));
        if (error > result->max_pair_error_after_cents)
            result->max_pair_error_after_cents = error;
    }
    for (i = 0; i < pa->c.M; i++) {
        float shift_cents = fm_fabsf(cents_between(mode_hz(pa, i),
                                                   initial_pa[i] * TANPURA_FS / (2.0f * FM_PI)));
        total_shift_sq += shift_cents * shift_cents;
        total_modes++;
        if (shift_cents > result->max_total_mode_shift_cents)
            result->max_total_mode_shift_cents = shift_cents;
    }
    for (i = 0; i < ni->c.M; i++) {
        float shift_cents = fm_fabsf(cents_between(mode_hz(ni, i),
                                                   initial_ni[i] * TANPURA_FS / (2.0f * FM_PI)));
        total_shift_sq += shift_cents * shift_cents;
        total_modes++;
        if (shift_cents > result->max_total_mode_shift_cents)
            result->max_total_mode_shift_cents = shift_cents;
    }
    result->rms_total_mode_shift_cents = fm_sqrtf(total_shift_sq / (float)total_modes);
    return 0;
}
