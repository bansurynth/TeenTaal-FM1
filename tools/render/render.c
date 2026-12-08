/* render — host tool: run the engine (the same DSP as the firmware) through a scenario and write a WAV.
 *
 *   build-host/render OUT.wav SECONDS [EVENT ...]
 *   build-host/render renders/step-1/sa.wav 6 0:sa=C#3 0:ref.on=1
 *
 * Events: tools/common/scen.h. Prints the peak level, the clips and the tone's frequency. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "tools/common/scen.h"
#include "tools/common/modal_snap.h"

int main(int argc, char **argv)
{
    static scen_run_t r;
    scen_ev_t *ev;
    int32_t *lr;
    uint32_t frames, f;
    double secs, peak = 0;
    int i, nev = 0, modal_limit = -1;
    if (argc < 3) {
        fprintf(stderr, "usage: render OUT.wav SECONDS [--modal-lock=CENTS] [T:name=value ...]\n");
        return 2;
    }
    secs = atof(argv[2]);
    if (secs <= 0 || secs > 600) {
        fprintf(stderr, "render: SECONDS 0..600\n");
        return 2;
    }
    ev = calloc((size_t)(argc > 3 ? argc - 3 : 1), sizeof *ev);
    for (i = 3; i < argc; i++) {
        if (!strncmp(argv[i], "--modal-lock=", 13)) {
            char *end;
            long value = strtol(argv[i] + 13, &end, 10);
            if (modal_limit >= 0 || *end || value < 0 || value > 50) {
                fprintf(stderr, "render: --modal-lock must be specified once, from 0 to 50 cents\n");
                free(ev);
                return 2;
            }
            modal_limit = (int)value;
        } else if (scen_parse(argv[i], &ev[nev])) {
            free(ev);
            return 2;
        } else
            nev++;
    }
    frames = scen_frames(secs);
    lr = malloc((size_t)frames * 2u * sizeof *lr);
    if (!ev || !lr)
        return 1;
    scen_start(&r, ev, nev);
    for (f = 0; f < frames; f += SCEN_PLAT_BLOCK) {
        r.frame = f;
        scen_apply_due(&r);
        if (f == 0 && modal_limit >= 0) {
            modal_snap_result_t result = {0};
            if (modal_snap_apply(&r.eng, modal_limit, &result)) {
                fprintf(stderr, "render: modal lock requires T1 Pa and T2 Ni and ordered, finite modes\n");
                free(lr);
                free(ev);
                return 2;
            }
            printf("modal lock: T1 %+d/T2 %+d cents before correction; %d/%d pairs, "
                   "RMS gap %.3f cents, max pair error %.3f -> %.4f cents, "
                   "max mode retune %.3f, total mode shift RMS/max %.3f/%.3f cents\n",
                   result.pa_shift_cents, result.ni_shift_cents,
                   result.matched_pairs, result.candidate_pairs,
                   result.rms_pair_error_before_cents, result.max_pair_error_before_cents,
                   result.max_pair_error_after_cents, result.max_mode_shift_cents,
                   result.rms_total_mode_shift_cents, result.max_total_mode_shift_cents);
        }
        engine_render(&r.eng, lr + 2u * f, SCEN_PLAT_BLOCK, r.master);
    }
    for (f = 0; f < 2u * frames; f++)
        if (fabs((double)lr[f]) > peak)
            peak = fabs((double)lr[f]);
    if (wav_write(argv[1], lr, frames)) {
        fprintf(stderr, "render: cannot write %s\n", argv[1]);
        return 1;
    }
    printf("%s: %.2f s, peak %.1f dBFS, %u clipped, tone at the end %.3f Hz (%s)\n", argv[1],
           (double)frames / SCEN_FS_EXACT, peak > 0 ? 20 * log10(peak / DSP_Q23_MAX) : -999.0, r.eng.mixer.clips,
           (double)reftone_hz(&r.eng.reftone), tuning_swara_name(r.eng.reftone.swara));
    free(lr);
    free(ev);
    return 0;
}
