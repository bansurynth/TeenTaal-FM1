#pragma once

#include "tanpura/tstring.h"

typedef struct {
    int pa_shift_cents;
    int ni_shift_cents;
    int candidate_pairs;
    int matched_pairs;
    float rms_pair_error_before_cents;
    float max_pair_error_before_cents;
    float max_pair_error_after_cents;
    float max_mode_shift_cents;
    float rms_total_mode_shift_cents;
    float max_total_mode_shift_cents;
} modal_snap_result_t;

int modal_snap_measure(const tstring_t *pa, const tstring_t *ni, modal_snap_result_t *result);
int modal_snap_apply_current(tstring_t *pa, tstring_t *ni, modal_snap_result_t *result);
