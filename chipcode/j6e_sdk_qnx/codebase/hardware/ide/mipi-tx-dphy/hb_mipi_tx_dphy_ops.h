/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_MIPI_TX_DPHY_OPS_H
#define HB_MIPI_TX_DPHY_OPS_H
#include "hb_mipi_tx_dphy_reg.h"

#define MIPI_TX_DPHY_MAX_NUM 2
#define MIPI_CTRL_MAX_NUM 2
#define TYPE_IS_OK(t, m) (((0) <= (t)) && ((t) < ((int32_t)(m))))
#define PORT_IS_OK(p, n) (((0) <= (p)) && ((p) < ((int32_t)(n))))
/* IP VERSION */
#define MIPI_IP_VERSION_1P2  (0x31323000)
#define MIPI_IP_VERSION_1P3  (0x31333000)
#define MIPI_IP_VERSION_1P4  (0x31343000)

#ifdef __linux__
#ifndef DEBUG_ONLY
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_tx_inf(id, format, ...) { \
	if(tx_debug >= 1 || dsi_tx_debug >=2) \
		printk(KERN_INFO "[mipi_tx%d][I] " format "\n", id, ##__VA_ARGS__); \
}
#else
#define mipi_tx_inf(id, format, ...) { \
	printk(KERN_INFO "[mipi_tx%d][D] " format "\n" , id, ##__VA_ARGS__); \
}
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_tx_wrn(id, format, ...) { \
	printk(KERN_WARNING "[mipi_tx%d][W] " format "\n", id, ##__VA_ARGS__); \
}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_tx_err(id, format, ...) { \
	printk(KERN_ERR "[mipi_tx%d][E] " format "\n", id, ##__VA_ARGS__); \
}
#endif
/* reg macro */
static inline uint32_t DP_VMASK(uint32_t mask, int32_t offs) {
	return ((mask) << (uint32_t)(offs));
}
static inline int32_t DP_REG2V(uint32_t regv, uint32_t mask, int32_t offs) {
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return (int32_t)(((regv) >> (uint32_t)(offs)) & (mask)); /* PRQA S 4394 */
}
static inline uint32_t DP_V2REG(int32_t val, uint32_t mask, int32_t offs) {
	return (((uint32_t)(val) & (mask)) << (uint32_t)(offs));
}
static inline uint32_t mipi_getreg(const volatile void __iomem *iomem, uint32_t offs) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return (readl((const volatile void __iomem *)(&(((const volatile uint8_t __iomem *)iomem)[offs])))); /* PRQA S ALL */ /* linux macro */
}
static inline void mipi_putreg(const volatile void __iomem *iomem, uint32_t offs, uint32_t val) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	writel(val, (volatile void __iomem *)(&(((const volatile uint8_t __iomem *)iomem)[offs]))); /* PRQA S ALL */ /* linux macro */
}
/* version judge */
static inline int32_t MIPI_VERSION_GE(const volatile void __iomem *iomem, uint32_t v) {
	return (mipi_getreg(iomem, 0U) >= v) ? 1 : 0;
}
enum {
	MIPI_CSI_TX_TYPE = 0,
	MIPI_DSI_TYPE,
};

enum {
	MIPI_TX_CFGCLKFREQRANGE,
	MIPI_TX_HSFREQRANGE,
};

typedef void (*set_test_code)(uint32_t port, void *base, uint16_t testcode,
			      uint8_t testdata);
typedef uint8_t (*get_test_code)(uint32_t port, void *base, uint16_t testcode);


struct hobot_mipi_tx_dphy_cfg {
	uint16_t mipiclk;
	uint16_t lanemode;
	uint16_t settle;
};

struct hobot_mipi_tx_dphy_state {
	void __iomem		     *ctrl_base;
	struct device		     *ctrl_dev;
	set_test_code		      set_cb;
	get_test_code		      get_cb;
	const void		     *pll_sel;
	int32_t			      ctrl_type;
	int32_t			      ctrl_port;
	uint16_t		      reged;
	uint16_t		      enabled;
	uint16_t		      mipiclk;
	uint16_t		      lanemode;
	uint16_t		      settle;
	uint32_t		      init_cnt;
	uint32_t		      reset_cnt;
};

struct hobot_mipi_tx_dphy_hw_ops {
	int32_t (*init)(void *ctrl_data, struct hobot_mipi_tx_dphy_cfg *cfg, void __iomem *phy_base);
	int32_t (*reset)(void *ctrl_data);
	int32_t (*set_freqrange)(void *ctrl_data, void __iomem *phy_base, int32_t region, int32_t value);
	int32_t (*get_freqrange)(void *ctrl_data, void __iomem *phy_base,int32_t region);
	int32_t (*set_lanemode)(int32_t type, int32_t port, int32_t value);
	int32_t (*get_lanemode)(int32_t type, int32_t port);
	int32_t (*wait_srcal)(void *ctrl_data);
};

struct mipi_tx_dphy_transitions_t {
	uint32_t phy_clklp2hs_time; /* lane byte clock cycles*/
	uint32_t phy_clkhs2lp_time; /* lane byte clock cycles*/
	uint32_t phy_lp2hs_time;    /* lane byte clock cycles*/
	uint32_t phy_hs2lp_time;    /* lane byte clock cycles*/
};

extern struct hobot_mipi_tx_dphy_hw_ops mipi_tx_dphy_hw_ops;
extern int32_t mipi_tx_dphy_get_transition_times(uint8_t id, void *regbase, uint32_t lane_rate,
		struct mipi_tx_dphy_transitions_t *times);
void mipi_tx_phy_wrap_write_field(void *reg_base, enum mipi_phy_wrap_field_name field, uint32_t field_value);
uint32_t mipi_tx_phy_wrap_read_field(void *reg_base, enum mipi_phy_wrap_field_name field);
void mipi_tx_phy_wrap_write_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg, uint32_t value);
uint32_t mipi_tx_phy_wrap_read_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg);
uint8_t mipi_tx_dphy_testdata_read(void *regbase, uint16_t testcode);
void mipi_tx_dphy_testdata(void *regbase, uint16_t testcode, uint8_t testdata);

#endif //HB_MIPI_TX_DPHY_OPS_H
