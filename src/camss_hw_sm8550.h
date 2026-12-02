/*
 * camss_hw_sm8550.h - Mainline-aligned Qualcomm SM8550 Camera Subsystem hardware bring-up
 * (RPMh MMCX/MXC + PM8010M rails, GCC/CAMCC clocks & PLL0/PLL2, TLMM pinmux, CCI v2 I2C).
 *
 * All register offsets & sequences verified 1:1 against mainline Linux:
 *   - drivers/clk/qcom/gcc-sm8550.c
 *   - drivers/clk/qcom/camcc-sm8550.c
 *   - drivers/clk/qcom/clk-alpha-pll.c
 *   - drivers/i2c/busses/i2c-qcom-cci.c
 *   - drivers/pinctrl/qcom/pinctrl-sm8550.c
 *   - arch/arm64/boot/dts/qcom/sm8550-xiaomi-sheng.dts
 */
#ifndef CAMSS_HW_SM8550_H
#define CAMSS_HW_SM8550_H

#include <ntddk.h>
#include <stdint.h>

/* ---- Physical Bases ---- */
#define SM8550_CAM_PA_CMD_DB         0x81C60000ULL
#define SM8550_CAM_SZ_CMD_DB         0x00020000U
#define SM8550_CAM_PA_APPS_RSC       0x17A20000ULL
#define SM8550_CAM_SZ_APPS_RSC       0x00010000U
#define SM8550_CAM_PA_GCC            0x00100000ULL
#define SM8550_CAM_SZ_GCC            0x00040000U
#define SM8550_CAM_PA_TLMM           0x0F100000ULL
#define SM8550_CAM_SZ_TLMM           0x00300000U
#define SM8550_CAM_PA_CAMCC          0x0ADE0000ULL
#define SM8550_CAM_SZ_CAMCC          0x00020000U
#define SM8550_CAM_PA_CCI0           0x0AC15000ULL
#define SM8550_CAM_PA_CCI1           0x0AC16000ULL
#define SM8550_CAM_SZ_CCI            0x00001000U
#define SM8550_CAM_PA_CSID_WRAPPER   0x0ACB6000ULL
#define SM8550_CAM_PA_CSID_LITE0     0x0ACCA000ULL
#define SM8550_CAM_PA_VFE_LITE0      0x0ACCB000ULL
#define SM8550_CAM_PA_CSID_LITE1     0x0ACCE000ULL
#define SM8550_CAM_PA_VFE_LITE1      0x0ACCF000ULL
#define SM8550_CAM_PA_CSIPHY3        0x0ACEA000ULL
#define SM8550_CAM_PA_CSIPHY4        0x0ACEC000ULL

/* ---- Exact SM8550 GCC Camera Clock Offsets (gcc-sm8550.c) ---- */
#define SM8550_GCC_CAM_BCR           0x26000U
#define SM8550_GCC_CAM_AHB_CBCR      0x26004U
#define SM8550_GCC_CAM_NRT_AHB_CBCR  0x26008U
#define SM8550_GCC_CAM_RT_AHB_CBCR   0x2600CU
#define SM8550_GCC_CAM_HF_AXI_CBCR   0x26010U
#define SM8550_GCC_CAM_SF_AXI_CBCR   0x2601CU
#define SM8550_GCC_CAM_XO_CBCR       0x26028U

/* ---- Exact SM8550 CAM_CC Offsets (camcc-sm8550.c) ---- */
#define CAMCC_PLL0_BASE              0x00000U  /* Lucid OLE (1200/600/400 MHz) */
#define CAMCC_PLL2_BASE              0x02000U  /* Rivian EVO (960 MHz for MCLK 24 MHz) */
#define CAMCC_FAST_AHB_RCGR          0x10018U
#define CAMCC_SLOW_AHB_RCGR          0x10148U
#define CAMCC_CPHY_RX_RCGR           0x11290U
#define CAMCC_IFE_LITE_RCGR          0x13000U
#define CAMCC_IFE_LITE_CBCR          0x1312CU
#define CAMCC_CPAS_IFE_LITE_CBCR     0x13138U
#define CAMCC_IFE_LITE_CSID_RCGR     0x1313CU
#define CAMCC_IFE_LITE_CSID_CBCR     0x13268U
#define CAMCC_IFE_LITE_CPHY_RX_CBCR  0x13274U
#define CAMCC_IFE_LITE_AHB_CBCR      0x13278U
#define CAMCC_CCI0_RCGR              0x13900U
#define CAMCC_CCI0_CBCR              0x13A2CU
#define CAMCC_CCI1_RCGR              0x13A30U
#define CAMCC_CCI1_CBCR              0x13B5CU
#define CAMCC_CPAS_AHB_CBCR          0x13C90U
#define CAMCC_CPAS_FAST_AHB_CBCR     0x13C9CU
#define CAMCC_CSID_RCGR              0x13CA8U
#define CAMCC_CSID_CBCR              0x13DD4U
#define CAMCC_CAMNOC_AXI_RCGR        0x13DE0U
#define CAMCC_CAMNOC_AXI_CBCR        0x13F0CU
#define CAMCC_CAMNOC_DCD_XO_CBCR     0x13F18U
#define CAMCC_CAMNOC_XO_CBCR         0x13F1CU
#define CAMCC_TITAN_TOP_GDSCR_V2     0x14058U
#define CAMCC_CORE_AHB_CBCR          0x1406CU
#define CAMCC_XO_RCGR                0x14070U
#define CAMCC_GDSC_CLK_CBCR          0x1419CU
#define CAMCC_SLEEP_CLK_CBCR         0x142CCU
#define CAMCC_MCLK2_RCGR             0x15260U
#define CAMCC_MCLK2_CBCR             0x1538CU
#define CAMCC_MCLK4_RCGR             0x154C0U
#define CAMCC_MCLK4_CBCR             0x155ECU
#define CAMCC_CSID_CSIPHY_RX_CBCR    0x15AB4U
#define CAMCC_CSI3PHYTIMER_RCGR      0x15D20U
#define CAMCC_CSI3PHYTIMER_CBCR      0x15E4CU
#define CAMCC_CSIPHY3_CBCR           0x15E50U
#define CAMCC_CSI4PHYTIMER_RCGR      0x15E54U
#define CAMCC_CSI4PHYTIMER_CBCR      0x15F80U
#define CAMCC_CSIPHY4_CBCR           0x15F84U

/* ---- Exact Linux i2c-qcom-cci.c v2 Registers ---- */
#define CCI2_HW_VERSION              0x0000U
#define CCI2_RESET_CMD               0x0004U
#define CCI2_RESET_CMD_MASK          0x0F73F3F7U
#define CCI2_RESET_CMD_M0_MASK       0x000003F1U
#define CCI2_RESET_CMD_M1_MASK       0x0003F001U
#define CCI2_QUEUE_START             0x0008U
#define CCI2_HALT_REQ                0x0034U
#define CCI2_SCL_CTL(m)              (0x0100U + 0x100U * (m))
#define CCI2_SDA_CTL_0(m)            (0x0104U + 0x100U * (m))
#define CCI2_SDA_CTL_1(m)            (0x0108U + 0x100U * (m))
#define CCI2_SDA_CTL_2(m)            (0x010CU + 0x100U * (m))
#define CCI2_MISC_CTL(m)             (0x0110U + 0x100U * (m))
#define CCI2_READ_DATA(m)            (0x0118U + 0x100U * (m))
#define CCI2_READ_BUF_LEVEL(m)       (0x011CU + 0x100U * (m))
#define CCI2_Q_EXEC_WORD_CNT(m, n)   (0x0300U + 0x200U * (m) + 0x100U * (n))
#define CCI2_Q_CUR_WORD_CNT(m, n)    (0x0304U + 0x200U * (m) + 0x100U * (n))
#define CCI2_Q_LOAD_DATA(m, n)       (0x0310U + 0x200U * (m) + 0x100U * (n))
#define CCI2_IRQ_GLOBAL_CLEAR        0x0C00U
#define CCI2_IRQ_MASK_0              0x0C04U
#define CCI2_IRQ_CLEAR_0             0x0C08U
#define CCI2_IRQ_STATUS_0            0x0C0CU

