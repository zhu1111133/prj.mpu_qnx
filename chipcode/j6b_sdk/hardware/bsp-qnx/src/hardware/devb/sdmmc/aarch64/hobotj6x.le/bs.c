/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

/* Module Description:  board specific interface */

#include <internal.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <aarch64/inout.h>
#include <sys/mman.h>

#include <sdhci.h>
#include <bs.h>

#include "hobot_diag.h"
#include "hobot_diag_id.h"

#define   SDHCI_HOBOT_SRS_BASE                  0x200u

/* HRS - Host Register Set (specific to Cadence) */
#define   SDHCI_HOBOT_HRS04                     0x10u
#define   SDHCI_HOBOT_HRS04_ACK                 (1u << 26)
#define   SDHCI_HOBOT_HRS04_RD                  (1u << 25)
#define   SDHCI_HOBOT_HRS04_WR                  (1u << 24)
#define   SDHCI_HOBOT_HRS04_RDATA               (0xFFu << 16)
#define   SDHCI_HOBOT_HRS04_WDATA               (0xFFu << 8)
#define   SDHCI_HOBOT_HRS04_ADDR                (0x3Fu)

#define   SDHCI_HOBOT_HRS06                     0x18u
#define   SDHCI_HOBOT_HRS06_TUNE_UP             (1u << 15)
#define   SDHCI_HOBOT_HRS06_TUNE                (0x3Fu << 8)
#define   SDHCI_HOBOT_HRS06_MODE                (0x07u)
#define   SDHCI_HOBOT_HRS06_MODE_SD             0x0
#define   SDHCI_HOBOT_HRS06_MODE_MMC_SDR        0x2
#define   SDHCI_HOBOT_HRS06_MODE_MMC_DDR        0x3
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS200      0x4
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400      0x5
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400ES    0x6

/* PHY */
#define   SDHCI_HOBOT_PHY_DLY_SD_HS             0x00
#define   SDHCI_HOBOT_PHY_DLY_SD_DEFAULT        0x01
#define   SDHCI_HOBOT_PHY_DLY_UHS_SDR12         0x02
#define   SDHCI_HOBOT_PHY_DLY_UHS_SDR25         0x03
#define   SDHCI_HOBOT_PHY_DLY_UHS_SDR50         0x04
#define   SDHCI_HOBOT_PHY_DLY_UHS_DDR50         0x05
#define   SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY       0x06
#define   SDHCI_HOBOT_PHY_DLY_EMMC_SDR          0x07
#define   SDHCI_HOBOT_PHY_DLY_EMMC_DDR          0x08
#define   SDHCI_HOBOT_PHY_DLY_SDCLK             0x0b
#define   SDHCI_HOBOT_PHY_DLY_HSMMC             0x0c
#define   SDHCI_HOBOT_PHY_DLY_STROBE            0x0d
#define   SDHCI_HOBOT_MAX_TUNING_LOOP           39

struct hobot_phy_cfg {
    uint8_t reg;
    uint8_t val;
};

static int hobot_phy_write_phy_reg(const uintptr_t base, const uint8_t addr, const uint8_t data)
{
    uint32_t          tmp;
    const uintptr_t   reg = base + SDHCI_HOBOT_HRS04;
    int               tmo = 0;

    tmp = (((uint32_t)data << 8) & SDHCI_HOBOT_HRS04_WDATA) | (SDHCI_HOBOT_HRS04_ADDR & addr);
    out32(reg, tmp);

    tmp |= SDHCI_HOBOT_HRS04_WR;
    out32(reg, tmp);

    for (tmo = 0; tmo < 1000; tmo++) {
        tmp = in32(reg);
        if (tmp & SDHCI_HOBOT_HRS04_ACK) break;
        nanospin_ns(100);
    }

    if (tmo >= 1000) {
        return ETIMEDOUT;
    }

    tmp &= ~SDHCI_HOBOT_HRS04_WR;
    out32(reg, tmp);

    return EOK;
}

