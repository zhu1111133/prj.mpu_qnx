/*************************************************************
  ****                    COPYRIGHT NOTICE
  ****            Copyright      2020 Horizon Robotics, Inc.
  ****                    All rights reserved.
  *************************************************************/
#ifndef HOBOT_LPWM_STL_H_
#define HOBOT_LPWM_STL_H_
#include <osal.h>
#if defined __linux__
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kfifo.h>
#elif defined __QNX__
#include "regmap.h"
#endif
#include "vio_hw_common_api.h"

#define CORE_BEGIN_BIT 1u
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define APB_BEGIN_BIT 4u
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define APB_BEGIN_BIT 5u
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define APB_BEGIN_BIT 5u
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define LPWM_INUM		3u		/**< Instance number of lpwm */
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define LPWM_INUM		4u		/**< Instance number of lpwm */
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define LPWM_INUM		1u		/**< Instance number of lpwm */
#endif

#define LPWM_RET_OK		0
#define LPWM_STL_SNPRINTF_MAX	256u	/**< Max size to snprintf */

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define LPWM_ERR_DCLS_CORE_0	168u
#define LPWM_ERR_DCLS_CORE_1	169u
#define LPWM_ERR_DCLS_CORE_2	170u
#define LPWM_ERR_DCLS_CORE_3	0u
#define LPWM_ERR_DCLS_APB_0		171u
#define LPWM_ERR_DCLS_APB_1		172u
#define LPWM_ERR_DCLS_APB_2		173u
#define LPWM_ERR_DCLS_APB_3		1u
#define LPWM_ERR_DCLS_CORE_MAX LPWM_ERR_DCLS_CORE_2
#define LPWM_ERR_DCLS_APB_MAX  LPWM_ERR_DCLS_APB_2
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define LPWM_ERR_DCLS_CORE_0	159u
#define LPWM_ERR_DCLS_CORE_1	160u
#define LPWM_ERR_DCLS_CORE_2	161u
#define LPWM_ERR_DCLS_CORE_3	162u
#define LPWM_ERR_DCLS_APB_0		163u
#define LPWM_ERR_DCLS_APB_1		164u
#define LPWM_ERR_DCLS_APB_2		165u
#define LPWM_ERR_DCLS_APB_3		166u
#define LPWM_ERR_DCLS_CORE_MAX LPWM_ERR_DCLS_CORE_3
#define LPWM_ERR_DCLS_APB_MAX  LPWM_ERR_DCLS_APB_3
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define LPWM_ERR_DCLS_CORE_0	144u
#define LPWM_ERR_DCLS_CORE_1	0u
#define LPWM_ERR_DCLS_CORE_2	0u
#define LPWM_ERR_DCLS_CORE_3	0u
#define LPWM_ERR_DCLS_APB_0		145u
#define LPWM_ERR_DCLS_APB_1		1u
#define LPWM_ERR_DCLS_APB_2		1u
#define LPWM_ERR_DCLS_APB_3		1u
#define LPWM_ERR_DCLS_CORE_MAX LPWM_ERR_DCLS_CORE_0
#define LPWM_ERR_DCLS_APB_MAX  LPWM_ERR_DCLS_APB_0
#endif


#define lpwm_stl_fmtn(fmt)	"[HOBOT_LPWM_STL|%s+%d: " fmt
#define lpwm_stl_fmtw(fmt)	"[HOBOT_LPWM_STL|%s+%d]: fchm_id:%d, fchm_err_code: %d, fchm_fault_sequence: %d, " fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define lpwm_stl_pr_warp(p_func_, fusa, fmt, ...) do { \
		if ((fusa) == NULL) { \
			p_func_(lpwm_stl_fmtn(fmt), __func__, __LINE__,  ##__VA_ARGS__); \
		} else { \
			p_func_(lpwm_stl_fmtw(fmt), \
				__func__, __LINE__, (((struct fchm_info *)(fusa))->fchm_id), \
				(((struct fchm_info *)(fusa))->fchm_err_code), \
				(((struct fchm_info *)(fusa))->fchm_fault_sequence), \
				  ##__VA_ARGS__); \
		} \
	} while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS],	## violation reason SYSSW_V_20.10_01
#define lpwm_stl_debug(fusa, fmt, ...)	lpwm_stl_pr_warp(osal_pr_debug, fusa, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define lpwm_stl_info(fusa, fmt, ...)	lpwm_stl_pr_warp(osal_pr_info, fusa, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define lpwm_stl_warn(fusa, fmt, ...)	lpwm_stl_pr_warp(osal_pr_warn, fusa, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define lpwm_stl_err(fusa, fmt, ...)	lpwm_stl_pr_warp(osal_pr_err, fusa, fmt, ##__VA_ARGS__)

