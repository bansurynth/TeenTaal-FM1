#pragma once

#include "mixer/engine.h"
#include "mixer/modal_snap.h"

/* Host-only audition: tune Pa/Ni before selectively matching their modal families. */
int modal_snap_apply(engine_t *engine, int max_shift_cents, modal_snap_result_t *result);
