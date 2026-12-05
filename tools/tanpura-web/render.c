#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "tanpura/tanpura.h"

static int parse_float(const char *text, float *value)
{
    char *end;
    errno = 0;
    *value = strtof(text, &end);
    return !errno && end != text && !*end && isfinite(*value);
}

static int parse_int(const char *text, int *value)
{
    char *end;
    long parsed;
    errno = 0;
    parsed = strtol(text, &end, 10);
    if (errno || end == text || *end || parsed < -2147483647L - 1 || parsed > 2147483647L)
        return 0;
    *value = (int)parsed;
    return 1;
}

static void put_u16(FILE *file, uint16_t value)
{
    fputc(value & 0xff, file);
    fputc(value >> 8, file);
}

static void put_u32(FILE *file, uint32_t value)
{
    put_u16(file, (uint16_t)value);
    put_u16(file, (uint16_t)(value >> 16));
}

static int valid(float value, float min, float max)
{
    return isfinite(value) && value >= min && value <= max;
}

int main(int argc, char **argv)
{
    static tanpura_t tan;
    tanpura_config_t cfg;
    int32_t block[DSP_BLOCK];
    int sa, first, jawari, volume, cycle, i;
    uint32_t frames, period_frames;
    float length, ei_scale, s0, s1, s3, xc_trim, kc, rc, pluck;
    FILE *file;

    if (argc != 16) {
        fprintf(stderr, "usage: tanpura_web_render OUT.wav SA FIRST JAWARI VOLUME L EI S0 S1 S3 XC_TRIM KC RC PLUCK CYCLE\n");
        return 2;
    }
    if (!parse_int(argv[2], &sa) || !parse_int(argv[3], &first) ||
        !parse_int(argv[4], &jawari) || !parse_int(argv[5], &volume) ||
        !parse_float(argv[6], &length) || !parse_float(argv[7], &ei_scale) ||
        !parse_float(argv[8], &s0) || !parse_float(argv[9], &s1) ||
        !parse_float(argv[10], &s3) || !parse_float(argv[11], &xc_trim) ||
        !parse_float(argv[12], &kc) || !parse_float(argv[13], &rc) ||
        !parse_float(argv[14], &pluck) || !parse_int(argv[15], &cycle) ||
        sa < TUNING_SA_MIN || sa > TUNING_SA_MAX || first < 0 || first > TANPURA_FIRST_MAX ||
        jawari < TANPURA_JAWARI_MIN || jawari > TANPURA_JAWARI_MAX || volume < 0 || volume > 100 ||
        !valid(length, 0.7f, 1.1f) || !valid(ei_scale, 0.25f, 4.0f) ||
        !valid(s0, -1.0f, 1.5f) || !valid(s1, 0.0f, 0.02f) || !valid(s3, 0.0f, 0.00002f) ||
        !valid(xc_trim, -1.0f, 1.0f) || !valid(kc, 0.0f, 600000.0f) ||
        !valid(rc, 0.0f, 5.0f) || !valid(pluck, 0.1f, 0.7f) || cycle < 25 || cycle > 600) {
        fprintf(stderr, "tanpura_web_render: invalid parameter or out-of-range value\n");
        return 2;
    }
    period_frames = (uint32_t)((double)cycle * 0.1 * DSP_FS_NUM / DSP_FS_DEN);
    frames = period_frames * 4u;

    tanpura_default_config(&cfg);
    cfg.model_L_m = length;
    cfg.model_EI_scale = ei_scale;
    cfg.model_s0 = s0;
    cfg.model_s1 = s1;
    cfg.model_s3 = s3;
    cfg.model_xc_offset_m = xc_trim * 0.001f;
    cfg.model_kc = kc;
    cfg.model_xe_ratio = pluck;
    tanpura_init(&tan, &cfg);
    tanpura_set_param(&tan, DSP_P_SA_CENTS, sa);
    tanpura_set_param(&tan, TANPURA_P_FIRST, first);
    tanpura_set_param(&tan, TANPURA_P_CYCLE, cycle);
    tanpura_set_param(&tan, TANPURA_P_HUMAN, 0);
    tanpura_set_param(&tan, TANPURA_P_PITCHVAR, 0);
    tanpura_set_param(&tan, TANPURA_P_ON, 1);
    for (i = 0; i < TANPURA_NGRP; i++)
        tanpura_set_param(&tan, TANPURA_P_JAWARI + i, jawari);
    for (i = 0; i < TANPURA_NSTR; i++)
        tanpura_set_param(&tan, TANPURA_P_VOL + i, volume);
    tanpura_take(&tan);

    file = fopen(argv[1], "wb");
    if (!file) {
        perror("tanpura_web_render: cannot create output");
        return 1;
    }
    fwrite("RIFF", 1, 4, file);
    put_u32(file, 36u + frames * 2u);
    fwrite("WAVEfmt ", 1, 8, file);
    put_u32(file, 16);
    put_u16(file, 1);
    put_u16(file, 1);
    put_u32(file, (uint32_t)(DSP_FS_NUM / DSP_FS_DEN));
    put_u32(file, (uint32_t)(DSP_FS_NUM / DSP_FS_DEN) * 2u);
    put_u16(file, 2);
    put_u16(file, 16);
    fwrite("data", 1, 4, file);
    put_u32(file, frames * 2u);

    for (uint32_t pos = 0; pos < frames; pos += DSP_BLOCK) {
        int n = (int)(frames - pos < DSP_BLOCK ? frames - pos : DSP_BLOCK);
        tanpura_take(&tan);
        for (i = 0; i < n; i++)
            block[i] = 0;
        tanpura_render(&tan, block, n);
        for (i = 0; i < n; i++) {
            int32_t sample = block[i] / 256;
            if (sample > 32767) sample = 32767;
            if (sample < -32768) sample = -32768;
            put_u16(file, (uint16_t)(int16_t)sample);
        }
    }
    if (fclose(file)) {
        perror("tanpura_web_render: cannot finish output");
        return 1;
    }
    return 0;
}
