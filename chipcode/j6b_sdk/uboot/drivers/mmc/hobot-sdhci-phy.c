// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 HORIZON Inc.
 *   Author: Qiang Wang <qiang.wang@horizon.ai>
 */

#include <stdlib.h>
#include <common.h>
#include <dm.h>
#include <linux/bitfield.h>
#include <linux/io.h>
#include <linux/iopoll.h>
#include <linux/sizes.h>
#include <linux/delay.h>
#include <mmc.h>
#include <sdhci.h>
#include <reset.h>

#include "hobot-sdhci-phy.h"

#define SDHCI_HOBOT_HRS06                       0x18        /* eMMC control */
#define   SDHCI_HOBOT_HRS06_TUNE_UP             BIT(15)
#define   SDHCI_HOBOT_HRS06_TUNE                GENMASK(13, 8)
#define   SDHCI_HOBOT_HRS06_MODE                GENMASK(2, 0)
#define   SDHCI_HOBOT_HRS06_MODE_SD             0x0
#define   SDHCI_HOBOT_HRS06_MODE_MMC_SDR        0x2
#define   SDHCI_HOBOT_HRS06_MODE_MMC_DDR        0x3
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS200      0x4
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400      0x5
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400ES    0x6
#define   SDHCI_HOBOT_HRS06_MODE_MMC_LEGACY     0x7

/* HRS - Host Register Set (specific to Cadence) */
#define SDHCI_HOBOT_HRS04                       0x10        /* PHY access port */
#define   SDHCI_HOBOT_HRS04_ACK                 BIT(26)
#define   SDHCI_HOBOT_HRS04_RD                  BIT(25)
#define   SDHCI_HOBOT_HRS04_WR                  BIT(24)
#define   SDHCI_HOBOT_HRS04_RDATA               GENMASK(23, 16)
#define   SDHCI_HOBOT_HRS04_WDATA               GENMASK(15, 8)
#define   SDHCI_HOBOT_HRS04_ADDR                GENMASK(5, 0)

/* PHY */
#define SDHCI_HOBOT_PHY_DLY_SD_HS               0x00
#define SDHCI_HOBOT_PHY_DLY_SD_DEFAULT          0x01
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR12           0x02
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR25           0x03
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR50           0x04
#define SDHCI_HOBOT_PHY_DLY_UHS_DDR50           0x05
#define SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY         0x06
#define SDHCI_HOBOT_PHY_DLY_EMMC_SDR            0x07
#define SDHCI_HOBOT_PHY_DLY_EMMC_DDR            0x08
#define SDHCI_HOBOT_PHY_DLY_SDCLK               0x0b
#define SDHCI_HOBOT_PHY_DLY_HSMMC               0x0c
#define SDHCI_HOBOT_PHY_DLY_STROBE              0x0d
#define SDHCI_HOBOT_TRAINING_PHY_REG_MASK       0xFF

#define SDHCI_HOBOT_MAX_TUNING_LOOP	40

#define TRAINING_MODE_NULL     0
#define TRAINING_MODE_RAW      1
#define TRAINING_MODE_NORMAL   2
#define TRAINING_MODE_FAST     3

#define MAX_HS_TRAINING_POINT 128
#define MAX_TRAINING_POINT    20

static int training_mode = TRAINING_MODE_FAST;

static int sdhci_hobot_phy_write_reg(struct sdhci_hobot_phy *phy, u32 addr, u32 data)
{
	void __iomem *reg = phy->hrs_addr + SDHCI_HOBOT_HRS04;
	u32 tmp;
	int ret;

	tmp = FIELD_PREP(SDHCI_HOBOT_HRS04_WDATA, data) | FIELD_PREP(SDHCI_HOBOT_HRS04_ADDR, addr);
	writel(tmp, reg);

	tmp |= SDHCI_HOBOT_HRS04_WR;
	writel(tmp, reg);

	ret = readl_poll_timeout(reg, tmp, tmp & SDHCI_HOBOT_HRS04_ACK, 100);
	if (ret)
		return ret;

	tmp &= ~SDHCI_HOBOT_HRS04_WR;
	writel(tmp, reg);

	return 0;
}

