// SPDX-License-Identifier: GPL-2.0+
/*
 * Hobot MMC Tools
 *
 * qiang.wang@horizon.auto
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <blk.h>
#include <command.h>
#include <console.h>
#include <memalign.h>
#include <mmc.h>
#include <sdhci.h>
#include "../drivers/mmc/hobot-sdhci-phy.h"

#define SDHCI_HOBOT_SRS_BASE    0x200

static int do_hbmmcops(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	u32 para0, para1 = 0u;
	struct mmc *mmc;
	struct sdhci_host *host;
	struct sdhci_hobot_phy this_phy;

	if (argc < 3)
		return CMD_RET_USAGE;

	/* we just support mmc0 */
	mmc = find_mmc_device(0);
	if (!mmc) {
		printf("no mmc device at slot 0\n");
		return CMD_RET_FAILURE;
	}
	host = mmc->priv;
	this_phy.hrs_addr = host->ioaddr - SDHCI_HOBOT_SRS_BASE;
	this_phy.mmc = mmc;

	if (!strcmp(argv[1], "training")) {
		para0 = (u32)dectoul(argv[2], NULL);
		return do_hbmmc_training_mode(&this_phy, para0);
	}

	if (!strcmp(argv[1], "setdelay")) {
		if (argc < 4)
			return CMD_RET_USAGE;
		para0 = (u32)dectoul(argv[2], NULL);
		para1 = (u32)dectoul(argv[3], NULL);
		return do_hbmmc_phy_set_mode_delay(&this_phy, para0, para1);
	}

	return CMD_RET_USAGE;
}

U_BOOT_CMD(
	hb_mmc,	4,	1,	do_hbmmcops,
	"Hobot MMC Tool",
	"training [mode] - set training mode for hb mmc phy\n"
	"  - hb_mmc training 0 ---set hb mmc training mode to none<not training>\n"
	"  - hb_mmc training 1 ---set hb mmc training mode to raw<full training>\n"
	"  - hb_mmc training 2 ---set hb mmc training mode to normal<input training>\n"
	"  - hb_mmc training 3 ---set hb mmc training mode to fast<fast training>\n"
	"hb_mmc setdelay [mode] [value] - set mode phy delay value\n"
	"  - hb_mmc setdelay 0 [value] ---set hb mmc phy-input-delay-legacy to <value>\n"
	"  - hb_mmc setdelay 1 [value] ---set hb mmc phy-input-delay-mmc-highspeed to <value>\n"
	"  - hb_mmc setdelay 2 [value] ---set hb mmc phy-input-delay-mmc-ddr to <value>\n"
	"  - hb_mmc setdelay 3 [value] ---set hb mmc phy-dll-delay-strobe to <value>\n"
	"  - hb_mmc setdelay 4 [value] ---set hb phy-dll-delay-sdclk to <value>\n"
	"  - hb_mmc setdelay 5 [value] ---set hb phy-dll-delay-sdclk-hsmmc to <value>\n"
);
