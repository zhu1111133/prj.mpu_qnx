/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_mipi_phy_ops.c
 *
 * @NO{S10E03C02}
 * @ASIL{B}
 */

#define osdev_pre	"[PHY]"

#include "cdphy/mipi_rx_cdphy.h"
#include "cdphy/mipi_rx_dphy.h"

#include "hobot_mipi_phy_ops.h"
#include "hobot_mipi_host_regs.h"
#include "hobot_mipi_phy_regs.h"


/* module params of reged num */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
uint32_t host_num;

/* module params: rxdphy vref */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
uint32_t rxdphy_vrefcd_lprx = RXPHY_VREFCD_LPRX_DEFFAULT;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
uint32_t rxdphy_v400_prog = RXPHY_V400_PROG_DEFFAULT;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
uint32_t rxdphy_deskew_cfg = RXPHY_DESKEW_DEFFAULT;

/* TODO: cdphy adapt to fix */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
uint32_t mipi_partial_good_rx0 = 0; /*0: normal, 1: rx0 to cpe1, rx1 to cpe2*/
uint32_t mipi_partial_good_rx1 = 0; /*0: normal, 1: rx1 to cpe2*/
#endif

uint32_t rx_debug = 1U;
uint32_t rx_fixed_lane_rate = 0U;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
uint32_t rx_cfg_clk_enum = (uint32_t)CFG_CLK_24_0_MHZ;
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
uint32_t rx_cfg_clk_enum = (uint32_t)CFG_CLK_25_0_MHZ;
#else
uint32_t rx_cfg_clk_enum = (uint32_t)CFG_CLK_26_0_MHZ; //j6p
#endif
#define PHY_WARP_PASSWD_KEY			(0x95F2D303U)

/* global var */
/* the main struct pointer of mipi dphy
 * see: hobot_mipi_dphy_probe
 */
static struct mipi_pdev_s *g_pdev;

/* debug loglevel by param->dbg_value */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_dbg(param, dev, fmt, ...) do { \
		if (((param)->dbg_value) != 0U) \
			mipi_debug((dev), fmt, ##__VA_ARGS__); \
	} while(0)

/* the type name of all phy type
 */
 //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
static const char *g_mp_type[] = { "host", "dev", "dsi" };

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy register for controller device
 *
 * @param[in] type: mipi controller type: host, etc.
 * @param[in] port: mipi controller port index
 * @param[in] sub: mipi phy sub struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_phy_register(int32_t type, int32_t port, const struct mipi_phy_sub_s *sub)
{
	struct mipi_phy_s *phy;
	struct os_dev *dev;
	int32_t phy_max;
	uint32_t *num;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	uint32_t pg_map = 0;
#endif
	if (sub == NULL) {
		return -EINVAL;
	}
	dev = (struct os_dev*)sub->osdev;

	if (type == MIPI_DPHY_TYPE_HOST) {
		phy = g_pdev->phy_host;
		phy_max = MIPI_HOST_MAX_NUM;
		num = &host_num;
	} else {
		mipi_err(dev, "dphy type %d error\n", type);
		return -EINVAL;
	}
	if ((port >= phy_max) || (phy[port].reged != 0U)) {
		mipi_err(dev, "dphy register error\n");
		return -EFAULT;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (sub->param != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		pg_map = *((volatile uint32_t *)sub->param);
		if ((pg_map & MIPI_HOST_CPE1_PG) != 0u)
			mipi_partial_good_rx1 = 1;
		if ((pg_map & MIPI_HOST_CPE0_PG) != 0u)
			mipi_partial_good_rx0 = 1;
	}
#endif
	(void)memset((void *)(&phy[port]), 0, sizeof(struct mipi_phy_s));
	(void)memcpy(&phy[port].sub, sub, sizeof(struct mipi_phy_sub_s));
	(void)mipi_phy_wrap_idi_enable(port, 1);

	phy[port].reged = 1U;
	*num = *num + 1U;

	return 0;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy unregister for controller device
 *
 * @param[in] type: mipi controller type: host, etc.
 * @param[in] port: mipi controller port index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mipi_phy_unregister(int32_t type, int32_t port)
{
	struct mipi_phy_s *phy;
	int32_t phy_max;
	uint32_t *num;

	if (type == MIPI_DPHY_TYPE_HOST) {
		phy = g_pdev->phy_host;
		phy_max = MIPI_HOST_MAX_NUM;
		num = &host_num;
	} else {
		return -EINVAL;
	}
	if (port >= phy_max) {
		return -EFAULT;
	}
	(void)mipi_phy_wrap_idi_enable(port, 0);
	phy[port].reged = 0U;
	*num = *num - 1U;

	return 0;
}

/* get osdev */
static inline struct os_dev *mipi_dphy_osdev(const struct mipi_phy_s *phy)
{
	return (struct os_dev *)((phy != NULL) ? phy->sub.osdev : &g_pdev->osdev);
}

/* mipi phy struct get by iomem */
static struct mipi_phy_s *mipi_dphy_get_phy(int32_t type, const void __iomem  *iomem)
{
	struct mipi_phy_s *phy;
	int32_t phy_max;
	int32_t i;

	if (type == MIPI_DPHY_TYPE_HOST) {
		phy = g_pdev->phy_host;
		phy_max = MIPI_HOST_MAX_NUM;
	} else {
		return NULL;
	}

	for (i = 0; i < phy_max; i ++) {
		if ((phy[i].reged != 0U) && (phy[i].sub.iomem == iomem)) {
			return &phy[i];
		}
	}

	return NULL;
}

/* mipi phy struct get by type & port */
static struct mipi_phy_s *mipi_dphy_get_phy_byport(int32_t type, int32_t port)
{
	struct mipi_phy_s *phy;
	int32_t phy_max;

	if (type == MIPI_DPHY_TYPE_HOST) {
		phy = g_pdev->phy_host;
		phy_max = MIPI_HOST_MAX_NUM;
	} else {
		return NULL;
	}

	if ((port < phy_max) && (phy[port].reged != 0U)) {
		return &phy[port];
	}

	return NULL;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy resume for controller device
 *
 * @param[in] type: mipi controller type: host, etc.
 * @param[in] port: mipi controller port index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mipi_phy_resume(int32_t type, int32_t port)
{
	int32_t ret;
	struct mipi_phy_s *phy = mipi_dphy_get_phy_byport(type, port);
	struct os_dev *dev = mipi_dphy_osdev(phy);

	if (type == MIPI_DPHY_TYPE_HOST) {
		ret = mipi_phy_wrap_idi_enable(port, 1);
	} else {
		mipi_err(dev, "dphy type %d error\n", type);
		return -EINVAL;
	}

	return ret;
}

/* mipi dphy pll range table */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct pll_sel_table_s g_pll_sel_table[] = {
	{438, 460, 80, 0x00},
	{438, 460, 90, 0x10},
	{438, 460, 100, 0x20},
	{438, 460, 110, 0x30},
	{438, 460, 120, 0x01},
	{438, 460, 130, 0x11},
	{438, 460, 140, 0x21},
	{438, 460, 150, 0x31},
	{438, 460, 160, 0x02},
	{438, 460, 170, 0x12},
	{438, 460, 180, 0x22},
	{438, 460, 190, 0x32},
	{438, 460, 205, 0x03},
	{438, 460, 220, 0x13},
	{438, 460, 235, 0x23},
	{438, 460, 250, 0x33},
	{438, 460, 270, 0x04},
	{438, 460, 290, 0x14},
	{438, 460, 310, 0x25},
	{438, 460, 330, 0x35},
	{438, 460, 375, 0x05},
	{438, 460, 425, 0x16},
	{438, 460, 475, 0x26},
	{438, 460, 525, 0x37},
	{438, 460, 575, 0x07},
	{438, 460, 630, 0x18},
	{438, 460, 680, 0x28},
	{438, 460, 720, 0x39},
	{438, 460, 780, 0x09},
	{438, 460, 820, 0x19},
	{438, 460, 880, 0x29},
	{438, 460, 920, 0x3A},
	{438, 460, 980, 0x0A},
	{438, 460, 1020, 0x1A},
	{438, 460, 1100, 0x2A},
	{438, 460, 1150, 0x3B},
	{438, 460, 1200, 0x0B},
	{438, 460, 1250, 0x1B},
	{438, 460, 1300, 0x2B},
	{438, 460, 1350, 0x3C},
	{438, 460, 1400, 0x0C},
	{438, 460, 1450, 0x1C},
	{438, 460, 1500, 0x2C},
	{271, 285, 1550, 0x3D},
	{280, 295, 1600, 0x0D},
	{289, 304, 1650, 0x1D},
	{298, 313, 1700, 0x2E},
	{306, 322, 1750, 0x3E},
	{315, 331, 1800, 0x0E},
	{324, 341, 1850, 0x1E},
	{333, 350, 1900, 0x2F},
	{341, 359, 1950, 0x3F},
	{350, 368, 2000, 0x0F},
	{359, 377, 2050, 0x40},
	{368, 387, 2100, 0x41},
	{376, 396, 2150, 0x42},
	{385, 405, 2200, 0x43},
	{394, 414, 2250, 0x44},
	{403, 423, 2300, 0x45},
	{411, 432, 2350, 0x46},
	{420, 442, 2400, 0x47},
	{429, 451, 2450, 0x48},
	{438, 460, 2500, 0x49},
	{438, 460, 2501, 0x49},
};
#define PLL_SEL_TABLE_SIZE	((int32_t)(sizeof(g_pll_sel_table)/sizeof(g_pll_sel_table[0])))

/* get clk range from table by mipiclk */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_dphy_clk_range(struct mipi_phy_s *phy, uint16_t mipiclk, uint16_t *osc_freq)
{
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t  index;
	uint16_t osc_freq_v;
	int32_t is_1p4 = 0;

	for (index = 0; index < (PLL_SEL_TABLE_SIZE - 1); index++) {
		if ((mipiclk >= g_pll_sel_table[index].freq) &&
			(mipiclk < g_pll_sel_table[index + 1].freq)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dbg(param, dev, "pll div mipiclk: %d, clk: %d-%d, range: 0x%x\n",
			 mipiclk, g_pll_sel_table[index].freq,
			 g_pll_sel_table[index + 1].freq,
			 g_pll_sel_table[index].value);
			if (osc_freq != NULL) {
				if (phy != NULL) {
					if (MIPI_VERSION_GE(phy->sub.iomem, MIPI_IP_VERSION_1P4) != 0) {
						is_1p4 = 1;
					}
				}
				if (is_1p4 != 0) {
					osc_freq_v = g_pll_sel_table[index].osc_freq_1p4;
				} else {
					osc_freq_v = g_pll_sel_table[index].osc_freq;
				}
				mipi_dbg(param, dev, "pll osc_freq: %d\n", osc_freq_v);
				*osc_freq = osc_freq_v;
			}
			if (phy != NULL) {
				phy->pll_sel = (const void *)&g_pll_sel_table[index];
			}
			return (int32_t)(g_pll_sel_table[index].value);
		}
	}

	mipi_dbg(param, dev, "mipi clock %d not supported\n", mipiclk);
	return 0;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
uint32_t mipi_host_read_field(uint8_t id, const void *regbase, enum mipi_csi_host_field_name field)
{
#ifndef DEBUG_ONLY
		uint32_t val = 0;
#endif
	const struct reg_field_def_s *info = NULL;
	if (NULL == regbase) {
		mipi_err(NULL, "dphy mem NULL not support\n");
		return 0;
	}
	if (field >= MIPI_CSI_HOST_REG_FIELD_CNT) {
		mipi_err(NULL, "dphy mem field not support\n");
		return 0;
	}

	info = &mipi_csi_host_fields[field];
	switch (info->access) {
	case ACC_WO:
	case ACC_WC:
	case ACC_NONE:
	case ACC_MAX:
		break;
	default:
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_read_field(regbase, info->reg, info->offset, info->length);
		break;
	}
	return val;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
void mipi_host_write_field(const void *regbase, enum mipi_csi_host_field_name field, uint32_t field_value)
{
#ifndef DEBUG_ONLY
	uint32_t val = 0;
#endif
	if (NULL == regbase) {
		mipi_err(NULL, "dphy mem NULL not support\n");
		return;
	}
	if (field >= MIPI_CSI_HOST_REG_FIELD_CNT) {
		mipi_err(NULL, "dphy mem field not support\n");
		return;
	}

	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, regbase);
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	volatile void __iomem *iomem = (volatile void __iomem *)regbase;

	const struct reg_field_def_s *info = NULL;

	info = &mipi_csi_host_fields[field];
	switch (info->access) {
	case ACC_RO:
	case ACC_RC:
	case ACC_NONE:
	case ACC_MAX:
		break;
	default:
		mipi_dbg(param, dev, "Set register base[0x%pK] offset[0x%x] bit[%d:%d] val[0x%x]", iomem,
			   info->reg, info->offset, info->offset + info->length - 1u, field_value);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_write_field(iomem, info->reg, info->offset, info->length, field_value);
		break;
	}
}
#endif
/**
 * brief mipi_host_dphy_testdata : write test data
 *
 * param [in] testdata : testdatas' array
 * param [in] size : size of testdata's array
 *
 * return void
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_host_dphy_testdata(const struct mipi_phy_s *phy, const void __iomem *iomem,
				uint16_t testcode, uint8_t testdata)
{
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t regv;

	if (iomem == NULL) {
		return;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	/*1. write 4-bit testcode MSBs*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK_RESETN); /*set testclk to low*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_EN_RESETN); /*set testen to low*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTEN, EN_WRITEADDR); /*set testen to high*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x1); /*set testclk to high*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTDIN, 0x00); /*place 0x00 in testdin*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x0); /*set testclk to low*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_EN_RESETN); /*set testen to low*/
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTDIN, (uint32_t)BIT_15_8(testcode)); /*place testcode 4-bit MSBs in testdin*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x1); /*set testclk to high*/
	/*2. write the 8-bit testcode LSBs*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x0); /*set testclk to low*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTEN, EN_WRITEADDR); /*set testen to high*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x1); /*set testclk to high*/
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTDIN, (uint32_t)BIT_7_0(testcode)); /*place testcode 8-bit LSBs in testdin*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x0); /*set testclk to low*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTEN, EN_WRITEDATA); /*set testen to low*/
	/*3. write the data*/
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1_F_PHY_TESTDIN, (uint32_t)BIT_7_0(testdata)); /*place testdata in testdin*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x1); /*set testclk to high*/
	mipi_host_write_field(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0_F_PHY_TESTCLK, 0x0); /*set testclk to low*/
#else
	/*write test code*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE); /*set testen to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, TESTCODE_MSBS_BYTE(testcode));    /*set testen to low, set test code MSBS*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/

	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	regv = mipi_getreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE | regv); /*set testen to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE | TESTCODE_LSBS_BYTE(testcode));  /*set test code LSBS*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/

	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, testdata);         /*set test data*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
#endif
	mipi_dbg(param, dev, "host dphy test code:0x%x, data: 0x%x\n", testcode, testdata);
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void mipi_host_dphy_setdata(uint8_t phy_id, void *iomem,
				uint16_t testcode, uint8_t testdata)
{
	struct mipi_phy_s *phy;
	int8_t port;
	port = mipi_phy_wrap_rxid_get(phy_id);
	if ((port < 0) || (port >= MIPI_HOST_MAX_NUM)) {
		mipi_err(NULL, "combo phy %d for rx %d invalid\n", phy_id, port);
		return;
	}
	phy = mipi_dphy_get_phy_byport(MIPI_DPHY_TYPE_HOST, port);
	if (phy != NULL)
		mipi_host_dphy_testdata(phy, iomem, testcode, testdata);
}
#endif
/**
 * @brief mipi_host_dphy_testdata_read: read test data
 *
 * @param [in] testdata : testdatas' array
 * @param [in] size : size of testdata's array
 *
 * @return void
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint16_t mipi_host_dphy_testdata_read(const struct mipi_phy_s *phy, const void __iomem *iomem, uint16_t testcode)
{
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
    uint32_t regv;
	uint16_t testdata;

	if (iomem == NULL) {
		return 0U;
	}

	/*write test code*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE); /*set testen to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, (uint32_t)testcode >> 8);    /*set testen to low, set test code MSBS*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/

	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/
	regv = mipi_getreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE | regv); /*set testen to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLK);    /*set testclk to high*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_ENABLE | (testcode & (uint32_t)0xff));  /*set test code LSBS*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN); /*set testclk to low*/

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	testdata = (mipi_getreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1) >> 8) & (uint16_t)0xff;
	mipi_dbg(param, dev, "host dphy test code:0x%x, read data: 0x%x\n", testcode, testdata);
	return testdata;
}