static int sdhci_hobot_phy_set_tune_val(struct sdhci_hobot_phy *phy, u32 val)
{
	void __iomem *reg = phy->hrs_addr + SDHCI_HOBOT_HRS06;
	u32 tmp;

	if (WARN_ON(!FIELD_FIT(SDHCI_HOBOT_HRS06_TUNE, val)))
		return -EINVAL;

	tmp = readl(reg);
	tmp &= ~SDHCI_HOBOT_HRS06_TUNE;
	tmp |= FIELD_PREP(SDHCI_HOBOT_HRS06_TUNE, val);
	tmp |= SDHCI_HOBOT_HRS06_TUNE_UP;
	writel(tmp, reg);
	mdelay(1);

	return 0;
}

static u32 sdhci_hobot_phy_get_input_delay_reg(struct sdhci_hobot_phy *phy)
{
	u32 phy_reg;
	struct mmc *mmc = phy->mmc;

	switch (mmc->selected_mode) {
		case MMC_LEGACY:
			phy_reg = SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY;
			break;
		case MMC_HS:
			phy_reg = SDHCI_HOBOT_PHY_DLY_EMMC_SDR;
			break;
		case MMC_HS_52:
			phy_reg = SDHCI_HOBOT_PHY_DLY_EMMC_SDR;
			break;
		case MMC_DDR_52:
			phy_reg = SDHCI_HOBOT_PHY_DLY_EMMC_DDR;
			break;
		case MMC_HS_400:
		case MMC_HS_400_ES:
			phy_reg = SDHCI_HOBOT_PHY_DLY_STROBE;
			break;
		default:
			phy_reg = SDHCI_HOBOT_TRAINING_PHY_REG_MASK;
			break;
	}
	return phy_reg;
}

static s32 sdhci_hobot_phy_set_input_delay(struct sdhci_hobot_phy *phy, u32 phy_reg, u32 input_delay)
{
	return sdhci_hobot_phy_write_reg(phy, phy_reg, input_delay);
}

static u32 sdhci_hobot_phy_get_output_delay_reg(struct sdhci_hobot_phy *phy)
{
	u32 phy_reg;
	struct mmc *mmc = phy->mmc;

	switch (mmc->selected_mode) {
	case MMC_HS_200:
	case MMC_HS_400:
	case MMC_HS_400_ES:
		phy_reg = (u32)SDHCI_HOBOT_PHY_DLY_HSMMC;
		break;
	default:
		phy_reg = SDHCI_HOBOT_TRAINING_PHY_REG_MASK;
		break;
	}

	return phy_reg;
}

static s32 sdhci_hobot_phy_set_output_delay(struct sdhci_hobot_phy *phy, u32 phy_reg, u32 output_delay)
{
	s32 ret;
	u16 clk_control;
	struct mmc *mmc = phy->mmc;
	struct udevice *dev = mmc->dev;
	struct sdhci_host *host = dev_get_priv(dev);

	/* disable SD clk */
	clk_control = sdhci_readw(host, SDHCI_CLOCK_CONTROL);
	clk_control &= (~(u16)SDHCI_CLOCK_CARD_EN);
	sdhci_writew(host, (u16)clk_control, SDHCI_CLOCK_CONTROL);


	ret = sdhci_hobot_phy_write_reg(phy, phy_reg, (u32)output_delay);
	if (ret != 0)
		printf("%s: sdhci write phy reg failed\n", __func__);

	/* enable SD clk */
	clk_control |= SDHCI_CLOCK_CARD_EN;
	sdhci_writew(host, clk_control, SDHCI_CLOCK_CONTROL);
	/* need a delay for stable */
    mdelay(5u);

	return ret;
}

static int sdhci_hobot_test_read_one_block(struct mmc *mmc, u8 *data_buf)
{
	struct mmc_cmd cmd;
	struct mmc_data data;
	int err;

	cmd.cmdidx = MMC_CMD_READ_SINGLE_BLOCK;
	cmd.cmdarg = 0;
	cmd.resp_type = MMC_RSP_R1;

	data.dest = (void *)data_buf;
	data.blocks = 1;
	data.blocksize = MMC_MAX_BLOCK_LEN;
	data.flags = MMC_DATA_READ;

	err = mmc_send_cmd(mmc, &cmd, &data);
	if (err)
		return err;

	return 0;
}

