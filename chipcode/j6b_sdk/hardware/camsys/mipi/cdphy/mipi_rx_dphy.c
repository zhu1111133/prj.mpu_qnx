/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */
#include "mipi_rx_dphy.h"
#include "mipi_rx_cdphy.h"
#include "mipi_phy_wrap.h"
#include "../../cam_subsys/hobot_camsys_ops.h"

#define DPHY_RAISE                                      (1)
#define DPHY_RESETN                                     (0)

#define mipi_rx_dphy_write_reg(id, regbase, reg, value) set_cb(id, regbase, mipi_rx_dphy_regs[reg].offset, value)
#define mipi_rx_dphy_read_reg(id, regbase, reg)         get_cb(id, regbase, mipi_rx_dphy_regs[reg].offset)
/*test code: data*/
#define RX_DDL_TUNING_DONE                              (0x8)
#define RX_DESKEW_DONE                                  (0x1)
#define RX_COUNTER_OVR_EN                               (BIT(0))           // counter_for_des_en_bypass_rw
#define RX_COUNTER_OVR(s)                               (((s) & 0xf) << 4) // counter_for_des_en_config_if_rw__3__0__
#define RX_BIAS_PROG                                    (BIT(6))           // rx_rxlp_bias_prog_rw
#define RX_PULL_LONG                                    (BIT(7))           // rxclk_rxhs_pull_long_channel_if_rw

#define CFGCLK_DEFAULT                                  (0x19u)                // for sigib cfgclk=25M
#define RX_HSFREQRANGE_OVR_EN                           (BIT(5))              // hsfreqrange_ovr_en_rw
#define RX_HSFREQRANGE_OVR(s)                           ((s) & 0x7f)          // hsfreqrange_ovr_rw__6__0__
#define RX_OSCFREQ_OVR_HIGH(f)                          (((f) & 0xF00u) >> 8u)  // ddl_osc_freq_target_ovr_rw__11__8__
#define RX_OSCFREQ_OVR_LOW(f)                           ((f) & 0xFFu)          // ddl_osc_freq_target_ovr_rw__7__0__
#define RX_OSCFREQ_OVR_EN                               (BIT(0))              // ddl_osc_freq_target_ovr_en_rw
#define RX_HS_SETTLE_OVR(s)                             (0x80u | ((s) & 0x7Fu)) // hsrxthssettle_datalanes_ovr_rw__6__0__
#define RX_HS_SETTLE_OVR_EN                             (BIT(7))              // hsrxthssettle_ovr_en_datalanes_rw
#define RX_DESKEW_POLARITY_EN                           (BIT(5))              // deskew_polarity_rw
#define RX_CMPMODE_OVR_EN                               (BIT(7))              // rx_rxhs_compatibility_mode_ovr_en_rw
#define RX_CMPMODE_OVR                                  (BIT(0))              // rx_rxhs_compatibility_mode_ovr_rw

#define RX_CB_VREF_DFT                                  (0x3U)
#define RX_CB_VREF_LP_MASK                              (0x3U)
#define RX_CB_VREF_V4_MASK                              (0x7U)
#define RX_DPHY4RXTESTER_VALUE                          (0xF3U)


//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
extern uint32_t rxdphy_vrefcd_lprx;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
extern uint32_t rxdphy_v400_prog;

enum ips_mipi_freqrange_region_e {
	MIPI_RX_CFGCLKFREQRANGE,
	MIPI_RX_HSFREQRANGE,
};

struct pll_range_table_t {
	uint16_t low;
	uint16_t high;
	uint32_t value;
};

struct pll_sel_table_t {
	uint16_t low;
	uint16_t def;
	uint16_t high;
	uint32_t value;
	uint32_t osc_freq;   // VT drift compensation disabled
	uint32_t osc_freq_2; // VT drift compensation enabled
};

