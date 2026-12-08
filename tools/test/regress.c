/* regress — host regression tests of the audio path (tools/test/run_tests.sh), on the model of Felucca's
 * tests/regress.c:
 *   - golden: FNV-1a 64 of each scenario's samples against tools/test/golden.txt
 *   - cpu: host instructions per sample (perf_event_open) against tools/test/cpu_baseline.txt, +25 % allowed,
 *     and the estimated cost on the FM-1 against the budget (CLAUDE.md §6)
 *   - checks: the tone's frequency against an independent double-precision reference, its harmonics, no
 *     clicks (sample-to-sample step bounded by a sine's steepest slope), silence where there must be silence
 * GOLDEN_UPDATE=1 rewrites golden.txt (only for an intended change of the sound), BUDGET_UPDATE=1 the baseline. */
#define _GNU_SOURCE
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#if defined(__linux__)
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <linux/perf_event.h>
#endif
#include "tools/common/scen.h"
#include "tools/common/modal_snap.h"
#include "dsp/tuning.h"
#include "tanpura/parameters.h"

/* host instructions -> FM-1 cycles: target instructions ~0.8 x host (step 0 disassembly), ~1.5 cycles each
 * (an estimate until a device measurement: PROGRESS.md step 0) */
#define TARGET_CYCLES_PER_HOST_INSTR 1.2
#define FM1_CYCLES_PER_SAMPLE (360e6 / SCEN_FS_EXACT)
#define BUDGET_TAAL_REFTONE_MIXER_PCT 5.0     /* CLAUDE.md §6: taal, reftone and mixer together */
#define BUDGET_TABLA_PCT 30.0                 /* CLAUDE.md §6: the tabla, on the first core */

typedef struct {
    const char *name;
    double seconds;
    const char *ev[48];
    double f_expect;           /* the tone's frequency over [1 s, end) (0: not checked) */
    double f_max;              /* the highest frequency in the scenario, for the click bound (0: silent) */
    double silent_from;        /* from this time on, exact silence (<0: not checked) */
    int tanpura;               /* a tanpura scenario: its cost is estimated from its mode counts (see tanpura_pct) */
    int tabla;                 /* a tabla scenario: checked against the tabla's budget (with the mixer's 5 %) */
} scenario_t;

/* the expected frequencies, computed here in double from the ratios (not from tuning.c's table) */
static double ref_hz(double a4, int sa_cents, double ratio, int oct)
{
    return a4 * pow(2.0, (sa_cents - 900 + 1200.0 * log2(ratio) + 1200.0 * oct) / 1200.0);
}