#define CCI2_IRQ_M0_RD_DONE          (1U << 0)
#define CCI2_IRQ_M0_Q0_REPORT        (1U << 4)
#define CCI2_IRQ_M0_Q1_REPORT        (1U << 8)
#define CCI2_IRQ_M1_RD_DONE          (1U << 12)
#define CCI2_IRQ_M1_Q0_REPORT        (1U << 16)
#define CCI2_IRQ_M1_Q1_REPORT        (1U << 20)
#define CCI2_IRQ_RST_DONE_ACK        (1U << 24)
#define CCI2_IRQ_M0_HALT_ACK         (1U << 25)
#define CCI2_IRQ_M1_HALT_ACK         (1U << 26)
#define CCI2_IRQ_M0_ERROR            0x18000EE6U
#define CCI2_IRQ_M1_ERROR            0x60EE6000U

#define CCI2_OP_SET_PARAM            1U
#define CCI2_OP_REPORT               8U
#define CCI2_OP_WRITE                9U
#define CCI2_OP_READ                 10U
#define CCI2_REPORT_IRQ_EN           (1U << 8)

typedef struct _CAM_SM8550_BRINGUP {
    uint32_t rpmh_mask;
    uint32_t mmcx_vlvl;
    uint32_t mxc_vlvl;
    uint32_t gcc_bcr;
    uint32_t gcc_ahb;
    uint32_t gcc_xo;
    uint32_t gcc_hf_axi;
    uint32_t titan_gdscr;
    uint32_t titan_cfg;
    uint32_t pll0_mode;
    uint32_t pll2_mode;
    uint32_t cpas_ahb;
    uint32_t camnoc_axi;
    uint32_t cci0_cbcr;
    uint32_t cci1_cbcr;
    uint32_t mclk2_cbcr;
    uint32_t mclk4_cbcr;
    uint32_t csid_cbcr;
    uint32_t ife_lite_cbcr;
    uint32_t csiphy3_cbcr;
    uint32_t csiphy4_cbcr;
    uint32_t cci0_ver;
    uint32_t cci1_ver;
    uint32_t csid_ver;
    uint32_t cci0_rst_ok;
    uint32_t cci1_rst_ok;
    uint32_t cci_clk_37m5;
    uint32_t rear_id;
    uint32_t rear_err;
    uint32_t front_id;
    uint32_t front_err;
} CAM_SM8550_BRINGUP;

static __inline uint32_t cam_rd32(volatile uint8_t *base, uint32_t off) {
    __dmb(_ARM64_BARRIER_SY);
    uint32_t v = *(volatile uint32_t *)(base + off);
    __dmb(_ARM64_BARRIER_SY);
    return v;
}

static __inline void cam_wr32(volatile uint8_t *base, uint32_t off, uint32_t val) {
    __dmb(_ARM64_BARRIER_SY);
    *(volatile uint32_t *)(base + off) = val;
    __dmb(_ARM64_BARRIER_SY);
}

static __inline void cam_sleep_ms(uint32_t ms) {
    LARGE_INTEGER d;
    d.QuadPart = -(LONGLONG)ms * 10000LL;
    KeDelayExecutionThread(KernelMode, FALSE, &d);
}

/* ---- Minimal standalone SM8550 CMD-DB + RPMh RSC DRV2 TCS sender ---- */
typedef struct {
    uint32_t addr;
    uint16_t levels[16];
    uint32_t level_cnt;
} CAM_RPMH_RES;

static uint16_t cam_le16(const uint8_t *p) { return (uint16_t)(p[0] | ((uint16_t)p[1] << 8)); }
static uint32_t cam_le32(const uint8_t *p) { return (uint32_t)cam_le16(p) | ((uint32_t)cam_le16(p + 2) << 16); }

static int cam_cmd_db_find(const uint8_t *db, uint32_t sz, const char *name, CAM_RPMH_RES *out) {
    if (!db || sz < 144U || cam_le32(db + 4U) != 0x0C0330DBU || !name || !out) return 0;
    uint8_t key[8] = {0};
    for (uint32_t i = 0; i < 8U && name[i]; i++) key[i] = (uint8_t)name[i];
    for (uint32_t s = 0; s < 8U; s++) {
        const uint8_t *slv = db + 8U + 16U * s;
        if (!cam_le16(slv)) break;
        uint32_t heads = 144U + cam_le16(slv + 2U);
        uint32_t data  = 144U + cam_le16(slv + 4U);
        uint32_t cnt   = cam_le16(slv + 6U);
        if (heads + cnt * 24U > sz) return 0;
        for (uint32_t e = 0; e < cnt; e++) {
            const uint8_t *ent = db + heads + 24U * e;
            int eq = 1;
            for (uint32_t k = 0; k < 8U; k++) {
                if (ent[k] != key[k]) { eq = 0; break; }
            }
            if (!eq) continue;
            for (size_t z = 0; z < sizeof(*out); z++) ((uint8_t *)out)[z] = 0;
            out->addr = cam_le32(ent + 16U);
            uint32_t dlen = cam_le16(ent + 20U);
            uint32_t at   = data + cam_le16(ent + 22U);
            if (!out->addr || at + dlen > sz) return 0;
            for (uint32_t l = 0; l + 1U < dlen && out->level_cnt < 16U; l += 2U) {
                uint16_t lv = cam_le16(db + at + l);
                if (out->level_cnt && !lv) break;
                out->levels[out->level_cnt++] = lv;
            }
            return 1;
        }
    }
    return 0;
}

static uint32_t cam_arc_hlvl(const CAM_RPMH_RES *res, uint16_t min_vlvl) {
    if (!res || res->level_cnt == 0U) return 1U;
    uint32_t best = 0U;
    for (uint32_t i = 0; i < res->level_cnt; i++) {
        if (res->levels[i] == 0U && i > 0U) break;
        best = i;
        if (res->levels[i] >= min_vlvl) return i;
    }
    return best;
}