/* host 1p4 dphy init */
static void mipi_host_dphy_initialize_1p4(const struct mipi_phy_s *phy, const void __iomem *iomem,
				uint8_t osc_freq_low, uint8_t osc_freq_high)
{
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_CLKLANE_LANE_6, RX_CLKLANE_PULLLONG);
#ifdef CONFIG_HOBOT_XJ3
		if (phy && (phy->lane > RXPHY_MERGE_LANE_MIN)) {
			mipi_host_dphy_testdata(phy, iomem, REGS_RX_CLKLANE_LANE_7, RX_CLK_200MODE);
		}
#endif
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_CB_0, RX_CB_VREF_CB(rxdphy_vrefcd_lprx, rxdphy_v400_prog));
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_CB_2, RX_CB_BIAS_ATB);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_2, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_3, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_4, RX_CLK_SETTLE | RX_OSCFREQ_EN);

		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_6, RX_OSCFREQ_EN);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_6, RX_OSCFREQ_EN);
}

/* host 1p3 dphy init */
static void mipi_host_dphy_initialize_1p3(const struct mipi_phy_s *phy, const void __iomem *iomem,
				uint8_t osc_freq_low, uint8_t osc_freq_high)
{
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE0_DDL_6, RX_OSCFREQ_EN);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE1_DDL_6, RX_OSCFREQ_EN);

		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE2_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE2_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE2_DDL_6, RX_OSCFREQ_EN);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE3_DDL_4, osc_freq_low);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE3_DDL_5, osc_freq_high);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_LANE3_DDL_6, RX_OSCFREQ_EN);
}


/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of dphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void mipi_csi_host_dphy_dummy_testclk(const void __iomem *iomem)
{
	int i;
	for (i= 0; i < 10; i++) {
		mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN);
		mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, 0x2);
	}

	return;
}
#endif

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of dphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_dphy_initialize(uint16_t mipiclk, uint16_t lane, uint16_t settle, const void __iomem *iomem)
{
	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t is_1p4 = (phy != NULL) ? MIPI_VERSION_GE(phy->sub.iomem, MIPI_IP_VERSION_1P4) : 1;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint16_t osc_freq = (is_1p4 != 0) ? OSC_FREQ_DEFAULT_1P4: OSC_FREQ_DEFAULT_1P3;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint8_t osc_freq_low, osc_freq_high;

	mipi_dbg(param, dev, "host dphy initialize begin\n");
	/*Release Synopsys-PHY test codes from reset*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_RESETN);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLEAR);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN);
	/*Ensure that testclk and testen is set to low*/

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (phy == NULL) {
		mipi_err(dev, "dphy mem NULL not support\n");
		return -ENODEV;
	}

	/* dummy testcode clk*/
	mipi_csi_host_dphy_dummy_testclk(iomem);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dphy_force_rx_mode(phy->sub.port, true);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_rx_dphy_initialize(phy->sub.port, (void *)iomem, mipiclk, lane, settle, mipi_host_dphy_setdata);
#else
	if (settle == 0U) {
		settle = mipi_host_dphy_testdata_read(phy, iomem, REGS_RX_SYSTIMERS_0);
		mipi_info(dev, "host dphy settle as default %d\n", settle);
	} else {
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_5, RX_CLK_SETTLE_EN);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_4, RX_CLK_SETTLE);
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_STARTUP_OVR_17, RX_HS_SETTLE(settle));
	}
	/*Configure the D-PHY frequency range*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)mipi_dphy_set_freqrange(MIPI_DPHY_TYPE_HOST, (phy != NULL) ? (phy->sub.port) : 0U,
		MIPI_HSFREQRANGE, mipi_dphy_clk_range(phy, mipiclk / lane, &osc_freq));
	osc_freq_low = RX_OSCFREQ_LOW(osc_freq);
	osc_freq_high = RX_OSCFREQ_HIGH(osc_freq);
	if (rxdphy_deskew_cfg != 0U) {
		mipi_host_dphy_testdata(phy, iomem, REGS_RX_SYS_7, (uint8_t)rxdphy_deskew_cfg); /* qacfix: conversion */
	} else {
		if (mipiclk < (lane * TXOUT_FREQ_SLEWRATE_MBPS)) {
			mipi_host_dphy_testdata(phy, iomem, REGS_RX_SYS_7, RX_SYSTEM_CONFIG);
		}
	}
	if (is_1p4 != 0) {
		mipi_host_dphy_initialize_1p4(phy, iomem, osc_freq_low, osc_freq_high);
	} else {
		mipi_host_dphy_initialize_1p3(phy, iomem, osc_freq_low, osc_freq_high);
	}