#define lpwm_for_each_module_id(id)	\
	for ((id) = ModuleId_Lpwm0; (id) < (ModuleId_Lpwm0 + LPWM_INUM); (id)++)

/**
 * @struct lpwm_fusa
 * Define the descriptor of lpwm fusa data
 * @NO{S10E05C02}
 */
struct lpwm_fusa {
	void __iomem		*subsys_base;	/**< base addr of cam subsys */
	uint16_t 		module_id;	/**< module id of lpwm in diag */
	int32_t			dev_idx;	/**< instance id */
	uint32_t 		core_err_cnt;	/**< err cnt of lpwm core */
	uint32_t 		apb_err_cnt;	/**< err cnt of lpwm apb */
	struct regmap *map;
	osal_sem_t selcheck_sem;
};

enum lpwm_stl_status {
	STL_PROBE_START,
	STL_PROBE_END,
	STL_REMOVE_START,
	STL_REMOVE_END,
};

enum lpwm_stl_reg_e {
	TOP_SOFT_RST,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	IO_CFG,
#else
	LPWM_CLK_EN,
#endif
	PASSWORD,
	FUSA_CTRL,
	MISSIONINT_MASK,
	MISSIONINT_STATUS_SET,
	MISSIONINT_STATUS,
};

enum lpwm_stl_reg_field_e {
	// TOP_SOFT_RST
	LPWM0_SOFT_RST,
	LPWM0_APB_SOFT_RST,
	LPWM1_SOFT_RST,
	LPWM1_APB_SOFT_RST,
	LPWM2_SOFT_RST,
	LPWM2_APB_SOFT_RST,
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	LPWM3_SOFT_RST,
	LPWM3_APB_SOFT_RST,
#endif

	// LPWM_CLK_EN
	LPWM_CLK_APB_EN,

	// PASSWORD
	PASSWD,

	// FUSA_CTRL
	LPWM_DCLS_FAULT_INJECT,

	// MISSIONINT_MASK
	LPWM_DCLS_CORE_MASK,
	LPWM_DCLS_APB_MASK,

	// MISSIONINT_STATUS_SET
	LPWM_DCLS_CORE_SET,
	LPWM_DCLS_APB_SET,

	// MISSIONINT_STATUS
	LPWM_DCLS_CORE_STATUS,
	LPWM_DCLS_APB_STATUS,
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	/* LPWM STL regs */
	static struct vio_reg_def cam_sub_sys_regs[]={
		{"TOP_SOFT_RST", 			0x01C, FUSA_RW, 0x0},
		{"IO_CFG", 					0x044, FUSA_RW, 0x1C},
		{"PASSWORD", 				0x300, FUSA_RW, 0x95F2D303},
		{"FUSA_CTRL", 				0x304, FUSA_RW, 0x0},
		{"MISSIONINT_MASK", 		0x310, FUSA_RW, 0x7F},
		{"MISSIONINT_STATUS_SET", 	0x314, FUSA_WO,0x0},
		{"MISSIONINT_STATUS", 		0x318, FUSA_W1C, 0x0},
	};
#else
/* LPWM STL regs */
static struct vio_reg_def cam_sub_sys_regs[]={
	{"TOP_SOFT_RST", 			0x024, FUSA_RW, 0x0},
	{"LPWM_CLK_EN", 			0x028, FUSA_RW, 0xF},
	{"PASSWORD", 				0x300, FUSA_RW, 0x95F2D303},
	{"FUSA_CTRL",				0x304, FUSA_RW, 0x0},
	{"MISSIONINT_MASK", 		0x328, FUSA_RW, 0x1FF},
	{"MISSIONINT_STATUS_SET",	0x32C, FUSA_WO, 0x0},
	{"MISSIONINT_STATUS", 		0x330, FUSA_W1C, 0x0},
};
#endif
#ifdef __QNX__
extern int32_t lpwm_stl_probe(struct platform_device *pdev);
extern int32_t lpwm_fusa_reg_init();
extern int32_t lpwm_fusa_periodic_check_cb(void *data, struct diag_cb_info *cb_info);
extern int32_t lpwm_stl_report_status(enum lpwm_stl_status status);
extern int32_t lpwm_fusa_func_unregister(void);
extern struct lpwm_fusa g_fusa[LPWM_INUM];
extern uint32_t core_id;
extern uint32_t apb_id;
extern void *lpwm_kfifo_buffer;
#endif

#endif  // HOBOT_LPWM_STL_H_