/* Use TCS 1 (stride 672) to avoid colliding with WinQcomSensors (TCS 0) and WinQcomIris (TCS 2) */
static int cam_rpmh_send_one(volatile uint8_t *rsc, uint32_t drv_major, uint32_t addr, uint32_t data) {
    const uint32_t tcs = 1U;
    const uint32_t tcs_bit = (1U << tcs);
    const uint32_t top = 0x0D00U;
    const uint32_t base = top + 672U * tcs;
    const uint32_t irqen  = 0x00U;
    const uint32_t irqst  = 0x04U;
    const uint32_t irqclr = 0x08U;
    const uint32_t wait   = (drv_major >= 3U) ? 0x20U : 0x10U;
    const uint32_t ctrl   = (drv_major >= 3U) ? 0x24U : 0x14U;
    const uint32_t stat   = (drv_major >= 3U) ? 0x28U : 0x18U;
    const uint32_t cmden  = (drv_major >= 3U) ? 0x2CU : 0x1CU;
    const uint32_t msgid  = (drv_major >= 3U) ? 0x34U : 0x30U;
    const uint32_t caddr  = (drv_major >= 3U) ? 0x38U : 0x34U;
    const uint32_t cdata  = (drv_major >= 3U) ? 0x3CU : 0x38U;

    /* Wait for TCS1 idle (status bit 0 == 1) */
    for (uint32_t i = 0; i < 200U; i++) {
        if ((cam_rd32(rsc, base + stat) & 1U) != 0U) break;
        KeStallExecutionProcessor(50U);
    }
    if ((cam_rd32(rsc, base + stat) & 1U) == 0U) return 0;

    uint32_t svIrq = cam_rd32(rsc, top + irqen);
    if ((svIrq & tcs_bit) == 0U) cam_wr32(rsc, top + irqen, svIrq | tcs_bit);

    cam_wr32(rsc, base + ctrl, 0U);
    cam_wr32(rsc, top + irqclr, tcs_bit);
    cam_wr32(rsc, base + cmden, 0U);
    cam_wr32(rsc, base + msgid, 8U | (1U << 8) | (1U << 16));
    cam_wr32(rsc, base + caddr, addr);
    cam_wr32(rsc, base + cdata, data);
    cam_wr32(rsc, base + wait, 1U);
    cam_wr32(rsc, base + cmden, 1U);

    /* Exact Linux rpmh-rsc write_tcs_reg_sync trigger sequence */
    uint32_t c = cam_rd32(rsc, base + ctrl);
    c &= ~(1U << 24); cam_wr32(rsc, base + ctrl, c); (void)cam_rd32(rsc, base + ctrl);
    c &= ~(1U << 16); cam_wr32(rsc, base + ctrl, c); (void)cam_rd32(rsc, base + ctrl);
    c |=  (1U << 16); cam_wr32(rsc, base + ctrl, c); (void)cam_rd32(rsc, base + ctrl);
    c |=  (1U << 24); cam_wr32(rsc, base + ctrl, c); (void)cam_rd32(rsc, base + ctrl);

    int acked = 0;
    for (uint32_t i = 0; i < 1000U; i++) {
        if ((cam_rd32(rsc, top + irqst) & tcs_bit) != 0U) { acked = 1; break; }
        KeStallExecutionProcessor(20U);
    }
    cam_wr32(rsc, top + irqclr, tcs_bit);
    cam_wr32(rsc, base + ctrl, 0U);
    cam_wr32(rsc, base + cmden, 0U);
    return acked;
}

static void cam_vote_rails(CAM_SM8550_BRINGUP *st) {
    PHYSICAL_ADDRESS pa;
    uint8_t *db = (uint8_t *)ExAllocatePool2(POOL_FLAG_NON_PAGED, SM8550_CAM_SZ_CMD_DB, 'MACQ');
    if (!db) return;

    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CMD_DB;
    volatile uint8_t *dbva = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CMD_DB, PAGE_READWRITE | PAGE_NOCACHE);
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_APPS_RSC;
    volatile uint8_t *rsc = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_APPS_RSC, PAGE_READWRITE | PAGE_NOCACHE);
    if (!dbva || !rsc) {
        if (dbva) MmUnmapIoSpace((PVOID)dbva, SM8550_CAM_SZ_CMD_DB);
        if (rsc)  MmUnmapIoSpace((PVOID)rsc, SM8550_CAM_SZ_APPS_RSC);
        ExFreePoolWithTag(db, 'MACQ');
        return;
    }

    for (uint32_t i = 0; i < SM8550_CAM_SZ_CMD_DB; i += 4U) {
        *(uint32_t *)(db + i) = cam_rd32(dbva, i);
    }
    MmUnmapIoSpace((PVOID)dbva, SM8550_CAM_SZ_CMD_DB);

    uint32_t drv_major = (cam_rd32(rsc, 0U) >> 16) & 0xFFU;

    /* 1. Vote ARC power domains: xo.lvl, mxc.lvl (NOM=256), mmcx.lvl (NOM=256) */
    CAM_RPMH_RES res;
    if (cam_cmd_db_find(db, SM8550_CAM_SZ_CMD_DB, "xo.lvl", &res)) {
        uint32_t hl = cam_arc_hlvl(&res, 0x80U);
        if (cam_rpmh_send_one(rsc, drv_major, res.addr, hl)) st->rpmh_mask |= (1U << 0);
    }
    if (cam_cmd_db_find(db, SM8550_CAM_SZ_CMD_DB, "mxc.lvl", &res)) {
        uint32_t hl = cam_arc_hlvl(&res, 256U);
        st->mxc_vlvl = hl;
        if (cam_rpmh_send_one(rsc, drv_major, res.addr, hl)) st->rpmh_mask |= (1U << 1);
    }
    if (cam_cmd_db_find(db, SM8550_CAM_SZ_CMD_DB, "mmcx.lvl", &res)) {
        uint32_t hl = cam_arc_hlvl(&res, 256U);
        st->mmcx_vlvl = hl;
        if (cam_rpmh_send_one(rsc, drv_major, res.addr, hl)) st->rpmh_mask |= (1U << 2);
    }

    /* 2. Vote VRM rails: parent PM8010M supplies (bobb2, smpg4, smpg6) + CSIPHY + S5KJN1 + OV32D40 */
    static const struct { const char *name; uint32_t mv; } kRails[] = {
        { "bobb2", 3296U }, /* parent of ldom3 (OV32D40 AVDD) & ldom4 (S5KJN1 AVDD) per sheng.dts */
        { "smpg4", 1350U }, /* parent of ldom1/ldom2 */
        { "smpg6", 1900U }, /* parent of ldom5 */
        { "ldoe1",  880U }, /* CSIPHY 0.88V */
        { "ldoe3", 1200U }, /* CSIPLL 1.2V */
        { "ldob4", 1800U }, /* S5KJN1 vddio */
        { "ldom2", 1080U }, /* S5KJN1 vddd */
        { "ldom4", 2800U }, /* S5KJN1 vdda */
        { "ldom5", 1800U }, /* OV32D40 vddio */
        { "ldom1", 1200U }, /* OV32D40 dvdd */
        { "ldom3", 2800U }, /* OV32D40 avdd */
    };
    for (uint32_t i = 0; i < (uint32_t)(sizeof(kRails) / sizeof(kRails[0])); i++) {
        if (!cam_cmd_db_find(db, SM8550_CAM_SZ_CMD_DB, kRails[i].name, &res)) continue;
        cam_rpmh_send_one(rsc, drv_major, res.addr + 8U, 7U);         /* HPM */
        cam_rpmh_send_one(rsc, drv_major, res.addr,      kRails[i].mv);
        if (cam_rpmh_send_one(rsc, drv_major, res.addr + 4U, 1U)) {   /* ENABLE */
            st->rpmh_mask |= (1U << (3U + i));
        }
    }

    /* 3. Vote BCMs for CAMNOC HF/Config paths (CN0, MM0, MM1) */
    static const char *const kBcms[] = { "CN0", "MM0", "MM1" };
    for (uint32_t i = 0; i < 3U; i++) {
        if (cam_cmd_db_find(db, SM8550_CAM_SZ_CMD_DB, kBcms[i], &res)) {
            uint32_t vote = 0x200U;
            if (cam_rpmh_send_one(rsc, drv_major, res.addr, (1U << 30) | (1U << 29) | (vote << 14) | vote)) {
                st->rpmh_mask |= (1U << (16U + i));
            }
        }
    }

    MmUnmapIoSpace((PVOID)rsc, SM8550_CAM_SZ_APPS_RSC);
    ExFreePoolWithTag(db, 'MACQ');
    cam_sleep_ms(10);
}

static uint32_t cam_enable_cbcr_hwcg(volatile uint8_t *base, uint32_t off) {
    /* Exact Linux gcc-sm8550.c / Sm8550VideoCc.c: preserve HW_CTL (bit 1) on HWCG-gated branches */
    uint32_t v = cam_rd32(base, off);
    cam_wr32(base, off, v | 1U);
    if (v & 2U) return cam_rd32(base, off);
    for (uint32_t i = 0; i < 200U; i++) {
        v = cam_rd32(base, off);
        if ((v & 0x80000000U) == 0U) break;
        KeStallExecutionProcessor(10U);
    }
    return v;
}

