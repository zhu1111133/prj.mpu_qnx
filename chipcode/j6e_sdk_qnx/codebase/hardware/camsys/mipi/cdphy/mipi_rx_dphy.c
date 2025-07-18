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

#define CFGCLK_DEFAULT                                  (0x19)                // for sigib cfgclk=25M
#define RX_HSFREQRANGE_OVR_EN                           (BIT(5))              // hsfreqrange_ovr_en_rw
#define RX_HSFREQRANGE_OVR(s)                           ((s) & 0x7f)          // hsfreqrange_ovr_rw__6__0__
#define RX_OSCFREQ_OVR_HIGH(f)                          (((f) & 0xF00) >> 8)  // ddl_osc_freq_target_ovr_rw__11__8__
#define RX_OSCFREQ_OVR_LOW(f)                           ((f) & 0xFF)          // ddl_osc_freq_target_ovr_rw__7__0__
#define RX_OSCFREQ_OVR_EN                               (BIT(0))              // ddl_osc_freq_target_ovr_en_rw
#define RX_HS_SETTLE_OVR(s)                             (0x80 | ((s) & 0x7F)) // hsrxthssettle_datalanes_ovr_rw__6__0__
#define RX_HS_SETTLE_OVR_EN                             (BIT(7))              // hsrxthssettle_ovr_en_datalanes_rw
#define RX_DESKEW_POLARITY_EN                           (BIT(5))              // deskew_polarity_rw
#define RX_CMPMODE_OVR_EN                               (BIT(7))              // rx_rxhs_compatibility_mode_ovr_en_rw
#define RX_CMPMODE_OVR                                  (BIT(0))              // rx_rxhs_compatibility_mode_ovr_rw

#define RX_CB_VREF_DFT                                  (0x3U)
#define RX_CB_VREF_LP_MASK                              (0x3U)
#define RX_CB_VREF_LP_OFFS                              (5)
#define RX_CB_VREF_V4_MASK                              (0x7U)
#define RX_CB_VREF_V4_OFFS                              (2)

uint32_t rx_dphy_oldcfg = 0;

extern uint32_t rxdphy_vrefcd_lprx;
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
static const struct pll_sel_table_t g_pll_sel_table[] = {
	{80, 80, 97, 0x00, 425, 425},       {80, 90, 107, 0x10, 425, 425},      {83, 100, 118, 0x20, 425, 425},
	{92, 110, 128, 0x30, 425, 425},     {102, 120, 139, 0x01, 425, 425},    {111, 130, 149, 0x11, 425, 425},
	{121, 140, 160, 0x21, 425, 425},    {130, 150, 170, 0x31, 425, 425},    {140, 160, 181, 0x02, 425, 425},
	{149, 170, 191, 0x12, 425, 425},    {159, 180, 202, 0x22, 425, 425},    {168, 190, 212, 0x32, 425, 425},
	{182, 205, 228, 0x03, 425, 425},    {197, 220, 244, 0x13, 425, 425},    {211, 235, 259, 0x23, 425, 425},
	{225, 250, 275, 0x33, 425, 425},    {249, 275, 301, 0x04, 425, 425},    {273, 300, 328, 0x14, 425, 425},
	{296, 325, 354, 0x25, 425, 425},    {320, 350, 380, 0x35, 425, 425},    {368, 400, 433, 0x05, 425, 425},
	{415, 450, 485, 0x16, 425, 425},    {463, 500, 538, 0x26, 425, 425},    {510, 550, 590, 0x37, 425, 425},
	{558, 600, 643, 0x07, 425, 425},    {605, 650, 695, 0x18, 425, 425},    {653, 700, 748, 0x28, 425, 425},
	{700, 750, 800, 0x39, 425, 425},    {748, 800, 853, 0x09, 425, 425},    {795, 850, 905, 0x19, 425, 425},
	{843, 900, 958, 0x29, 425, 425},    {890, 950, 1010, 0x3A, 425, 425},   {938, 1000, 1063, 0x0A, 425, 425},
	{985, 1050, 1115, 0x1A, 425, 425},  {1033, 1100, 1168, 0x2A, 425, 425}, {1080, 1150, 1220, 0x3B, 425, 425},
	{1128, 1200, 1273, 0x0B, 425, 425}, {1175, 1250, 1325, 0x1B, 425, 425}, {1223, 1300, 1378, 0x2B, 425, 425},
	{1270, 1350, 1430, 0x3C, 425, 425}, {1318, 1400, 1483, 0x0C, 425, 425}, {1365, 1450, 1535, 0x1C, 425, 425},
	{1413, 1500, 1588, 0x2C, 425, 425}, {1460, 1550, 1640, 0x3D, 229, 264}, {1508, 1600, 1693, 0x0D, 237, 272},
	{1555, 1650, 1745, 0x1D, 244, 281}, {1603, 1700, 1798, 0x2E, 252, 289}, {1650, 1750, 1850, 0x3E, 259, 298},
	{1698, 1800, 1903, 0x0E, 266, 306}, {1745, 1850, 1955, 0x1E, 274, 315}, {1793, 1900, 2008, 0x2F, 281, 323},
	{1840, 1950, 2060, 0x3F, 289, 332}, {1888, 2000, 2113, 0x0F, 296, 340}, {1935, 2050, 2165, 0x40, 303, 349},
	{1983, 2100, 2218, 0x41, 311, 357}, {2030, 2150, 2270, 0x42, 318, 366}, {2078, 2200, 2323, 0x43, 325, 374},
	{2125, 2250, 2375, 0x44, 333, 383}, {2173, 2300, 2428, 0x45, 340, 391}, {2220, 2350, 2480, 0x46, 348, 400},
	{2268, 2400, 2500, 0x47, 355, 408}, {2315, 2450, 2500, 0x48, 362, 417}, {2363, 2500, 2500, 0x49, 370, 425},
};

