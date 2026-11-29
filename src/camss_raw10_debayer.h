/*
 * camss_raw10_debayer.h - Fast freestanding C11 MIPI CSI-2 packed RAW10 -> NV12 Bayer debayer
 * with black-level subtraction, 2.2 gamma LUT, and automatic brightness/white-balance scaling.
 * Supports SGRBG10 (Rear S5KJN1 4080x2296) and SBGGR10 (Front OV32D40 3264x1836).
 */
#ifndef CAMSS_RAW10_DEBAYER_H
#define CAMSS_RAW10_DEBAYER_H

#include <stdint.h>
#include <stddef.h>

typedef enum _CAM_BAYER_FMT {
    CAM_BAYER_GRBG = 0, /* S5KJN1:  (0,0)=G (0,1)=R (1,0)=B (1,1)=G */
    CAM_BAYER_BGGR = 1, /* OV32D40: (0,0)=B (0,1)=G (1,0)=G (1,1)=R */
} CAM_BAYER_FMT;

/* 256-entry linear-to-sRGB (gamma ~1/2.2) lookup table */
static const uint8_t g_CamGammaLut[256] = {
      0, 13, 22, 28, 34, 38, 42, 46, 50, 53, 56, 59, 61, 64, 66, 69,
     71, 73, 75, 77, 79, 81, 83, 85, 86, 88, 90, 92, 93, 95, 96, 98,
     99,101,102,104,105,106,108,109,110,112,113,114,115,117,118,119,
    120,121,122,124,125,126,127,128,129,130,131,132,133,134,135,136,
    137,138,139,140,141,142,143,144,145,146,147,148,148,149,150,151,
    152,153,154,155,155,156,157,158,159,159,160,161,162,163,163,164,
    165,166,167,167,168,169,170,170,171,172,173,173,174,175,175,176,
    177,178,178,179,180,180,181,182,182,183,184,184,185,186,186,187,
    188,188,189,190,190,191,192,192,193,193,194,195,195,196,197,197,
    198,198,199,200,200,201,201,202,203,203,204,204,205,206,206,207,
    207,208,208,209,210,210,211,211,212,212,213,213,214,215,215,216,
    216,217,217,218,218,219,219,220,220,221,222,222,223,223,224,224,
    225,225,226,226,227,227,228,228,229,229,230,230,231,231,232,232,
    233,233,234,234,235,235,236,236,237,237,238,238,238,239,239,240,
    240,241,241,242,242,243,243,244,244,245,245,246,246,246,247,247,
    248,248,249,249,250,250,251,251,251,252,252,253,253,254,254,255
};

static __inline uint8_t cam_raw10_px8(const uint8_t *row, uint32_t x) {
    /* Packed MIPI RAW10: every 4 pixels occupy 5 bytes; bytes 0..3 hold bits [9:2] */
    return row[(x >> 2) * 5U + (x & 3U)];
}

static __inline uint8_t cam_clamp_u8(int32_t v) {
    if (v < 0) return 0U;
    if (v > 255) return 255U;
    return (uint8_t)v;
}