#endif

	/* record host */
	if (phy != NULL) {
		phy->phy_mode = 0U;
		phy->mipiclk = mipiclk;
		phy->lane= lane;
		phy->settle = settle;
		phy->init_cnt ++;
	}
	return 0;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy of cdphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of cphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 * @param[in] phy_iomem: iomem phy reg base address
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_cdphy_dphy_initialize(uint16_t mipiclk, uint16_t lane, uint16_t settle, const void __iomem *iomem, const void __iomem *phy_iomem)
{
	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);
	struct os_dev *dev = mipi_dphy_osdev(phy);
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int8_t port, real_port;
	int32_t ret;

	if (phy == NULL) {
		mipi_err(dev, "dphy mem NULL not support\n");
		return -ENODEV;
	}

	if ((mipiclk < lane * (uint16_t)MIN_MIPI_DPHY_LANE_BITRATE) || (mipiclk > lane * (uint16_t)MAX_MIPI_DPHY_LANE_BITRATE)) {
		mipi_err(dev, "dphy mipiclk %u / %ulane over [%u-%u] error\n", mipiclk, lane,
			MIN_MIPI_DPHY_LANE_BITRATE, MAX_MIPI_DPHY_LANE_BITRATE);
		return -EINVAL;
	}

	mipi_dbg(param, dev, "host combo dphy initialize begin\n");
	/*Release Synopsys-PHY test codes from reset*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_RESETN);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLEAR);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN);

	/*Ensure that testclk and testen is set to low*/
	port = mipi_phy_wrap_id_get((uint32_t)phy->sub.port);
	if (port < 0) {
		mipi_err(dev, "dphy for rx%d not support\n", phy->sub.port);
		return -ERANGE;
	}
	real_port = mipi_rx_cdphy_partial_good_config((uint8_t)port);
	if (real_port < 0) {
		mipi_err(dev, "host combo dphy initialize partial good failed\n");
		return -EACCES;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	ret = mipi_rx_cdphy_dphy_initialize((uint8_t)port, (uint8_t)real_port, (void*)iomem, (void*)phy_iomem, mipiclk, lane, settle);
	if (ret < 0) {
		mipi_err(dev, "host combo dphy initialize failed %d\n", ret);
		return ret;
	}

	/* record host */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	phy->real_port = (uint8_t)port;
#else
	phy->real_port = (uint8_t)real_port;
#endif
	phy->phy_mode = 0U;
	phy->mipiclk = mipiclk;
	phy->lane= lane;
	phy->settle = settle;
	phy->init_cnt ++;

	return ret;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi cphy of cdphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of cphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 * @param[in] phy_iomem: iomem phy reg base address
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_cdphy_cphy_initialize(uint16_t mipiclk, uint16_t lane, uint16_t settle, const void __iomem *iomem, const void __iomem *phy_iomem)
{

	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);
	struct os_dev *dev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int8_t port, real_port;
	int32_t ret;

	if (phy == NULL) {
		mipi_err(NULL, "%s: mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, %pK) error\n", __func__, iomem);
		return -ENODEV;
	}
	dev = mipi_dphy_osdev(phy);

	if (phy_iomem == NULL) {
		mipi_err(dev, "cphy mem NULL not support\n");
		return -ENODEV;
	}

	if ((mipiclk < lane * (uint16_t)MIN_MIPI_DPHY_LANE_BITRATE) || (mipiclk > lane * (uint16_t)MAX_MIPI_DPHY_LANE_BITRATE)) {
		mipi_err(dev, "cphy mipiclk %u / %ulane over [%u-%u] error\n", mipiclk, lane,
			MIN_MIPI_DPHY_LANE_BITRATE, MAX_MIPI_DPHY_LANE_BITRATE);
		return -EINVAL;
	}

	mipi_dbg(param, dev, "host combo cphy initialize begin\n");
	/*Release Synopsys-PHY test codes from reset*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_RESETN);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLEAR);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_RESETN);

	/*Ensure that testclk and testen is set to low*/
	port = mipi_phy_wrap_id_get((uint32_t)phy->sub.port);
	if (port < 0) {
		mipi_err(dev, "cphy for rx%d not support\n", phy->sub.port);
		return -ERANGE;
	}
	real_port = mipi_rx_cdphy_partial_good_config((uint8_t)port);
	if (real_port < 0) {
		mipi_err(dev, "host combo cphy initialize partial good failed\n");
		return -EACCES;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	ret = mipi_rx_cdphy_cphy_initialize((uint8_t)port, (uint8_t)real_port, (void*)iomem, (void*)phy_iomem, mipiclk, lane, settle);
	if (ret < 0) {
		mipi_err(dev, "host combo cphy initialize failed %d\n", ret);
		return ret;
	}

	/* record host */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	phy->real_port = (uint8_t)port;
#else
	phy->real_port = (uint8_t)real_port;
#endif
	phy->phy_mode = 1U;
	phy->mipiclk = mipiclk;
	phy->lane= lane;
	phy->settle = settle;
	phy->init_cnt ++;

	return ret;

}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of dphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 * @param[in] phy_mode: phy mode select: 0-dphy, 1-cphy
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
void mipi_dphy_force_rx_mode(int8_t port, bool enable){

	int phy_id;
	phy_id = mipi_phy_wrap_id_get((uint32_t)port);
	if (phy_id < 0) {
		mipi_err(NULL, "dphy for rx%d not support\n", port);
		return;
	}
	mipi_rx_dphy_force_rx_mode((uint8_t)phy_id, enable);
}
#endif

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy initialize for host controller
 *
 * @param[in] mipiclk: mipi clock frequency as Mbps
 * @param[in] lane: mipi lane num of dphy
 * @param[in] settle: mipi hs settle config for dphy
 * @param[in] iomem: iomem reg base address
 * @param[in] phy_mode: phy mode select: 0-dphy, 1-cphy
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t mipi_host_phy_initialize(uint16_t mipiclk, uint16_t lane, uint16_t settle, const void __iomem *iomem, uint16_t phy_mode)
{
	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);
	struct os_dev *dev = mipi_dphy_osdev(phy);
	int32_t is_1p5 = (phy != NULL) ? MIPI_VERSION_GE(phy->sub.iomem, MIPI_IP_VERSION_1P5) : 0;
	const void __iomem *phy_iomem = NULL;
	int32_t ret;

	if ((is_1p5 != 0) && (phy != NULL) && (phy->sub.phy_iomem != NULL)) {
		phy_iomem = phy->sub.phy_iomem;
		if (phy_iomem == NULL) {
			mipi_err(dev, "init phy%u mem invalid\n", phy->sub.port);
			return -ENODEV;
		}
		if (phy_mode == 0U)
			ret = mipi_host_cdphy_dphy_initialize(mipiclk, lane, settle, iomem, phy_iomem);
		else
			ret = mipi_host_cdphy_cphy_initialize(mipiclk, lane, settle, iomem, phy_iomem);
	} else {
		/* normal dphy */
#if defined CONFIG_HOBOT_J5 && defined DEBUG_ONLY
		if (phy_mode == 0U)
			ret = mipi_host_cdphy_dphy_initialize(mipiclk, lane, settle, iomem, iomem);
		else
			ret = mipi_host_cdphy_cphy_initialize(mipiclk, lane, settle, iomem, iomem);
#else
		ret = mipi_host_dphy_initialize(mipiclk, lane, settle, iomem);
#endif
	}

	return ret;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy wait and check if ready for host controller
 *
 * @param[in] iomem: iomem reg base address
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
int32_t mipi_host_phy_wait_ready(const void __iomem *iomem)
{
	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);
	struct os_dev *dev = mipi_dphy_osdev(phy);
	int32_t is_1p5 = (phy != NULL) ? MIPI_VERSION_GE(phy->sub.iomem, MIPI_IP_VERSION_1P5) : 0;
	const void __iomem *phy_iomem = NULL;
	int8_t port, real_port;
	int8_t phy_rx;
	int32_t ret = 0;

	if ((is_1p5 != 0) && (phy != NULL) && (phy->sub.phy_iomem != NULL)) {
		/* combo cdphy */
		phy_iomem = phy->sub.phy_iomem;

		if (phy_iomem == NULL) {
			mipi_err(dev, "wait ready phy%u mem invalid\n", phy->sub.port);
			return -ENODEV;
		}
		port = mipi_phy_wrap_id_get((uint32_t)phy->sub.port);
		if (port < 0) {
			mipi_err(dev, "combo phy for rx%d not support\n", phy->sub.port);
			return -ERANGE;
		}
		real_port = mipi_rx_cdphy_partial_good_config((uint8_t)port);
		if (real_port < 0) {
			mipi_err(dev, "combo phy %d for rx %d partial good failed\n", port, phy->sub.port);
			return -EACCES;
		}
		if (port != real_port) {
			phy_rx = mipi_phy_wrap_rxid_get((uint8_t)real_port);
			if ((phy_rx < 0) || (phy_rx >= MIPI_HOST_MAX_NUM)) {
				mipi_err(dev, "combo phy %d for rx %d invalid\n",  phy->sub.port, real_port);
				return -EINVAL;
			}
			phy_iomem = g_pdev->phy_host[phy_rx].sub.phy_iomem;
		} else {
			phy_iomem = phy->sub.phy_iomem;
		}

		#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
		ret = mipi_rx_cdphy_wait_phy_ready((uint8_t)phy->sub.port, (void*)iomem, (void*)phy_iomem);
		#else
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
		ret = mipi_rx_cdphy_wait_phy_ready((uint8_t)real_port, (void*)iomem, (void*)phy_iomem);
		#endif
		if (ret == 0)
			#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			mipi_rx_cdphy_getstatus((uint8_t)phy->sub.port, (void*)iomem, (void*)phy_iomem);
			#else
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			mipi_rx_cdphy_getstatus((uint8_t)real_port, (void*)iomem, (void*)phy_iomem);
			#endif
#if defined CONFIG_HOBOT_J5 && defined DEBUG_ONLY
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
		ret = mipi_rx_cdphy_wait_phy_ready(phy->sub.port, (void*)iomem, (void*)iomem);
		if (ret == 0)
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			mipi_rx_cdphy_getstatus(phy->sub.port, (void*)iomem, (void*)iomem);
#endif
	}

	return ret;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy reset for host controller
 *
 * @param[in] iomem: iomem reg base address
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void mipi_host_phy_reset(const void __iomem *iomem)
{
	struct mipi_phy_s *phy = mipi_dphy_get_phy(MIPI_DPHY_TYPE_HOST, iomem);

	/*Release Synopsys-PHY test codes from reset*/
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL1, DPHY_TEST_RESETN);
	mipi_putreg(iomem, REG_MIPI_HOST_PHY_TEST_CTRL0, DPHY_TEST_CLEAR);

	/* record host */
	if (phy != NULL) {
		phy->reset_cnt ++;
	}
}