static uint32_t cam_enable_cbcr(volatile uint8_t *base, uint32_t off) {
    uint32_t v = cam_rd32(base, off);
    cam_wr32(base, off, v | 1U);
    for (uint32_t i = 0; i < 200U; i++) {
        v = cam_rd32(base, off);
        if ((v & 0x80000000U) == 0U) break;
        KeStallExecutionProcessor(10U);
    }
    return v;
}

static void cam_rcg2_set(volatile uint8_t *cc, uint32_t cmd_off, uint32_t src, uint32_t hid,
                         uint32_t m, uint32_t n) {
    /* Exact Linux clk_rcg2_shared_ops: force ROOT_EN -> wait ROOT_OFF=0 -> CFG -> UPDATE -> clear ROOT_EN */
    cam_wr32(cc, cmd_off, cam_rd32(cc, cmd_off) | 2U); /* ROOT_EN */
    for (uint32_t i = 0; i < 200U; i++) {
        if ((cam_rd32(cc, cmd_off) & 0x80000000U) == 0U) break;
        KeStallExecutionProcessor(5U);
    }
    uint32_t cfg = (src << 8) | (hid & 0x1FU);
    if (n != 0U) {
        cfg |= (2U << 12); /* dual-edge MND mode */
        cam_wr32(cc, cmd_off + 0x08U, m & 0xFFU);
        cam_wr32(cc, cmd_off + 0x0CU, (~(n - m)) & 0xFFU);
        cam_wr32(cc, cmd_off + 0x10U, (~(n)) & 0xFFU);
    }
    cam_wr32(cc, cmd_off + 0x04U, cfg);
    cam_wr32(cc, cmd_off + 0x00U, cam_rd32(cc, cmd_off + 0x00U) | 1U); /* UPDATE */
    for (uint32_t i = 0; i < 200U; i++) {
        if ((cam_rd32(cc, cmd_off + 0x00U) & 1U) == 0U) break;
        KeStallExecutionProcessor(5U);
    }
    cam_wr32(cc, cmd_off, cam_rd32(cc, cmd_off) & ~2U); /* clear ROOT_EN */
}

/* Lucid OLE PLL enable (CAM_CC_PLL0 @ 0x0000: 1200 MHz MAIN, 600 MHz EVEN, 400 MHz ODD) */
static uint32_t cam_enable_pll0_lucid_ole(volatile uint8_t *cc) {
    uint32_t b = CAMCC_PLL0_BASE;
    uint32_t mode = cam_rd32(cc, b + 0x00U);
    if ((mode & (1U << 31)) != 0U && (mode & 1U) != 0U) return mode;
    cam_wr32(cc, b + 0x04U, 0U);          /* OPMODE = STANDBY */
    cam_wr32(cc, b + 0x00U, mode & ~1U);  /* clear OUTCTRL */
    /* Lucid OLE requires TRION_PLL_CAL_VAL (0x44) in bits 23:16 and 31:24 of L_VAL (Sm8550VideoCc.c) */
    cam_wr32(cc, b + 0x10U, 0x3EU | (0x44U << 16) | (0x44U << 24));
    cam_wr32(cc, b + 0x14U, 0x8000U);     /* ALPHA_VAL = 0x8000 -> 62.5 * 19.2 = 1200 MHz */
    cam_wr32(cc, b + 0x18U, 0x00008400U); /* USER_CTL (EVEN=div2, ODD=div3) */
    cam_wr32(cc, b + 0x1CU, 0x00000005U); /* USER_CTL_U */
    cam_wr32(cc, b + 0x20U, 0x20485699U); /* CONFIG_CTL */
    cam_wr32(cc, b + 0x24U, 0x00182261U); /* CONFIG_CTL_U */
    cam_wr32(cc, b + 0x28U, 0x82AA299CU); /* CONFIG_CTL_U1 */
    cam_wr32(cc, b + 0x30U, 0x00000003U); /* TEST_CTL_U */
    cam_wr32(cc, b + 0x34U, 0x00009000U); /* TEST_CTL_U1 */
    cam_wr32(cc, b + 0x38U, 0x00000034U); /* TEST_CTL_U2 */
    /* Release RESET_N, enable RUN mode */
    cam_wr32(cc, b + 0x00U, cam_rd32(cc, b + 0x00U) | 0x04U); /* RESET_N */
    KeStallExecutionProcessor(10U);
    cam_wr32(cc, b + 0x04U, 1U);          /* OPMODE = RUN */
    for (uint32_t i = 0; i < 1500U; i++) {
        if ((cam_rd32(cc, b + 0x00U) & (1U << 31)) != 0U) break;
        KeStallExecutionProcessor(1U);
    }
    /* Enable MAIN, EVEN, ODD outputs */
    cam_wr32(cc, b + 0x18U, cam_rd32(cc, b + 0x18U) | 0x07U);
    cam_wr32(cc, b + 0x00U, cam_rd32(cc, b + 0x00U) | 0x01U); /* OUTCTRL */
    return cam_rd32(cc, b + 0x00U);
}

/* Rivian EVO PLL enable (CAM_CC_PLL2 @ 0x2000: 960 MHz MAIN for 24 MHz MCLK) */
static uint32_t cam_enable_pll2_rivian_evo(volatile uint8_t *cc) {
    uint32_t b = CAMCC_PLL2_BASE;
    uint32_t mode = cam_rd32(cc, b + 0x00U);
    if ((mode & (1U << 31)) != 0U && (mode & 7U) == 7U) return mode;
    cam_wr32(cc, b + 0x04U, 0U);          /* OPMODE = STANDBY */
    cam_wr32(cc, b + 0x00U, mode & ~7U);
    cam_wr32(cc, b + 0x10U, 0x32U);       /* L_VAL = 50 -> 50 * 19.2 = 960 MHz */
    cam_wr32(cc, b + 0x14U, 0x00000000U); /* USER_CTL */
    cam_wr32(cc, b + 0x18U, 0x00100000U); /* USER_CTL_U */
    cam_wr32(cc, b + 0x1CU, 0x10000030U); /* CONFIG_CTL */
    cam_wr32(cc, b + 0x20U, 0x80890263U); /* CONFIG_CTL_U */
    cam_wr32(cc, b + 0x24U, 0x00000217U); /* CONFIG_CTL_U1 */
    cam_wr32(cc, b + 0x00U, 0x00000006U); /* BYPASSNL | RESET_N */
    KeStallExecutionProcessor(10U);
    cam_wr32(cc, b + 0x04U, 1U);          /* OPMODE = RUN */
    for (uint32_t i = 0; i < 500U; i++) {
        if ((cam_rd32(cc, b + 0x00U) & (1U << 31)) != 0U) break;
        KeStallExecutionProcessor(10U);
    }
    cam_wr32(cc, b + 0x14U, cam_rd32(cc, b + 0x14U) | 0x01U); /* MAIN_OUT */
    cam_wr32(cc, b + 0x00U, cam_rd32(cc, b + 0x00U) | 0x01U); /* OUTCTRL */
    return cam_rd32(cc, b + 0x00U);
}