uint32_t mipi_rx_dphy_clk_range(uint8_t id, uint32_t mipiclk, uint32_t *oscfreq_target, uint32_t *hsfreq_range)
{
	uint8_t index = 0;
	int     delta = 0xffffffff;
	for (index = 0; index < sizeof(g_pll_sel_table) / sizeof(struct pll_sel_table_t); index++) {
		if (mipiclk >= g_pll_sel_table[index].low && mipiclk <= g_pll_sel_table[index].high) {
			if (g_pll_sel_table[index].def >= mipiclk && (g_pll_sel_table[index].def - mipiclk) < delta) {
				delta = g_pll_sel_table[index].def - mipiclk;
				*hsfreq_range = g_pll_sel_table[index].value;
				*oscfreq_target = g_pll_sel_table[index].osc_freq;
			} else if (g_pll_sel_table[index].def < mipiclk &&
				   (mipiclk - g_pll_sel_table[index].def) < delta) {
				delta = mipiclk - g_pll_sel_table[index].def;
				*hsfreq_range = g_pll_sel_table[index].value;
				*oscfreq_target = g_pll_sel_table[index].osc_freq;
			}
			mipi_rx_cdphy_inf(id,
				"dphy pll div mipiclk: %d, selected clk: %d - %d, range value: %d, default: %d, osc_freq %d",
				mipiclk, g_pll_sel_table[index].low, g_pll_sel_table[index].high,
				g_pll_sel_table[index].value, g_pll_sel_table[index].def,
				g_pll_sel_table[index].osc_freq);
		} else if (delta != 0xffffffff) {
			break;
		}
		if (delta == 0)
			break;
	}
	if (delta == 0xffffffff) {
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
	uint8_t cfgclkfreqrange = (cfg_clk - 17) * 4;
	if (cfgclkfreqrange <= 12) {
		return 0;
	} else if (cfgclkfreqrange <= 38) {
		return 1;
	} else if (cfgclkfreqrange <= 40) {
		return 2;
	} else {
		return 1;
	}
}

void mipi_rx_dphy_force_rx_mode(uint8_t id, bool enable)
{
	void __iomem *phy_wrap_virt_base = NULL;
	static uint32_t forcerxmode[] = {
		MIPI_PHY_WRAP_R_RX0_FORCERXMODE,
		MIPI_PHY_WRAP_R_RX1_FORCERXMODE
	};

	phy_wrap_virt_base = mipi_phy_wrap_get_phy_base();
	if (phy_wrap_virt_base == NULL) {
		mipi_rx_cdphy_err(id, "%s phy_wrap_virt_base is NULL!", __func__);
		return;
	}
	if (enable)
		mipi_phy_wrap_write_reg(phy_wrap_virt_base, forcerxmode[id], RX_FORCE_MODE_EN);
	else
		mipi_phy_wrap_write_reg(phy_wrap_virt_base, forcerxmode[id], RX_FORCE_MODE_DIS);
	return;
}

uint32_t mipi_rx_dphy_initialize(uint8_t port, void *regbase, uint16_t mipiclk, uint16_t lane, uint16_t settle,
				set_test_code set_cb)
{
	uint32_t osc_freq = 0;
	uint32_t hsfreq = 0;
	uint32_t counter = 0;
	void __iomem *phy_wrap_virt_base = NULL;
	uint8_t id;

	if (port >= (uint8_t)MAX_MIPI_RX)
		return -EINVAL;

	id = mipi_phy_wrap_id_get((uint32_t)port);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	const uint32_t cfgclkfreqrange_fields[] = {MIPI_PHY_WRAP_R_RX0_FREQRANGE_F_REG_MIPI_RX0_CFGCLKFREQRANGE,
					     MIPI_PHY_WRAP_R_RX1_FREQRANGE_F_REG_MIPI_RX1_CFGCLKFREQRANGE};
	const uint32_t hsfreqrange_fields[] = {MIPI_PHY_WRAP_R_RX0_FREQRANGE_F_REG_MIPI_RX0_HSFREQRANGE,
					       MIPI_PHY_WRAP_R_RX1_FREQRANGE_F_REG_MIPI_RX1_HSFREQRANGE};
#endif
	phy_wrap_virt_base = mipi_phy_wrap_get_phy_base();
	if (phy_wrap_virt_base == NULL) {
		mipi_rx_cdphy_err(id, "%s phy_wrap_virt_base is NULL!", __func__);
		return -EINVAL;
	}
	/* Refer to J5 RX DPHY v7.02a start-up sequence */
	if (rx_dphy_oldcfg == 1) {
		/*Configure IP operating frequency: hsfreqrange[6:0] & DDL target oscillation frequency: osc_freq_target[11:0]*/
		mipi_rx_dphy_clk_range(id, mipiclk / lane, &osc_freq, &hsfreq);
		/*Configure cfgfreqrange & hsfreqrange*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		mipi_phy_wrap_write_field(phy_wrap_virt_base, cfgclkfreqrange_fields[id], (CFGCLK_DEFAULT - 17) * 4);
		mipi_phy_wrap_write_field(phy_wrap_virt_base, hsfreqrange_fields[id], hsfreq);
#endif
		// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_0, RX_HSFREQRANGE_OVR_EN);
		// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_1, RX_HSFREQRANGE_OVR(hsfreq));

		counter = cal_counter_for_des_en(CFGCLK_DEFAULT);
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_5,
				       RX_COUNTER_OVR_EN);
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_4,
				       RX_COUNTER_OVR(counter) | RX_OSCFREQ_OVR_EN);
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_CB_2, RX_BIAS_PROG | 0x0B);
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_CLKLANE_LANE_6, RX_PULL_LONG);

		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_2,
				       RX_OSCFREQ_OVR_LOW(osc_freq));
		mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_3,
				       RX_OSCFREQ_OVR_HIGH(osc_freq));
		if (mipiclk <= lane * 1500) {
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_7,
					       RX_DESKEW_POLARITY_EN | 0x1c);
		}
		if (settle)
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_17,
					       RX_HS_SETTLE_OVR(settle) | RX_HS_SETTLE_OVR_EN);

		// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_CB_0,
		// RX_CB_VREF_CB(rxdphy_vrefcd_lprx, rxdphy_v400_prog));	// RX no need
		/* Refer to J6 RX DPHY v7.04a start-up sequence */
	} else {
		/*Configure IP operating frequency: hsfreqrange[6:0] & DDL target oscillation frequency: osc_freq_target[11:0]*/
		mipi_rx_dphy_clk_range(id, mipiclk / lane, &osc_freq, &hsfreq);
		/*Configure cfgfreqrange & hsfreqrange*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		mipi_phy_wrap_write_field(phy_wrap_virt_base, cfgclkfreqrange_fields[id], (CFGCLK_DEFAULT - 17) * 4);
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
		if (mipiclk <= lane * 1500) {
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_SYS_7,
					       RX_DESKEW_POLARITY_EN | 0x1c);
		}
		if (settle)
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_17,
					       RX_HS_SETTLE_OVR(settle) | RX_HS_SETTLE_OVR_EN);
		/*Use test interface and set compatibility_mode*/
		if (mipiclk == lane * 1500) {
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_0,
					       RX_CMPMODE_OVR_EN);
			mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_RX_STARTUP_OVR_1,
					       RX_CMPMODE_OVR);
		}
		// mipi_rx_dphy_write_reg(id, regbase, MIPI_RX_R_DPHY4RXTESTER_DIG_RDWR_RX_CB_0,
		// RX_CB_VREF_CB(rxdphy_vrefcd_lprx, rxdphy_v400_prog));	// RX no need
	}

	return 0;
}