#if defined CONFIG_HOBOT_XJ3
#define MIPI_HOST_HW_PORT_NUM	(4)
#define MIPI_DEV_HW_PORT_NUM	(1)
static int32_t x3vio_mipi_get_ctl(int32_t type, int32_t port, int32_t region)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	mipi_flags_t flags;
	uint32_t val;
	int32_t ret;

	if ((iomem == NULL) || (type != MIPI_DPHY_TYPE_DEV) || (port >= MIPI_DEV_HW_PORT_NUM)) {
		return -1;
	}

	osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
	val = mipi_getreg(iomem, REG_X3VIO_MIPI_DEV_CTRL);
	osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	switch (region) {
	case MIPI_BYPASS_GEN_HSYNC_DLY_CNT:
		ret = DP_REG2V(val, X3VIO_MIPI_BPASS_GEN_DLY_MASK, X3VIO_MIPI_BPASS_GEN_DLY_OFFS);
		break;
	case MIPI_BYPASS_GEN_HSYNC_EN:
		ret = DP_REG2V(val, X3VIO_MIPI_BPASS_GEN_HSYNC_MASK, X3VIO_MIPI_BPASS_GEN_HSYNC_OFFS);
		break;
	case MIPI_DEV_SHADOW_CLEAR:
		ret = DP_REG2V(val, X3VIO_MIPI_DEV_SHADOW_CLR_MASK, X3VIO_MIPI_DEV_SHADOW_CLR_OFFS);
		break;
	default:
		ret = -1;
		break;
	}

	return ret;
}

static int32_t x3vio_mipi_set_ctl(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	mipi_flags_t flags;
	uint32_t val;
	int32_t ret = 0;

	if ((iomem == NULL) || (type != MIPI_DPHY_TYPE_DEV) || (port >= MIPI_DEV_HW_PORT_NUM)) {
		return -1;
	}

	osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
	val = mipi_getreg(iomem, REG_X3VIO_MIPI_DEV_CTRL);
	switch (region) {
	case MIPI_BYPASS_GEN_HSYNC_DLY_CNT:
		val &= ~DP_VMASK(X3VIO_MIPI_BPASS_GEN_DLY_MASK, X3VIO_MIPI_BPASS_GEN_DLY_OFFS);
		val |= DP_V2REG(value, X3VIO_MIPI_BPASS_GEN_DLY_MASK, X3VIO_MIPI_BPASS_GEN_DLY_OFFS);
		break;
	case MIPI_BYPASS_GEN_HSYNC_EN:
		val &= ~DP_VMASK(X3VIO_MIPI_BPASS_GEN_HSYNC_MASK, X3VIO_MIPI_BPASS_GEN_HSYNC_OFFS);
		val |= DP_V2REG(value, X3VIO_MIPI_BPASS_GEN_HSYNC_MASK, X3VIO_MIPI_BPASS_GEN_HSYNC_OFFS);
		break;
	case MIPI_DEV_SHADOW_CLEAR:
		val &= ~DP_VMASK(X3VIO_MIPI_DEV_SHADOW_CLR_MASK, X3VIO_MIPI_DEV_SHADOW_CLR_OFFS);
		val |= DP_V2REG(value, X3VIO_MIPI_DEV_SHADOW_CLR_MASK, X3VIO_MIPI_DEV_SHADOW_CLR_OFFS);
		break;
	default:
		ret = -1;
		break;
	}
	mipi_putreg(iomem, REG_X3VIO_MIPI_DEV_CTRL, val);
	osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */

	mipi_dbg(param, dev, "set mipi%s%d ctl region %d value %d, regv 0x%x, %d\n",
			g_mp_type[(uint32_t)type], port, region, value, val, ret);
	return ret;
}