static int sdhci_hobot_test_write_one_block(struct mmc *mmc, u8 *data_buf)
{
	struct mmc_cmd cmd;
	struct mmc_data data;
	int err;

	cmd.cmdidx = MMC_CMD_WRITE_SINGLE_BLOCK;
	cmd.cmdarg = 0;
	cmd.resp_type = MMC_RSP_R1;

	data.src = data_buf;
	data.blocks = 1;
	data.blocksize = MMC_MAX_BLOCK_LEN;
	data.flags = MMC_DATA_WRITE;

	err = mmc_send_cmd(mmc, &cmd, &data);
	if (err)
		return err;

	return 0;
}

static int sdhci_hobot_phy_input_training(struct sdhci_hobot_phy *phy, bool report)
{
	struct mmc *mmc = phy->mmc;
	u32 loop, i;
	u32 cur_streak = 0;
	u32 max_streak = 0;
	u32 end_of_streak = 0;
	u32 select_delay = 0;
	s32 ret1, ret2, error;
	u8 data_buf[512];
	u32 phy_reg;

	switch (mmc->selected_mode) {
		case MMC_HS_400:
		case MMC_HS_400_ES:
			loop = MAX_HS_TRAINING_POINT;
			break;
		default:
			loop = MAX_TRAINING_POINT;
			break;
	}
	phy_reg = sdhci_hobot_phy_get_input_delay_reg(phy);

	for (i = 0; i < loop; i++) {
		ret1 = sdhci_hobot_phy_set_input_delay(phy, phy_reg, i);
		ret2 = sdhci_hobot_test_read_one_block(mmc, data_buf);
		if (report)
			printf("%s: test delay[%d]: set delay ret[%d], training ret[%d]\n", __func__, i, ret1, ret2);
		if ((ret1 != 0) || (ret2 != 0)) { /* bad */
			cur_streak = 0u;
		} else { /* good */
			cur_streak++;
			if (cur_streak > max_streak) {
				max_streak = cur_streak;
				end_of_streak = i;
			}
		}
	}

	if (max_streak != 0u) {
		if (max_streak == MAX_TRAINING_POINT)
			select_delay = 0;
		else
			select_delay = end_of_streak - (max_streak >> 1);

		error = sdhci_hobot_phy_set_input_delay(phy, phy_reg, select_delay);
	} else {
		return -EIO;
	}
	if (report)
		printf("mmc set read input delay=%d(start_val=%d, end_val=%d)\n", select_delay, end_of_streak - max_streak + 1u, end_of_streak);

	return error;
}

static int sdhci_hobot_send_tuning(struct mmc *mmc, u32 opcode)
{
	int ret= 0;

#ifdef MMC_SUPPORTS_TUNING
	ret = mmc_send_tuning(mmc, opcode, NULL);
#endif
	return ret;
}

static int sdhci_hobot_phy_hs200_tuning(struct sdhci_hobot_phy *phy, bool report)
{
	int i = 0;
	s32 ret1, ret2, error;
	u32 cur_streak = 0;
	u32 max_streak = 0;
	u32 end_of_streak = 0;
	struct mmc *mmc = phy->mmc;
	u32 opcode = MMC_CMD_SEND_TUNING_BLOCK_HS200;
	u32 select_delay = 0;

	for (i = 0; i < SDHCI_HOBOT_MAX_TUNING_LOOP; i++) {
		ret1 = sdhci_hobot_phy_set_tune_val(phy, i);
		ret2 = sdhci_hobot_send_tuning(mmc, opcode);
		if (report)
			printf("%s: test tuning value[%d]: set value ret[%d], tuning ret[%d]\n", __func__, i, ret1, ret2);
		if ((ret1 != 0) || (ret2 != 0)) { /* bad */
			cur_streak = 0u;
		} else { /* good */
			cur_streak++;
			if (cur_streak > max_streak) {
				max_streak = cur_streak;
				end_of_streak = i;
			}
		}
	}

	if (max_streak != 0u) {
		if (max_streak == 40)
			select_delay = 0;
		else
			select_delay = end_of_streak - (max_streak >> 1);

		error = sdhci_hobot_phy_set_tune_val(phy, select_delay);
	} else {
		printf("mmc no tuning point found\n");
		return -EIO;
	}
	if (report)
		printf("mmc set hs200 tuning value=%d(start_val=%d, end_val=%d)\n", select_delay, end_of_streak - max_streak + 1u, end_of_streak);

	return error;
}