static scenario_t SC[] = {
    {"idle", 3, {0}, 0, 0, 0, 0, 0},
    {"ref_sa_c4", 6, {"0:sa=C4", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_sa_cs3", 6, {"0:sa=C#3", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_sa_cs3_plus37", 6, {"0:sa=C#3+37", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_a432_sa_d3", 6, {"0:a4=432", "0:sa=D3", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_pa_tar", 6, {"0:sa=C#3", "0:ref.swara=Pa", "0:ref.oct=1", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_ni_k_mandra", 6, {"0:sa=G2", "0:ref.swara=ni", "0:ref.oct=-1", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_onoff", 4, {"0:sa=C#3", "0:ref.vol=100", "0.1:ref.on=1", "0.6:ref.on=0", "0.913:ref.on=1",
                      "1.37:ref.on=0", "1.8:ref.on=1", "2.2:ref.vol=10", "2.6:ref.vol=100", "2.9:master=500",
                      "3.1:master=4096", "3.3:ref.on=0"}, 0, 0, 3.4, 0, 0},
    {"ref_changes", 6, {"0:sa=C#3", "0:ref.vol=100", "0:ref.on=1", "0.5:ref.swara=Pa", "1.0:ref.oct=1",
                        "1.5:ref.swara=Ni", "2.0:ref.vol=30", "2.5:sa=E3", "3.0:ref.vol=100", "3.5:ref.on=0",
                        "3.7:ref.on=1", "4.0:master=1000", "4.5:mix.ref=50", "5.0:ref.on=0"}, 0, 0, 5.1, 0, 0},
    /* the absolute tone (ref.note): the frequency is set by the note alone, not by Sa */
    {"ref_note_G4_sa_A3", 4, {"0:sa=A3", "0:ref.note=G4", "0:ref.vol=100", "0:ref.on=1"}, 0, 0, -1, 0, 0},
    {"ref_note_F2_oct_sa_G4", 4, {"0:sa=G4", "0:ref.note=F2", "0:ref.oct=1", "0:ref.vol=100", "0:ref.on=1"},
     0, 0, -1, 0, 0},
    /* the tanpura (step 2b) */
    {"tan_single_A2", 8, {"0:sa=A2", "0:tan2.on=0", "0:tan.on=1"}, 0, 0, -1, 1, 0},
    {"tan2_phase0_Ma", 8, {"0:sa=A2", "0:tan2.phase=0", "0:tan2.first=Ma", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_A2_default", 8, {"0:sa=A2", "0:tan2.on=1", "0:tan.on=1"}, 0, 0, -1, 1, 0},
    {"tan_A2_Ma_high", 6, {"0:sa=A2", "0:tan.first=Ma^", "0:tan2.on=1", "0:tan.on=1"}, 0, 0, -1, 1, 0},
    {"tan_extra_strings", 8, {"0:sa=A3", "0:tan.extra=Ni", "0:tan2.extra=Ga^",
                              "0:tan2.on=1", "0:tan.on=1"}, 0, 0, -1, 1, 0},
    {"tan_A3_Ga_alto_sustain", 6, {"0:sa=A3", "0:tan.first=Ga^", "0:tan.vol1=0", "0:tan.vol2=0",
                                   "0:tan.vol3=0", "0:tan2.on=0", "0:tan.on=1"}, 0, 0, -1, 1, 0},
    {"tan_G4_Ma_high", 6, {"0:sa=G4", "0:tan.first=Ma^", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_G4_extra", 6, {"0:sa=G4", "0:tan.first=Ma^", "0:tan.extra=Ni", "0:tan2.on=1",
                         "0:tan.on=1"},
                     0, 0, -1, 1, 0},
    {"tan_G3_cycle", 12, {"0:sa=G3", "0:tan.human=0", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_G3_cycle_human", 12, {"0:sa=G3", "0:tan.human=50", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_pitchvar100", 12, {"0:sa=E3", "0:tan.pitchvar=100", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_jawari2", 6, {"0:sa=E3", "0:tan.jawari0=2", "0:tan.jawari1=2", "0:tan.jawari2=2", "0:tan.jawari3=2",
                        "0:tan2.jawari0=3", "0:tan2.jawari1=3", "0:tan2.jawari2=3", "0:tan2.jawari3=3",
                        "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_jawari1", 6, {"0:sa=E3", "0:tan.jawari0=1", "0:tan.jawari1=1", "0:tan.jawari2=1", "0:tan.jawari3=1",
                        "0:tan2.jawari0=2", "0:tan2.jawari1=2", "0:tan2.jawari2=2", "0:tan2.jawari3=2",
                        "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_preview_G3", 6, {"0:sa=G3", "0:tan.preview=G3"}, 0, 0, -1, 1, 0},
    {"tan_Fs2_j4_Ma", 6, {"0:sa=F#2", "0:tan.jawari0=4", "0:tan.jawari1=4", "0:tan.jawari2=4", "0:tan.jawari3=4",
                          "0:tan.first=Ma", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_G4_j5_Ni", 6, {"0:sa=G4", "0:tan.jawari0=5", "0:tan.jawari1=5", "0:tan.jawari2=5",
                         "0:tan.jawari3=5", "0:tan.first=Ni", "0:tan2.on=1", "0:tan.on=1"},
     0, 0, -1, 1, 0},
    {"tan_retune", 6, {"0:sa=A2", "0:tan2.on=1", "0:tan.on=1", "1:sa=A2+30",
                       "1.5:tan.jawari0=4", "1.5:tan.jawari1=4", "1.5:tan.jawari2=4", "1.5:tan.jawari3=4",
                       "2:tan.first=Ma", "2.5:sa=D3",
                       "3:tan.fine1=-20", "3.5:tan.jawari0=5", "3.5:tan.jawari1=5", "3.5:tan.jawari2=5",
                       "3.5:tan.jawari3=5", "4:tan.cycle=25", "4.5:tan.human=0"}, 0, 0, -1, 1, 0},
    {"tan_onoff", 5, {"0:sa=A2", "0:tan2.on=1", "0:tan.on=1", "3:tan.on=0", "3:tan2.on=0"},
     0, 0, 3.4, 1, 0},
    /* the tabla (step 5) */
    {"tab_bols_A3", 9, {"0.1:tab.hit=Dha/127", "0.6:tab.hit=Dhin", "1.1:tab.hit=Tin/90", "1.6:tab.hit=Na/60",
                        "2.1:tab.hit=Tun/30", "2.6:tab.hit=Ge/110", "3.1:tab.hit=Ke", "3.4:tab.hit=Ge", "3.6:tab.hit=Te",
                        "3.7:tab.hit=Re", "3.8:tab.hit=Ti", "3.9:tab.hit=Ne", "4.2:tab.hit=Dhet", "4.7:tab.hit=Tas",
                        "5.2:tab.hit=Dha/127", "5.3:tab.hit=Dha/127", "5.4:tab.hit=Dha/127", "6:tab.hit=Ge/127",
                        "6.2:tab.hit=Na/127", "6.4:tab.hit=Tin/127"}, 0, 0, -1, 0, 1},
    /* the dense worst case: a stroke every 46 ms on both drums, the dayan at its highest step (Sa F#4: 370 Hz) */
    {"tab_drut_Fs4", 3, {"0:sa=F#4", "0.05:tab.hit=Dha/127", "0.1:tab.hit=Tin", "0.15:tab.hit=Dhin/127",
                         "0.2:tab.hit=Na", "0.25:tab.hit=Dha", "0.3:tab.hit=Tun", "0.35:tab.hit=Dha/127",
                         "0.4:tab.hit=Tin", "0.45:tab.hit=Dhin", "0.5:tab.hit=Ge", "0.55:tab.hit=Dha/127",
                         "0.6:tab.hit=Tin", "0.65:tab.hit=Dhin/127", "0.7:tab.hit=Na", "0.75:tab.hit=Dha",
                         "0.8:tab.hit=Tun", "0.85:tab.hit=Dha/127", "0.9:tab.hit=Tin", "0.95:tab.hit=Dhin",
                         "1.0:tab.hit=Dha/127", "1.05:tab.hit=Dhin"}, 0, 0, -1, 0, 1},
    {"tab_stop_retune", 4, {"0.1:tab.hit=Dhin/127", "0.5:sa=C4", "0.6:tab.hit=Tin", "0.8:sa=F#2+40",
                            "0.9:tab.hit=Dha", "1.0:tab.stop=1"}, 0, 0, 1.05, 0, 1},
    /* the taal engine driving the tabla (step 6) */
    {"taal_teentaal_160", 8, {"0:taal.mpm=160", "0.05:taal.on=1"}, 0, 0, -1, 0, 1},
    {"taal_switch_tempo", 12, {"0:taal.taal=Jhaptaal", "0:taal.mpm=90", "0.05:taal.on=1", "3:taal.mpm=200",
                               "4.3:taal.taal=Ektaal", "6:taal.mpm=60", "7:taal.mpm=61", "7.5:taal.mpm=300",
                               "8.1:taal.taal=Rupak", "9:taal.human=100", "10:taal.on=0"}, 0, 0, -1, 0, 1},
    {"taal_drut_ektaal_600", 4, {"0:sa=F#4", "0:taal.taal=Ektaal", "0:taal.mpm=600", "0.05:taal.on=1",
                                 "3:taal.on=0", "3.2:tab.stop=1"}, 0, 0, 3.3, 0, 1},
    {"taal_teentaal_tanpura", 8, {"0:sa=A3", "0:tan2.on=1", "0:tan.on=1", "0:taal.mpm=120",
                                  "0.05:taal.on=1"},
     0, 0, -1, 1, 0},
};

/* the tanpura's cost on the FM-1, estimated from what it computes: 31.6 pi32v2 instructions per mode and string
 * step (the merged loop, 31, and the per-call setup, 20 / 32, from the disassembly), the strings at half rate, plus
 * the per-step contact solution (~90 a string), the body (24 sections, ~14 each) and the upsampler (~40), all at
 * 1.0..1.3 cycles an instruction (not measured yet: step 3). The four strings count while computed (on, or fading
 * out), the body and upsampler while active, and each FX voice that sounds costs its modes, its contact and ~8 a step */
static void tanpura_pct(const tanpura_t *t, double *lo, double *hi)
{
    double steps = 0, instr = 0;
    int contact_strings = TANPURA_NSTR - 1 + (t->extra >= 0);
    int j, v;
    if (t->strings_live) {
        for (j = 0; j < TANPURA_NSTR; j++)
            if (j != TANPURA_NSTR - 1 || t->extra >= 0)
                steps += t->str[j].c.M;
        steps /= TANPURA_OS;
        instr += steps * 31.6 + contact_strings * 90 / (double)TANPURA_OS;
    }
    if (t->pv)
        for (v = 0; v < TANPURA_PREVIEW_VOICES; v++)
            if (t->pv->v[v].sounding)
                instr += (t->pv->v[v].str.c.M * 31.6 + 90 + 8) / (double)TANPURA_OS;
    if (t->active)
        instr += 24 * 14 / (double)TANPURA_OS + 40;
    *lo = instr * 1.0 / FM1_CYCLES_PER_SAMPLE * 100;
    *hi = instr * 1.3 / FM1_CYCLES_PER_SAMPLE * 100;
}
#define BUDGET_TANPURA_PCT 85.0                 /* of the second core, all of it the tanpura's (CLAUDE.md §6); 105 % was tried and the device could not keep up */
#define NSC ((int)(sizeof SC / sizeof SC[0]))

static int fails;
static void check(const char *sc, const char *what, int ok, const char *detail)
{
    printf("  %-4s %-20s %-34s %s\n", ok ? "ok" : "FAIL", sc, what, detail ? detail : "");
    if (!ok)
        fails++;
}

static void tanpura_engine_defaults_checks(void)
{
    static engine_t e;
    static const int t1_jawari_defaults[TANPURA_NGRP] = {6, 6, 6, 6};
    static const int t2_jawari_defaults[TANPURA_NGRP] = {1, 1, 1, 1};
    tstring_par_t p, p2;
    double t1, t2, max_length_diff = 0.0;
    int j, sa, jawari_defaults_ok = 1, t1_thread_ok = 1, t2_thread_ok = 1, lengths_equal = 1;
    char buf[128];
    engine_init(&e);
    check("first_defaults", "T1 Pa; T2 Ni",
          e.tanpura.first == SW_PA && e.tanpura2.first == SW_NI, 0);
    for (j = 0; j < TANPURA_NGRP; j++)
        jawari_defaults_ok &= e.tanpura.jawari[j] == t1_jawari_defaults[j]
            && e.tanpura2.jawari[j] == t2_jawari_defaults[j];
    check("jawari_defaults", "T1 6/6/6/6; T2 1/1/1/1", jawari_defaults_ok, 0);
    tanpura_string_par(&e.tanpura, 0, &p);
    t1 = p.xe / p.L;
    tanpura_string_par(&e.tanpura2, 0, &p);
    t2 = p.xe / p.L;
    snprintf(buf, sizeof buf, "T1 %.1f%%, T2 %.1f%%", t1 * 100, t2 * 100);
    check("tan1_pluck", "default position 35%", fabs(t1 - 0.35) < 1e-6, buf);
    check("tan2_pluck", "same default position as T1", fabs(t2 - t1) < 1e-6, buf);

    tanpura_string_par(&e.tanpura, 0, &p);
    tanpura_string_par(&e.tanpura2, 0, &p2);
    snprintf(buf, sizeof buf, "T1 %.1f mm, T2 %.1f mm", p.xc * 1000.0f, p2.xc * 1000.0f);
    check("bridge_geometry", "T1 jawari 6 and T2 jawari 1 without THREAD POS",
          fabs((double)p.xc - 0.009) < 1e-7 && fabs((double)p2.xc - 0.004) < 1e-7, buf);

    for (j = 0; j < TANPURA_NSTR; j++) {
        float t1_length;
        tanpura_string_par(&e.tanpura, j, &p);
        t1_thread_ok &= fabs((double)p.kc - 550000.0) < 0.1 && fabs((double)p.rc - 0.8) < 1e-5;
        t1_length = p.L;
        tanpura_string_par(&e.tanpura2, j, &p);
        t2_thread_ok &= fabs((double)p.kc - ENGINE_TAN2_THREAD_STIFFNESS_N_M) < 0.1
            && fabs((double)p.rc - 0.8) < 1e-5;
        if (fabs((double)p.L - (double)t1_length) > max_length_diff)
            max_length_diff = fabs((double)p.L - (double)t1_length);
    }
    snprintf(buf, sizeof buf, "T1 %.0f kN/m / %.2f kg/s, T2 %.0f kN/m / %.2f kg/s",
             (double)e.tanpura.cfg.model_kc / 1000.0, (double)e.tanpura.cfg.rc,
             (double)e.tanpura2.cfg.model_kc / 1000.0, (double)e.tanpura2.cfg.rc);
    check("tan1_thread", "550 kN/m, 0.8 kg/s on all strings", t1_thread_ok, buf);
    check("tan2_thread", "550 kN/m, 0.8 kg/s on all strings", t2_thread_ok, buf);
    snprintf(buf, sizeof buf, "max |dL| %.3f um at default Sa", max_length_diff * 1e6);
    check("tan_lengths", "same length for corresponding strings", max_length_diff < 1e-7, buf);

    for (sa = -1900; sa <= 700; sa += 100) {
        tanpura_set_param(&e.tanpura, DSP_P_SA_CENTS, sa);
        tanpura_set_param(&e.tanpura2, DSP_P_SA_CENTS, sa);
        for (j = 0; j < TANPURA_NSTR; j++) {
            float t1_length;
            double diff;
            tanpura_string_par(&e.tanpura, j, &p);
            t1_length = p.L;
            tanpura_string_par(&e.tanpura2, j, &p);
            diff = fabs((double)p.L - (double)t1_length);
            if (diff > max_length_diff)
                max_length_diff = diff;
            if (diff > 1e-7)
                lengths_equal = 0;
        }
    }
    snprintf(buf, sizeof buf, "max |dL| %.3f um, Sa -1900..+700 cents", max_length_diff * 1e6);
    check("tan_lengths", "same corresponding-string lengths over full Sa range", lengths_equal, buf);
}

static void tanpura_harmonic_modes_checks(void)
{
    static engine_t e;
    static tstring_coefs_t first_coefs;
    static const int swaras[] = {SW_PA, SW_NI};
    double max_cents = 0.0;
    int sa, jawari, note_i, count = 0;
    char buf[128];
    engine_init(&e);
    for (sa = -1900; sa <= 700; sa += 100) {
        tanpura_set_param(&e.tanpura, DSP_P_SA_CENTS, sa);
        for (jawari = 1; jawari <= TANPURA_JAWARI_MAX; jawari++) {
            int group;
            for (group = 0; group < TANPURA_NGRP; group++)
                tanpura_set_param(&e.tanpura, TANPURA_P_JAWARI + group, jawari);
            for (note_i = 0; note_i < (int)(sizeof swaras / sizeof swaras[0]); note_i++) {
                    tstring_par_t first_par;
                    int mode;
                    tanpura_set_param(&e.tanpura, TANPURA_P_FIRST, swaras[note_i]);
                    tanpura_string_par(&e.tanpura, 0, &first_par);
                    tstring_coefs(&first_coefs, &first_par, TANPURA_FS);
                    for (mode = 0; mode < first_coefs.k.M; mode++) {
                        double actual = (double)first_coefs.theta[mode] *
                                        (double)TANPURA_FS / (2.0 * 3.14159265358979323846);
                        double expected = (double)(mode + 1) * (double)first_par.f1;
                        double cents = fabs(1200.0 * log2(actual / expected));
                        if (cents > max_cents)
                            max_cents = cents;
                        count++;
                }
            }
        }
    }
    snprintf(buf, sizeof buf, "%.4f cents, %d modes", max_cents, count);
    check("harmonic_modes", "all Pa/Ni modes are harmonic", count > 0 && max_cents < 0.02, buf);
    {
        tstring_par_t p;
        tanpura_set_param(&e.tanpura, TANPURA_P_FIRST, SW_MA);
        tanpura_string_par(&e.tanpura, 0, &p);
        check("harmonic_modes", "other swaras remain inharmonic", !p.harmonic_modes, 0);
        tanpura_string_par(&e.tanpura, 1, &p);
        check("harmonic_modes", "Sa remains inharmonic", !p.harmonic_modes, 0);
        tanpura_set_param(&e.tanpura, TANPURA_P_EXTRA, SW_NI);
        tanpura_string_par(&e.tanpura, TANPURA_NSTR - 1, &p);
        check("harmonic_modes", "optional Pa/Ni string is harmonic", p.harmonic_modes, 0);
    }
}

static void tanpura_cycle_checks(void)
{
    tanpura_t t;
    int32_t d01, d12, d23, cycle_n, phase_due;
    char buf[128];
    tanpura_init(&t, 0);
    cycle_n = (int32_t)((float)t.cycle * 0.1f * TANPURA_FS);
    tanpura_set_param(&t, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&t, TANPURA_P_ON, 1);
    tanpura_take(&t);
    d01 = t.due[1] - t.due[0];
    d12 = t.due[2] - t.due[1];
    d23 = t.due[3] - t.due[2];
    snprintf(buf, sizeof buf, "%.3f, %.3f, %.3f s",
             (double)d01 / TANPURA_FS, (double)d12 / TANPURA_FS, (double)d23 / TANPURA_FS);
    check("tan_cycle", "pluck intervals",
          d01 == (int32_t)(0.20f * cycle_n)
              && d12 == (int32_t)(0.35f * cycle_n) - (int32_t)(0.20f * cycle_n)
              && d23 == (int32_t)(0.50f * cycle_n) - (int32_t)(0.35f * cycle_n), buf);
    tanpura_set_param(&t, TANPURA_P_PHASE, 50);   /* a running cycle follows the phase */
    tanpura_take(&t);
    snprintf(buf, sizeof buf, "first pluck in %d samples", (int)t.due[0]);
    phase_due = (int32_t)(0.02f * TANPURA_FS) + cycle_n / 100 * 50;
    check("tan_phase", "cycle moved by half a cycle", t.due[0] == phase_due, buf);

    tanpura_init(&t, 0);
    tanpura_set_param(&t, TANPURA_P_FIRST, SW_PA); /* the 125-mode bound was set for a Pa first string */
    tanpura_set_param(&t, DSP_P_SA_CENTS, 700);
    tanpura_take(&t);
    {
        int j, modes = 0;
        for (j = 0; j < TANPURA_NSTR - 1; j++)
            modes += t.str[j].c.M;
        snprintf(buf, sizeof buf, "%d modes across the four standard strings", modes);
        /* high Sa plays the normal octave (the removed octave-under register gave 220+ modes) */
        check("tan_G4_modes", "high-Sa mode count", modes >= 125, buf);
    }
}

static int32_t tanpura_block_peak(tanpura_t *t, int blocks)
{
    int32_t peak = 0, out[DSP_BLOCK];
    int b, k;
    for (b = 0; b < blocks; b++) {
        memset(out, 0, sizeof out);             /* tanpura_render adds into out */
        tanpura_render(t, out, DSP_BLOCK);
        for (k = 0; k < DSP_BLOCK; k++) {
            int32_t a = out[k] < 0 ? -out[k] : out[k];
            if (a > peak)
                peak = a;
        }
    }
    return peak;
}

static void tanpura_mute_checks(void)
{
    tanpura_t t;
    const int quarter = (int)(0.25 * (double)DSP_FS / DSP_BLOCK);
    int32_t on_peak, muted_peak, back_peak;
    char buf[96];
    tanpura_init(&t, 0);
    tanpura_set_param(&t, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&t, TANPURA_P_ON, 1);
    tanpura_take(&t);                      /* starts the cycle (the render does not) */
    tanpura_block_peak(&t, 4 * quarter);
    on_peak = tanpura_block_peak(&t, quarter);
    tanpura_set_param(&t, TANPURA_P_MUTE, 1);
    tanpura_block_peak(&t, 2 * quarter);   /* the 20 ms ramp; the strings keep plucking underneath */
    muted_peak = tanpura_block_peak(&t, quarter);
    tanpura_set_param(&t, TANPURA_P_MUTE, 0);
    tanpura_block_peak(&t, 2 * quarter);
    back_peak = tanpura_block_peak(&t, quarter);
    snprintf(buf, sizeof buf, "playing %ld, muted %ld, back %ld",
             (long)on_peak, (long)muted_peak, (long)back_peak);
    check("tan_mute", "muted output is exact silence", on_peak > 0 && muted_peak == 0 && back_peak > 0, buf);
}

/* renders blocks, the main loop's tanpura_take before each one as on the device, tracking the peak and the
 * samples at full scale */
static void tanpura_poly_render(tanpura_t *t, int blocks, int32_t *peak, int *clips)
{
    int32_t out[DSP_BLOCK];
    int b, k;
    for (b = 0; b < blocks; b++) {
        memset(out, 0, sizeof out);             /* tanpura_render adds into out */
        tanpura_take(t);
        tanpura_render(t, out, DSP_BLOCK);
        for (k = 0; k < DSP_BLOCK; k++) {
            int32_t a = out[k] < 0 ? -out[k] : out[k];
            if (a > *peak)
                *peak = a;
            if (a >= DSP_Q23_MAX)
                (*clips)++;
        }
    }
}

/* four presses sound together, a press with all four still waiting is dropped, a fifth press with all four
 * sounding steals the oldest, and the voices end in exact silence */
static void tanpura_poly_checks(void)
{
    static tanpura_t t;
    static tanpura_preview_t pv;
    static const int32_t cents[5] = {-1300, -1000, -700, -500, -300};
    const int per_s = (int)((double)DSP_FS / DSP_BLOCK);
    int32_t peak = 0, end_peak = 0;
    int clips = 0, end_clips = 0, i, dropped, four, stolen, end_count;
    double lo, hi;
    char buf[128];

    tanpura_init(&t, 0);
    tanpura_attach_preview(&t, &pv);
    for (i = 0; i < 4; i++)
        tanpura_preview(&t, cents[i]);
    tanpura_preview(&t, cents[4]);
    dropped = pv.presses == 4 && tanpura_preview_count(&t) == 4;
    tanpura_take(&t);
    four = tanpura_preview_count(&t);
    tanpura_poly_render(&t, per_s, &peak, &clips);           /* 1 s with all four sounding */
    tanpura_pct(&t, &lo, &hi);
    tanpura_preview(&t, cents[4]);
    tanpura_take(&t);
    stolen = pv.presses == 5 && tanpura_preview_count(&t) == 4;
    tanpura_poly_render(&t, 6 * per_s, &peak, &clips);       /* to 7 s: the voices hold, fade, and go quiet */
    tanpura_poly_render(&t, per_s / 2, &end_peak, &end_clips);
    end_count = tanpura_preview_count(&t);

    snprintf(buf, sizeof buf, "%d voices sounding", four);
    check("tan_poly", "four presses take four voices", four == 4, buf);
    check("tan_poly", "fifth press dropped while all wait", dropped, NULL);
    check("tan_poly", "fifth press steals the oldest", stolen, NULL);
    snprintf(buf, sizeof buf, "peak %.1f dBFS", peak > 0 ? 20.0 * log10(peak / DSP_Q23_F) : -999.0);
    check("tan_poly", "four voices audible", peak > 0, buf);
    snprintf(buf, sizeof buf, "%d samples at full scale", clips);
    check("tan_poly", "four voices: clamp within ±1", peak <= DSP_Q23_F && end_clips == 0, buf);
    snprintf(buf, sizeof buf, "%.1f-%.1f %% of the second core", lo, hi);
    check("tan_poly", "four voices within cost budget", hi <= BUDGET_TANPURA_PCT, buf);
    snprintf(buf, sizeof buf, "%d voices, last 0.5 s peak %ld", end_count, (long)end_peak);
    check("tan_poly", "voices end in exact silence", end_count == 0 && end_peak == 0, buf);
}

static double goertzel_power(const float *x, const double *window, int n, double fs, double target, double cents)
{
    double coeff = 2.0 * cos(2.0 * M_PI * target * pow(2.0, cents / 1200.0) / fs);
    double q1 = 0.0, q2 = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        double q0 = (double)x[i] * window[i] + coeff * q1 - q2;
        q2 = q1, q1 = q0;
    }
    return q1 * q1 + q2 * q2 - coeff * q1 * q2;
}

static double tanpura_pitch_cents(tanpura_t *t, double target)
{
    const int before = (int)(0.5 * (double)TANPURA_FS);
    const int n = (int)(2.0 * (double)TANPURA_FS);
    const int total = before + n;
    float *x = (float *)malloc((size_t)n * sizeof *x);
    double *window = (double *)malloc((size_t)n * sizeof *window);
    double power_sum = 0.0, frequency_sum = 0.0;
    int i, pos = 0;
    if (!x || !window) {
        fprintf(stderr, "tanpura pitch check: allocation failed\n");
        free(x);
        free(window);
        return NAN;
    }
    while (pos < total) {
        int32_t out[DSP_BLOCK] = {0};
        int k;
        tanpura_render(t, out, DSP_BLOCK);
        for (k = 0; k < DSP_BLOCK / TANPURA_OS && pos < total; k++, pos++)
            if (pos >= before)
                x[pos - before] = (float)out[k * TANPURA_OS] * (1.0f / 8388608.0f);
    }
    for (i = 0; i < n; i++)
        window[i] = 0.5 - 0.5 * cos(2.0 * M_PI * (double)i / (double)(n - 1));
    for (i = -80; i <= 80; i++) {
        double frequency = target * pow(2.0, (double)i / 1200.0);
        double power = goertzel_power(x, window, n, TANPURA_FS, target, (double)i);
        power_sum += power;
        frequency_sum += frequency * power;
    }
    free(x);
    free(window);
    if (!(power_sum > 0.0) || !(frequency_sum > 0.0))
        return NAN;
    return 1200.0 * log2(frequency_sum / (power_sum * target));
}

static double sa_note_hz(int a4_dhz, int sa_cents, double relative_cents)
{
    return (double)a4_dhz * 0.1 * pow(2.0, ((double)sa_cents + relative_cents - 900.0) / 1200.0);
}

static double equal_cents(int s);

static void tanpura_pitch_check_volume(const char *name, int sa_cents, int jawari, int string, int first,
                                      int fine, double relative_cents, int a4_dhz, int volume, int temperament)
{
    static tanpura_t t;
    char detail[128];
    double target, measured;
    int j;
    tanpura_init(&t, 0);
    tanpura_set_param(&t, DSP_P_A4_DHZ, a4_dhz);
    tanpura_set_param(&t, DSP_P_SA_CENTS, sa_cents);
    tanpura_set_param(&t, DSP_P_TEMPERAMENT, temperament);
    for (j = 0; j < TANPURA_NGRP; j++)
        tanpura_set_param(&t, TANPURA_P_JAWARI + j, jawari);
    tanpura_set_param(&t, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&t, TANPURA_P_VOL + string, volume);
    if (first >= 0) {
        int id = string == TANPURA_NSTR - 1 ? TANPURA_P_EXTRA : TANPURA_P_FIRST;
        tanpura_set_param(&t, id, first);
    }
    if (fine && string < TANPURA_NFINE)
        tanpura_set_param(&t, TANPURA_P_FINE + string, fine);
    tanpura_set_param(&t, TANPURA_P_ON, 1);
    tanpura_take(&t);
    for (j = 0; j < TANPURA_NSTR; j++) {
        t.due[j] = j == string ? 0 : INT_MAX / 2;
        if (j != string)
            t.str[j].c.M = 0;
    }
    t.nominal[string] = 0;
    target = sa_note_hz(a4_dhz, sa_cents, relative_cents + fine);
    measured = tanpura_pitch_cents(&t, target);
    snprintf(detail, sizeof detail, "%+.2f cents from %.3f Hz", measured, target);
    check(name, "tanpura pitch within 5 cents", isfinite(measured) && fabs(measured) < 5.0, detail);
}

static void tanpura_pair_pitch_check(void)
{
    static engine_t e;
    char detail[128];
    double target, measured, pa5, ni4, mode_gap;
    int j;
    engine_init(&e);
    engine_set_param(&e, ENG_ALL, DSP_P_SA_CENTS, -800);
    engine_set_param(&e, ENG_TANPURA, TANPURA_P_FIRST, SW_PA);
    engine_set_param(&e, ENG_TANPURA2, TANPURA_P_FIRST, SW_NI);
    engine_set_param(&e, ENG_TANPURA, TANPURA_P_JAWARI + TANPURA_G_FIRST, 6);
    engine_set_param(&e, ENG_TANPURA2, TANPURA_P_JAWARI + TANPURA_G_FIRST, 1);
    pa5 = (double)e.tanpura.stage[0].theta[4] * (double)TANPURA_FS / (2.0 * 3.14159265358979323846);
    ni4 = (double)e.tanpura2.stage[0].theta[3] * (double)TANPURA_FS / (2.0 * 3.14159265358979323846);
    mode_gap = fabs(1200.0 * log2(pa5 / ni4));
    snprintf(detail, sizeof detail, "Pa mode 5 / Ni mode 4 differ by %.2f cents", mode_gap);
    check("tan_pair_partials", "equal-tempered fundamentals remain unlocked", mode_gap > 9.0, detail);
    tanpura_set_param(&e.tanpura, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&e.tanpura, TANPURA_P_ON, 1);
    tanpura_take(&e.tanpura);
    for (j = 0; j < TANPURA_NSTR; j++) {
        e.tanpura.due[j] = j == 0 ? 0 : INT_MAX / 2;
        if (j != 0)
            e.tanpura.str[j].c.M = 0;
    }
    e.tanpura.nominal[0] = 0;
    target = sa_note_hz(4400, -800, equal_cents(SW_PA) - 1200.0);
    measured = tanpura_pitch_cents(&e.tanpura, target);
    snprintf(detail, sizeof detail, "%+.2f cents from %.3f Hz", measured, target);
    check("tan_pair_pitch_Pa", "T1 Pa retains its equal-tempered pitch in a Pa/Ni pair",
          isfinite(measured) && fabs(measured) <= 2.0, detail);

    tanpura_set_param(&e.tanpura2, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&e.tanpura2, TANPURA_P_ON, 1);
    tanpura_take(&e.tanpura2);
    for (j = 0; j < TANPURA_NSTR; j++) {
        e.tanpura2.due[j] = j == 0 ? 0 : INT_MAX / 2;
        if (j != 0)
            e.tanpura2.str[j].c.M = 0;
    }
    e.tanpura2.nominal[0] = 0;
    target = sa_note_hz(4400, -800, equal_cents(SW_NI) - 1200.0);
    measured = tanpura_pitch_cents(&e.tanpura2, target);
    snprintf(detail, sizeof detail, "%+.2f cents from %.3f Hz", measured, target);
    check("tan_pair_pitch_Ni", "T2 Ni retains its equal-tempered pitch in a Pa/Ni pair",
          isfinite(measured) && fabs(measured) <= 2.0, detail);
}

static void modal_snap_check(void)
{
    static engine_t e;
    modal_snap_result_t result = {0};
    char detail[128];
    double target, pa_pitch, ni_pitch;
    int j;
    engine_init(&e);
    engine_set_param(&e, ENG_ALL, DSP_P_SA_CENTS, -800);
    engine_set_param(&e, ENG_TANPURA, TANPURA_P_FIRST, SW_PA);
    engine_set_param(&e, ENG_TANPURA2, TANPURA_P_FIRST, SW_NI);
    engine_set_param(&e, ENG_TANPURA, TANPURA_P_JAWARI + TANPURA_G_FIRST, 6);
    engine_set_param(&e, ENG_TANPURA2, TANPURA_P_JAWARI + TANPURA_G_FIRST, 1);
    if (modal_snap_apply(&e, 2, &result)) {
        check("modal_snap", "host-only pitch-first modal matching succeeds", 0, "failed");
        return;
    }
    snprintf(detail, sizeof detail, "T1 %+d/T2 %+d cents", result.pa_shift_cents, result.ni_shift_cents);
    check("modal_snap", "pre-shift stays within +/-2 cents",
          abs(result.pa_shift_cents) <= 2 && abs(result.ni_shift_cents) <= 2, detail);
    snprintf(detail, sizeof detail, "%d/%d pairs; residual %.4f cents",
             result.matched_pairs, result.candidate_pairs, result.max_pair_error_after_cents);
    check("modal_snap", "selected Pa/Ni modes align without reusing modes",
          result.matched_pairs > 0 && result.max_pair_error_after_cents < 0.02f &&
              e.tanpura.fine[0] == result.pa_shift_cents &&
              e.tanpura2.fine[0] == result.ni_shift_cents,
          detail);
    check("modal_snap", "modal retune remains finite", isfinite(result.max_mode_shift_cents), detail);
    check("modal_snap", "total mode shift remains finite",
          isfinite(result.rms_total_mode_shift_cents) && isfinite(result.max_total_mode_shift_cents), detail);

    tanpura_set_param(&e.tanpura, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&e.tanpura, TANPURA_P_ON, 1);
    tanpura_take(&e.tanpura);
    for (j = 0; j < TANPURA_NSTR; j++) {
        e.tanpura.due[j] = j == 0 ? 0 : INT_MAX / 2;
        if (j != 0)
            e.tanpura.str[j].c.M = 0;
    }
    e.tanpura.nominal[0] = 0;
    target = sa_note_hz(4400, -800, equal_cents(SW_PA) - 1200.0);
    pa_pitch = tanpura_pitch_cents(&e.tanpura, target);

    tanpura_set_param(&e.tanpura2, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&e.tanpura2, TANPURA_P_ON, 1);
    tanpura_take(&e.tanpura2);
    for (j = 0; j < TANPURA_NSTR; j++) {
        e.tanpura2.due[j] = j == 0 ? 0 : INT_MAX / 2;
        if (j != 0)
            e.tanpura2.str[j].c.M = 0;
    }
    e.tanpura2.nominal[0] = 0;
    target = sa_note_hz(4400, -800, equal_cents(SW_NI) - 1200.0);
    ni_pitch = tanpura_pitch_cents(&e.tanpura2, target);
    snprintf(detail, sizeof detail, "Pa %+.2f / Ni %+.2f cents", pa_pitch, ni_pitch);
    check("modal_snap", "audible fundamentals stay within +/-2 cents",
          isfinite(pa_pitch) && isfinite(ni_pitch) && fabs(pa_pitch) <= 2.0 && fabs(ni_pitch) <= 2.0,
          detail);
}

static void modal_snap_firmware_check(void)
{
    static engine_t e;
    modal_snap_result_t result = {0};
    char detail[128];
    int j;

    engine_init(&e);
    engine_set_param(&e, ENG_ALL, DSP_P_SA_CENTS, -800);
    engine_set_param(&e, ENG_ALL, DSP_P_A4_DHZ, 4400);
    engine_set_param(&e, ENG_TANPURA, TANPURA_P_FIRST, SW_PA);
    engine_set_param(&e, ENG_TANPURA2, TANPURA_P_FIRST, SW_NI);
    for (j = 0; j < TANPURA_NGRP; j++) {
        engine_set_param(&e, ENG_TANPURA, TANPURA_P_JAWARI + j, 6);
        engine_set_param(&e, ENG_TANPURA2, TANPURA_P_JAWARI + j, 1);
    }
    engine_modal_lock_enable_10c(&e);
    engine_tanpura_take(&e);
    check("modal_snap_firmware", "E3 Pa/Ni profile applies the +/-10-limit offsets",
          e.modal_lock_active && !e.modal_lock_error &&
              e.tanpura.modal_pitch_offset_cents == 5 &&
              e.tanpura2.modal_pitch_offset_cents == -5 &&
              e.tanpura.fine[0] == 0 && e.tanpura2.fine[0] == 0,
          "the +/-10-cent sweep selects +/-5; fine controls remain unchanged");
    if (modal_snap_measure(&e.tanpura.str[0], &e.tanpura2.str[0], &result)) {
        check("modal_snap_firmware", "matched modes remain aligned", 0, "measurement failed");
        return;
    }
    snprintf(detail, sizeof detail, "%d/%d pairs; residual %.4f cents",
             result.matched_pairs, result.candidate_pairs, result.max_pair_error_before_cents);
    check("modal_snap_firmware", "matched modes remain aligned",
          result.matched_pairs == 14 && result.max_pair_error_before_cents < 0.02f, detail);

    engine_set_param(&e, ENG_ALL, DSP_P_SA_CENTS, -900);
    engine_tanpura_take(&e);
    check("modal_snap_firmware", "profile change removes the audition offsets",
          !e.modal_lock_active && e.tanpura.modal_pitch_offset_cents == 0 &&
              e.tanpura2.modal_pitch_offset_cents == 0,
          "outside E3, both strings return to their configured pitch");
}

static void tanpura_pitch_check(const char *name, int sa_cents, int jawari, int string, int first,
                               int fine, double relative_cents, int a4_dhz)
{
    tanpura_pitch_check_volume(name, sa_cents, jawari, string, first, fine, relative_cents, a4_dhz, 100,
                               TUNING_TEMPERAMENT_EQUAL);
}

/* equal-tempered cents above mandra Sa for swara s, independent of dsp/tuning.c */
static double equal_cents(int s)
{
    return 100.0 * s;
}


static void tanpura_preview_pitch_check(const char *name, int sa_cents, int jawari, int preview_cents)
{
    static tanpura_t t;
    static tanpura_preview_t pv;
    char detail[128];
    double target = 440.0 * pow(2.0, ((double)preview_cents - 900.0) / 1200.0);
    double measured;
    int j;
    tanpura_init(&t, 0);
    tanpura_attach_preview(&t, &pv);
    tanpura_set_param(&t, DSP_P_SA_CENTS, sa_cents);
    for (j = 0; j < TANPURA_NGRP; j++)
        tanpura_set_param(&t, TANPURA_P_JAWARI + j, jawari);
    tanpura_preview(&t, preview_cents);
    tanpura_take(&t);
    for (j = 0; j < TANPURA_NSTR; j++)
        t.str[j].c.M = 0;
    measured = tanpura_pitch_cents(&t, target);
    snprintf(detail, sizeof detail, "%+.2f cents from %.3f Hz", measured, target);
    check(name, "preview pitch within 5 cents", isfinite(measured) && fabs(measured) < 5.0, detail);
}

static void tanpura_pitch_checks(void)
{
    int k;
    tanpura_pitch_check("tan_pitch_A2", -1500, 4, 1, -1, 0, 0, 4400);
    tanpura_pitch_check("tan_pitch_E3_Pa", -800, 4, 0, SW_PA, 0, equal_cents(SW_PA) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_E3_Sa", -800, 5, 1, -1, 0, 0, 4400);
    tanpura_pitch_check("tan_pitch_E3_kharaj", -800, 4, 3, -1, 0, -1200, 4400);
    tanpura_pitch_check("tan_pitch_Ni", -800, 4, 0, SW_NI, 0, equal_cents(SW_NI) - 1200.0, 4400);
    tanpura_pair_pitch_check();
    modal_snap_check();
    modal_snap_firmware_check();
    tanpura_pitch_check("tan_pitch_Ma", -800, 5, 0, SW_MA, 0, equal_cents(SW_MA) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_fine", -800, 4, 0, SW_PA, 37, equal_cents(SW_PA) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_G4", 700, 5, 1, -1, 0, 0, 4400);
    tanpura_pitch_check("tan_pitch_Ma_high", -800, 4, 0, 17, 0, equal_cents(17) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_G3_Pa", 0, 4, 0, SW_PA, 0, equal_cents(SW_PA) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_G3_upper", 200, 4, 0, 17, 0, equal_cents(17) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_G3_extra", 200, 5, 4, 17, 0, equal_cents(17) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_G3_kharaj", 700, 4, 3, -1, 0, -1200, 4400);
    tanpura_pitch_check("tan_pitch_G3_A415", -500, 4, 1, -1, 0, 0, 4150);
    tanpura_pitch_check("tan_pitch_G3_A466", -500, 5, 1, -1, 0, 0, 4660);
    tanpura_pitch_check("tan_pitch_kharaj_fine", -500, 4, 3, -1, -50, -1200, 4660);
    tanpura_pitch_check("tan_pitch_upper_A466_fine", 500, 4, 0, 17, 50, equal_cents(17) - 1200.0, 4660);
    tanpura_pitch_check("tan_pitch_upper_Sa_A466", 700, 5, 0, 12, 50, 0, 4660);
    tanpura_pitch_check("tan_pitch_upper_350_fine", 350, 4, 0, 17, 50, equal_cents(17) - 1200.0, 4660);
    tanpura_pitch_check_volume("tan_pitch_G3_volume25", -500, 4, 1, -1, 0, 0, 4400, 25, TUNING_TEMPERAMENT_EQUAL);
    tanpura_pitch_check_volume("tan_pitch_G3_upper_volume25", 200, 4, 0, 17, 0, 500, 4400, 25,
                               TUNING_TEMPERAMENT_EQUAL);
    tanpura_pitch_check("tan_pitch_upper_negative_fine", 669, 4, 0, 17, -43, equal_cents(17) - 1200.0, 4460);
    tanpura_pitch_check("tan_pitch_upper_extreme_fine", 600, 5, 0, 17, 50, equal_cents(17) - 1200.0, 4660);
    tanpura_pitch_check("tan_pitch_F2_Pa", -1900, 4, 0, SW_PA, 0, equal_cents(SW_PA) - 1200.0, 4400);
    tanpura_pitch_check("tan_pitch_F2_Sa", -1900, 5, 1, -1, 0, 0, 4400);
    for (k = 0; k < 2; k++) {
        char name[32];
        int jawari = k == 0 ? TANPURA_JAWARI_MIN : TANPURA_JAWARI_MAX;
        snprintf(name, sizeof name, "tan_G3_Sa_j%d", jawari);
        tanpura_pitch_check(name, -500, jawari, 1, -1, 0, 0, 4400);
    }
    tanpura_preview_pitch_check("tan_preview_Ma", -800, 4, -300);
    tanpura_preview_pitch_check("tan_preview_G3", -500, 5, -500);
    tanpura_preview_pitch_check("tan_preview_C4", -1800, 4, 0);
    tanpura_preview_pitch_check("tan_preview_B2", -1300, 4, -1300);
    tanpura_preview_pitch_check("tan_preview_F2", -1900, 4, -1900);
    tanpura_preview_pitch_check("tan_preview_F1", -1900, 4, -3100);
    tanpura_preview_pitch_check("tan_preview_F1_sa-300", -300, 5, -3100);
    tanpura_preview_pitch_check("tan_preview_F1_sa700", 700, 5, -3100);
    tanpura_preview_pitch_check("tan_preview_B1", -300, 4, -2500);
    tanpura_preview_pitch_check("tan_preview_G4", 0, 5, 700);
    tanpura_preview_pitch_check("tan_preview_Cs4", 0, 5, 100);
}

/* each swara on the first string, and the high Ma, against its equal-tempered target */
static void tanpura_equal_pitch_checks(void)
{
    int s;
    for (s = 1; s <= TANPURA_FIRST_MAX; s++) {
        char name[48];
        if (s == 12)
            continue;
        snprintf(name, sizeof name, "tan_equal_swara%d", s);
        tanpura_pitch_check_volume(name, -800, 4, 0, s, 0,
                                   equal_cents(s) - 1200.0,
                                   4400, 100, TUNING_TEMPERAMENT_JUST7);
    }
}

static void tuning_default_checks(void)
{
    tuning_t tuning;
    int s, equal = 1;
    tuning_default(&tuning);
    for (s = 0; s <= TUNING_SWARA_MAX; s++)
        if (tuning_swara_cents(&tuning, s) != 100.0f * (float)s)
            equal = 0;
    tuning_set_param(&tuning, DSP_P_TEMPERAMENT, TUNING_TEMPERAMENT_JUST7);
    check("tuning_default", "all swaras use equal semitones despite legacy temperament",
          equal && tuning.temperament == TUNING_TEMPERAMENT_EQUAL,
          "swara 0..17 map to 0..1700 cents in 100-cent steps");
}

static uint64_t fnv1a(const int32_t *x, size_t n)
{
    uint64_t h = 1469598103934665603ull;
    size_t i;
    int b;
    for (i = 0; i < n; i++)
        for (b = 0; b < 4; b++)
            h = (h ^ (uint8_t)((uint32_t)x[i] >> (8 * b))) * 1099511628211ull;
    return h;
}

/* positive-going zero crossings of the left channel in [t0, t1), interpolated: the mean frequency */
static double zc_freq(const int32_t *lr, uint32_t frames, double t0, double t1)
{
    uint32_t a = (uint32_t)(t0 * SCEN_FS_EXACT), b = (uint32_t)(t1 * SCEN_FS_EXACT), i;
    double first = -1, last = -1;
    long n = 0;
    if (b > frames)
        b = frames;
    for (i = a + 1; i < b; i++) {
        double p = lr[2 * (i - 1)], c = lr[2 * i];
        if (p < 0 && c >= 0) {
            double t = (i - 1) + p / (p - c);
            if (first < 0)
                first = t;
            last = t;
            n++;
        }
    }
    return n > 1 ? (n - 1) * SCEN_FS_EXACT / (last - first) : 0;
}

/* power of frequency f in [t0, t0 + 1 s) of the left channel, Hann window (Goertzel at any frequency) */
static double tone_power(const int32_t *lr, double t0, double f)
{
    uint32_t a = (uint32_t)(t0 * SCEN_FS_EXACT), n = (uint32_t)SCEN_FS_EXACT, i;
    double w = 2 * M_PI * f / SCEN_FS_EXACT, re = 0, im = 0;
    for (i = 0; i < n; i++) {
        double win = 0.5 - 0.5 * cos(2 * M_PI * i / n), x = lr[2 * (a + i)] * win;
        re += x * cos(w * i);
        im -= x * sin(w * i);
    }
    return re * re + im * im;
}

static int perf_fd(void)
{
#if defined(__linux__)
    struct perf_event_attr a;
    memset(&a, 0, sizeof a);
    a.type = PERF_TYPE_HARDWARE, a.size = sizeof a, a.config = PERF_COUNT_HW_INSTRUCTIONS;
    a.disabled = 1, a.exclude_kernel = 1, a.exclude_hv = 1;
    return (int)syscall(SYS_perf_event_open, &a, 0, -1, -1, 0);
#else
    return -1;
#endif
}

/* "name value" lines; returns the value for name, or -1 */
static double file_lookup(const char *path, const char *name, char *sval, size_t svn)
{
    FILE *f = fopen(path, "r");
    char line[256], n[128], v[64];
    double r = -1;
    if (!f)
        return -1;
    while (fgets(line, sizeof line, f))
        if (line[0] != '#' && sscanf(line, "%127s %63s", n, v) == 2 && !strcmp(n, name)) {
            if (sval)
                snprintf(sval, svn, "%s", v);
            r = atof(v);
        }
    fclose(f);
    return r;
}


/* the taal engine's timing (step 6), on its own: human 0, every taal at slow, medium and fast tempo; each event against
 * its exact instant in double (matra k, part j of n: (k + j / n) * 60 / mpm s); then a tempo change in the middle
 * of a matra: the position must go on from where it was (the next event at the time the two tempos give) */
static void taal_timing_checks(void)
{
    static const int MPM[3] = {20, 137, 600};
    char buf[160];
    int t, q;
    for (t = 0; t < taal_count(); t++)
        for (q = 0; q < 3; q++) {
            taal_t m;
            taal_event_t ev[16];
            double worst = 0, spm = 60.0 / MPM[q] * SCEN_FS_EXACT;     /* samples a matra */
            uint32_t at = 0, nev = 0;
            int matra = 0, part = 0, k, cycles = 0;
            taal_init(&m, 0);
            taal_set_param(&m, TAAL_P_HUMAN, 0);
            taal_set_param(&m, TAAL_P_TAAL, t);
            taal_set_param(&m, TAAL_P_MPM, MPM[q]);
            taal_set_param(&m, TAAL_P_ON, 1);
            /* the expected sequence: walk the matras with the same table the engine reads (taal_matra_parts) */
            while (cycles < 2) {
                int ne = taal_advance(&m, DSP_BLOCK, ev, 16);
                for (k = 0; k < ne; k++) {
                    double exact, d;
                    int n;
                    /* skip rests: advance (matra, part) to the next sounding part */
                    for (;;) {
                        n = taal_matra_parts(t, matra);
                        if (taal_part_bol(t, matra, part) >= 0)
                            break;
                        if (++part >= n) part = 0, matra = (matra + 1) % taal_matras(t), cycles += matra == 0;
                    }
                    exact = (cycles * taal_matras(t) + matra + (double)part / n) * spm;
                    d = fabs((double)(at + ev[k].offset) - exact);
                    if (d > worst) worst = d;
                    if (ev[k].stroke != taal_part_bol(t, matra, part)) worst = 1e9;
                    nev++;
                    if (++part >= n) part = 0, matra = (matra + 1) % taal_matras(t), cycles += matra == 0;
                }
                at += DSP_BLOCK;
                if (at > 4000000u) break;
            }
            snprintf(buf, sizeof buf, "%u events, worst %.2f samples off", nev, worst);
            if (q == 1 || worst > 1.0) {
                char nm[40];
                snprintf(nm, sizeof nm, "taal_%s_%d", taal_name(t), MPM[q]);
                check(nm, "timing within 1 sample", worst <= 1.0, buf);
            }
        }
    {   /* tempo change at 0.3 of matra 5 of Teentaal: 120 -> 240 */
        taal_t m;
        taal_event_t ev[16];
        uint32_t at = 0, change = (uint32_t)(5.3 * 0.5 * SCEN_FS_EXACT) / DSP_BLOCK * DSP_BLOCK, got = 0;
        double expect;
        taal_init(&m, 0);
        taal_set_param(&m, TAAL_P_HUMAN, 0);
        taal_set_param(&m, TAAL_P_ON, 1);
        while (at < 10u * (uint32_t)SCEN_FS_EXACT && !got) {
            int ne, k;
            if (at == change)
                taal_set_param(&m, TAAL_P_MPM, 240);
            ne = taal_advance(&m, DSP_BLOCK, ev, 16);
            for (k = 0; k < ne; k++)
                if (at > change && !got)
                    got = at + ev[k].offset;
            at += DSP_BLOCK;
        }
        /* matra 6 starts after the rest of matra 5 at the new tempo */
        expect = change + (6.0 - change / (0.5 * SCEN_FS_EXACT)) * 0.25 * SCEN_FS_EXACT;
        snprintf(buf, sizeof buf, "next event at %u, expected %.1f", got, expect);
        check("taal_tempo_change", "continuous position", fabs(got - expect) <= 1.0, buf);
    }
}

int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : "tools/test";
    char golden[512], baseline[512];
    int upd_golden = getenv("GOLDEN_UPDATE") && atoi(getenv("GOLDEN_UPDATE"));
    int upd_budget = getenv("BUDGET_UPDATE") && atoi(getenv("BUDGET_UPDATE"));
    FILE *gout = NULL, *bout = NULL;
    int fd = perf_fd(), s;
    double worst_pct = 0;
    snprintf(golden, sizeof golden, "%s/golden.txt", dir);
    snprintf(baseline, sizeof baseline, "%s/cpu_baseline.txt", dir);
    if (fd < 0)
        printf("  (perf_event_open unavailable: no CPU checks)\n");
    if (upd_golden && (gout = fopen(golden, "w")))
        fprintf(gout, "# golden renders (tools/test/regress.c): name, FNV-1a 64 of the samples.\n"
                      "# Rewritten by GOLDEN_UPDATE=1 tools/test/run_tests.sh -- only for an intended change of the sound.\n");
    if (upd_budget && fd >= 0 && (bout = fopen(baseline, "w")))
        fprintf(bout, "# host instructions per sample of engine_render (tools/test/regress.c), gcc -O2 under WSL2.\n"
                      "# The check allows +25 %%. Rewritten by BUDGET_UPDATE=1 tools/test/run_tests.sh.\n");

    /* the expected frequencies (independent of tuning.c) */
    SC[1].f_expect = ref_hz(440, 0, 1, 0);
    SC[2].f_expect = ref_hz(440, -1100, 1, 0);
    SC[3].f_expect = ref_hz(440, -1063, 1, 0);
    SC[4].f_expect = ref_hz(432, -1000, 1, 0);
    SC[5].f_expect = ref_hz(440, -1100, pow(2.0, 7.0 / 12.0), 1);
    SC[6].f_expect = ref_hz(440, -1700, pow(2.0, 10.0 / 12.0), -1);
    for (s = 1; s <= 6; s++)
        SC[s].f_max = SC[s].f_expect;
    SC[7].f_max = SC[2].f_expect;                   /* Sa C#3 throughout */
    SC[8].f_max = ref_hz(440, -800, pow(2.0, 11.0 / 12.0), 1); /* Ni, tar, Sa = E3: highest the scenario reaches */
    /* the absolute tone: ref_hz with the note in place of Sa (independent of Sa) */
    SC[9].f_expect = ref_hz(440, 700, 1, 0);                  /* G4 = 392.00 Hz */
    SC[10].f_expect = ref_hz(440, -1900, 1, 1);               /* F2 an octave up = F3 = 174.61 Hz */
    SC[9].f_max = SC[9].f_expect;
    SC[10].f_max = SC[10].f_expect;

    tuning_default_checks();
    tanpura_engine_defaults_checks();
    tanpura_harmonic_modes_checks();
    tanpura_cycle_checks();
    tanpura_mute_checks();
    tanpura_poly_checks();
    tanpura_pitch_checks();
    tanpura_equal_pitch_checks();
    for (s = 0; s < NSC; s++) {
        static scen_run_t r;
        scen_ev_t ev[48];
        const scenario_t *sc = &SC[s];
        uint32_t frames = scen_frames(sc->seconds), f;
        int32_t *lr = malloc((size_t)frames * 2u * sizeof *lr);
        int nev = 0, i;
        long long instr = 0;
        char buf[160], name[128], gv[64];
        uint64_t h;
        while (nev < 48 && sc->ev[nev]) {
            if (scen_parse(sc->ev[nev], &ev[nev]))
                return 2;
            nev++;
        }
        scen_start(&r, ev, nev);
#if defined(__linux__)
        if (fd >= 0) {
            ioctl(fd, PERF_EVENT_IOC_RESET, 0);
        }
#endif
        for (f = 0; f < frames; f += SCEN_PLAT_BLOCK) {
            r.frame = f;
            scen_apply_due(&r);
#if defined(__linux__)
            if (fd >= 0) ioctl(fd, PERF_EVENT_IOC_ENABLE, 0);
#endif
            engine_render(&r.eng, lr + 2u * f, SCEN_PLAT_BLOCK, r.master);
#if defined(__linux__)
            if (fd >= 0) ioctl(fd, PERF_EVENT_IOC_DISABLE, 0);
#endif
        }
        if (fd >= 0 && read(fd, &instr, sizeof instr) != sizeof instr)
            instr = 0;

        /* golden */
        h = fnv1a(lr, 2u * (size_t)frames);
        snprintf(name, sizeof name, "render/%s", sc->name);
        if (gout) {
            fprintf(gout, "%s %016llx\n", name, (unsigned long long)h);
        } else {
            gv[0] = 0;
            file_lookup(golden, name, gv, sizeof gv);
            snprintf(buf, sizeof buf, "%016llx%s%s", (unsigned long long)h, gv[0] ? " vs " : " (no golden)", gv);
            check(sc->name, "golden hash", gv[0] && strtoull(gv, 0, 16) == h, buf);
        }

        if (sc->tanpura) {
            double lo, hi;
            tanpura_pct(&r.eng.tanpura, &lo, &hi);
            snprintf(buf, sizeof buf, "est. %.0f-%.0f %% of the second core (budget %.0f %%)", lo, hi,
                     BUDGET_TANPURA_PCT);
            check(sc->name, "tanpura cpu vs budget", hi <= BUDGET_TANPURA_PCT, buf);
            if (hi > worst_pct)
                worst_pct = hi;
            if (r.eng.tanpura2.active) {
                tanpura_pct(&r.eng.tanpura2, &lo, &hi);
                snprintf(buf, sizeof buf, "est. %.0f-%.0f %% of the first core (budget %.0f %%)", lo, hi,
                         BUDGET_TANPURA_PCT);
                check(sc->name, "tanpura2 cpu vs budget", hi <= BUDGET_TANPURA_PCT, buf);
                if (hi > worst_pct)
                    worst_pct = hi;
            }
        }

        /* cpu */
        if (fd >= 0 && instr > 0) {
            double ips = (double)instr / frames, base, pct = ips * TARGET_CYCLES_PER_HOST_INSTR / FM1_CYCLES_PER_SAMPLE * 100;
            snprintf(name, sizeof name, "cpu/%s", sc->name);
            if (bout)
                fprintf(bout, "%s %.1f\n", name, ips);
            base = file_lookup(baseline, name, 0, 0);
            snprintf(buf, sizeof buf, "%.1f instr/sample (baseline %.1f), FM-1 est. %.2f %%", ips, base, pct);
            if (!bout)
                check(sc->name, "cpu vs baseline +25 %", base > 0 && ips <= base * 1.25, buf);
            if (sc->tabla) {
                snprintf(buf, sizeof buf, "est. %.2f %% of a core with the mixer (budget %.0f + %.0f %%)", pct,
                         BUDGET_TABLA_PCT, BUDGET_TAAL_REFTONE_MIXER_PCT);
                check(sc->name, "tabla cpu vs budget", pct <= BUDGET_TABLA_PCT + BUDGET_TAAL_REFTONE_MIXER_PCT, buf);
                if (r.eng.tabla.dropped)
                    check(sc->name, "no hits dropped", 0, 0);
            } else if (!sc->tanpura) {
                snprintf(buf, sizeof buf, "est. %.2f %% of a core (budget %.0f %%)", pct, BUDGET_TAAL_REFTONE_MIXER_PCT);
                check(sc->name, "cpu vs budget", pct <= BUDGET_TAAL_REFTONE_MIXER_PCT, buf);
                if (pct > worst_pct)
                    worst_pct = pct;
            }
        }

        /* frequency, harmonics */
        if (sc->f_expect > 0) {
            double fm = zc_freq(lr, frames, 1.0, sc->seconds - 0.05);
            double cents = 1200 * log2(fm / sc->f_expect), p1 = tone_power(lr, 2.0, sc->f_expect), worst = -999;
            int k;
            snprintf(buf, sizeof buf, "%.4f Hz vs %.4f Hz (%+.4f cents)", fm, sc->f_expect, cents);
            check(sc->name, "frequency within 0.02 cents", fabs(cents) < 0.02, buf);
            for (k = 2; k <= 6; k++)
                if (k * sc->f_expect < SCEN_FS_EXACT / 2) {
                    double d = 10 * log10(tone_power(lr, 2.0, k * sc->f_expect) / p1 + 1e-30);
                    if (d > worst)
                        worst = d;
                }
            snprintf(buf, sizeof buf, "worst of harmonics 2..6: %.1f dB", worst);
            check(sc->name, "harmonics below -90 dB", worst < -90, buf);
        }

        /* clicks: no step larger than the steepest sine at f_max and the scenario's peak allows (+1 %, +2 LSB) */
        if (sc->f_max > 0) {
            double peak = 0, bound, worst = 0;
            uint32_t at = 0;
            for (f = 0; f < 2u * frames; f++)
                if (fabs((double)lr[f]) > peak)
                    peak = fabs((double)lr[f]);
            bound = 2 * M_PI * sc->f_max / SCEN_FS_EXACT * peak * 1.01 + 2;
            for (f = 1; f < frames; f++) {
                double d = fabs((double)lr[2 * f] - lr[2 * (f - 1)]);
                if (d > worst)
                    worst = d, at = f;
            }
            snprintf(buf, sizeof buf, "largest step %.0f at %.3f s, bound %.0f", worst, at / SCEN_FS_EXACT, bound);
            check(sc->name, "no clicks", worst <= bound, buf);
        }

        /* silence */
        if (sc->silent_from >= 0) {
            uint32_t a = (uint32_t)(sc->silent_from * SCEN_FS_EXACT), bad = 0;
            for (f = 2u * a; f < 2u * frames; f++)
                bad += lr[f] != 0;
            snprintf(buf, sizeof buf, "from %.2f s: %u non-zero samples", sc->silent_from, bad);
            check(sc->name, "silence", bad == 0, buf);
        }
        snprintf(buf, sizeof buf, "%u", r.eng.mixer.clips);
        check(sc->name, "no clipping", r.eng.mixer.clips == 0, buf);
        (void)i;
        free(lr);
    }
    taal_timing_checks();
    if (gout)
        fclose(gout), printf("  golden rewritten: %s\n", golden);
    if (bout)
        fclose(bout), printf("  cpu baseline rewritten: %s\n", baseline);
    printf("%s (%d failed); worst estimated cost %.2f %% of a core\n", fails ? "REGRESS FAILED" : "regress ok", fails, worst_pct);
    return fails ? 1 : 0;
}