static inline void cam_debayer_raw10_to_nv12(
    const uint8_t *raw, uint32_t raw_w, uint32_t raw_h, uint32_t raw_stride,
    CAM_BAYER_FMT fmt, uint8_t *nv12_dst, uint32_t dst_w, uint32_t dst_h)
{
    if (!raw || !nv12_dst || raw_w < 4U || raw_h < 4U || dst_w < 2U || dst_h < 2U) return;

    /* Quick 32x18 grid sample to compute auto-gain & simple gray-world AWB */
    uint64_t sum_r = 1, sum_g = 1, sum_b = 1;
    uint32_t samples = 0;
    const int32_t blk = 16; /* 64 in 10-bit = 16 in top-8-bit */
    for (uint32_t gy = 1U; gy < 17U; gy++) {
        uint32_t sy = ((gy * raw_h) / 18U) & ~1U;
        const uint8_t *r0 = raw + (size_t)sy * raw_stride;
        const uint8_t *r1 = r0 + raw_stride;
        for (uint32_t gx = 1U; gx < 31U; gx++) {
            uint32_t sx = ((gx * raw_w) / 32U) & ~1U;
            int32_t p00 = (int32_t)cam_raw10_px8(r0, sx)      - blk;
            int32_t p01 = (int32_t)cam_raw10_px8(r0, sx + 1U) - blk;
            int32_t p10 = (int32_t)cam_raw10_px8(r1, sx)      - blk;
            int32_t p11 = (int32_t)cam_raw10_px8(r1, sx + 1U) - blk;
            if (p00 < 0) p00 = 0;
            if (p01 < 0) p01 = 0;
            if (p10 < 0) p10 = 0;
            if (p11 < 0) p11 = 0;
            if (fmt == CAM_BAYER_GRBG) {
                sum_g += (uint64_t)(p00 + p11);
                sum_r += (uint64_t)(p01 * 2);
                sum_b += (uint64_t)(p10 * 2);
            } else {
                sum_b += (uint64_t)(p00 * 2);
                sum_g += (uint64_t)(p01 + p10);
                sum_r += (uint64_t)(p11 * 2);
            }
            samples++;
        }
    }
    uint32_t avg_g = (uint32_t)(sum_g / ((uint64_t)samples * 2ULL + 1ULL));
    /* Target linear mean ~64 (after 2.2 gamma -> ~136 mid-gray) */
    uint32_t gain_g = (avg_g >= 4U) ? ((64U * 256U) / avg_g) : (16U * 256U);
    if (gain_g < 256U) gain_g = 256U;
    if (gain_g > 12U * 256U) gain_g = 12U * 256U;
    uint32_t gain_r = (uint32_t)((gain_g * sum_g) / (sum_r + 1ULL));
    uint32_t gain_b = (uint32_t)((gain_g * sum_g) / (sum_b + 1ULL));
    if (gain_r < gain_g / 2U) gain_r = gain_g / 2U;
    if (gain_r > gain_g * 3U) gain_r = gain_g * 3U;
    if (gain_b < gain_g / 2U) gain_b = gain_g / 2U;
    if (gain_b > gain_g * 3U) gain_b = gain_g * 3U;

    uint8_t *y_plane  = nv12_dst;
    uint8_t *uv_plane = nv12_dst + (size_t)dst_w * dst_h;
    uint32_t step_x = ((raw_w - 2U) << 16) / dst_w;
    uint32_t step_y = ((raw_h - 2U) << 16) / dst_h;

    for (uint32_t dy = 0; dy < dst_h; dy++) {
        uint32_t sy = ((dy * step_y) >> 16) & ~1U;
        const uint8_t *r0 = raw + (size_t)sy * raw_stride;
        const uint8_t *r1 = r0 + raw_stride;
        uint8_t *y_row  = y_plane + (size_t)dy * dst_w;
        uint8_t *uv_row = ((dy & 1U) == 0U) ? (uv_plane + (size_t)(dy >> 1) * dst_w) : NULL;

        uint32_t fx = 0;
        for (uint32_t dx = 0; dx < dst_w; dx++, fx += step_x) {
            uint32_t sx = (fx >> 16) & ~1U;
            int32_t p00 = (int32_t)cam_raw10_px8(r0, sx)      - blk;
            int32_t p01 = (int32_t)cam_raw10_px8(r0, sx + 1U) - blk;
            int32_t p10 = (int32_t)cam_raw10_px8(r1, sx)      - blk;
            int32_t p11 = (int32_t)cam_raw10_px8(r1, sx + 1U) - blk;
            if (p00 < 0) p00 = 0;
            if (p01 < 0) p01 = 0;
            if (p10 < 0) p10 = 0;
            if (p11 < 0) p11 = 0;

            int32_t r_lin, g_lin, b_lin;
            if (fmt == CAM_BAYER_GRBG) {
                g_lin = (p00 + p11) >> 1; r_lin = p01; b_lin = p10;
            } else {
                b_lin = p00; g_lin = (p01 + p10) >> 1; r_lin = p11;
            }

            uint8_t r8 = g_CamGammaLut[cam_clamp_u8((int32_t)(((uint32_t)r_lin * gain_r) >> 8))];
            uint8_t g8 = g_CamGammaLut[cam_clamp_u8((int32_t)(((uint32_t)g_lin * gain_g) >> 8))];
            uint8_t b8 = g_CamGammaLut[cam_clamp_u8((int32_t)(((uint32_t)b_lin * gain_b) >> 8))];

            int32_t yv = ((66 * r8 + 129 * g8 + 25 * b8 + 128) >> 8) + 16;
            y_row[dx] = cam_clamp_u8(yv);

            if (uv_row && ((dx & 1U) == 0U)) {
                int32_t uv = ((-38 * r8 - 74 * g8 + 112 * b8 + 128) >> 8) + 128;
                int32_t vv = ((112 * r8 - 94 * g8 - 18 * b8 + 128) >> 8) + 128;
                uv_row[dx]      = cam_clamp_u8(uv);
                uv_row[dx + 1U] = cam_clamp_u8(vv);
            }
        }
    }
}

#endif /* CAMSS_RAW10_DEBAYER_H */