static int sdhci_hobot_phy_hs200_training(struct sdhci_hobot_phy *phy)
{
	struct mmc *mmc = phy->mmc;
	u32 i;
	u32 cur_streak = 0;
	u32 max_streak = 0;
	u32 end_of_streak = 0;
	u32 select_delay = 0;
	s32 ret1, ret2, error;
	u8 data_buf[512];
	u32 phy_reg;

	phy_reg = sdhci_hobot_phy_get_output_delay_reg(phy);

	for (i = 0u; i < MAX_HS_TRAINING_POINT; i++) {
		/* set output delay */
		ret1 = sdhci_hobot_phy_set_output_delay(phy, phy_reg, i);
		/* check RX path */
		ret2 = sdhci_hobot_phy_hs200_tuning(phy, false);
		/* check TX path */
		if (ret2 == 0) {
			/* read a prefer block */
			ret2 = sdhci_hobot_test_read_one_block(mmc, data_buf);
			if (ret2) {
				/* bad */
				printf("%s: sdhci read data failed\n", __func__);
				cur_streak = 0;
				continue;
			}
			/* write back the prefer block */
			ret2 = sdhci_hobot_test_write_one_block(mmc, data_buf);
		}

		printf("%s: test delay[%d]: set delay ret[%d], training ret[%d]\n", __func__, i, ret1, ret2);
		if ((ret1 != 0) || (ret2 != 0)) { /* bad */
			cur_streak = 0U;
		} else { /* good */
			cur_streak++;
			if (cur_streak > max_streak) {
				max_streak = cur_streak;
				end_of_streak = (u32)i;
			}
		}
	}

	if (max_streak != 0u) {
		if (max_streak == MAX_HS_TRAINING_POINT)
			select_delay = 0;
		else
			select_delay = end_of_streak - (max_streak >> 1);

		printf("\n");
		error = sdhci_hobot_phy_set_output_delay(phy, phy_reg, select_delay);
		if (error == 0) {
			/* after test, write back the prefer block in safety */
			ret1 = sdhci_hobot_phy_hs200_tuning(phy, false);
			ret2 = sdhci_hobot_test_write_one_block(mmc, data_buf);
			if ((ret1 != 0) || (ret2 != 0)) { /* bad */
				printf("%s: write prefer block failed\n", __func__);
				return -EIO;
			}
		} else {
			return -EIO;
		}
	}

	debug("mmc set hs200 output delay=%d(start_val=%d, end_val=%d)\n", select_delay, end_of_streak - max_streak + 1u, end_of_streak);

	return error;
}

static int sdhci_hobot_phy_hs400_training(struct sdhci_hobot_phy *phy)
{
	struct mmc *mmc = phy->mmc;
	u32 i;
	u32 cur_streak = 0;
	u32 max_streak = 0;
	u32 end_of_streak = 0;
	u32 select_delay = 0;
	s32 ret1, ret2, error;
	u8 data_buf[512];
	u32 phy_reg;

	phy_reg = sdhci_hobot_phy_get_output_delay_reg(phy);


	for (i = 0u; i < MAX_HS_TRAINING_POINT; i++) {
		/* set output delay */
		ret1 = sdhci_hobot_phy_set_output_delay(phy, phy_reg, i);
		/* check RX path */
		ret2 = sdhci_hobot_phy_input_training(phy, false);
		/* check TX path */
		if (ret2 == 0) {
			/* read a prefer block */
			ret2 = sdhci_hobot_test_read_one_block(mmc, data_buf);
			if (ret2) {
				/* bad */
				printf("%s: sdhci read data failed\n", __func__);
				cur_streak = 0;
				continue;
			}
			/* write back the prefer block */
			ret2 = sdhci_hobot_test_write_one_block(mmc, data_buf);
		}

		printf("%s: test delay[%d]: set delay ret[%d], training ret[%d]\n", __func__, i, ret1, ret2);
		if ((ret1 != 0) || (ret2 != 0)) { /* bad */
			cur_streak = 0U;
		} else { /* good */
			cur_streak++;
			if (cur_streak > max_streak) {
				max_streak = cur_streak;
				end_of_streak = (u32)i;
			}
		}
	}

	if (max_streak != 0u) {
		if (max_streak == MAX_HS_TRAINING_POINT)
			select_delay = 0;
		else
			select_delay = end_of_streak - (max_streak >> 1);

		printf("\n");
		error = sdhci_hobot_phy_set_output_delay(phy, phy_reg, select_delay);
		if (error == 0) {
			/* after test, write back the prefer block in safety */
			ret1 = sdhci_hobot_phy_input_training(phy, false);
			ret2 = sdhci_hobot_test_write_one_block(mmc, data_buf);
			if ((ret1 != 0) || (ret2 != 0)) { /* bad */
				printf("%s: write prefer block failed\n", __func__);
				return -EIO;
			}
		} else {
			return -EIO;
		}
	}

	debug("mmc set hs400 output delay=%d(start_val=%d, end_val=%d)\n", select_delay, end_of_streak - max_streak + 1u, end_of_streak);

	return error;
}

