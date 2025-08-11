/**
 * @file ufs-hobot-hsi.c
 *
 * @NO{S03E02C03}
 * @ASIL{B}
 */

#include <linux/printk.h>
#include "ufs-hobot-hsi.h"

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief read the host register
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] reg: register address
 *
 * @retval val: value of register
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t ufs_hobot_hsi_readl(struct ufs_hobot_hsi *hsi, uint32_t reg)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return hsi->osops->readl(hsi->host_base + reg);
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief write the host register
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] val: register value
 * @param[in] reg: register address
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void ufs_hobot_hsi_writel(struct ufs_hobot_hsi *hsi, uint32_t val, uint32_t reg)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	hsi->osops->writel(val, hsi->host_base + reg);
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief initialize the host clock
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_hsi_host_clk_init(struct ufs_hobot_hsi *hsi)
{
	ufs_hobot_hsi_writel(hsi, HSI_UFS_HCLKDIV_VALUE, HSI_REG_HCLK_DIVIDER);
	hsi->osops->usleep_range(3000, 5000);

	return 0;
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief check if UFS MPHY moved from DISABLED to HIBERN8
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ufs_hobot_check_hibern8(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	uint32_t tx_fsm_val_0 = 0;
	uint32_t tx_fsm_val_1 = 0;
	uint32_t rx_fsm_val_0 = 0;
	uint32_t rx_fsm_val_1 = 0;
	int32_t retry = 5000;

	do {
		ret = hsi->osops->dme_get(hsi, HSI_UIC_ARG_MIB_SEL(MPHY_TX_FSM_STATE, SELIND_LN0_TX), &tx_fsm_val_0);
		ret += hsi->osops->dme_get(hsi, HSI_UIC_ARG_MIB_SEL(MPHY_TX_FSM_STATE, SELIND_LN1_TX), &tx_fsm_val_1);
		ret += hsi->osops->dme_get(hsi, HSI_UIC_ARG_MIB_SEL(MPHY_RX_FSM_STATE, SELIND_LN0_RX), &rx_fsm_val_0);
		ret += hsi->osops->dme_get(hsi, HSI_UIC_ARG_MIB_SEL(MPHY_RX_FSM_STATE, SELIND_LN1_RX), &rx_fsm_val_1);
		if (ret) {
			pr_err("get FSM_STATE failed, ret: %d\n", ret);
			return -1;
		}
		if (tx_fsm_val_0 == FSM_HIBERN8 && tx_fsm_val_1 == FSM_HIBERN8 && rx_fsm_val_0 == FSM_HIBERN8 && rx_fsm_val_1 == FSM_HIBERN8) {
			return 0;
		}

		/* sleep for max 200us */
		hsi->osops->usleep_range(100, 200);
	} while (--retry);

	pr_err("get FSM_STATE timeout, tx0: %u, tx1: %u, rx0: %u, rx1: %u\n", tx_fsm_val_0, tx_fsm_val_1, rx_fsm_val_0, rx_fsm_val_1);
	return -1;
}

static int ufs_hobot_disable_csv_csd(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	uint32_t val = 0;

	ret = hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(T_CONNECTION_STATE), 0x0);
	ret += hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(T_CPORT_FLAGS), 0x6);
	ret += hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(T_CONNECTION_STATE), 0x1);
	ret += hsi->osops->dme_get(hsi, HSI_UIC_ARG_MIB(T_CONNECTION_STATE), &val);

	if ((ret != 0) || (val != 1U)) {
		pr_err("ufs disable cvs and csd failed, ret: %d, val: %d\n", ret, val);
		return -1;
	}

	return 0;
}