static int32_t x3vio_mipi_get_freqrange(int32_t type, int32_t port, int32_t region)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	mipi_flags_t flags;
	uint32_t reg, val;
	int32_t ret;

	if (iomem == NULL) {
		return -1;
	}

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM)) {
		switch (port) {
		case MIPI_PORT0:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX0;
			break;
		case MIPI_PORT1:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX1;
			break;
		case MIPI_PORT2:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX2;
			break;
		case MIPI_PORT3:
		default:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX3;
			break;
		}
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, reg);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
		switch (region) {
		case MIPI_CFGCLKFREQRANGE:
			ret = DP_REG2V(val, X3VIO_MIPI_RXN_CFGCLK_FRANGE_MASK, X3VIO_MIPI_RXN_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_HSFREQRANGE:
			ret = DP_REG2V(val, X3VIO_MIPI_RXN_HS_FRANGE_MASK, X3VIO_MIPI_RXN_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
	} else if (((type == MIPI_DPHY_TYPE_DEV) ||
			(type == MIPI_DPHY_TYPE_DSI)) && (port < MIPI_DEV_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_DEV_FREQRANGE);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
		switch (region) {
			case MIPI_CFGCLKFREQRANGE:
				ret = DP_REG2V(val, X3VIO_MIPI_DEV_CFGCLK_FRANGE_MASK, X3VIO_MIPI_DEV_CFGCLK_FRANGE_OFFS);
				break;
			case MIPI_HSFREQRANGE:
				ret = DP_REG2V(val, X3VIO_MIPI_DEV_HS_FRANGE_MASK, X3VIO_MIPI_DEV_HS_FRANGE_OFFS);
				break;
			default:
				ret = -1;
				break;
		}
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t x3vio_mipi_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	mipi_flags_t flags;
	int32_t ret = 0;
	uint32_t reg, val = 0U;

	if (iomem == NULL) {
		return -1;
	}

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM)) {
		switch (port) {
		case MIPI_PORT0:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX0;
			break;
		case MIPI_PORT1:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX1;
			break;
		case MIPI_PORT2:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX2;
			break;
		case MIPI_PORT3:
		default:
			reg = REG_X3VIO_MIPI_FREQRANGE_RX3;
			break;
		}
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, reg);
		switch (region) {
		case MIPI_CFGCLKFREQRANGE:
			val &= ~DP_VMASK(X3VIO_MIPI_RXN_CFGCLK_FRANGE_MASK, X3VIO_MIPI_RXN_CFGCLK_FRANGE_OFFS);
			val |= DP_V2REG(value, X3VIO_MIPI_RXN_CFGCLK_FRANGE_MASK, X3VIO_MIPI_RXN_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_HSFREQRANGE:
			val &= ~DP_VMASK(X3VIO_MIPI_RXN_HS_FRANGE_MASK, X3VIO_MIPI_RXN_HS_FRANGE_OFFS);
			val |= DP_V2REG(value, X3VIO_MIPI_RXN_HS_FRANGE_MASK, X3VIO_MIPI_RXN_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
		mipi_putreg(iomem, reg, val);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	} else if (((type == MIPI_DPHY_TYPE_DEV) ||
			(type == MIPI_DPHY_TYPE_DSI)) && (port < MIPI_DEV_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_DEV_PLL_CTRL2);
		val &= ~DP_VMASK(X3VIO_MIPI_PLL_SEL_CLR_MASK, X3VIO_MIPI_PLL_SEL_CLR_OFFS);
		val |= DP_V2REG(1, X3VIO_MIPI_PLL_SEL_CLR_MASK, X3VIO_MIPI_PLL_SEL_CLR_OFFS);
		mipi_putreg(iomem, REG_X3VIO_MIPI_DEV_PLL_CTRL2, val);

		val = mipi_getreg(iomem, REG_X3VIO_MIPI_DEV_FREQRANGE);
		switch (region) {
		case MIPI_CFGCLKFREQRANGE:
			val &= ~DP_VMASK(X3VIO_MIPI_DEV_CFGCLK_FRANGE_MASK, X3VIO_MIPI_DEV_CFGCLK_FRANGE_OFFS);
			val |= DP_V2REG(value, X3VIO_MIPI_DEV_CFGCLK_FRANGE_MASK, X3VIO_MIPI_DEV_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_HSFREQRANGE:
			val &= ~DP_VMASK(X3VIO_MIPI_DEV_HS_FRANGE_MASK, X3VIO_MIPI_DEV_HS_FRANGE_OFFS);
			val |= DP_V2REG(value, X3VIO_MIPI_DEV_HS_FRANGE_MASK, X3VIO_MIPI_DEV_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
		mipi_putreg(iomem, REG_X3VIO_MIPI_DEV_FREQRANGE, val);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	} else {
		ret = -1;
	}

	mipi_dbg(param, dev, "set mipi%s%d freq region %d range %d, regv 0x%x, %d\n",
			g_mp_type[(uint32_t)type], port, region, value, val, ret);
	return ret;
}

static int32_t x3vio_mipi_get_lanemode(int32_t type, int32_t port)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	mipi_flags_t flags;
	uint32_t val;
	int32_t ret;

	if (iomem == NULL) {
		return -1;
	}

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_RX_DPHY_CTRL);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
		if ((port == MIPI_PORT0) || (port == MIPI_PORT2)) {
			ret = DP_REG2V(val, X3VIO_MIPI_RX_DPHY_MODE02_MASK, X3VIO_MIPI_RX_DPHY_MODE02_OFFS);
		} else {
			ret = DP_REG2V(val, X3VIO_MIPI_RX_DPHY_MODE13_MASK, X3VIO_MIPI_RX_DPHY_MODE13_OFFS);
		}
	} else if (((type == MIPI_DPHY_TYPE_DEV) ||
			(type == MIPI_DPHY_TYPE_DSI)) && (port < MIPI_DEV_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_TX_DPHY_CTRL);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
		ret = DP_REG2V(val, X3VIO_MIPI_TX_DPHY_SEL_MASK, X3VIO_MIPI_TX_DPHY_SEL_OFFS);
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t x3vio_mipi_set_lanemode(int32_t type, int32_t port, int32_t lanemode)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	mipi_flags_t flags;
	int32_t ret = 0;
	uint32_t val = 0U;

	if (iomem == NULL) {
		return -1;
	}

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_RX_DPHY_CTRL);
		if ((port == MIPI_PORT0) || (port == MIPI_PORT2)) {
			val &= ~DP_VMASK(X3VIO_MIPI_RX_DPHY_MODE02_MASK, X3VIO_MIPI_RX_DPHY_MODE02_OFFS);
			val |= DP_V2REG(lanemode, X3VIO_MIPI_RX_DPHY_MODE02_MASK, X3VIO_MIPI_RX_DPHY_MODE02_OFFS);
		} else {
			val &= ~DP_VMASK(X3VIO_MIPI_RX_DPHY_MODE13_MASK, X3VIO_MIPI_RX_DPHY_MODE13_OFFS);
			val |= DP_V2REG(lanemode, X3VIO_MIPI_RX_DPHY_MODE13_MASK, X3VIO_MIPI_RX_DPHY_MODE13_OFFS);
		}
		mipi_putreg(iomem, REG_X3VIO_MIPI_RX_DPHY_CTRL, val);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	} else if (((type == MIPI_DPHY_TYPE_DEV) ||
			(type == MIPI_DPHY_TYPE_DSI)) && (port < MIPI_DEV_HW_PORT_NUM)) {
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, REG_X3VIO_MIPI_TX_DPHY_CTRL);
		val &= ~DP_VMASK(X3VIO_MIPI_TX_DPHY_SEL_MASK, X3VIO_MIPI_TX_DPHY_SEL_OFFS);
		val |= DP_V2REG(lanemode, X3VIO_MIPI_TX_DPHY_SEL_MASK, X3VIO_MIPI_TX_DPHY_SEL_OFFS);
		mipi_putreg(iomem, REG_X3VIO_MIPI_TX_DPHY_CTRL, val);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	} else {
		ret = -1;
	}

	mipi_dbg(param, dev, "set mipi%s%d lanemode %d, regv 0x%x, %d\n",
			g_mp_type[(uint32_t)type], port, lanemode, val, ret);
	return ret;
}

static const struct mipi_dump_reg x3vio_dump_regs[] = {
	{ "MIPI_DEV_PLL_CTRL1", REG_X3VIO_MIPI_DEV_PLL_CTRL1 },
	{ "MIPI_DEV_PLL_CTRL2", REG_X3VIO_MIPI_DEV_PLL_CTRL2 },
	{ "MIPI_DEV_CTRL", REG_X3VIO_MIPI_DEV_CTRL },
	{ "MIPI_DEV_FREQRANGE", REG_X3VIO_MIPI_DEV_FREQRANGE },
	{ "MIPI_RX0_PLL_CTRL1", REG_X3VIO_MIPI_RX0_PLL_CTRL1 },
	{ "MIPI_RX0_PLL_CTRL2", REG_X3VIO_MIPI_RX0_PLL_CTRL2 },
	{ "MIPI_RX1_PLL_CTRL1", REG_X3VIO_MIPI_RX1_PLL_CTRL1 },
	{ "MIPI_RX1_PLL_CTRL2", REG_X3VIO_MIPI_RX1_PLL_CTRL2 },
	{ "MIPI_RX2_PLL_CTRL1", REG_X3VIO_MIPI_RX2_PLL_CTRL1 },
	{ "MIPI_RX2_PLL_CTRL2", REG_X3VIO_MIPI_RX2_PLL_CTRL2 },
	{ "MIPI_RX3_PLL_CTRL1", REG_X3VIO_MIPI_RX3_PLL_CTRL1 },
	{ "MIPI_RX3_PLL_CTRL2", REG_X3VIO_MIPI_RX3_PLL_CTRL2 },
	{ "MIPI_RX0", REG_X3VIO_MIPI_RX0 },
	{ "MIPI_FREQRANGE_RX0", REG_X3VIO_MIPI_FREQRANGE_RX0 },
	{ "MIPI_RX1", REG_X3VIO_MIPI_RX1 },
	{ "MIPI_FREQRANGE_RX1", REG_X3VIO_MIPI_FREQRANGE_RX1 },
	{ "MIPI_RX2", REG_X3VIO_MIPI_RX2 },
	{ "MIPI_FREQRANGE_RX2", REG_X3VIO_MIPI_FREQRANGE_RX2 },
	{ "MIPI_RX3", REG_X3VIO_MIPI_RX3 },
	{ "MIPI_FREQRANGE_RX3", REG_X3VIO_MIPI_FREQRANGE_RX3 },
	{ "MIPI_TX_DPHY_CTRL", REG_X3VIO_MIPI_TX_DPHY_CTRL },
	{ "MIPI_RX_DPHY_CTRL", REG_X3VIO_MIPI_RX_DPHY_CTRL },
	{ NULL, 0 },
};

static struct mipi_dphy_ops_s x3vio_dphy_ops = {
	.name = "x3vio",
	.regs = x3vio_dump_regs,
	.get_ctl = x3vio_mipi_get_ctl,
	.set_ctl = x3vio_mipi_set_ctl,
	.get_freqrange = x3vio_mipi_get_freqrange,
	.set_freqrange = x3vio_mipi_set_freqrange,
	.get_lanemode = x3vio_mipi_get_lanemode,
	.set_lanemode = x3vio_mipi_set_lanemode,
};
#elif defined CONFIG_HOBOT_J5 || defined CONFIG_HOBOT_FPGA_J5
#define MIPI_HOST_HW_PORT_NUM	(4)
static int32_t j5sys_mipi_get_ctl(int32_t type, int32_t port, int32_t region)
{
	return -1;
}

static int32_t j5sys_mipi_set_ctl(int32_t type, int32_t port, int32_t region, int32_t value)
{
	return -1;
}

static int32_t j5sys_mipi_get_freqrange_host(int32_t port, int32_t region)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	mipi_flags_t flags;
	uint32_t reg, val;
	int32_t ret;

	if (iomem == NULL) {
		return -1;
	}

	if (port < MIPI_HOST_HW_PORT_NUM) {
		uint32_t reg_host_ctrl[MIPI_HOST_HW_PORT_NUM] = {
			REG_J5SYS_MIPI_HOST0_CTRL,
			REG_J5SYS_MIPI_HOST1_CTRL,
			REG_J5SYS_MIPI_HOST2_CTRL,
			REG_J5SYS_MIPI_HOST3_CTRL,
		};
		reg = reg_host_ctrl[port];
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, reg);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
		switch (region) {
		case MIPI_CFGCLKFREQRANGE:
			ret = DP_REG2V(val, J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_HSFREQRANGE:
			ret = DP_REG2V(val, J5SYS_MIPI_HOSTN_HS_FRANGE_MASK, J5SYS_MIPI_HOSTN_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t j5sys_mipi_get_freqrange(int32_t type, int32_t port, int32_t region)
{
	int32_t ret;

	if (type == MIPI_DPHY_TYPE_HOST) {
		ret = j5sys_mipi_get_freqrange_host(port, region);
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t j5sys_mipi_set_freqrange_host(int32_t port, int32_t region, int32_t value)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	mipi_flags_t flags;
	int32_t ret = 0;
	uint32_t reg, val = 0U;

	if (iomem == NULL) {
		return -1;
	}

	if (port < MIPI_HOST_HW_PORT_NUM) {
		uint32_t reg_host_ctrl[MIPI_HOST_HW_PORT_NUM] = {
			REG_J5SYS_MIPI_HOST0_CTRL,
			REG_J5SYS_MIPI_HOST1_CTRL,
			REG_J5SYS_MIPI_HOST2_CTRL,
			REG_J5SYS_MIPI_HOST3_CTRL,
		};
		reg = reg_host_ctrl[port];
		osal_spin_lock_irqsave(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_lock_irqsave macro */
		val = mipi_getreg(iomem, reg);
		switch (region) {
		case MIPI_CFGCLKFREQRANGE:
			val &= ~DP_VMASK(J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_OFFS);
			val |= DP_V2REG(value, J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_MASK, J5SYS_MIPI_HOSTN_CFGCLK_FRANGE_OFFS);
			break;
		case MIPI_HSFREQRANGE:
			val &= ~DP_VMASK(J5SYS_MIPI_HOSTN_HS_FRANGE_MASK, J5SYS_MIPI_HOSTN_HS_FRANGE_OFFS);
			val |= DP_V2REG(value, J5SYS_MIPI_HOSTN_HS_FRANGE_MASK, J5SYS_MIPI_HOSTN_HS_FRANGE_OFFS);
			break;
		default:
			ret = -1;
			break;
		}
		mipi_putreg(iomem, reg, val);
		osal_spin_unlock_irqrestore(&dphy->lock, &flags); /* PRQA S 2996 */ /* osal_spin_unlock_irqrestore macro */
	} else {
		ret = -1;
	}

	mipi_dbg(param, dev, "set mipihost%d freq region %d range %d, regv 0x%x, %d\n",
			port, region, value, val, ret);
	return ret;
}

static int32_t j5sys_mipi_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value)
{
	int32_t ret;

	if (type == MIPI_DPHY_TYPE_HOST) {
		ret = j5sys_mipi_set_freqrange_host(port, region,value);
	} else {
		ret = -1;
	}

	return ret;
}

static int32_t j5sys_mipi_get_lanemode(int32_t type, int32_t port)
{
	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM))
		return 0;
	return -1;
}

static int32_t j5sys_mipi_set_lanemode(int32_t type, int32_t port, int32_t lanemode)
{
	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_HW_PORT_NUM))
		return 0;
	return -1;
}