static int sdhci_hobot_fast_training_test(struct mmc *mmc)
{
	u8 data_buf[512];

	if (sdhci_hobot_test_read_one_block(mmc, data_buf))
		return -EIO;

	return 0;
}

int sdhci_hobot_phy_execute_training(struct sdhci_hobot_phy *phy)
{
	int ret = 0;
	struct mmc *mmc = phy->mmc;

	if (training_mode == TRAINING_MODE_NULL)
		return 0;

	if (training_mode != TRAINING_MODE_RAW) {
		if (training_mode == TRAINING_MODE_FAST) {
			/* the fast_training is ok */
			if (!sdhci_hobot_fast_training_test(mmc))
				return 0;
		}
		switch (mmc->selected_mode) {
		case MMC_LEGACY:
		case MMC_HS:
		case MMC_HS_52:
		case MMC_DDR_52:
		case MMC_HS_400:
		case MMC_HS_400_ES:
			ret = sdhci_hobot_phy_input_training(phy, true);
			break;
		case MMC_HS_200:
			ret = sdhci_hobot_phy_hs200_tuning(phy, true);
		default:
			break;
		}
		return ret;
	}
	switch (mmc->selected_mode) {
	case MMC_LEGACY:
	case MMC_HS:
	case MMC_HS_52:
	case MMC_DDR_52:
		ret = sdhci_hobot_phy_input_training(phy, true);
		break;
	case MMC_HS_200:
		ret = sdhci_hobot_phy_hs200_training(phy);
		break;
	case MMC_HS_400:
	case MMC_HS_400_ES:
		ret = sdhci_hobot_phy_hs400_training(phy);
		break;
	default:
		break;
	}
	return ret;
}

int do_hbmmc_training_mode(struct sdhci_hobot_phy *phy, u32 mode)
{
	if (mode > TRAINING_MODE_FAST) {
		printf("invalid mmc training mode\n");
		return -1;
	}
	training_mode = mode;

	printf("hb_mmc:set phy training mode to %u success\n", mode);

	return 0;
}

int do_hbmmc_phy_set_mode_delay(struct sdhci_hobot_phy *phy, u32 mode, u32 delay)
{
	int ret = 0;

	switch (mode) {
		case 0:
			if (delay >= MAX_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_input_delay(phy, SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY, delay);
			break;
		case 1:
			if (delay >= MAX_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_input_delay(phy, SDHCI_HOBOT_PHY_DLY_EMMC_SDR, delay);
			break;
		case 2:
			if (delay >= MAX_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_input_delay(phy, SDHCI_HOBOT_PHY_DLY_EMMC_DDR, delay);
			break;
		case 3:
			if (delay >= MAX_HS_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_input_delay(phy, SDHCI_HOBOT_PHY_DLY_STROBE, delay);
			break;
		case 4:
			if (delay >= MAX_HS_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_output_delay(phy, SDHCI_HOBOT_PHY_DLY_SDCLK, delay);
			break;
		case 5:
			if (delay >= MAX_HS_TRAINING_POINT)
				printf("invalid delay\n");
			else
				ret = sdhci_hobot_phy_set_output_delay(phy, SDHCI_HOBOT_PHY_DLY_HSMMC, delay);
			break;
		default:
			ret = -1;
			break;
	}
		if (ret == 0)
			printf("hb_mmc: phy mode %u set delay %u success\n", mode, delay);
		else
			printf("hb_mmc: phy mode %u set delay %u failed\n", mode, delay);
	return ret;
}