/* ---- Exact Linux i2c-qcom-cci.c v2 Reset, Init, Write, Read ---- */
static int cam_cci2_reset_init(volatile uint8_t *cci, uint32_t is_37m5) {
    cam_wr32(cci, CCI2_IRQ_MASK_0, 0xFFFFFFFFU);
    cam_wr32(cci, CCI2_IRQ_CLEAR_0, 0xFFFFFFFFU);
    cam_wr32(cci, CCI2_IRQ_GLOBAL_CLEAR, 1U);

    cam_wr32(cci, CCI2_RESET_CMD, CCI2_RESET_CMD_MASK);
    int rst_ok = 0;
    for (uint32_t i = 0; i < 500U; i++) {
        uint32_t st = cam_rd32(cci, CCI2_IRQ_STATUS_0);
        if (st & CCI2_IRQ_RST_DONE_ACK) {
            cam_wr32(cci, CCI2_IRQ_CLEAR_0, st);
            cam_wr32(cci, CCI2_IRQ_GLOBAL_CLEAR, 1U);
            rst_ok = 1;
            break;
        }
        KeStallExecutionProcessor(20U);
    }

    /* Configure 400kHz Fast Mode timing on BOTH masters (exact Linux cci_hw_params) */
    for (uint32_t m = 0; m < 2U; m++) {
        if (is_37m5) {
            cam_wr32(cci, CCI2_SCL_CTL(m),   (38U << 16) | 56U);
            cam_wr32(cci, CCI2_SDA_CTL_0(m), (40U << 16) | 40U);
            cam_wr32(cci, CCI2_SDA_CTL_1(m), (22U << 16) | 35U);
            cam_wr32(cci, CCI2_SDA_CTL_2(m), (62U << 16));
            cam_wr32(cci, CCI2_MISC_CTL(m),  (6U << 4) | 3U);
        } else {
            cam_wr32(cci, CCI2_SCL_CTL(m),   (20U << 16) | 28U);
            cam_wr32(cci, CCI2_SDA_CTL_0(m), (21U << 16) | 21U);
            cam_wr32(cci, CCI2_SDA_CTL_1(m), (13U << 16) | 18U);
            cam_wr32(cci, CCI2_SDA_CTL_2(m), (32U << 16));
            cam_wr32(cci, CCI2_MISC_CTL(m),  (6U << 4) | 3U);
        }
    }
    return rst_ok;
}

static uint32_t cam_cci2_run_queue(volatile uint8_t *cci, uint32_t m, uint32_t q) {
    uint32_t cnt = cam_rd32(cci, CCI2_Q_CUR_WORD_CNT(m, q));
    cam_wr32(cci, CCI2_Q_EXEC_WORD_CNT(m, q), cnt);
    cam_wr32(cci, CCI2_IRQ_CLEAR_0, 0xFFFFFFFFU);
    cam_wr32(cci, CCI2_IRQ_GLOBAL_CLEAR, 1U);
    cam_wr32(cci, CCI2_QUEUE_START, 1U << (m * 2U + q));

    uint32_t done_mask = (m == 0U)
        ? (CCI2_IRQ_M0_RD_DONE | CCI2_IRQ_M0_Q0_REPORT | CCI2_IRQ_M0_Q1_REPORT)
        : (CCI2_IRQ_M1_RD_DONE | CCI2_IRQ_M1_Q0_REPORT | CCI2_IRQ_M1_Q1_REPORT);
    uint32_t err_mask = (m == 0U) ? CCI2_IRQ_M0_ERROR : CCI2_IRQ_M1_ERROR;

    for (uint32_t i = 0; i < 1000U; i++) {
        uint32_t st = cam_rd32(cci, CCI2_IRQ_STATUS_0);
        if (st & (done_mask | err_mask)) {
            cam_wr32(cci, CCI2_IRQ_CLEAR_0, st);
            cam_wr32(cci, CCI2_IRQ_GLOBAL_CLEAR, 1U);
            if (st & err_mask) {
                /* Halt & reset master on NACK/error */
                cam_wr32(cci, CCI2_HALT_REQ, 1U << m);
                KeStallExecutionProcessor(100U);
                cam_wr32(cci, CCI2_RESET_CMD, (m == 0U) ? CCI2_RESET_CMD_M0_MASK : CCI2_RESET_CMD_M1_MASK);
                KeStallExecutionProcessor(100U);
                cam_wr32(cci, CCI2_IRQ_CLEAR_0, 0xFFFFFFFFU);
                cam_wr32(cci, CCI2_IRQ_GLOBAL_CLEAR, 1U);
                return st;
            }
            return 0U;
        }
        KeStallExecutionProcessor(20U);
    }
    return 0xDEAD0001U;
}

static uint32_t cam_cci2_write(volatile uint8_t *cci, uint32_t m, uint8_t addr7,
                               const uint8_t *buf, uint32_t len) {
    if (len == 0U || len > 11U) return 0xDEAD0002U;
    uint32_t q = 0U; /* QUEUE_0 for writes (exact Linux i2c-qcom-cci.c) */
    cam_wr32(cci, CCI2_Q_LOAD_DATA(m, q), CCI2_OP_SET_PARAM | ((uint32_t)(addr7 & 0x7FU) << 4));
    uint8_t load[16] = {0};
    load[0] = (uint8_t)(CCI2_OP_WRITE | (len << 4));
    for (uint32_t j = 0; j < len; j++) load[1U + j] = buf[j];
    for (uint32_t j = 0; j < 1U + len; j += 4U) {
        uint32_t w = (uint32_t)load[j] | ((uint32_t)load[j + 1] << 8)
                   | ((uint32_t)load[j + 2] << 16) | ((uint32_t)load[j + 3] << 24);
        cam_wr32(cci, CCI2_Q_LOAD_DATA(m, q), w);
    }
    cam_wr32(cci, CCI2_Q_LOAD_DATA(m, q), CCI2_OP_REPORT | CCI2_REPORT_IRQ_EN);
    return cam_cci2_run_queue(cci, m, q);
}

static uint32_t cam_cci2_read(volatile uint8_t *cci, uint32_t m, uint8_t addr7,
                              uint8_t *out, uint32_t len) {
    if (len == 0U || len > 12U) return 0xDEAD0003U;
    uint32_t q = 1U; /* QUEUE_1 for reads (exact Linux i2c-qcom-cci.c) */
    cam_wr32(cci, CCI2_Q_LOAD_DATA(m, q), CCI2_OP_SET_PARAM | ((uint32_t)(addr7 & 0x7FU) << 4));
    cam_wr32(cci, CCI2_Q_LOAD_DATA(m, q), CCI2_OP_READ | (len << 4));
    uint32_t err = cam_cci2_run_queue(cci, m, q);
    if (err != 0U) return err;

    uint32_t words = cam_rd32(cci, CCI2_READ_BUF_LEVEL(m));
    uint32_t idx = 0U;
    int first = 1;
    while (words > 0U) {
        uint32_t w = cam_rd32(cci, CCI2_READ_DATA(m));
        for (uint32_t i = 0; i < 4U && idx < len; i++) {
            if (first) { first = 0; continue; } /* Byte 0 is dummy slave status per Linux i2c-qcom-cci.c! */
            out[idx++] = (uint8_t)((w >> (i * 8U)) & 0xFFU);
        }
        words--;
    }
    return (idx == len) ? 0U : 0xDEAD0004U;
}

static uint32_t cam_cci2_read_reg16(volatile uint8_t *cci, uint32_t m, uint8_t addr7,
                                    uint16_t reg, uint8_t *out, uint32_t nbytes) {
    uint8_t rb[2] = { (uint8_t)(reg >> 8), (uint8_t)(reg & 0xFFU) };
    uint32_t err = cam_cci2_write(cci, m, addr7, rb, 2U);
    if (err != 0U) return err;
    return cam_cci2_read(cci, m, addr7, out, nbytes);
}