static const struct mipi_dump_reg j5sys_dump_regs[] = {
	{ "MIPI_HOST0_CTRL", REG_J5SYS_MIPI_HOST0_CTRL },
	{ "MIPI_HOST1_CTRL", REG_J5SYS_MIPI_HOST1_CTRL },
	{ "MIPI_HOST2_CTRL", REG_J5SYS_MIPI_HOST2_CTRL },
	{ "MIPI_HOST3_CTRL", REG_J5SYS_MIPI_HOST3_CTRL },
	{ "MIPI_HOST0_CTRL1", REG_J5SYS_MIPI_HOST0_CTRL1 },
	{ "MIPI_HOST1_CTRL1", REG_J5SYS_MIPI_HOST1_CTRL1 },
	{ "MIPI_HOST2_CTRL1", REG_J5SYS_MIPI_HOST2_CTRL1 },
	{ "MIPI_HOST3_CTRL1", REG_J5SYS_MIPI_HOST3_CTRL1 },
	{ "MIPI_RX_DEBUG", REG_J5SYS_MIPI_RX_DEBUG },
	{ NULL, 0 },
};

static struct mipi_dphy_ops_s j5sys_dphy_ops = {
	.name = "j5sys",
	.regs = j5sys_dump_regs,
	.get_ctl = j5sys_mipi_get_ctl,
	.set_ctl = j5sys_mipi_set_ctl,
	.get_freqrange = j5sys_mipi_get_freqrange,
	.set_freqrange = j5sys_mipi_set_freqrange,
	.get_lanemode = j5sys_mipi_get_lanemode,
	.set_lanemode = j5sys_mipi_set_lanemode,
};
#endif