static int hobot_phy_init(const sdio_hc_t * const hc)
{
    struct hobot_phy_cfg const phycfg[] = {
        { .reg = SDHCI_HOBOT_PHY_DLY_SD_DEFAULT, .val = 0 },
        { .reg = SDHCI_HOBOT_PHY_DLY_EMMC_SDR,   .val = 3 },
        { .reg = SDHCI_HOBOT_PHY_DLY_EMMC_DDR,   .val = 1 },
        { .reg = SDHCI_HOBOT_PHY_DLY_STROBE,     .val = 32 },
        { .reg = SDHCI_HOBOT_PHY_DLY_SDCLK,      .val = 0 },
        { .reg = SDHCI_HOBOT_PHY_DLY_HSMMC,      .val = 25 },
    };

    sdhci_hc_t  const *sdhc;
    uintptr_t   base;
    int         ret = EOK;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    sdhc = hc->cs_hdl;
    base = sdhc->base - SDHCI_HOBOT_SRS_BASE;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (int idx = 0; idx < sizeof(phycfg) / sizeof(phycfg[0]); idx++) {
        ret = hobot_phy_write_phy_reg(base, phycfg[idx].reg, phycfg[idx].val);
        if (ret != EOK) return ret;
    }

    return ret;
}

static void hobot_set_tune_val(const sdio_hc_t * const hc, const uint32_t val)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    sdhci_hc_t  const * const sdhc = hc->cs_hdl;
    uintptr_t   base;
    uint32_t    tmp;

    base = sdhc->base - SDHCI_HOBOT_SRS_BASE;

    tmp = in32(base + SDHCI_HOBOT_HRS06);
    tmp &= ~SDHCI_HOBOT_HRS06_TUNE;
    tmp |= val << 8;
    tmp |= SDHCI_HOBOT_HRS06_TUNE_UP;
    out32(base + SDHCI_HOBOT_HRS06, tmp);
}

static int hobot_tune(sdio_hc_t *hc, const uint32_t op)
{
    struct sdio_cmd     *cmd;
    uintptr_t           base;
    uint32_t            tlc;
    uint8_t             *rbuf;
    uint32_t            tlen;
    int                 status;
    uint32_t            cur_streak = 0;
    uint32_t            max_streak = 0;
    uint32_t            end_of_streak = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    sdhci_hc_t          const * const sdhc = hc->cs_hdl;

    base = sdhc->base;
    tlen = (hc->bus_width == BUS_WIDTH_8) ? 128U : 64U;
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
    rbuf = alloca(tlen);

    cmd = sdio_alloc_cmd();
    if (cmd == NULL) {
        return ENOMEM;
    }

    for (tlc = SDHCI_HOBOT_MAX_TUNING_LOOP; tlc; tlc--) {
        hobot_set_tune_val(hc, tlc);

        cmd->status = CS_CMD_INPROG;
        sdio_setup_cmd(cmd, SCF_CTYPE_ADTC | SCF_RSP_R1, op, 0);
        sdio_setup_cmd_io(cmd, SCF_DIR_IN, 1, tlen, NULL, 0, NULL);

        status = sdio_issue_cmd(&hc->device, cmd, SDHCI_TUNING_TIMEOUT);
        if (status == EOK) {
            cur_streak++;
            if (cur_streak > max_streak) {
                max_streak = cur_streak;
                end_of_streak = tlc;
            }
            sdhci_in32s(rbuf, tlen >> 2, base + SDHCI_DATA);
        } else {
            cur_streak = 0;
        }
    }

    if (max_streak == 0u) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        sdio_slogf(_SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: failed", __FUNCTION__);
        status = EIO;
    } else {
        hobot_set_tune_val(hc, end_of_streak - max_streak / 2u);
    }

    sdio_free_cmd(cmd);

    return status;
}

