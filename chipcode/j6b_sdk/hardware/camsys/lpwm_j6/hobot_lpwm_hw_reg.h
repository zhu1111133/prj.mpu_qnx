/*************************************************************
  ****                    COPYRIGHT NOTICE
  ****            Copyright      2020 Horizon Robotics, Inc.
  ****                    All rights reserved.
  *************************************************************/

#ifndef HOBOT_LPWM_HW_REG_J6_H_
#define HOBOT_LPWM_HW_REG_J6_H_

#define LPWM_CORE_REG_OFFSET	12		/**< Offset of each lpwm core attr reg */

/* LPWM reg bit */
#define LPWM_INT_EN_SHIFT	4
#define LPWM_MODE_SEL_SHIFT	5
#define LPWM_TRIG_SOURCE_SHIFT	8
#define LPWM_TRIG_SOURCE_MASK	(BIT(8) | BIT(9) | BIT(10) | BIT(11))
// #define LPWM_OFFSET_MASK	0x000FFFFF

#define LPWM_DUTY_TIME_MASK	0xFFF00000
#define LPWM_DUTY_TIME_SHIFT	20
#define LPWM_ADJUST_STEP_MASK	0xFFFF0000
#define LPWM_ADJUST_STEP_SHIFT	16

/* LPWM trigger source */
#define TRIGGER_AON_RTC		0
#define TRIGGER_SOFTWARE_RTC0	1
#define TRIGGER_SOFTWARE_RTC1	2
#define TRIGGER_SOFTWARE_RTC2	3
#define TRIGGER_SOFTWARE_RTC3	4
#define TRIGGER_PAD0		5
#define TRIGGER_PAD1		6
#define TRIGGER_PAD2		7
#define TRIGGER_PAD3		8
#define PCIE_ETH		9
#define MCU_ETH			10
#define LPWM_TRIG_SOURCE_MAX	11u

/* lpwm config range */
#define LPWM_OFFSET_MAX		0xFFFFFu
#define LPWM_PERIOD_MIN		2u
#define LPWM_PERIOD_MAX		0xFFFFFu
#define LPWM_HIGH_MAX		0xFFFu
#define LPWM_THRESHOLD_MAX	0xFFFFu
#define LPWM_STEP_MAX		0xFu

#define LPWM_REG_NUM		16u
#define LPWM_REG_FILED_NUM	34u
#define LPWM_REG_CFG_OFF	3u
#define LPWM_FILED_CFG_OFF	3u

enum lpwm_reg_e {
	LPWM_GLB_CFG,
	LPWM_SW_TRIG,
	LPWM_RST,
	LPWM_0_CFG0,
	LPWM_0_CFG1,
	LPWM_0_CFG2,
	LPWM_1_CFG0,
	LPWM_1_CFG1,
	LPWM_1_CFG2,
	LPWM_2_CFG0,
	LPWM_2_CFG1,
	LPWM_2_CFG2,
	LPWM_3_CFG0,
	LPWM_3_CFG1,
	LPWM_3_CFG2,
	LPWM_PPS_FAIL_CNT,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	LPWM_INT_STATUS,
	LPWM_INT_MASK,
#endif
};

enum lpwm_reg_field_e {
	// LPWM_GLB_CFG
	LPWMF_0_EN,
	LPWMF_1_EN,
	LPWMF_2_EN,
	LPWMF_3_EN,
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	LPWMF_INT_EN,
#endif
	LPWMF_MODE_SEL,
	LPWMF_TRIGGER_SRC_SEL,
	LPWMF_DIV_RATIO,
	// LPWM_SW_TRIG
	LPWMF_SW_TEIG,
	// LPWM_RST
	LPWMF_RST,

	// LPWM_0_CFG0
	LPWMF_0_OFFSET,
	// LPWM_0_CFG1
	LPWMF_0_CFG1,

	// LPWM_0_CFG2
	LPWMF_0_CFG2,

	// LPWM_1_CFG0
	LPWMF_1_OFFSET,
	// LPWM_1_CFG1
	LPWMF_1_CFG1,
	// LPWM_1_CFG2
	LPWMF_1_CFG2,

	// LPWM_2_CFG0
	LPWMF_2_OFFSET,
	// LPWM_2_CFG1
	LPWMF_2_CFG1,
	// LPWM_2_CFG2
	LPWMF_2_CFG2,

	// LPWM_3_CFG0
	LPWMF_3_OFFSET,
	// LPWM_3_CFG1
	LPWMF_3_CFG1,
	// LPWM_3_CFG2
	LPWMF_3_CFG2,