#define DUMMY_REGION_SIZE	(4)
enum {
	DUMMY_TYPE_CTRL = 0,
	DUMMY_TYPE_FREQRANGE,
	DUMMY_TYPE_LANEMODE,
	DUMMY_TYPE_MAX,
};
struct dummy_region_s {
	int32_t region[DUMMY_REGION_SIZE];
};
static struct dummy_region_s region_host_dummy[MIPI_HOST_MAX_NUM][DUMMY_TYPE_MAX] = { 0 };

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_get_ctl(int32_t type, int32_t port, int32_t region)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t val;

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM) &&
		(region < DUMMY_REGION_SIZE)) {
		val = region_host_dummy[(uint32_t)port][DUMMY_TYPE_CTRL].region[region];
	} else {
		val = -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "get mipi%s%d ctl region %d value %d, dummy\n",
			g_mp_type[(uint32_t)type], port, region, val);
	return val;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_set_ctl(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t ret = 0;

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM) &&
		(region < DUMMY_REGION_SIZE)) {
		region_host_dummy[(uint32_t)port][DUMMY_TYPE_CTRL].region[region] = value;
	} else {
		ret = -1;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "set mipi%s%d ctl region %d value %d, dummy %d\n",
			g_mp_type[(uint32_t)type], port, region, value, ret);
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_get_freqrange(int32_t type, int32_t port, int32_t region)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t val;

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM) &&
		(region < DUMMY_REGION_SIZE)) {
		val = region_host_dummy[(uint32_t)port][DUMMY_TYPE_FREQRANGE].region[region];
	} else {
		val = -1;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "get mipi%s%d freq region %d value %d, dummy\n",
			g_mp_type[(uint32_t)type], port, region, val);
	return val;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t ret = 0;


	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM) &&
		(region < DUMMY_REGION_SIZE)) {
		region_host_dummy[(uint32_t)port][DUMMY_TYPE_FREQRANGE].region[region] = value;
	} else {
		ret = -1;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "set mipi%s%d freq region %d value %d, dummy %d\n",
			g_mp_type[(uint32_t)type], port, region, value, ret);
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_get_lanemode(int32_t type, int32_t port)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t val;

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM)) {
		val = region_host_dummy[(uint32_t)port][DUMMY_TYPE_LANEMODE].region[0];
	} else {
		val = -1;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "get mipi%s%d lanemode region %d value %d, dummy\n",
			g_mp_type[(uint32_t)type], port, DUMMY_TYPE_LANEMODE, val);
	return val;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t dummy_mipi_set_lanemode(int32_t type, int32_t port, int32_t lanemode)
{
	struct os_dev *dev = &g_pdev->osdev;
	struct mipi_phy_param_s *param = &g_pdev->dphy.param;
	int32_t ret = 0;

	if ((type == MIPI_DPHY_TYPE_HOST) && (port < MIPI_HOST_MAX_NUM)) {
		region_host_dummy[(uint32_t)port][DUMMY_TYPE_LANEMODE].region[0] = lanemode;
	} else {
		ret = -1;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dbg(param, dev, "set mipi%s%d lanemode region %d value %d, dummy %d\n",
			g_mp_type[(uint32_t)type], port, DUMMY_TYPE_LANEMODE, lanemode, ret);
	return ret;
}

static void mipi_dphy_ops_init(struct mipi_pdev_s *pdev)
{
#if defined CONFIG_HOBOT_XJ3
	pdev->ops = &x3vio_dphy_ops;
#elif defined CONFIG_HOBOT_J5 || defined CONFIG_HOBOT_FPGA_J5
	pdev->ops = &j5sys_dphy_ops;
#endif
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy get region value of ctrl reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 * @param[in] region: reg region select
 *
 * @return value of reg region
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_dphy_get_ctl(int32_t type, int32_t port, int32_t region)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->get_ctl == NULL)) {
		return dummy_mipi_get_ctl(type, port, region);
	} else {
		return ops->get_ctl(type, port, region);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy set region value of ctrl reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 * @param[in] region: reg region select
 * @param[in] value: reg region value to set
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_dphy_set_ctl(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->set_ctl == NULL)) {
		return dummy_mipi_set_ctl(type, port, region, value);
	} else {
		return ops->set_ctl(type, port, region, value);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy get region value of freqrange reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 * @param[in] region: reg region select
 *
 * @return value of reg region
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_dphy_get_freqrange(int32_t type, int32_t port, int32_t region)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->get_freqrange == NULL)) {
		return dummy_mipi_get_freqrange(type, port, region);
	} else {
		return ops->get_freqrange(type, port, region);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy set region value of freqrange reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 * @param[in] region: reg region select
 * @param[in] value: reg region value to set
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mipi_dphy_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->set_freqrange == NULL)) {
		return dummy_mipi_set_freqrange(type, port, region, value);
	} else {
		return ops->set_freqrange(type, port, region, value);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy get region value of lanemode reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 *
 * @return value of reg region
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mipi_dphy_get_lanemode(int32_t type, int32_t port)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->get_lanemode == NULL)) {
		return dummy_mipi_get_lanemode(type, port);
	} else {
		return ops->get_lanemode(type, port);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi dphy set region value of lanemode reg
 *
 * @param[in] type: controller type
 * @param[in] port: controller port index
 * @param[in] value: reg region value to set
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mipi_dphy_set_lanemode(int32_t type, int32_t port, int32_t lanemode)
{
	struct mipi_dphy_s *dphy = &g_pdev->dphy;
	void __iomem *iomem = dphy->iomem;
	struct mipi_dphy_ops_s *ops = g_pdev->ops;

	if ((iomem == NULL) || (ops == NULL) || (ops->set_lanemode == NULL)) {
		return dummy_mipi_set_lanemode(type, port, lanemode);
	} else {
		return ops->set_lanemode(type, port, lanemode);
	}
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi mclk output config
 *
 * @param[in] name: clock name string of mclk
 * @param[in] freq_set: clock frequency Hz to set
 * @param[in] freq_get: clock frequency Hz to readback
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8_7_04
int32_t mipi_dphy_outclk_config(const char *name, uint64_t freq_set, uint64_t *freq_get)
{
	uint64_t freq = 0;
	int32_t ret = -1;

	if ((name == NULL) || ((freq_set == 0UL) && (freq_get == NULL))) {
		return -1;
	}

#if MIPI_DPHY_CLK_24M_OUT_J5
	if (g_pdev->dphy.outclk.iomem != NULL) {
		struct mipi_dphy_outclk_s *outclk = &g_pdev->dphy.outclk;
		struct os_dev *dev = &g_pdev->osdev;
		struct mipi_phy_param_s *param = &g_pdev->dphy.param;
		uint32_t ctrl0, ctrl1;

		if (freq_set != 0UL) {
			/* set out clk freq */
			if (freq_set != MIPI_DPHY_CLK_24M_SEL_24M) {
				if ((MIPI_DPHY_CLK_24M_SEL_ARMPLL1 % freq_set) < (MIPI_DPHY_CLK_24M_SEL_PERIPLL2 % freq_set)) {
					ctrl0 = mipi_dphy_pinctrl0_sel(MIPI_DPHY_PINREG_CTRL0_SEL_ARMPLL1);
					ctrl1 = (uint32_t)((MIPI_DPHY_CLK_24M_SEL_ARMPLL1 / freq_set) - 1U); /* qacfix: conversion */
					if (ctrl1 > MIPI_DPHY_PINREG_CTRL1_PLL1_MASK)
						ctrl1 = MIPI_DPHY_PINREG_CTRL1_PLL1_MASK;
					ctrl1 = (uint32_t)((ctrl1 << MIPI_DPHY_PINREG_CTRL1_PLL1_OFFS) | MIPI_DPHY_PINREG_CTRL1_PLL2_DFT); /* qacfix: conversion */
				} else {
					ctrl0 = mipi_dphy_pinctrl0_sel(MIPI_DPHY_PINREG_CTRL0_SEL_PERIPLL2);
					ctrl1 = (uint32_t)((MIPI_DPHY_CLK_24M_SEL_PERIPLL2 / freq_set) - 1U); /* qacfix: conversion */
					if (ctrl1 > MIPI_DPHY_PINREG_CTRL1_PLL2_MASK)
						ctrl1 = MIPI_DPHY_PINREG_CTRL1_PLL2_MASK;
					ctrl1 = (uint32_t)((ctrl1 << MIPI_DPHY_PINREG_CTRL1_PLL2_OFFS) | MIPI_DPHY_PINREG_CTRL1_PLL1_DFT); /* qacfix: conversion */
				}
			} else {
				ctrl0 = mipi_dphy_pinctrl0_sel(MIPI_DPHY_PINREG_CTRL0_SEL_24M);
				ctrl1 = (uint32_t)(MIPI_DPHY_PINREG_CTRL1_PLL1_DFT | MIPI_DPHY_PINREG_CTRL1_PLL2_DFT); /* qacfix: conversion */
			}
			mipi_putreg(outclk->iomem, REG_MIPI_DPHY_PINREG_CTRL0, ctrl0);
			mipi_putreg(outclk->iomem, REG_MIPI_DPHY_PINREG_CTRL1, ctrl1);
		} else {
			/* get out clk freq */
			ctrl0 = mipi_getreg(outclk->iomem, REG_MIPI_DPHY_PINREG_CTRL0);
			ctrl1 = mipi_getreg(outclk->iomem, REG_MIPI_DPHY_PINREG_CTRL1);
		}


		/* update freq */
		switch  ((ctrl0 & MIPI_DPHY_PINREG_CTRL0_SEL_MASK) >> MIPI_DPHY_PINREG_CTRL0_SEL_OFFS) {
			case MIPI_DPHY_PINREG_CTRL0_SEL_24M:
				freq = MIPI_DPHY_CLK_24M_SEL_24M;
				break;
			case MIPI_DPHY_PINREG_CTRL0_SEL_ARMPLL1:
				freq = MIPI_DPHY_CLK_24M_SEL_ARMPLL1 /
					(uint32_t)(((ctrl1 >> MIPI_DPHY_PINREG_CTRL1_PLL1_OFFS) & MIPI_DPHY_PINREG_CTRL1_PLL1_MASK) + 1U); /* qacfix: conversion */
				break;
			case MIPI_DPHY_PINREG_CTRL0_SEL_PERIPLL2:
				freq = MIPI_DPHY_CLK_24M_SEL_PERIPLL2 /
					(uint32_t)(((ctrl1 >> MIPI_DPHY_PINREG_CTRL1_PLL2_OFFS) & MIPI_DPHY_PINREG_CTRL1_PLL2_MASK) + 1U); /* qacfix: conversion */
				break;
			default:
				freq = 0;
				break;
		}

		mipi_dbg(param, dev, "%s: ctrl0=0x%x ctrl1=0x%x freq=%lld\n", name, ctrl0, ctrl1, freq);
		outclk->freq = freq;
		ret = 0;
	}
#else
	if (freq_set == 0UL) {
		ret = 0;
	}
#endif

	if (((ret == 0) || (freq_set == 0U)) && (freq_get != NULL)) {
		*freq_get = freq;
	}

	return ret;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy ioctl operation
 *
 * @param[in] pdev: mipi phy device struct
 * @param[in] cmd: ioctl cmd
 * @param[in] arg: ioctl arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_mipi_phy_ioctl_do(struct mipi_pdev_s *pdev, uint32_t cmd, mipi_ioc_arg_t arg)
{
	int32_t ret = 0;
#ifdef CONFIG_HOBOT_MIPI_REG_OPERATE
	struct os_dev *osdev = &g_pdev->osdev;
	struct mipi_phy_s *phy;
	void __iomem  *iomem;
	reg_t reg;
    int32_t type, port;
	uint32_t offset, regv;
#endif

	/* Check type and command number */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((pdev == NULL) || (_IOC_TYPE(cmd) != (uint32_t)MIPIDPHYIOC_MAGIC)) {
		return -ENOTTY;
	}

#ifdef CONFIG_HOBOT_MIPI_REG_OPERATE
	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDPHYTIOC_READ:
		{
			if (arg == 0U) {
				mipi_err(dev, "reg read error, reg should not be NULL\n");
				return -EINVAL;
			}
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
			if (osap_copy_from_app((void *)&reg, (void __user *)arg, sizeof(reg)) != 0U) {
				mipi_err(dev, "reg read error, copy data from user failed\n\n");
				return -EFAULT;
			}
			offset = (uint32_t)(reg.offset);
			port = (int32_t)(reg.port);
			type = (int32_t)(reg.type);
			phy = mipi_dphy_get_phy_byport(type, port);
			if ((phy == NULL) || (phy->sub.iomem == NULL)) {
				mipi_err(dev, "reg read error, %s%d not registered\n\n",
						(type == MIPI_DPHY_TYPE_DEV) ? "dev" : "host", port);
				return -ENODEV;
			}
			iomem = phy->sub.iomem;
			reg.value = mipi_getreg(iomem, offset);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
			if (osal_copy_to_app((void __user *)arg, (void *)&reg, sizeof(reg)) != 0U) {
				mipi_err(dev, "reg read error, copy data to user failed\n\n");
				return -EFAULT;
			}
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDPHYTIOC_WRITE:
		{
			if (arg == 0U) {
				mipi_err(dev, "reg write error, reg should not be NULL\n");
				return -EINVAL;
			}
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
			if (osal_copy_from_app((void *)&reg, (void __user *)arg, sizeof(reg)) != 0U) {
				mipi_err(dev, "reg write error, copy data from user failed\n");
				return -EFAULT;
			}
			offset = (uint32_t)(reg.offset);
			port = (int32_t)(reg.port);
			type = (int32_t)(reg.type);
			phy = mipi_dphy_get_phy_byport(type, port);
			if ((phy == NULL) || (phy->sub.iomem == NULL)) {
				mipi_err(dev, "reg write error, %s%d not registered\n\n",
						(type == MIPI_DPHY_TYPE_DEV) ? "dev" : "host", port);
				return -ENODEV;
			}
			iomem = phy->sub.iomem;
			mipi_putreg(iomem, offset, reg.value);
			regv = mipi_getreg(iomem, offset);
			if (regv != reg.value) {
				mipi_err(dev, "reg write error, write 0x%x got 0x%x\n", reg.value, regv);
				return -EFAULT;
			}
		}
		break;
	default:
		ret = -ERANGE;
		break;
	}
#endif

	return ret;
}

/* get index of mipi phy devices' param/ */
static int32_t mipi_phy_param_idx(const char *name)
{
	int32_t i;
	/* run params */
	/* run params name of sysfs, see: struct mipi_phy_param_s */
	static const char *g_mp_param_names[MIPI_PHY_PARAMS_NUM] = MIPI_PHY_PARAM_STRINGS;

	for (i = 0; i < MIPI_PHY_PARAMS_NUM; i++) {
		if (strcmp(g_mp_param_names[i], name) == 0) {
			return i;
		}
	}

	return -1;
}

/* sprintf show for mipi phy devices' param/ */
static int32_t mipi_phy_param_show_do(struct mipi_pdev_s *pdev,
		const char *name, char *buf, int32_t count)
{
	uint32_t *param;
	char *s = buf;
	int32_t idx, l = 0;

	if ((pdev == NULL) || (s == NULL)) {
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	param = (uint32_t *)((void *)(&pdev->dphy.param));

	idx = mipi_phy_param_idx(name);
	if ((idx >= 0) && (idx < MIPI_PHY_PARAMS_NUM)) {
		l += sprintf(&s[l], "%u\n", param[idx]);
	}

	return l;
}

/* string store for mipi phy devices' param/ */
static int32_t mipi_phy_param_store_do(struct mipi_pdev_s *pdev,
		const char *name, char *buf, int32_t count)
{
	uint32_t *param;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
	int32_t ret, error = -EINVAL;
	int32_t idx;
	uint32_t val;

	if ((pdev == NULL) || (buf == NULL)) {
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	param = (uint32_t *)((void *)(&pdev->dphy.param));

	idx = mipi_phy_param_idx(name);
	if ((idx >= 0) && (idx < MIPI_PHY_PARAMS_NUM)) {
		ret = kstrtouint(buf, 0, &val);
		if (ret == 0) {
			param[idx] = val;
			error = 0;
		}
	}

	return ((error != 0) ? error : count);
}

/* sprintf show for mipi phy devices' status/info */
static int32_t mipi_phy_status_info_show_do(struct mipi_pdev_s *pdev,
		const char *name, char *buf, int32_t count)
{
	struct mipi_phy_s *phy;
	char *s = buf;
	int32_t i, l = 0;

	if ((pdev == NULL) || (s == NULL)) {
		return -EFAULT;
	}

	//coverity[cert_err33_c_violation:SUPPRESS]
	l = sprintf(&s[l], "%-15s: %d\n", "host", host_num);
	for (i = 0; i < MIPI_HOST_MAX_NUM; i++) {
		phy = &pdev->phy_host[i];
		if (phy->reged != 0U) {
			l += sprintf(&s[l], "%-15s: mipi_host%d\n", "____", i);
		}
	}

	if (pdev->ops != NULL)
		l += sprintf(&s[l], "%-15s: %s\n", "ops", pdev->ops->name);
	l += sprintf(&s[l], "%-15s: 0x%08x +0x%x\n", "reg",
		pdev->dphy.reg.base, pdev->dphy.reg.size);
	l += sprintf(&s[l], "%-15s: %pK\n", "iomem", pdev->dphy.iomem);
#if MIPI_DPHY_CLK_24M_OUT_J5
	if (pdev->dphy.outclk.iomem != NULL) {
		l += sprintf(&s[l], "%-15s: supported\n", "outclk");
		l += sprintf(&s[l], "%-15s: 0x%08x +0x%x\n", "reg",
			pdev->dphy.outclk.reg.base, pdev->dphy.outclk.reg.size);
		l += sprintf(&s[l], "%-15s: %pK\n", "iomem", pdev->dphy.outclk.iomem);
		l += sprintf(&s[l], "%-15s: %llu\n", "freq", pdev->dphy.outclk.freq);
	}
#endif
	return l;
}

/* sprintf show for mipi phy devices' status/host */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_phy_status_host_show_do(struct mipi_pdev_s *pdev,
		const char *name, char *buf, int32_t count)
{
	struct mipi_phy_s *phy;
	const struct pll_sel_table_s *pll_sel;
	char *s = buf;
	int32_t i, l = 0;

	if ((pdev == NULL) || (s == NULL)) {
		return -EFAULT;
	}

	for (i = 0; i < MIPI_HOST_MAX_NUM; i++) {
		phy = &pdev->phy_host[i];
		if (phy->reged == 0U) {
			continue;
		}
		l += sprintf(&s[l], "%-14s%d: --------\n", "host", i);
		l += sprintf(&s[l], "%-15s: %pK\n", "iomem", phy->sub.iomem);
		if (phy->init_cnt > 0U) {
			if (phy->real_port != phy->sub.port)
				l += sprintf(&s[l], "%-15s: %u\n", "real_port", phy->real_port);
			l += sprintf(&s[l], "%-15s: %u %s\n", "phy_mode", phy->phy_mode, (phy->phy_mode != (uint16_t)0) ? "cphy" : "dphy");
			l += sprintf(&s[l], "%-15s: %u\n", "lane", phy->lane);
			l += sprintf(&s[l], "%-15s: %u Mbps\n", "mipiclk", phy->mipiclk);
			l += sprintf(&s[l], "%-15s: %u\n", "settle", phy->settle);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
			pll_sel = (const struct pll_sel_table_s *)phy->pll_sel;
			if (pll_sel != NULL) {
				l += sprintf(&s[l], "%-15s: %u Mbps\n", "laneclk", pll_sel->freq);
				l += sprintf(&s[l], "%-15s: %u\n", "osc_freq", pll_sel->osc_freq);
				l += sprintf(&s[l], "%-15s: %u\n", "range", pll_sel->value);
			}
			l += sprintf(&s[l], "%-15s: %u\n", "init_cnt", phy->init_cnt);
			l += sprintf(&s[l], "%-15s: %u\n", "reset_cnt", phy->reset_cnt);
		}
	}
	return l;
}

static int32_t mipi_phy_status_regs_show_do(struct mipi_pdev_s *pdev,
		const char *name, char *buf, int32_t count)
{
	const struct mipi_dump_reg *regs;
	void __iomem *iomem;
	char *s = buf;
	int32_t l = 0;

	if ((pdev == NULL) || (pdev->ops == NULL) || (s == NULL)) {
		return -EFAULT;
	}
	regs = pdev->ops->regs;

	if ((regs == NULL) || (regs->name == NULL)) {
		l += snprintf(&s[l], (size_t)count - (size_t)l, "no op dump regs\n" );
		return l;
	}
	iomem = pdev->dphy.iomem;

	if (iomem == NULL) {
		l += snprintf(&s[l], (size_t)count - (size_t)l, "not ioremap\n" );
		return l;
	}

	//coverity[cert_err33_c_violation:SUPPRESS]
	l = snprintf(&s[l], (size_t)count - (size_t)l, "%s regs:\n", pdev->ops->name);
	l += mipi_dumpregs(iomem, regs, s, (uint32_t)count - (uint32_t)l);

	return l;
}

typedef int32_t (* mipi_phy_sys_do_func)(struct mipi_pdev_s *, const char *, char *, int32_t);
struct mipi_phy_sys_s {
	int32_t type;
	mipi_phy_sys_do_func sys_do[MIPI_SYS_INVALID];
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct mipi_phy_sys_s mipi_phy_sys[MIPI_PHY_SYS_NUM] = {
	{ MIPI_PHY_SYS_PARAM, { mipi_phy_param_show_do, mipi_phy_param_store_do } },
	{ MIPI_PHY_SYS_STATUS_INFO, { mipi_phy_status_info_show_do, NULL } },
	{ MIPI_PHY_SYS_STATUS_HOST, { mipi_phy_status_host_show_do, NULL } },
	{ MIPI_PHY_SYS_STATUS_REGS, { mipi_phy_status_regs_show_do, NULL } },
	{ 0 }
};

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy sys operation
 *
 * @param[in] type: mipi phy sys type
 * @param[in] sub: sys sub type as show or store
 * @param[in] pdev: mipi phy device struct
 * @param[in] name: sys node name string
 * @param[in] buf: buf to show or store
 * @param[in] count: buf size
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_mipi_phy_sys_do(int32_t type, int32_t sub, struct mipi_pdev_s *pdev,
			       const char *name, char *buf, int32_t count)
{
	if ((type >= MIPI_PHY_SYS_NUM) || (sub >= MIPI_SYS_INVALID) ||
	    (mipi_phy_sys[(uint32_t)type].sys_do[(uint32_t)sub] == NULL)) {
		return -EINVAL;
	}
	return mipi_phy_sys[(uint32_t)type].sys_do[(uint32_t)sub](pdev, name, buf, count);
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device remove operation
 *
 * @param[in] pdev: mipi phy device struct
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hobot_mipi_phy_remove_do(struct mipi_pdev_s *pdev)
{
	struct mipi_dphy_s *dphy;

	if ((pdev == NULL) || (g_pdev != pdev)) {
		return;
	}
	dphy = &pdev->dphy;

	g_pdev = NULL;
	return;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy probe operation
 *
 * @param[in] pdev: mipi phy device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_mipi_phy_probe_do(struct mipi_pdev_s *pdev)
{
	struct mipi_dphy_s *dphy;

	if (pdev == NULL) {
		return -EINVAL;
	}
	if (g_pdev != NULL) {
		return -EBUSY;
	}
	dphy = &pdev->dphy;
	/* pdev probe */
	osal_spin_init(&dphy->lock); /* PRQA S 3334 */ /* osal_spin_init macro */
	mipi_rx_cdphy_lock_init();

	/* dphy probe */
	mipi_dphy_ops_init(pdev);

	if ((dphy->iomem == NULL) || (pdev->ops == NULL) || (pdev->ops->name == NULL)) {
		mipi_info(&pdev->osdev, "probe with dummy done\n");
	} else {
		mipi_info(&pdev->osdev, "probe with %s done\n", pdev->ops->name);
	}
	g_pdev = pdev;

#ifdef CONFIG_HOBOT_DIAG_FUSA
	(void)mipi_phy_wrap_write_reg(mipi_phy_wrap_get_phy_base(), MIPI_PHY_WRAP_R_PASSWORD, PHY_WARP_PASSWD_KEY);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)mipi_phy_wrap_write_field(mipi_phy_wrap_get_phy_base(),
		(uint32_t)MIPI_PHY_WRAP_R_FUSA_CTRL_F_PARITY_DECODER_ENABLE, ENABLE);
#endif
	return 0;
}

/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy device struct get
 *
 * @return mipi phy device struct point
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct mipi_pdev_s *hobot_mipi_phy_pdev(void)
{
	return g_pdev;
}

#ifdef CONFIG_HOBOT_DIAG_FUSA
/**
 * @NO{S10E03C02I}
 * @ASIL{B}
 * @brief mipi phy stl setup operation
 *
 * @param[in] setup: mipi phy stl setup fuction
 * @param[in] call: mipi phy stl functions to be called
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8_7_04
int32_t hobot_mipi_phy_stl_setup_do(MIPI_CSI_STL_SETUP setup, const struct mipi_csi_stl_call *call)
{
	struct mipi_csi_stl_setup_s s = { 0 };
	struct mipi_pdev_s *pdev = hobot_mipi_phy_pdev();
	struct mipi_dphy_s *dphy;
	int32_t ret;

	if (pdev == NULL) {
		return -EEXIST;
	}

	dphy = &pdev->dphy;
	if ((setup == NULL) || (call == NULL)) {
		/* remove */
		mipi_csi_stl_remove(&dphy->erm.stl);
		dphy->erm.stl.call = NULL;
		return 0;
	}

	/* setup */
	if (dphy->erm.stl.call != NULL) {
		return -EBUSY;
	}
	s.iomem = dphy->erm.iomem;
	s.osdev = &pdev->osdev;
	s.dbg_level = &dphy->param.stl_dbg;
	s.fun_mask = &dphy->param.stl_mask;
	s.fun_pile = &dphy->param.stl_pile;
	ret = setup(&dphy->erm.stl, &s);
	if (ret < 0) {
		return ret;
	}
	dphy->erm.stl.call = call;

	return 0;
}
#endif

