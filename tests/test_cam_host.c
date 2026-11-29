#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../src/camss_core.h"

int main(void)
{
    /* 1. Verify exact sheng DT sensor descriptors */
    const SHENG_CAM_DESC *rear = camss_get_sensor_desc(SHENG_CAM_REAR_MAIN);
    const SHENG_CAM_DESC *front = camss_get_sensor_desc(SHENG_CAM_FRONT);
    const SHENG_CAM_DESC *depth = camss_get_sensor_desc(SHENG_CAM_REAR_DEPTH);
    assert(rear && rear->cci_idx == 0 && rear->cci_master == 1 && rear->i2c_addr7 == 0x10U && rear->reset_gpio == 118U);
    assert(front && front->cci_idx == 1 && front->cci_master == 1 && front->i2c_addr7 == 0x10U && front->reset_gpio == 120U);
    assert(depth && depth->cci_idx == 1 && depth->cci_master == 0 && depth->i2c_addr7 == 0x3CU && depth->reset_gpio == 117U);
    assert(camss_get_sensor_desc(SHENG_CAM_COUNT) == NULL);

    /* 2. Verify mainline CCI v2 command queue encoding for S5KJN1 / OV32D40 / OV02B1B */
    CCI_CMD_BUF q;
    assert(camss_cci_build_reg_read_seq(&q, rear->i2c_addr7, 0x0000U, 2U, 2U) == 0);
    assert(q.count == 4U);
    assert((q.words[0] & 0xFU) == CCI_CMD_SET_PARAM && ((q.words[0] >> 4) & 0x7FU) == 0x10U);
    assert((q.words[1] & 0xFFU) == (CCI_CMD_I2C_WRITE | (2U << 4)));
    assert((q.words[2] & 0xFU) == CCI_CMD_I2C_READ && ((q.words[2] >> 4) & 0xFFFFU) == 2U);
    assert((q.words[3] & 0xFU) == CCI_CMD_REPORT);

    assert(camss_cci_build_reg_read_seq(&q, front->i2c_addr7, 0x300AU, 2U, 3U) == 0);
    assert(((q.words[1] >> 8) & 0xFFU) == 0x30U && ((q.words[1] >> 16) & 0xFFU) == 0x0AU);
    assert(((q.words[2] >> 4) & 0xFFFFU) == 3U);

    assert(camss_cci_build_reg_read_seq(&q, depth->i2c_addr7, 0x02U, 1U, 2U) == 0);
    assert(((q.words[0] >> 4) & 0x7FU) == 0x3CU);
    assert(((q.words[1] >> 8) & 0xFFU) == 0x02U);

    /* 3. Verify sensor chip ID validation (positive & negative cases) */
    uint8_t s5k_id[2] = { 0x38, 0xE1 };
    uint8_t ov32_id[3] = { 0x56, 0x32, 0x44 };
    uint8_t ov02_id[2] = { 0x00, 0x2B };
    uint8_t bad_id[2] = { 0xFF, 0xFF };
    assert(camss_validate_chip_id(SHENG_CAM_REAR_MAIN,  s5k_id,  2) == 0);
    assert(camss_validate_chip_id(SHENG_CAM_FRONT,      ov32_id, 3) == 0);
    assert(camss_validate_chip_id(SHENG_CAM_REAR_DEPTH, ov02_id, 2) == 0);
    assert(camss_validate_chip_id(SHENG_CAM_REAR_MAIN,  bad_id,  2) < 0);

    /* 4. Verify NV12 buffer size & ASan-checked frame fill */
    size_t sz = camss_nv12_frame_bytes(1280U, 720U);
    assert(sz == 1280U * 720U * 3U / 2U);
    assert(camss_nv12_frame_bytes(1281U, 720U) == 0U);
    uint8_t *fb = (uint8_t *)malloc(sz);
    assert(fb != NULL);
    camss_fill_nv12_colorbar(fb, 1280U, 720U, 7U, 0U);
    camss_fill_nv12_colorbar(fb, 1280U, 720U, 8U, 1U);
    free(fb);

    printf("PASS: SM8550 CAMSS CCI queue encoding, S5KJN1/OV32D40/OV02B1B IDs, and NV12 ASan+UBSan tests\n");
    return 0;
}
