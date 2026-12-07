/* Render one actual tanpura string through its body for offline pitch calibration.
 * The binary output is float32: target Hz, applied correction in cents, sample rate, then mono samples.
 *
 * pitch_probe SA JAWARI first|sa|kharaj|preview SELECTION FINE A4_DHZ auto|CORRECTION SECONDS OFFSET XC_OFFSET_UM
 * THREAD_POS [TEMPERAMENT] */
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tanpura/parameters.h"

static int parse_int(const char *text, int *out)
{
    char *end;
    long value;
    errno = 0;
    value = strtol(text, &end, 10);
    if (errno || end == text || *end || value < INT_MIN || value > INT_MAX)
        return 0;
    *out = (int)value;
    return 1;
}

static int parse_real(const char *text, double *out)
{
    char *end;
    errno = 0;
    *out = strtod(text, &end);
    return !errno && end != text && !*end && isfinite(*out);
}

int main(int argc, char **argv)
{
    static tanpura_t t;
    tstring_par_t p;
    tstring_coefs_t coefs;
    int32_t out[DSP_BLOCK];
    float buffer[DSP_BLOCK], header[3];
    int sa, jawari, selection, fine, a4, string, i, pos, count, xc_offset_um, thread_pos;
    int temperament = TUNING_TEMPERAMENT_EQUAL;
    float note;
    double target, correction = 0.0, seconds, offset;
    tanpura_config_t cfg;

    if (argc != 12 && argc != 13) {
        fprintf(stderr, "usage: pitch_probe SA JAWARI first|sa|kharaj|preview "
                        "SELECTION FINE A4_DHZ auto|CORRECTION SECONDS OFFSET XC_OFFSET_UM THREAD_POS "
                        "[TEMPERAMENT]\n");
        return 2;
    }
    if (!parse_int(argv[1], &sa) || !parse_int(argv[2], &jawari) ||
        !parse_int(argv[4], &selection) || !parse_int(argv[5], &fine) || !parse_int(argv[6], &a4) ||
        (strcmp(argv[7], "auto") && !parse_real(argv[7], &correction)) || !parse_real(argv[8], &seconds) ||
        !parse_real(argv[9], &offset) || !parse_int(argv[10], &xc_offset_um) || !parse_int(argv[11], &thread_pos) ||
        (argc == 13 && !parse_int(argv[12], &temperament)) ||
        (xc_offset_um != 0 && xc_offset_um != 500) || thread_pos < 0 || thread_pos > 1 ||
        temperament < TUNING_TEMPERAMENT_EQUAL || temperament >= TUNING_TEMPERAMENT_N ||
        sa < TUNING_SA_MIN || sa > TUNING_SA_MAX ||
        jawari < TANPURA_JAWARI_MIN || jawari > TANPURA_JAWARI_MAX || fine < -50 || fine > 50 || a4 < TUNING_A4_DHZ_MIN ||
        a4 > TUNING_A4_DHZ_MAX || seconds <= 0.0 || seconds > 60.0 || fabs(offset) > 300.0 ||
        fabs(correction) > 300.0) {
        fprintf(stderr, "pitch_probe: invalid argument or out-of-range value\n");
        return 2;
    }
    count = (int)(seconds * DSP_FS);
    tanpura_default_config(&cfg);
    cfg.model_xc_offset_m = (float)xc_offset_um * 1.0e-6f;
    tanpura_init(&t, &cfg);
    tanpura_set_param(&t, DSP_P_A4_DHZ, a4);
    tanpura_set_param(&t, DSP_P_SA_CENTS, sa);
    tanpura_set_param(&t, DSP_P_TEMPERAMENT, temperament);
    for (i = 0; i < TANPURA_NGRP; i++)
        tanpura_set_param(&t, TANPURA_P_JAWARI + i, jawari);
    tanpura_set_param(&t, TANPURA_P_THREAD_POS, thread_pos);
    tanpura_set_param(&t, TANPURA_P_HUMAN, 0);
    note = (float)tanpura_get_param(&t, TANPURA_P_SA_NOW);
    if (!strcmp(argv[3], "first")) {
        if (selection < 0 || selection > TANPURA_FIRST_MAX) {
            fprintf(stderr, "pitch_probe: invalid first-string swara\n");
            return 2;
        }
        string = 0;
        tanpura_set_param(&t, TANPURA_P_FIRST, selection);
        tanpura_set_param(&t, TANPURA_P_FINE, fine);
        note += tuning_swara_cents(&t.tuning, selection) - 1200.0f + (float)fine;
        tanpura_string_par(&t, string, &p);
    } else if (!strcmp(argv[3], "sa") || !strcmp(argv[3], "kharaj")) {
        string = !strcmp(argv[3], "sa") ? 1 : 3;
        tanpura_set_param(&t, TANPURA_P_FINE + string, fine);
        note += (float)(fine - (string == 3 ? 1200 : 0));
        tanpura_string_par(&t, string, &p);
    } else if (!strcmp(argv[3], "preview")) {
        string = 1;
        note = (float)selection;
        tanpura_preview_par(&t, selection, &p);
    } else {
        fprintf(stderr, "pitch_probe: unknown string profile %s\n", argv[3]);
        return 2;
    }
    target = (double)a4 * 0.1 * pow(2.0, ((double)note - 900.0) / 1200.0);
    if (!strcmp(argv[7], "auto"))
        correction = 1200.0 * log2(target / (double)p.f1);
    target *= pow(2.0, offset / 1200.0);
    if (strcmp(argv[7], "auto") || offset != 0.0) {
        float cents = note - (float)sa;
        if (!strcmp(argv[3], "first"))
            cents = (float)fine + (tuning_swara_cents(&t.tuning, selection) - 1200.0f);
        p.f1 = tuning_hz(&t.tuning, cents + (float)offset - (float)correction);
    }
    tstring_coefs(&coefs, &p, TANPURA_FS);

    tanpura_set_param(&t, TANPURA_P_ON, 1);
    tanpura_take(&t);
    for (i = 0; i < TANPURA_NSTR; i++) {
        tstring_silence(&t.str[i]);
        t.due[i] = i == string ? 0 : INT_MAX / 2;
        if (i != string)
            t.str[i].c.M = 0;
    }
    t.nominal[string] = 0;
    tstring_init(&t.str[string], &coefs);
    t.gain = 1.0f;
    header[0] = (float)target;
    header[1] = (float)correction;
    header[2] = DSP_FS;
    if (fwrite(header, sizeof header[0], 3, stdout) != 3)
        return 1;
    for (pos = 0; pos < count; pos += DSP_BLOCK) {
        int n = count - pos < DSP_BLOCK ? count - pos : DSP_BLOCK;
        if (n & 1)
            n--;
        if (!n)
            break;
        memset(out, 0, sizeof out);
        tanpura_render(&t, out, n);
        for (i = 0; i < n; i++)
            buffer[i] = (float)out[i] * (1.0f / 8388608.0f);
        if (fwrite(buffer, sizeof buffer[0], (size_t)n, stdout) != (size_t)n)
            return 1;
    }
    return 0;
}