static void cam_tlmm_cfg(volatile uint8_t *tlmm, uint32_t gpio, uint32_t func, uint32_t drv_ma,
                         uint32_t pull, int is_out, int out_val, int i2c_pull) {
    uint32_t off = gpio * 0x1000U;
    uint32_t old = cam_rd32(tlmm, off + 0U);
    uint32_t drv = (drv_ma >= 16U) ? 7U : ((drv_ma >= 4U) ? 1U : 0U);
    uint32_t ctl = (pull & 3U) | ((func & 0xFU) << 2) | ((drv & 7U) << 6) | (is_out ? (1U << 9) : 0U);
    /* Exact Linux pinctrl-msm.c: bit 13 = 2.2kOhm I2C strong pull-up; if egpio_present (bit 11) is set
     * (e.g. GPIO 104 cam_aon_mclk4, GPIO 208/209 aon_cci), MUST set egpio_enable (bit 12) to claim for APPS! */
    if (i2c_pull) ctl |= (1U << 13);
    if (old & (1U << 11)) ctl |= (1U << 12);
    if (is_out) {
        cam_wr32(tlmm, off + 4U, out_val ? 2U : 0U);
    }
    cam_wr32(tlmm, off + 0U, ctl);
}

typedef void (*CAM_CKPT_FN)(const char *tag, uint32_t a, uint32_t b);