	// LPWM_PPS_FAIL_CNT
	LPWMF_0_PPS_FAIL_CNT,
	LPWMF_1_PPS_FAIL_CNT,
	LPWMF_2_PPS_FAIL_CNT,
	LPWMF_3_PPS_FAIL_CNT,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	// LPWM_INT_STATUS
	LPWMF_INT_STATUS,
	// LPWM_INT_MASK
	LPWMF_INT_MASK,
#endif
};

/* Used by MCU, should be consistent with Acore  */
struct lpwm_attr_single {
	uint32_t trigger_source;
	uint32_t trigger_mode;
	uint32_t period;
	uint32_t offset;
	uint32_t duty_time;
	uint32_t threshold;
	uint32_t adjust_step;
};

// lpwm hw interface
extern void lpwm_channel_enable_single(void __iomem *base_reg, uint32_t c_id, uint32_t enable);
extern void lpwm_interrupt_config(void __iomem *base_reg, uint32_t enable);
extern void lpwm_interrupt_read(void __iomem *base_reg, uint32_t *enable);
extern void lpwm_trigger_mode_config(void __iomem *base_reg, uint32_t mode);
extern void lpwm_trigger_source_config(void __iomem *base_reg, uint32_t source);
extern void lpwm_offset_config_single(void __iomem *base_reg, uint32_t c_id, uint32_t ofs);
extern void lpwm_cfg1_config_single(void __iomem *base_reg, uint32_t c_id, uint32_t period,
				    uint32_t duty_time);
extern void lpwm_cfg2_config_single(void __iomem *base_reg, uint32_t c_id,
			     uint32_t threshold, uint32_t adjust_step);
extern void lpwm_sw_trigger(void __iomem *base_reg);
extern void lpwm_ins_reset(void __iomem *base_reg);
extern void lpwm_div_ratio_config(void __iomem *base_reg, uint32_t ratio);
extern void lpwm_single_channel_config_enable(void __iomem *base_reg, uint32_t c_id,
				       struct lpwm_attr_single *config);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
extern void lpwm_interrupt_state_clear(void __iomem *base_reg);
#endif


/* lpwm fusa control register */
#define LPWM_SUBSYS_PASSWD_OFFSET	0x300	/**< Offset of passwd to base */
#define LPWM_FAULT_INJECT_OFFSET	0x304	/**< Offset of fault injection to base */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP //J6P REG
#define LPWM_FAULT_INJECT_SHIFT 	15	/**< Shift of fault injection */
#define LPWM_FAULT_INJECT_WIDTH 	2	/**< width of fault injection */
#define LPWM_ERR_MASK_OFFSET 		0X328	/**< Offset of err mask to base */
#define LPWM_CORE_ERR_MASK_SHIFT 	1	/**< Shift of core err mask */
#define LPWM_APB_ERR_MASK_SHIFT 	5	/**< Shift of apb err mask */
#define LPWM_ERR_SET_OFFSET 		0x32C	/**< Offset of err set to base */
#define LPWM_CORE_ERR_SET_SHIFT 	1	/**< Shift of core err set */
#define LPWM_APB_ERR_SET_SHIFT 		5	/**< Shift of apb err set */
#define LPWM_ERR_STATUS_OFFSET 		0x330	/**< Offset of err status to base */
#define LPWM_CORE_ERR_STATUS_SHIFT 	1	/**< Shift of core err status */
#define LPWM_APB_ERR_STATUS_SHIFT 	5	/**< Shift of apb err status */
#else //J6E REG
#define LPWM_FAULT_INJECT_SHIFT 	13	/**< Shift of fault injection */
#define LPWM_FAULT_INJECT_WIDTH 	2	/**< width of fault injection */
#define LPWM_ERR_MASK_OFFSET 		0X310	/**< Offset of err mask to base */
#define LPWM_CORE_ERR_MASK_SHIFT 	1	/**< Shift of core err mask */
#define LPWM_APB_ERR_MASK_SHIFT 	4	/**< Shift of apb err mask */
#define LPWM_ERR_SET_OFFSET 		0x314	/**< Offset of err set to base */
#define LPWM_CORE_ERR_SET_SHIFT 	1	/**< Shift of core err set */
#define LPWM_APB_ERR_SET_SHIFT 		4	/**< Shift of apb err set */
#define LPWM_ERR_STATUS_OFFSET 		0x318	/**< Offset of err status to base */
#define LPWM_CORE_ERR_STATUS_SHIFT 	1	/**< Shift of core err status */
#define LPWM_APB_ERR_STATUS_SHIFT 	4	/**< Shift of apb err status */
#endif
#define UNLOCK_PASSWORD			0x95F2D303u
#define LOCK_PASSWORD			0x0u
#define LPWM_FAULT_INJECT_INTERVAL	20
#define LPWM_FAULT_INJECT_VAL1		0x10u
#define LPWM_FAULT_INJECT_VAL2		0x01u

#endif // HOBOT_LPWM_HW_REG_J6_H_