static int hobot_timing(sdio_hc_t * const hc, const uint32_t timing)
{
    uintptr_t           base;
    uint32_t            mode, tmp;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    const sdhci_hc_t    *const sdhc = hc->cs_hdl;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    const hobot_ext_t   *const ext = hc->bs_hdl;

    base = sdhc->base - SDHCI_HOBOT_SRS_BASE;

    ext->timing(hc, timing);

    switch (timing) {
        case TIMING_HS:
            mode = SDHCI_HOBOT_HRS06_MODE_MMC_SDR;
            break;
        case TIMING_DDR50:
            mode = SDHCI_HOBOT_HRS06_MODE_MMC_DDR;
            break;
        case TIMING_HS200:
            mode = SDHCI_HOBOT_HRS06_MODE_MMC_HS200;
            break;
        case TIMING_HS400:
            mode = SDHCI_HOBOT_HRS06_MODE_MMC_HS400;
            break;
        case TIMING_HS400ES:
            mode = SDHCI_HOBOT_HRS06_MODE_MMC_HS400ES;
            break;
        default:
            mode = SDHCI_HOBOT_HRS06_MODE_SD;
            break;
    }

    tmp = in32(base + SDHCI_HOBOT_HRS06);
    tmp &= ~SDHCI_HOBOT_HRS06_MODE;
    tmp |= mode;
    out32(base + SDHCI_HOBOT_HRS06, tmp);

    sdhci_out32(base + SDHCI_SYSCTL, sdhci_in32(base + SDHCI_SYSCTL) & (~SDHCI_SYSCTL_CEN));
    sdhci_out32(base + SDHCI_SYSCTL, sdhci_in32(base + SDHCI_SYSCTL) | (SDHCI_SYSCTL_CEN));

    return EOK;
}

static int hobot_init(sdio_hc_t *hc)
{
    hobot_ext_t     *ext = NULL;
    int             status = EOK;

    (void)diag_report_probe_sta((u16)ModuleId_Emmc0, MODULE_STATE_BEGIN);

    if ((hc->flags & HC_FLAG_DEV_MMC) == 0u) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01sss
        sdio_slogf(_SLOGC_SDIODI, _SLOG_ERROR, 1, 1, "%s: only eMMC is supported", __FUNCTION__);
        return ENOTSUP;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
    ext = calloc(1, sizeof(hobot_ext_t));
    if (ext == NULL) {
        return ENOMEM;
    }

    hc->bs_hdl = ext;

    hc->caps |= HC_CAP_HS200 | HC_CAP_HS400 | HC_CAP_HS400ES;

    status = sdhci_init(hc);
    if (status != EOK) {
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
        free(ext);
        return status;
    }

    hc->clk_max = 200000000;
    hc->clk_min = hc->clk_max / SDHCI_CLK_MAX_DIV_SPEC_VER_3;

    hc->caps &= ~HC_CAP_CD_INTR;

    hobot_phy_init(hc);

    ext->timing = hc->entry.timing;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    hc->entry.timing = hobot_timing;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    hc->entry.tune   = hobot_tune;

    (void)diag_report_probe_sta((u16)ModuleId_Emmc0, MODULE_STATE_END);

    return status;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int bs_event(sdio_hc_t * const hc,  sdio_event_t * const ev)
{
    int    status;

    switch (ev->code) {
        case HC_EV_CD:
            status = sdio_hc_event(hc, HC_EV_CD);
            break;

        default:
            status = ENOTSUP;
            break;
    }

    return status;
}

static sdio_product_t  sdio_fs_products[] = {
    { .did = SDIO_DEVICE_ID_WILDCARD, .class = 0, .aflags = 0, .name = "hobot", .init = hobot_init },
};

sdio_vendor_t   sdio_vendors[] = {
    { .vid = SDIO_VENDOR_ID_WILDCARD, .name = "Horizon", .chipsets = sdio_fs_products },
    { .vid = 0, .name = NULL, .chipsets = NULL }
};