static void cam_sm8550_power_and_probe_ex(CAM_SM8550_BRINGUP *st, CAM_CKPT_FN ckpt) {
    for (size_t i = 0; i < sizeof(*st); i++) ((uint8_t *)st)[i] = 0;
    if (KeGetCurrentIrql() != PASSIVE_LEVEL) return;

    /* Step 1: RPMh MMCX + MXC + PM8010M + S5KJN1 + OV32D40 power rails (TCS 1, ack-verified) */
    if (ckpt) ckpt("STEP1_RPMH_START", 0U, 0U);
    cam_vote_rails(st);
    if (ckpt) ckpt("STEP1_RPMH_DONE", st->rpmh_mask, (st->mmcx_vlvl << 16) | (st->mxc_vlvl & 0xFFFFU));
    if ((st->rpmh_mask & 0x06U) != 0x06U) {
        /* Never touch CAMCC without acked MXC + MMCX votes! */
        return;
    }

    /* Step 2: GCC Camera AHB + XO + AXI clocks (exact gcc-sm8550.c: preserve HW_CTL) */
    if (ckpt) ckpt("STEP2_GCC_START", 0U, 0U);
    PHYSICAL_ADDRESS pa;
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_GCC;
    volatile uint8_t *gcc = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_GCC, PAGE_READWRITE | PAGE_NOCACHE);
    if (!gcc) return;
    st->gcc_bcr    = cam_rd32(gcc, SM8550_GCC_CAM_BCR);
    if (st->gcc_bcr & 1U) {
        cam_wr32(gcc, SM8550_GCC_CAM_BCR, st->gcc_bcr & ~1U);
        KeStallExecutionProcessor(10U);
        st->gcc_bcr = cam_rd32(gcc, SM8550_GCC_CAM_BCR);
    }
    st->gcc_ahb    = cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_AHB_CBCR);
    st->gcc_xo     = cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_XO_CBCR);
    (void)cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_NRT_AHB_CBCR);
    (void)cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_RT_AHB_CBCR);
    st->gcc_hf_axi = cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_HF_AXI_CBCR);
    (void)cam_enable_cbcr_hwcg(gcc, SM8550_GCC_CAM_SF_AXI_CBCR);
    MmUnmapIoSpace((PVOID)gcc, SM8550_CAM_SZ_GCC);
    if (ckpt) ckpt("STEP2_GCC_DONE", st->gcc_ahb, st->gcc_xo);

    /* GCC_CAMERA_AHB_CBCR has HW_CTL (bit 1) set by default so CLK_OFF stays 1 while idle
     * (exact match to gcc-sm8550.c & Sm8550VideoCc.c); only verify CLK_ENABLE (bit 0) == 1. */
    if ((st->gcc_ahb & 1U) == 0U) {
        if (ckpt) ckpt("STEP2_GCC_AHB_EN0_ABORT", st->gcc_ahb, st->gcc_hf_axi);
        return;
    }

    /* Step 3: CAM_CC critical CBCRs + TITAN_TOP_GDSC (POLL_CFG_GDSCR) + PLL0 + PLL2 + Core/CCI/MCLK clocks */
    if (ckpt) ckpt("STEP3A_CAMCC_MAP", SM8550_CAM_PA_CAMCC, 0U);
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CAMCC;
    volatile uint8_t *cc = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CAMCC, PAGE_READWRITE | PAGE_NOCACHE);
    if (!cc) return;

    /* Exact camcc-sm8550.c probe: enable critical GDSC_CLK (0x1419c) & SLEEP_CLK (0x142cc) first */
    if (ckpt) ckpt("STEP3A_GDSC_CLK", CAMCC_GDSC_CLK_CBCR, CAMCC_SLEEP_CLK_CBCR);
    uint32_t gdsc_clk_v = cam_rd32(cc, CAMCC_GDSC_CLK_CBCR);
    cam_wr32(cc, CAMCC_GDSC_CLK_CBCR,  gdsc_clk_v | 1U);
    uint32_t slp_clk_v  = cam_rd32(cc, CAMCC_SLEEP_CLK_CBCR);
    cam_wr32(cc, CAMCC_SLEEP_CLK_CBCR, slp_clk_v | 1U);
    if (ckpt) ckpt("STEP3A_GDSC_CLK_OK", cam_rd32(cc, CAMCC_GDSC_CLK_CBCR), cam_rd32(cc, CAMCC_SLEEP_CLK_CBCR));

    /* gdsc_init + gdsc_on for CAM_CC_TITAN_TOP_GDSC (0x14058, POLL_CFG_GDSCR | RETAIN_FF_ENABLE) */
    if (ckpt) ckpt("STEP3B_TITAN_GDSC", CAMCC_TITAN_TOP_GDSCR_V2, 0U);
    uint32_t gd = cam_rd32(cc, CAMCC_TITAN_TOP_GDSCR_V2);
    uint32_t wait_mask = (0xFU << 20) | (0xFU << 16) | (0xFU << 12);
    gd = (gd & ~(0x6U | wait_mask)) | (2U << 20) | (2U << 16) | (0xFU << 12);
    cam_wr32(cc, CAMCC_TITAN_TOP_GDSCR_V2, gd & ~1U); /* clear SW_COLLAPSE */
    uint32_t gcfg = 0U;
    for (uint32_t i = 0; i < 2000U; i++) {
        gcfg = cam_rd32(cc, CAMCC_TITAN_TOP_GDSCR_V2 + 4U);
        if (gcfg & (1U << 16)) break; /* GDSC_POWER_UP_COMPLETE */
        KeStallExecutionProcessor(1U);
    }
    KeStallExecutionProcessor(2U);
    cam_wr32(cc, CAMCC_TITAN_TOP_GDSCR_V2, cam_rd32(cc, CAMCC_TITAN_TOP_GDSCR_V2) | (1U << 11)); /* RETAIN_FF_ENABLE */
    st->titan_gdscr = cam_rd32(cc, CAMCC_TITAN_TOP_GDSCR_V2);
    st->titan_cfg   = gcfg;
    if (ckpt) ckpt("STEP3B_TITAN_DONE", st->titan_gdscr, st->titan_cfg);
    if ((gcfg & (1U << 16)) == 0U && (st->titan_gdscr & 0x80000000U) == 0U) {
        MmUnmapIoSpace((PVOID)cc, SM8550_CAM_SZ_CAMCC);
        return;
    }

    /* Lock PLL0 (1200/600/400 MHz) & PLL2 (960 MHz for 24 MHz MCLK) */
    if (ckpt) ckpt("STEP3C_PLL0_START", 0U, 0U);
    st->pll0_mode = cam_enable_pll0_lucid_ole(cc);
    if (ckpt) ckpt("STEP3C_PLL2_START", st->pll0_mode, 0U);
    st->pll2_mode = cam_enable_pll2_rivian_evo(cc);
    if (ckpt) ckpt("STEP3C_PLLS_DONE", st->pll0_mode, st->pll2_mode);

    uint32_t pll0_ok = ((st->pll0_mode & (1U << 31)) != 0U) ? 1U : 0U;
    uint32_t pll2_ok = ((st->pll2_mode & (1U << 31)) != 0U) ? 1U : 0U;
    st->cci_clk_37m5 = pll0_ok;

    /* Unpark shared RCGs BEFORE enabling downstream CBCRs! */
    if (ckpt) ckpt("STEP3D_RCG_CBCR", pll0_ok, pll2_ok);
    cam_rcg2_set(cc, CAMCC_XO_RCGR, 0U, 1U, 0U, 0U);
    if (pll0_ok) {
        cam_rcg2_set(cc, CAMCC_SLOW_AHB_RCGR,       2U, 14U, 0U, 0U); /* 80 MHz = 600/7.5 */
        cam_rcg2_set(cc, CAMCC_FAST_AHB_RCGR,       2U,  3U, 0U, 0U); /* 300 MHz = 600/2 */
        cam_rcg2_set(cc, CAMCC_CAMNOC_AXI_RCGR,     2U,  3U, 0U, 0U); /* 300 MHz = 600/2 */
        cam_rcg2_set(cc, CAMCC_CCI0_RCGR,           2U, 31U, 0U, 0U); /* 37.5 MHz = 600/16 */
        cam_rcg2_set(cc, CAMCC_CCI1_RCGR,           2U, 31U, 0U, 0U); /* 37.5 MHz = 600/16 */
        /* MIPI CSI-2 streaming RCGs: 400 MHz (PLL0_MAIN/3 or PLL0_ODD/1) */
        cam_rcg2_set(cc, CAMCC_CPHY_RX_RCGR,        1U,  5U, 0U, 0U); /* 400 MHz = 1200/3 */
        cam_rcg2_set(cc, CAMCC_CSID_RCGR,           1U,  5U, 0U, 0U); /* 400 MHz = 1200/3 */
        cam_rcg2_set(cc, CAMCC_IFE_LITE_RCGR,       1U,  5U, 0U, 0U); /* 400 MHz = 1200/3 */
        cam_rcg2_set(cc, CAMCC_IFE_LITE_CSID_RCGR,  1U,  5U, 0U, 0U); /* 400 MHz = 1200/3 */
        cam_rcg2_set(cc, CAMCC_CSI3PHYTIMER_RCGR,   3U,  1U, 0U, 0U); /* 400 MHz = PLL0_ODD/1 */
        cam_rcg2_set(cc, CAMCC_CSI4PHYTIMER_RCGR,   3U,  1U, 0U, 0U); /* 400 MHz = PLL0_ODD/1 */
    } else {
        cam_rcg2_set(cc, CAMCC_SLOW_AHB_RCGR,       0U,  1U, 0U, 0U);
        cam_rcg2_set(cc, CAMCC_FAST_AHB_RCGR,       0U,  1U, 0U, 0U);
        cam_rcg2_set(cc, CAMCC_CAMNOC_AXI_RCGR,     0U,  1U, 0U, 0U);
        cam_rcg2_set(cc, CAMCC_CCI0_RCGR,           0U,  1U, 0U, 0U);
        cam_rcg2_set(cc, CAMCC_CCI1_RCGR,           0U,  1U, 0U, 0U);
    }

    if (pll2_ok) {
        cam_rcg2_set(cc, CAMCC_MCLK2_RCGR, 5U, 19U, 1U, 4U); /* 24.000 MHz */
        cam_rcg2_set(cc, CAMCC_MCLK4_RCGR, 5U, 19U, 1U, 4U);
    } else {
        cam_rcg2_set(cc, CAMCC_MCLK2_RCGR, 0U, 1U, 0U, 0U);
        cam_rcg2_set(cc, CAMCC_MCLK4_RCGR, 0U, 1U, 0U, 0U);
    }

    (void)cam_enable_cbcr(cc, CAMCC_CORE_AHB_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CAMNOC_XO_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CAMNOC_DCD_XO_CBCR);
    st->cpas_ahb      = cam_enable_cbcr(cc, CAMCC_CPAS_AHB_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CPAS_FAST_AHB_CBCR);
    st->camnoc_axi    = cam_enable_cbcr(cc, CAMCC_CAMNOC_AXI_CBCR);
    st->cci0_cbcr     = cam_enable_cbcr(cc, CAMCC_CCI0_CBCR);
    st->cci1_cbcr     = cam_enable_cbcr(cc, CAMCC_CCI1_CBCR);
    st->mclk2_cbcr    = cam_enable_cbcr(cc, CAMCC_MCLK2_CBCR);
    st->mclk4_cbcr    = cam_enable_cbcr(cc, CAMCC_MCLK4_CBCR);
    /* MIPI CSI-2 streaming CBCRs (CSIPHY3/4 + CSID_LITE0/1 + VFE_LITE0/1) */
    st->csid_cbcr     = cam_enable_cbcr(cc, CAMCC_CSID_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CSID_CSIPHY_RX_CBCR);
    st->ife_lite_cbcr = cam_enable_cbcr(cc, CAMCC_IFE_LITE_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CPAS_IFE_LITE_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_IFE_LITE_CSID_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_IFE_LITE_CPHY_RX_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_IFE_LITE_AHB_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CSI3PHYTIMER_CBCR);
    st->csiphy3_cbcr  = cam_enable_cbcr(cc, CAMCC_CSIPHY3_CBCR);
    (void)cam_enable_cbcr(cc, CAMCC_CSI4PHYTIMER_CBCR);
    st->csiphy4_cbcr  = cam_enable_cbcr(cc, CAMCC_CSIPHY4_CBCR);
    MmUnmapIoSpace((PVOID)cc, SM8550_CAM_SZ_CAMCC);
    if (ckpt) ckpt("STEP3D_CBCR_DONE", st->cpas_ahb, st->cci0_cbcr);

    /* Step 4: TLMM pinmux for MCLK2 (102), MCLK4 (104), CCI0_1 (112/113), CCI1_1 (208/209 aon_cci), Resets (118/120) */
    if (ckpt) ckpt("STEP4_TLMM_START", st->camnoc_axi, st->cci1_cbcr);
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_TLMM;
    volatile uint8_t *tlmm = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_TLMM, PAGE_READWRITE | PAGE_NOCACHE);
    if (tlmm) {
        /* Hold both sensors in reset first */
        cam_tlmm_cfg(tlmm, 118U, 0U, 2U, 0U, 1, 0, 0); /* Rear S5KJN1 RESET_N = LOW */
        cam_tlmm_cfg(tlmm, 120U, 0U, 2U, 0U, 1, 0, 0); /* Front OV32D40 RESET_N = LOW */
        /* Mux MCLK2 & MCLK4 (GPIO 104 is egpio_present -> claims egpio_enable!) */
        cam_tlmm_cfg(tlmm, 102U, 1U, 4U, 0U, 0, 0, 0); /* GPIO 102 = cam_mclk */
        cam_tlmm_cfg(tlmm, 104U, 1U, 4U, 0U, 0, 0, 0); /* GPIO 104 = cam_aon_mclk4 */
        /* Mux CCI0_1 (112/113) and CCI1_1 (208/209 aon_cci, egpio_present!) with 2.2k I2C pull-up */
        cam_tlmm_cfg(tlmm, 112U, 1U, 2U, 3U, 0, 0, 1); /* CCI0_1 SDA */
        cam_tlmm_cfg(tlmm, 113U, 1U, 2U, 3U, 0, 0, 1); /* CCI0_1 SCL */
        cam_tlmm_cfg(tlmm, 208U, 1U, 2U, 3U, 0, 0, 1); /* CCI1_1 SDA (aon_cci + egpio_enable!) */
        cam_tlmm_cfg(tlmm, 209U, 1U, 2U, 3U, 0, 0, 1); /* CCI1_1 SCL (aon_cci + egpio_enable!) */
        cam_sleep_ms(5);
        /* Release sensor resets HIGH */
        cam_tlmm_cfg(tlmm, 118U, 0U, 2U, 0U, 1, 1, 0); /* Rear S5KJN1 RESET_N = HIGH */
        cam_tlmm_cfg(tlmm, 120U, 0U, 2U, 0U, 1, 1, 0); /* Front OV32D40 RESET_N = HIGH */
        uint32_t g208 = cam_rd32(tlmm, 208U * 0x1000U);
        uint32_t g209 = cam_rd32(tlmm, 209U * 0x1000U);
        MmUnmapIoSpace((PVOID)tlmm, SM8550_CAM_SZ_TLMM);
        if (ckpt) ckpt("STEP4_TLMM_G208_209", g208, g209);
        cam_sleep_ms(12); /* Sensor boot time (S5KJN1 >= 5ms, OV32D40 >= 8ms) */
    }
    if (ckpt) ckpt("STEP4_TLMM_DONE", st->mclk2_cbcr, st->mclk4_cbcr);

    /* Step 5: Probe CCI0 (Rear S5KJN1) & CCI1 (Front OV32D40) ONLY when ALL 3 required clocks are ON! */
    int cci_bus_on = (((st->camnoc_axi & 0x80000001U) == 1U) && ((st->cpas_ahb & 0x80000001U) == 1U));
    if (cci_bus_on && (st->cci0_cbcr & 0x80000001U) == 1U) {
        if (ckpt) ckpt("STEP5_CCI0_START", st->cci0_cbcr, 0U);
        pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CCI0;
        volatile uint8_t *cci0 = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CCI, PAGE_READWRITE | PAGE_NOCACHE);
        if (cci0) {
            st->cci0_ver = cam_rd32(cci0, CCI2_HW_VERSION);
            st->cci0_rst_ok = (uint32_t)cam_cci2_reset_init(cci0, st->cci_clk_37m5);
            uint8_t idb[2] = {0, 0};
            st->rear_err = cam_cci2_read_reg16(cci0, 1U, 0x10U, 0x0000U, idb, 2U);
            if (st->rear_err == 0U) {
                st->rear_id = ((uint32_t)idb[0] << 8) | (uint32_t)idb[1];
            }
            MmUnmapIoSpace((PVOID)cci0, SM8550_CAM_SZ_CCI);
        }
        if (ckpt) ckpt("STEP5_CCI0_DONE", st->rear_id, st->rear_err);
    }

    if (cci_bus_on && (st->cci1_cbcr & 0x80000001U) == 1U) {
        if (ckpt) ckpt("STEP5_CCI1_START", st->cci1_cbcr, 0U);
        pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CCI1;
        volatile uint8_t *cci1 = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CCI, PAGE_READWRITE | PAGE_NOCACHE);
        if (cci1) {
            st->cci1_ver = cam_rd32(cci1, CCI2_HW_VERSION);
            st->cci1_rst_ok = (uint32_t)cam_cci2_reset_init(cci1, st->cci_clk_37m5);
            uint8_t idb[3] = {0, 0, 0};
            st->front_err = cam_cci2_read_reg16(cci1, 1U, 0x10U, 0x300AU, idb, 3U);
            if (st->front_err == 0U) {
                st->front_id = ((uint32_t)idb[0] << 16) | ((uint32_t)idb[1] << 8) | (uint32_t)idb[2];
            }
            MmUnmapIoSpace((PVOID)cci1, SM8550_CAM_SZ_CCI);
        }
        if (ckpt) ckpt("STEP5_CCI1_DONE", st->front_id, st->front_err);
    }
}