/* Refer to Table 5-6 Frequency Ranges and Defaults */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS] ## violation reason SYSSW_V_8.9_01
static const struct pll_sel_table_t pll_sel_table[] = {
	{80u, 80u, 97u, 0x00u, 425u, 425u},       {80u, 90u, 107u, 0x10u, 425u, 425u},      {83u, 100u, 118u, 0x20u, 425u, 425u},
	{92u, 110u, 128u, 0x30u, 425u, 425u},     {102u, 120u, 139u, 0x01u, 425u, 425u},    {111u, 130u, 149u, 0x11u, 425u, 425u},
	{121u, 140u, 160u, 0x21u, 425u, 425u},    {130u, 150u, 170u, 0x31u, 425u, 425u},    {140u, 160u, 181u, 0x02u, 425u, 425u},
	{149u, 170u, 191u, 0x12u, 425u, 425u},    {159u, 180u, 202u, 0x22u, 425u, 425u},    {168u, 190u, 212u, 0x32u, 425u, 425u},
	{182u, 205u, 228u, 0x03u, 425u, 425u},    {197u, 220u, 244u, 0x13u, 425u, 425u},    {211u, 235u, 259u, 0x23u, 425u, 425u},
	{225u, 250u, 275u, 0x33u, 425u, 425u},    {249u, 275u, 301u, 0x04u, 425u, 425u},    {273u, 300u, 328u, 0x14u, 425u, 425u},
	{296u, 325u, 354u, 0x25u, 425u, 425u},    {320u, 350u, 380u, 0x35u, 425u, 425u},    {368u, 400u, 433u, 0x05u, 425u, 425u},
	{415u, 450u, 485u, 0x16u, 425u, 425u},    {463u, 500u, 538u, 0x26u, 425u, 425u},    {510u, 550u, 590u, 0x37u, 425u, 425u},
	{558u, 600u, 643u, 0x07u, 425u, 425u},    {605u, 650u, 695u, 0x18u, 425u, 425u},    {653u, 700u, 748u, 0x28u, 425u, 425u},
	{700u, 750u, 800u, 0x39u, 425u, 425u},    {748u, 800u, 853u, 0x09u, 425u, 425u},    {795u, 850u, 905u, 0x19u, 425u, 425u},
	{843u, 900u, 958u, 0x29u, 425u, 425u},    {890u, 950u, 1010u, 0x3Au, 425u, 425u},   {938u, 1000u, 1063u, 0x0Au, 425u, 425u},
	{985u, 1050u, 1115u, 0x1Au, 425u, 425u},  {1033u, 1100u, 1168u, 0x2Au, 425u, 425u}, {1080u, 1150u, 1220u, 0x3Bu, 425, 425u},
	{1128u, 1200u, 1273u, 0x0Bu, 425u, 425u}, {1175u, 1250u, 1325u, 0x1Bu, 425u, 425u}, {1223u, 1300u, 1378u, 0x2Bu, 425u, 425u},
	{1270u, 1350u, 1430u, 0x3Cu, 425u, 425u}, {1318u, 1400u, 1483u, 0x0Cu, 425u, 425u}, {1365u, 1450u, 1535u, 0x1Cu, 425u, 425u},
	{1413u, 1500u, 1588u, 0x2Cu, 425u, 425u}, {1460u, 1550u, 1640u, 0x3Du, 229u, 264u}, {1508u, 1600u, 1693u, 0x0Du, 237u, 272u},
	{1555u, 1650u, 1745u, 0x1Du, 244u, 281u}, {1603u, 1700u, 1798u, 0x2Eu, 252u, 289u}, {1650u, 1750u, 1850u, 0x3Eu, 259u, 298u},
	{1698u, 1800u, 1903u, 0x0Eu, 266u, 306u}, {1745u, 1850u, 1955u, 0x1Eu, 274u, 315u}, {1793u, 1900u, 2008u, 0x2Fu, 281u, 323u},
	{1840u, 1950u, 2060u, 0x3Fu, 289u, 332u}, {1888u, 2000u, 2113u, 0x0Fu, 296u, 340u}, {1935u, 2050u, 2165u, 0x40u, 303u, 349u},
	{1983u, 2100u, 2218u, 0x41u, 311u, 357u}, {2030u, 2150u, 2270u, 0x42u, 318u, 366u}, {2078u, 2200u, 2323u, 0x43u, 325u, 374u},
	{2125u, 2250u, 2375u, 0x44u, 333u, 383u}, {2173u, 2300u, 2428u, 0x45u, 340u, 391u}, {2220u, 2350u, 2480u, 0x46u, 348u, 400u},
	{2268u, 2400u, 2500u, 0x47u, 355u, 408u}, {2315u, 2450u, 2500u, 0x48u, 362u, 417u}, {2363u, 2500u, 2500u, 0x49u, 370u, 425u},
};

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
uint32_t mipi_rx_dphy_clk_range(uint8_t id, uint32_t mipiclk, uint32_t *oscfreq_target, uint32_t *hsfreq_range)
{
	uint8_t index = 0;
	uint32_t delta = 0xffffffffu;
	for (index = 0; index < sizeof(pll_sel_table) / sizeof(struct pll_sel_table_t); index++) {
		if (mipiclk >= pll_sel_table[index].low && mipiclk <= pll_sel_table[index].high) {
			if (pll_sel_table[index].def >= mipiclk && (pll_sel_table[index].def - mipiclk) < delta) {
				delta = pll_sel_table[index].def - mipiclk;
				*hsfreq_range = pll_sel_table[index].value;
				*oscfreq_target = pll_sel_table[index].osc_freq;
			} else {
				if (pll_sel_table[index].def < mipiclk &&
				   (mipiclk - pll_sel_table[index].def) < delta) {
					delta = mipiclk - pll_sel_table[index].def;
					*hsfreq_range = pll_sel_table[index].value;
					*oscfreq_target = pll_sel_table[index].osc_freq;
				}
			}
			mipi_rx_cdphy_inf(id,
				"dphy pll div mipiclk: %d, selected clk: %d - %d, range value: %d, default: %d, osc_freq %d",
				mipiclk, pll_sel_table[index].low, pll_sel_table[index].high,
				pll_sel_table[index].value, pll_sel_table[index].def,
				pll_sel_table[index].osc_freq);
		} else {
			if (delta != 0xffffffffu)
				break;
		}
		if (delta == 0u)
			break;
	}

	if (delta == 0xffffffffu) {
		mipi_rx_cdphy_inf(id, "rxdphy mipi clock %d not supported", mipiclk);
	} else {
		mipi_rx_cdphy_inf(id, "rxdphy finally pll div mipiclk: %d, selected clk: %d - %d ", mipiclk,
			   *oscfreq_target, *hsfreq_range);
	}
	return 0;
}