static void ufs_hobot_disable_bushrtl_lp(struct ufs_hobot_hsi *hsi)
{
	uint32_t val = 0;
	val = ufs_hobot_hsi_readl(hsi, HSI_REG_BUS_THROTTLING);
	val &= ~(LP_AH8_PGE | LP_PGE);
	ufs_hobot_hsi_writel(hsi, val, HSI_REG_BUS_THROTTLING);
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief set the dme attributes array
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] attrs: attributes array address
 * @param[in] size: attributes array size
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ufs_hobot_dme_set_attrs(struct ufs_hobot_hsi *hsi, struct ufshcd_dme_attr *attrs, int size)
{
	int32_t ret = 0;
	int node = 0;

	for (node = 0; node < size; node++) {
		ret = hsi->osops->dme_set(hsi, attrs[node].attr_sel, attrs[node].mib_val);
#ifndef HOBOT_UFS_VDK
#ifndef BRING_UP
		if (ret)
			return ret;
#endif
#endif
	}

	return 0;
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief writes to the c10 interface in hobot ufs
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] reg: c10 register address
 * @param[in] val: c10 register value
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_mphy_write(struct ufs_hobot_hsi *hsi, uint16_t reg, uint16_t val)
{
	struct ufshcd_dme_attr data[] = {
		{ HSI_UIC_ARG_MIB(TC_CBC_REG_ADDR_LSB), REG_16_LSB(reg) },
		{ HSI_UIC_ARG_MIB(TC_CBC_REG_ADDR_MSB), REG_16_MSB(reg) },
		{ HSI_UIC_ARG_MIB(TC_CBC_REG_WR_LSB), REG_16_LSB(val) },
		{ HSI_UIC_ARG_MIB(TC_CBC_REG_WR_MSB), REG_16_MSB(val) },
		{ HSI_UIC_ARG_MIB(CBC_REG_RD_WR_SEL), CBC_REG_WRITE },
		{ HSI_UIC_ARG_MIB(VS_MPHY_CFGUPDT), 0x1 },
		// { HSI_UIC_ARG_MIB(VS_MPHY_LNAECFGUPDT), 0x1 },
	};

	return ufs_hobot_dme_set_attrs(hsi, data, HSI_ARRAY_SIZE(data));
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief preparing for link initialization
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ufs_hobot_hsi_link_startup_pre(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	struct ufs_mphy_calibration *mphy_calibration = &hsi->mphy_calibration;

	/* disable bushrtl reg： LP_AH8_PGE, LP_PGE */
	ufs_hobot_disable_bushrtl_lp(hsi);

	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(RMMI_CBREFCLKCTRL2), 0x80);
	if (hsi->caps & UFS_HOBOT_CAPS_RATEB)
		hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(RMMI_CBRATSEL), RATE_B);
	else
		hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(RMMI_CBRATSEL), RATE_A);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB_SEL(RMMI_RXSQCONTROL, SELIND_LN0_RX), 0x1);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB_SEL(RMMI_RXSQCONTROL, SELIND_LN1_RX), 0x1);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB_SEL(RMMI_RXRHOLDCTRLOPT, SELIND_LN0_RX), 0x2);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB_SEL(RMMI_RXRHOLDCTRLOPT, SELIND_LN1_RX), 0x2);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(RMMI_CBCRCTRL), 0x1);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(VS_MPHY_CFGUPDT), 0x1);

	ret = hsi->osops->mphy_deassert(hsi);
	if (ret)
		return ret;

	/* config ATT0/1 CTLE0/1, value from efuse*/
	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_FAST_FLAGS0, 0x4);
	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_FAST_FLAGS1, 0x4);

	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_AFE_ATT_IDAC_OFST0, mphy_calibration->att0);
	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_AFE_CTLE_IDAC_OFST0, mphy_calibration->ctle0);
	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_AFE_ATT_IDAC_OFST1, mphy_calibration->att1);
	ufs_hobot_mphy_write(hsi, RAWAONLANEN_DIG_AFE_CTLE_IDAC_OFST1, mphy_calibration->ctle1);

	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(VS_MPHY_CFGUPDT), 0x1);
	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(VS_MPHY_DISABLE), 0x0);

	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD0, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL0, mphy_calibration->att0);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_SEL0, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN0, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD0, 0x0);

	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD0, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL0, mphy_calibration->ctle0);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_SEL0, 0x2);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN0, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD0, 0x0);

	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD1, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL1, mphy_calibration->att1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_SEL1, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN1, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD1, 0x0);

	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD1, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL1, mphy_calibration->ctle1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_SEL1, 0x2);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN1, 0x1);
	ufs_hobot_mphy_write(hsi, LANEN_DIG_ANA_RX_DAC_CTRL_OVRD1, 0x0);

	hsi->osops->dme_set(hsi, HSI_UIC_ARG_MIB(VS_MPHY_CFGUPDT), 0x1);

	ret = ufs_hobot_check_hibern8(hsi);
	if (ret < 0) {
		pr_err("ufs_hobot_check_hibern8 failed\n");
#ifndef BRING_UP
		return ret;
#endif
	}

	return 0;
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief performed after link initialization
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_hsi_link_startup_post(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	struct ufshcd_dme_attr data[] = {
		{ HSI_UIC_ARG_MIB(0x2044), 0x0 },	/* DL_AFC0CreditThreshold */
		{ HSI_UIC_ARG_MIB(0x2045), 0x0 },	/* DL_TC0OutAckThreshold */
		{ HSI_UIC_ARG_MIB(0x2040), 0x9 },	/* DL_TC0TXFCThreshold */
		{ HSI_UIC_ARG_MIB(0xd09a), 0x80000000 },/* VS_DebugCounter0Mask, Symbol count enable */
		{ HSI_UIC_ARG_MIB(0xd09c), 0x00000005 },/* VS_DebugCounterControl, reset counter0 and enable */
	};

	ret = ufs_hobot_disable_csv_csd(hsi);
	if (ret < 0) {
		pr_err("ufs disable csv csd failed\n");
#ifndef BRING_UP
		return ret;
#endif
	}

	return ufs_hobot_dme_set_attrs(hsi, data, HSI_ARRAY_SIZE(data));
}

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief prepare to change the power mode
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ufs_hobot_hsi_pwr_change_pre(struct ufs_hobot_hsi *hsi)
{
	struct ufshcd_dme_attr data[] = {
		/* copy from other snps pwr change config */
		{ HSI_UIC_ARG_MIB(0xD0A0), 0x13 },	/* VS_DebugSaveConfigTime */
		{ HSI_UIC_ARG_MIB(0x1552), 0x4f },	/* g1 sync length */
		{ HSI_UIC_ARG_MIB(0x1554), 0x4f },	/* g2 sync length */
		{ HSI_UIC_ARG_MIB(0x1556), 0x4f },	/* g3 sync length */
		{ HSI_UIC_ARG_MIB(0x15a7), 0xA }, 	/* PA_Hibern8Time */
		{ HSI_UIC_ARG_MIB(0xd085), 0x01 },	/* update */
		{ HSI_UIC_ARG_MIB(0x155c), 0x0 }, 	/* PA_TxSkip */
		{ HSI_UIC_ARG_MIB(0x15b0), 8191 },	/* PA_PWRModeUserData0 */
		{ HSI_UIC_ARG_MIB(0x15b1), 65535 },	/* PA_PWRModeUserData1 */
		{ HSI_UIC_ARG_MIB(0x15b2), 32767 },	/* PA_PWRModeUserData2 */
		{ HSI_UIC_ARG_MIB(0xd041), 8191 },	/* DME_FC0ProtectionTimeOutVal */
		{ HSI_UIC_ARG_MIB(0xd042), 65535 },	/* DME_TC0ReplayTimeOutVal */
		{ HSI_UIC_ARG_MIB(0xd043), 32767 },	/* DME_AFC0ReqTimeOutVal */
		{ HSI_UIC_ARG_MIB(0x15b3), 8191 },	/* PA_PWRModeUserData3 */
		{ HSI_UIC_ARG_MIB(0x15b4), 65535 },	/* PA_PWRModeUserData4 */
		{ HSI_UIC_ARG_MIB(0x15b5), 32767 },	/* PA_PWRModeUserData5 */
		{ HSI_UIC_ARG_MIB(0xd044), 8191 },	/* DME_FC1ProtectionTimeOutVal */
		{ HSI_UIC_ARG_MIB(0xd045), 65535 },	/* DME_TC1ReplayTimeOutVal */
		{ HSI_UIC_ARG_MIB(0xd046), 32767 },	/* DME_AFC1ReqTimeOutVal */
	};

	return ufs_hobot_dme_set_attrs(hsi, data, HSI_ARRAY_SIZE(data));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hsi_ops ufs_hobot_hsi_ops = {
	.host_readl = ufs_hobot_hsi_readl,
	.host_writel = ufs_hobot_hsi_writel,
	.host_clk_init = ufs_hobot_hsi_host_clk_init,
	.link_startup_pre = ufs_hobot_hsi_link_startup_pre,
	.link_startup_post = ufs_hobot_hsi_link_startup_post,
	.pwr_change_pre = ufs_hobot_hsi_pwr_change_pre,
};

/**
 * @NO{S03E02C03}
 * @ASIL{B}
 * @brief initialize ufs hobot hsi ops
 *
 * @param[in] hsi: hardware software interfaces
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ufs_hobot_hsi_init(struct ufs_hobot_hsi *hsi)
{
	if (hsi == HSI_NULL || hsi->host_base == HSI_NULL || hsi->osops == HSI_NULL ||
	    hsi->osops->readl == HSI_NULL || hsi->osops->writel == HSI_NULL ||
	    hsi->osops->dme_set == HSI_NULL || hsi->osops->dme_get == HSI_NULL ||
	    hsi->osops->mphy_deassert == HSI_NULL || hsi->osops->usleep_range == HSI_NULL)
		return -HSI_EINVAL;

	hsi->hsiops = &ufs_hobot_hsi_ops;
	if (hsi->hsiops == HSI_NULL)
		return -HSI_EINVAL;

	return 0;
}