static void cam_sm8550_power_and_probe(CAM_SM8550_BRINGUP *st) {
    cam_sm8550_power_and_probe_ex(st, NULL);
}

static void cam_disable_cbcr(volatile uint8_t *base, uint32_t off) {
    uint32_t v = cam_rd32(base, off);
    cam_wr32(base, off, v & ~1U);
}

/* Put camera sensors into low-power hardware reset (RESET_N LOW) and gate ONLY external
 * sensor MCLK2/MCLK4 outputs while idle.
 *
 * CRITICAL HARDWARE SAFETY:
 * Do NOT disable CAMCC_CORE_AHB_CBCR / CAMCC_GDSC_CLK_CBCR / CAMCC_SLEEP_CLK_CBCR, park
 * PLL0/PLL2 while RCGs select them, collapse TITAN_TOP_GDSC, gate GCC_CAM_HF_AXI_CBCR /
 * GCC_CAM_XO_CBCR, or send unsynchronized APPS_RSC TCS 1 writes during boot/idle — on
 * SM8550 doing so causes an immediate MMNOC/NoC hardware reset! */
static void cam_sm8550_power_down(void) {
    if (KeGetCurrentIrql() != PASSIVE_LEVEL) return;
    PHYSICAL_ADDRESS pa;

    /* 1. Assert sensor RESET_N LOW (GPIO 118 Rear S5KJN1, GPIO 120 Front OV32D40) */
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_TLMM;
    volatile uint8_t *tlmm = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_TLMM, PAGE_READWRITE | PAGE_NOCACHE);
    if (tlmm) {
        cam_tlmm_cfg(tlmm, 118U, 0U, 2U, 0U, 1, 0, 0);
        cam_tlmm_cfg(tlmm, 120U, 0U, 2U, 0U, 1, 0, 0);
        MmUnmapIoSpace((PVOID)tlmm, SM8550_CAM_SZ_TLMM);
    }

    /* 2. Gate ONLY the external sensor 24 MHz MCLK branches (MCLK2 & MCLK4) */
    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CAMCC;
    volatile uint8_t *cc = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CAMCC, PAGE_READWRITE | PAGE_NOCACHE);
    if (cc) {
        cam_disable_cbcr(cc, CAMCC_MCLK2_CBCR);
        cam_disable_cbcr(cc, CAMCC_MCLK4_CBCR);
        MmUnmapIoSpace((PVOID)cc, SM8550_CAM_SZ_CAMCC);
    }
}

/* Re-enable sensor MCLK2/MCLK4 and release sensor RESET_N HIGH before streaming starts. */
static void cam_sm8550_wake_sensors(void) {
    if (KeGetCurrentIrql() != PASSIVE_LEVEL) return;
    PHYSICAL_ADDRESS pa;

    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_CAMCC;
    volatile uint8_t *cc = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_CAMCC, PAGE_READWRITE | PAGE_NOCACHE);
    if (cc) {
        (void)cam_enable_cbcr(cc, CAMCC_MCLK2_CBCR);
        (void)cam_enable_cbcr(cc, CAMCC_MCLK4_CBCR);
        MmUnmapIoSpace((PVOID)cc, SM8550_CAM_SZ_CAMCC);
    }

    pa.QuadPart = (LONGLONG)SM8550_CAM_PA_TLMM;
    volatile uint8_t *tlmm = (volatile uint8_t *)MmMapIoSpaceEx(pa, SM8550_CAM_SZ_TLMM, PAGE_READWRITE | PAGE_NOCACHE);
    if (tlmm) {
        cam_tlmm_cfg(tlmm, 118U, 0U, 2U, 0U, 1, 1, 0);
        cam_tlmm_cfg(tlmm, 120U, 0U, 2U, 0U, 1, 1, 0);
        MmUnmapIoSpace((PVOID)tlmm, SM8550_CAM_SZ_TLMM);
    }
    cam_sleep_ms(10U);
}

#endif /* CAMSS_HW_SM8550_H */