/* Refer to J5 RX DPHY v7.02a Table 5-7 counter_for_des_en configuration */
static inline uint8_t cal_counter_for_des_en(uint8_t cfg_clk)
{
	uint8_t cfgclkfreqrange = (cfg_clk - 17u) * 4u;
	if (cfgclkfreqrange <= 12u) {
		return 0u;
	} else if (cfgclkfreqrange <= 38u) {
		return 1u;
	} else if (cfgclkfreqrange <= 40u) {
		return 2u;
	} else {
		return 1u;
	}
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
void mipi_rx_dphy_force_rx_mode(uint8_t id, bool enable)
{
	void __iomem *phy_wrap_virt_base = NULL;
	static uint32_t forcerxmode[] = {
		(uint32_t)MIPI_PHY_WRAP_R_RX0_FORCERXMODE,
		(uint32_t)MIPI_PHY_WRAP_R_RX1_FORCERXMODE
	};

	phy_wrap_virt_base = mipi_phy_wrap_get_phy_base();
	if (phy_wrap_virt_base == NULL) {
		mipi_rx_cdphy_err(id, "%s phy_wrap_virt_base is NULL!", __func__);
		return;
	}
	if (enable)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_phy_wrap_write_reg(phy_wrap_virt_base, forcerxmode[id], RX_FORCE_MODE_EN);
	else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_phy_wrap_write_reg(phy_wrap_virt_base, forcerxmode[id], RX_FORCE_MODE_DIS);
	return;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t mipi_rx_dphy_initialize(uint8_t port, void *regbase, uint16_t mipiclk, uint16_t lane, uint16_t settle,
				set_test_code set_cb)
{
	uint32_t osc_freq = 0;
	uint32_t hsfreq = 0;
	void __iomem *phy_wrap_virt_base = NULL;
	uint8_t id;

	if (port >= (uint8_t)MAX_MIPI_RX)
		return -EINVAL;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	id = mipi_phy_wrap_id_get((uint32_t)port);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	const uint32_t cfgclkfreqrange_fields[] = {(uint32_t)MIPI_PHY_WRAP_R_RX0_FREQRANGE_F_REG_MIPI_RX0_CFGCLKFREQRANGE,
					     (uint32_t)MIPI_PHY_WRAP_R_RX1_FREQRANGE_F_REG_MIPI_RX1_CFGCLKFREQRANGE};
	const uint32_t hsfreqrange_fields[] = {(uint32_t)MIPI_PHY_WRAP_R_RX0_FREQRANGE_F_REG_MIPI_RX0_HSFREQRANGE,
					       (uint32_t)MIPI_PHY_WRAP_R_RX1_FREQRANGE_F_REG_MIPI_RX1_HSFREQRANGE};
#endif
	phy_wrap_virt_base = mipi_phy_wrap_get_phy_base();
	if (phy_wrap_virt_base == NULL) {
		mipi_rx_cdphy_err(id, "%s phy_wrap_virt_base is NULL!", __func__);
		return -EINVAL;
	}

	camsys_mutex_lock();

	/*Configure IP operating frequency: hsfreqrange[6:0] & DDL target oscillation frequency: osc_freq_target[11:0]*/
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mipi_rx_dphy_clk_range(id, mipiclk / lane, &osc_freq, &hsfreq);
	/*Configure cfgfreqrange & hsfreqrange*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_phy_wrap_write_field(phy_wrap_virt_base, cfgclkfreqrange_fields[id], (CFGCLK_DEFAULT - 17u) * 4u);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_phy_wrap_write_field(phy_wrap_virt_base, hsfreqrange_fields[id], hsfreq);
#endif
	// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_0, RX_HSFREQRANGE_OVR_EN);
	// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_1, RX_HSFREQRANGE_OVR(hsfreq));
	mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_2,
			       RX_OSCFREQ_OVR_LOW(osc_freq));
	mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_3,
			       RX_OSCFREQ_OVR_HIGH(osc_freq));
	mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_4,
			       RX_OSCFREQ_OVR_EN);
	/*Enable Built-in De-skew Calibration pattern in backwards compatibility*/
	if (mipiclk <= lane * 1500u) {
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_7,
				       RX_DESKEW_POLARITY_EN | 0x1cu);
	}
	if (settle)
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_17,
				       RX_HS_SETTLE_OVR(settle) | RX_HS_SETTLE_OVR_EN);
	/*Use test interface and set compatibility_mode*/
	if (mipiclk == lane * 1500u) {
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_0,
				       RX_CMPMODE_OVR_EN);
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_1,
				       RX_CMPMODE_OVR);
	}

	/* deskew_numedges to fix jira:J6B-1545 */
	mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_9, RX_DPHY4RXTESTER_VALUE);

	camsys_mutex_unlock();

	return 0;
}
