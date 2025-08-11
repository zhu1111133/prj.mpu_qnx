/**
 * @file hobot_mipi_csi_stl.h
 *
 * @NO{S10E03C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef __HOBOT_MIPI_CSI_STL_H__
#define __HOBOT_MIPI_CSI_STL_H__ /* PRQA S 0603 */ /* header file macro */

#if defined (__linux__)
#include <linux/bitmap.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/hobot_diag.h>
#elif defined (__QNX__)
#include "hobot_diag.h"
#endif

#include "hobot_mipi_osal.h"

/* events table index, see mipi_host_stl_events[] */
enum {
	ESTL_MipiHostAccessErr = 0,
	ESTL_MipiHostRBackErr,
	ESTL_MipiHostIRBackErr,
	ESTL_MipiHostIntStimulateErr,
	ESTL_MipiHostCaliCheckErr,
	ESTL_MipiHostDphyCheckErr,
	ESTL_MipiHostIntInvalidErr,
	ESTL_MipiHostIntFailedErr,
	ESTL_MipiHostIntFatalErr,
	ESTL_MipiHostFaultInjectErr,
	ESTL_MipiHostSanityCheckErr,
#ifdef __QNX__
	ESTL_MipiHostMaskCheckErr,
#endif
	ESTL_MipiHostEventCnt,
};

#define CONFIG_MIPI_CSI_STL_DEBUG
// #define CONFIG_MIPI_CSI_STL_PILE_ENABLE
// #define CONFIG_MIPI_CSI_STL_DERR_PRIO_UP

/**
 * @def MIPI_CSI_INT_REG_ERRSTR
 * enable the description strings of intterrupt registers.
 */
#define MIPI_CSI_INT_REG_ERRSTR     (1)

/* #define MIPI_CSI_SND_MIN_MS         (1) */
/* #define MIPI_CSI_SND_MAX_MS         (500) */
/* #define MIPI_CSI_INFO_WAIT_MS       (1000) */

#define MIPI_CSI_DIAG_PAYLOAD_0     (0)
#define MIPI_CSI_DIAG_PAYLOAD_1     (1)
#define MIPI_CSI_DIAG_PAYLOAD_2     (2)
#define MIPI_CSI_DIAG_PAYLOAD_3     (3)
#define MIPI_CSI_DIAG_PAYLOAD_NUM   (4)

/**
 * @def MIPI_CSI_NS_INVALID
 * the invalid ns value for mipi csi stl driver.
 */
#define MIPI_CSI_NS_INVALID        ((uint64_t)(-1))
/**
 * @def MIPI_CSI_NS_PER_USEC
 * the ns count per us.
 */
#define MIPI_CSI_NS_PER_USEC        (1000UL)
/**
 * @def MIPI_CSI_ICNT_INVALID
 * the invalid value for icnt as intterrupt count index.
 */
#define MIPI_CSI_ICNT_INVALID       (-1)
/**
 * @def MIPI_CSI_ICNT_MAX
 * the max value for icnt as intterrupt count index.
 */
#define MIPI_CSI_ICNT_MAX           (32)
/**
 * @def MIPI_CSI_FUN_MAX
 * the max value for stl function to mask.
 */
#define MIPI_CSI_FUN_MAX            (32)

/**
 * @def MIPI_CSI_INJECT_BUFF_LEN
 * the length of inject command string buffer.
 */
#define MIPI_CSI_INJECT_BUFF_LEN    (32)
/**
 * @def MIPI_CSI_INJECT_NOMATCH
 * the result of inject command if no match.
 */
#define MIPI_CSI_INJECT_NOMATCH     (-1)
/**
 * @def MIPI_CSI_INJECT_AUTO
 * the result of inject command as auto test.
 */
#define MIPI_CSI_INJECT_AUTO        (-2)

/**
 * @def MIPI_CSI_PRIO_UP_JUDGE_NUM
 * the count number to judge the priority level should upgrade.
 */
#define MIPI_CSI_PRIO_UP_JUDGE_NUM  (3u)

/**
 * @def MIPI_CSI_STL_PRIO_INC_FLAG
 * the flag char to show: priority level upgrage.
 */
#define MIPI_CSI_STL_PRIO_INC_FLAG	('+')
/**
 * @def MIPI_CSI_STL_EVENTEN_FLAG
 * the flag char to show: event enable.
 */
#define MIPI_CSI_STL_EVENTEN_FLAG	('+')
/**
 * @def MIPI_CSI_STL_EVENTDIS_FLAG
 * the flag char to show: event disable.
 */
#define MIPI_CSI_STL_EVENTDIS_FLAG	('-')
/**
 * @def MIPI_CSI_STL_EVENTERR_FLAG
 * the flag char to show: event error happended.
 */
#define MIPI_CSI_STL_EVENTERR_FLAG	('X')
/**
 * @def MIPI_CSI_STL_EVENTOK_FLAG
 * the flag char to show: event always ok.
 */
#define MIPI_CSI_STL_EVENTOK_FLAG	('O')
/**
 * @def MIPI_CSI_STL_SHOW_NONE
 * the flag char to show: nothing.
 */
#define MIPI_CSI_STL_SHOW_NONE		(' ')

/**
 * @def MIPI_CSI_STL_INJFLAG_INVALID
 * the flag char of inject cmd: set invalid time.
 */
#define MIPI_CSI_STL_INJFLAG_INVALID ('%')
/**
 * @def MIPI_CSI_STL_INJFLAG_IGNORE
 * the flag char of inject cmd: set ignore time.
 */
#define MIPI_CSI_STL_INJFLAG_IGNORE	('+')
/**
 * @def MIPI_CSI_STL_INJFLAG_FAULT
 * the flag char of inject cmd: fault inject once(first).
 */
#define MIPI_CSI_STL_INJFLAG_FAULT	('-')
/**
 * @def MIPI_CSI_STL_INJFLAG_FAULTS
 * the flag char of inject cmd: fault inject all this type.
 */
#define MIPI_CSI_STL_INJFLAG_FAULTS	('=')
/**
 * @def MIPI_CSI_STL_INJFLAG_MASK
 * the flag char of inject cmd: fault inject with mask.
 */
#define MIPI_CSI_STL_INJFLAG_MASK	('@')
/**
 * @def MIPI_CSI_STL_INJFLAG_BREAKR
 * the flag char of inject cmd: end of string.
 */
#define MIPI_CSI_STL_INJFLAG_BREAKR	('\r')
/**
 * @def MIPI_CSI_STL_INJFLAG_BREAKN
 * the flag char of inject cmd: end of line.
 */
#define MIPI_CSI_STL_INJFLAG_BREAKN	('\n')

/**
 * @def MIPI_CSI_PILE_VER_ERROR
 * the register value to pipe error for test.
 */
#define MIPI_CSI_PILE_VER_ERROR     (0xDEADE00Eu)
/**
 * @def MIPI_CSI_PILE_PHYCHK
 * the value to pipe phychk error for test.
 */
#define MIPI_CSI_PILE_PHYCHK        (2U)

/**
 * @def MIPI_CSI_IGNORE_DISABLE
 * the value to disable ignore function.
 */
#define MIPI_CSI_IGNORE_DISABLE     (0x0u)
/**
 * @def MIPI_CSI_IGNORE_ALWAYS
 * the value to set ignore always.
 */
#define MIPI_CSI_IGNORE_ALWAYS      (0xFFFFFFFFu)

/**
 * @def MIPI_CSI_INVALID_DISABLE
 * the value to disable invalid function.
 */
#define MIPI_CSI_INVALID_DISABLE    (0x0u)
/**
 * @def MIPI_CSI_INVALID_ALWAYS
 * the value to set invalid always.
 */
#define MIPI_CSI_INVALID_ALWAYS     (0xFFFFFFFFu)

#define MIPI_NO_ERROR_PRINT         (100)

/**
 * @def MIPI_CSI_VMASK_ALLBIT
 * the mask of all bits of register value.
 */
#define MIPI_CSI_VMASK_ALLBITS      (0xFFFFFFFFu)

/**
 * @def MIPI_CSI_RCMP_REGV_MASK
 * the mask of register value to compare.
 */
#define MIPI_CSI_RCMP_REGV_MASK		((uint32_t)0xFFFFFFFFFul)
/**
 * @def FCHM_ERR_CODE_STL_NONE
 * the default error code value for none error.
 */
#define FCHM_ERR_CODE_STL_NONE      (0xFFFFu)


#define MIPI_HOST_OPS_DISABLE_MASK	(0U)
#define MIPI_HOST_OPS_IPIMIS_MASK	(1U)
#define MIPI_HOST_OPS_IPIMIS_SET	(2U)
#define MIPI_HOST_OPS_IPIMIS_STATUS	(3U)
#ifdef __QNX__
#define MIPI_HOST_OPS_DISABLE_MASK_GET	(4U)
#define MIPI_HOST_OPS_IPIMIS_MASK_GET	(5U)
#endif

#define MIPI_HOST_FUSA_DISABLE_ALL	(0x3FFFFU)
#define MIPI_HOST_FUSA_ENABLE_ALL	(0x0U)
#define MIPI_HOST_FUSA_MASK_DIAG_INT	(0x20000U)

#define MIPI_HOST_FUSA_PHY_FATAL_MASK (0x70000u)
#define MIPI_HOST_FUSA_PHY_MASK       (0x1ffu)

/**
 * @enum mipi_csi_ioc_e
 * the type of mipi csi driver ioctl function.
 * @NO{S10E03C03}
 */
enum mipi_csi_ioc_e {
	CSI_STL_IOC_INIT,
	CSI_STL_IOC_START,
	CSI_STL_IOC_STOP,
	CSI_STL_IOC_DEINIT,
	CSI_STL_IOC_INVALID,
};

/**
 * @def CSI_STL_IOC_NAMES
 * the name stings of mipi csi driver ioctl type.
 */
#define CSI_STL_IOC_NAMES { \
	"init", \
	"start", \
	"stop", \
	"deinit", \
	"invalid", \
}

/**
 * @enum mipi_csi_flags_e
 * the bit index of mipi csi driver flags.
 * @NO{S10E03C03}
 */
enum mipi_csi_flags_e {
	CSI_STL_FLAGS_RESERVED = 0,
	CSI_STL_FLAGS_SETUP,
	CSI_STL_FLAGS_REG,
	CSI_STL_FLAGS_INIT,
	CSI_STL_FLAGS_START,
	CSI_STL_FLAGS_INTMASK,
	CSI_STL_FLAGS_USER = 8,
	CSI_STL_FLAGS_BITS = 32,
};

/**
 * @struct mipi_csi_stl_callback
 * mipi csi diag callback desp struct.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_callback {
	callback_f fusa_handler_cb;
	callback_f inject_cb;
	callback_f selfcheck_cb;
	callback_f clear_cb;
	callback_f periodic_check_cb;
};

/**
 * @struct mipi_csi_stl_error_desp
 * mipi csi diag error desp struct.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_error_desp {
	uint16_t                bit;
	uint16_t                code;
	uint16_t                is_ce;
	uint8_t                 prio;
	uint8_t                 index;
	uint32_t                imask;
	uint32_t                lmask;
	const char              *name;
	const uint32_t          *vmask;
	uint32_t              event_id;
};
/**
 * @def MIPI_CSI_STL_ERROR_D
 * definition of a error bit description.
 */
#define MIPI_CSI_STL_ERROR_D(i, n, c, f, p, m, l, v, e) { \
	.bit = (uint16_t)((c) - 97U), \
	.code = (uint16_t)(c), \
	.is_ce = (uint16_t)(f), \
	.prio = (uint8_t)(p), \
	.index = (uint8_t)(i), \
	.imask = (uint32_t)(m), \
	.lmask = (uint32_t)(l), \
	.name = (n), \
	.vmask = (v), \
	.event_id = (e), \
}
/**
 * @def MIPI_CSI_STL_ERNCE_D
 * definition of a NCE error bit description.
 */
#define MIPI_CSI_STL_ERNCL_D(i, n, c, p, l, v, e) MIPI_CSI_STL_ERROR_D(i, n, c, 0U, p, 0U, l, v, e)
/**
 * @def MIPI_CSI_STL_ERNCE_D
 * definition of a NCE error bit description.
 */
#define MIPI_CSI_STL_ERNCE_D(i, n, c, p, m, v, e) MIPI_CSI_STL_ERROR_D(i, n, c, 0U, p, m, 0U, v, e)
/**
 * @def MIPI_CSI_STL_ERRCE_D
 * definition of a CE error bit description.
 */
#define MIPI_CSI_STL_ERRCE_D(i, n, c, p, m, v, e) MIPI_CSI_STL_ERROR_D(i, n, c, 1U, p, m, 0U, v, e)
/**
 * @def MIPI_CSI_STL_ERR_END
 * end of error bit description arrays.
 */
#define MIPI_CSI_STL_ERR_END()	         MIPI_CSI_STL_ERROR_D(0, NULL, 0U, 0U, 0U, 0U, 0U, NULL, 0U)

/**
 * @struct mipi_csi_stl_event_desp
 * mipi csi diag event desp struct.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_event_desp {
	uint8_t                 id;
	uint8_t                 prio;
	uint8_t                 prio_up;
	uint8_t                 up_judge;
	const char              *name;
};
/**
 * @def MIPI_CSI_STL_EVTUP_D
 * definition of a diag evnet which can be upgrade level.
 */
#define MIPI_CSI_STL_EVTUP_D(n, e, p, u, j) { \
	.id = (uint8_t)(e), \
	.prio = (uint8_t)(p), \
	.prio_up = (uint8_t)(u), \
	.up_judge = (uint8_t)(j), \
	.name = (n), \
}
/**
 * @def MIPI_CSI_STL_EVENT_D
 * definition of a diag evnet normally.
 */
#define MIPI_CSI_STL_EVENT_D(n, e, p) \
			MIPI_CSI_STL_EVTUP_D(n, e, p, 0U, 0U)

/**
 * @struct mipi_csi_stl_ireg
 * mipi csi stl interrupt register desp struct.
 * note: same as mipi host/dev ireg&ierr.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_ireg {
	uint32_t icnt_n;
	uint32_t st_mask;
	uint32_t reg_st;
	uint32_t reg_mask;
	uint32_t reg_force;
	uint32_t err_mask;
#if MIPI_CSI_INT_REG_ERRSTR
	const char* err_str[32];
#endif
};
/**
 * @struct mipi_csi_stl_ierr
 * mipi csi stl interrupt error desp struct.
 * note: same as mipi host/dev ireg&ierr.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_ierr {
	const struct mipi_csi_stl_ireg *iregs;
	uint32_t num;
	uint32_t st_main;
};

/* mipi csi stl priv struct */
typedef struct mipi_csi_stl_call MIPI_CSI_STL_CALL;
typedef struct mipi_csi_stl_ops MIPI_CSI_STL_OPS;
typedef struct mipi_csi_stl_priv MIPI_CSI_STL_PRIV;
typedef int32_t	(*MIPI_CSI_STL_CB)(MIPI_CSI_STL_PRIV*, uint32_t, uint32_t);
/**
 * @struct mipi_csi_stl_priv
 * mipi csi driver private struct.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_priv {
	int32_t                 port;
	uint16_t                module_id;
	uint16_t                fchm_id;
	uint16_t                event_cnt;
	uint32_t                event_id;
	uint32_t                fchm_fault_sequence;
	uint32_t                disable_mask;
	volatile uint64_t       flags;
	volatile uint64_t       event;
	volatile uint64_t       enable;
	const struct mipi_csi_stl_error_desp *error_desp;
	const struct mipi_csi_stl_event_desp *event_desp;
	const struct mipi_csi_stl_callback *callback;
	uint64_t                ignore_ns;
	uint64_t                invalid_ns;
	void __iomem            *iomem;
	void __iomem            *phy_iomem;
	struct os_dev           *osdev;
	const MIPI_CSI_STL_CALL *call;
	const MIPI_CSI_STL_OPS  *ops;
	MIPI_CSI_STL_CB	        err_cb;
	MIPI_CSI_STL_CB	        ops_cb;
	struct mipi_csi_stl_ierr *ierr;
	struct mipi_csi_stl_ierr *ieap;
	const char             **iname;
	uint32_t                *dbg_level;
	uint32_t                *fun_mask;
	uint32_t                *fun_pile;
	uint32_t                *error_cnt;
	uint32_t                *ignore_cnt;
	void                    *priv;
	int8_t                   icnt_x[MIPI_CSI_ICNT_MAX];
};

/**
 * @struct mipi_csi_stl_call
 * mipi csi stl call functions for csi driver to call.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_call {
	void (* stl_remove)(struct mipi_csi_stl_priv *stl);
	int32_t (* stl_ioc)(struct mipi_csi_stl_priv *stl, uint32_t ioc);
	int32_t (* stl_phychk)(struct mipi_csi_stl_priv *stl,uint32_t lane, uint32_t lane_clk);
	int32_t (* stl_ioctl)(struct mipi_csi_stl_priv *stl, void __user *data);
	int32_t (* stl_interrupt)(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal);
	int32_t (* stl_rcompare)(struct mipi_csi_stl_priv *stl, uint32_t reg, uint32_t value);
	int32_t (* stl_info)(struct mipi_csi_stl_priv *stl, char *buf);
	int32_t (* stl_inshow)(struct mipi_csi_stl_priv *stl, char *buf, uint32_t count);
	void (* stl_inhook)(struct mipi_csi_stl_priv *stl, int32_t step, int32_t icnt, uint32_t vmask);
	int32_t (* stl_inject)(struct mipi_csi_stl_priv *stl, const char *buf, int32_t count);
	int32_t (* stl_ignore)(struct mipi_csi_stl_priv *stl, uint32_t us);
	int32_t (* stl_invalid)(struct mipi_csi_stl_priv *stl, uint32_t us);
	int32_t (* stl_disable)(struct mipi_csi_stl_priv *stl, uint32_t mask);
};

/**
 * @struct mipi_csi_stl_ops
 * mipi csi stl operate functions of sub driver.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_ops {
	int32_t (*stl_init)(struct mipi_csi_stl_priv *stl);
	int32_t (*stl_start)(struct mipi_csi_stl_priv *stl);
	int32_t (*stl_stop)(struct mipi_csi_stl_priv *stl);
	int32_t (*stl_deinit)(struct mipi_csi_stl_priv *stl);
	int32_t (*stl_phychk)(struct mipi_csi_stl_priv *stl, uint32_t lane, uint32_t lane_clk);
	int32_t (*stl_ioctl)(struct mipi_csi_stl_priv *stl, void __user *data);
	int32_t (*stl_interrupt)(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal);
	int32_t (*stl_rcompare)(struct mipi_csi_stl_priv *stl, uint32_t reg, uint32_t value);
	int32_t (*stl_inject)(struct mipi_csi_stl_priv *stl, int32_t inap, uint32_t vmask, const char *buf, int32_t fault);
	int32_t (* stl_disable)(struct mipi_csi_stl_priv *stl, uint32_t mask);
};

/**
 * @struct mipi_csi_stl_setup_s
 * mipi csi stl sub driver setup info struct.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_setup_s {
	int32_t port;
	void __iomem *iomem;
	void __iomem *phy_iomem;
	struct os_dev *osdev;
	uint32_t *dbg_level;
	uint32_t *fun_mask;
	uint32_t *fun_pile;
	void *ierr;
	void *ieap;
	const char **iname;
	MIPI_CSI_STL_CB err_cb;
	MIPI_CSI_STL_CB ops_cb;
};
typedef int32_t (* MIPI_CSI_STL_SETUP)(MIPI_CSI_STL_PRIV*, struct mipi_csi_stl_setup_s *setup);

/**
 * @struct mipi_csi_stl_reg
 * mipi csi stl reg.
 * @NO{S10E03C03}
 */
struct mipi_csi_stl_reg {
	uint32_t offset;
	uint32_t mask;
};

/**
 * @def mstl_pr
 * mipi stl print macro: support debug,info,err,...
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mstl_pr(level_pr, stl, fmt, ...) do { \
		if ((stl) == NULL) \
			level_pr(NULL, fmt, ##__VA_ARGS__); \
		else \
			level_pr(((struct mipi_csi_stl_priv *)(stl))->osdev, fmt, ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mstl_debug(stl, fmt, ...)	mstl_pr(mipi_debug, stl, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mstl_info(stl, fmt, ...)	mstl_pr(mipi_info, stl, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mstl_err(stl, fmt, ...)		mstl_pr(mipi_err, stl, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mstl_dbg(stl, fmt, ...) do { \
		if (((stl) != NULL) && (((struct mipi_csi_stl_priv *)(stl))->dbg_level != NULL) && \
			(*(((struct mipi_csi_stl_priv *)(stl))->dbg_level) > (uint32_t)0)) \
			mstl_info(stl, fmt, ##__VA_ARGS__); \
	} while(0)

/* stl reg r/w */
inline static uint32_t mstl_getreg(const struct mipi_csi_stl_priv *stl, uint32_t offs) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	return (readl((volatile void __iomem *)(&(((const volatile uint8_t __iomem *)stl->iomem)[offs])))); /* PRQA S ALL */ /* linux macro */
}
inline static void mstl_putreg(const struct mipi_csi_stl_priv *stl, uint32_t offs, uint32_t val) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	writel(val, (volatile void __iomem *)(&(((volatile uint8_t __iomem *)stl->iomem)[offs]))); /* PRQA S ALL */ /* linux macro */
}

/* stl reg r/w */
inline static uint32_t mphystl_getreg(const struct mipi_csi_stl_priv *stl, uint32_t offs) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	return (readl((volatile void __iomem *)(&(((const volatile uint8_t __iomem *)stl->phy_iomem)[offs])))); /* PRQA S ALL */ /* linux macro */
}
inline static void mphystl_putreg(const struct mipi_csi_stl_priv *stl, uint32_t offs, uint32_t val) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	writel(val, (volatile void __iomem *)(&(((volatile uint8_t __iomem *)stl->phy_iomem)[offs]))); /* PRQA S ALL */ /* linux macro */
}


/* PRQA S 3451,3449 ++ */
/* stl internal functions */
inline static int32_t mstl_isen(struct mipi_csi_stl_priv *stl, int32_t fun) {
	if (stl == NULL)
		return 0;
	if ((stl->fun_mask == NULL) ||
		(((uint32_t)fun < (uint32_t)MIPI_CSI_FUN_MAX) && ((*stl->fun_mask & ((uint32_t)0x1 << (uint32_t)fun)) == 0U)))
		return 1;
	else
		return 0;
}
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
inline static int32_t mstl_ispile(struct mipi_csi_stl_priv *stl, int32_t fun) {
	if ((stl == NULL) || (stl->fun_pile == NULL))
		return 0;
	if ((fun < MIPI_CSI_FUN_MAX) && ((*stl->fun_pile & (0x1U << fun)) != 0U))
		return 1;
	else
		return 0;
}
inline static void mstl_outpile(struct mipi_csi_stl_priv *stl, int32_t fun, uint8_t prio) {
	if ((stl == NULL) || (stl->fun_pile == NULL))
		return;
	if ((fun < MIPI_CSI_FUN_MAX) && ((*stl->fun_pile & (0x1U << fun)) != 0U)) {
		mstl_pr(MSTL_INFO, stl, "pile %s prio %u as %u", stl->event_desp[fun].name,
				stl->event_desp[fun].prio, prio);
		if ((*stl->fun_pile & 0x1U) == 0)
			*stl->fun_pile &= ~(0x1U << fun);
	}
}
#endif
inline static void mstl_icntx_init(struct mipi_csi_stl_priv *stl) {
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	int8_t i;
	for (i = 0; i < MIPI_CSI_ICNT_MAX; i++) {
		stl->icnt_x[i] = MIPI_CSI_ICNT_INVALID;
	}
	if (ieap != NULL) {
		for (i = 0; (uint32_t)i < ieap->num; i++) {
			if (ieap->iregs[i].icnt_n < (uint32_t)MIPI_CSI_ICNT_MAX)
				stl->icnt_x[ieap->iregs[i].icnt_n] = i;
		}
	}
}
extern void mipi_csi_stli_diagsend(struct mipi_csi_stl_priv *stl, int32_t event_index,
				uint8_t state, uint16_t errcode, const uint8_t *payload, uint32_t len);
inline static void mipi_csi_stli_failsend(struct mipi_csi_stl_priv *stl, int32_t event_index,
				uint16_t errcode, const uint8_t *payload, uint32_t len) {
	mipi_csi_stli_diagsend(stl, event_index, (uint8_t)EventStaFail, errcode, (const uint8_t *)payload, len);
}
inline static void mipi_csi_stli_succsend(struct mipi_csi_stl_priv *stl, int32_t event_index,
				uint16_t errcode) {
	mipi_csi_stli_diagsend(stl, event_index, (uint8_t)EventStaSuccess, errcode, NULL, 0U);
}
extern int32_t mipi_csi_stli_register(struct mipi_csi_stl_priv *stl);
extern const struct mipi_csi_stl_error_desp *mipi_csi_stli_error_desp(const struct mipi_csi_stl_priv *stl, uint16_t code);

/* stl inline call func */
/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi csi stl call: remove to exit
 *
 * @param[in] stl: mipi stl struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void mipi_csi_stl_remove(struct mipi_csi_stl_priv *stl){
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_remove != NULL))
		return stl->call->stl_remove(stl);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioc for init/start/stop/deinit.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] ioc: mipi stl ioc cmd: init/start/stop/deinit.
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
static inline int32_t mipi_csi_stl_ioc(struct mipi_csi_stl_priv *stl, uint32_t ioc){
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_ioc != NULL))
		return stl->call->stl_ioc(stl, ioc);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: phy check when init/start.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] lane: mipi data lane number for check
 * @param[in] lane_clk: mipi clk lane freq for check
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
static inline int32_t mipi_csi_stl_phychk(struct mipi_csi_stl_priv *stl,uint32_t lane, uint32_t lane_clk) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_phychk != NULL))
		return stl->call->stl_phychk(stl, lane, lane_clk);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioctl for driver ioctl call.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] data: ioctl arg data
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
static inline int32_t mipi_csi_stl_ioctl(struct mipi_csi_stl_priv *stl, void __user *data){
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_ioctl != NULL))
		return stl->call->stl_ioctl(stl, data);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: interrupt handle when error happend.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] icnt: interrupt count index to handle
 * @param[in] fatal: interrupt sub type fatal of this icnt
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
static inline int32_t mipi_csi_stl_interrupt(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_interrupt != NULL))
		return stl->call->stl_interrupt(stl, icnt, fatal);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: register read compare.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] reg: register offset address to read
 * @param[in] value: register value to check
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
static inline int32_t mipi_csi_stl_rcompare(struct mipi_csi_stl_priv *stl, uint32_t reg, uint32_t value) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_rcompare != NULL))
		return stl->call->stl_rcompare(stl, reg, value);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: get stl info string to buffer.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[out] buf: mipi stl info buffer to store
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
static inline int32_t mipi_csi_stl_info(struct mipi_csi_stl_priv *stl, char *buf) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_info != NULL))
		return stl->call->stl_info(stl, buf);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: inject info get for sysfs show.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] buf: mipi stl inject info buffer to store
 * @param[in] count: buffer size count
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
static inline int32_t mipi_csi_stl_inshow(struct mipi_csi_stl_priv *stl, char *buf, uint32_t count) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_inshow != NULL))
		return stl->call->stl_inshow(stl, buf, count);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: inject hook for print info.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] step: the hook step: pre/post
 * @param[in] icnt: the inject icnt value
 * @param[in] vmask: the mask bits of inject icnt
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void mipi_csi_stl_inhook(struct mipi_csi_stl_priv *stl, int32_t step, int32_t icnt, uint32_t vmask) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_inhook != NULL))
		return stl->call->stl_inhook(stl, step, icnt, vmask);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: inject operation for sysfs store.
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] buf: mipi stl inject command string
 * @param[in] count: string length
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
static inline int32_t mipi_csi_stl_inject(struct mipi_csi_stl_priv *stl, const char *buf, int32_t count) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_inject != NULL))
		return stl->call->stl_inject(stl, buf, count);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: set ignore time
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] us: ignore time us since now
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
static inline int32_t mipi_csi_stl_ignore(struct mipi_csi_stl_priv *stl, uint32_t us) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_ignore != NULL))
		return stl->call->stl_ignore(stl, us);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: set invalid time
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] us: invalid time us since now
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
static inline int32_t mipi_csi_stl_invalid(struct mipi_csi_stl_priv *stl, uint32_t us) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_invalid != NULL))
		return stl->call->stl_invalid(stl, us);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: disable fusa with bit mask
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] mask: mipi stl disable bit mask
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
static inline int32_t mipi_csi_stl_disable(struct mipi_csi_stl_priv *stl, uint32_t mask) {
	if ((stl != NULL) && (stl->call != NULL) && (stl->call->stl_disable != NULL))
		return stl->call->stl_disable(stl, mask);
	return 0;
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioc init
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline int32_t mipi_csi_stl_init(struct mipi_csi_stl_priv *stl) {
	return mipi_csi_stl_ioc(stl, (uint32_t)CSI_STL_IOC_INIT);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioc start
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline int32_t mipi_csi_stl_start(struct mipi_csi_stl_priv *stl) {
	return mipi_csi_stl_ioc(stl, (uint32_t)CSI_STL_IOC_START);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioc stop
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline int32_t mipi_csi_stl_stop(struct mipi_csi_stl_priv *stl) {
	return mipi_csi_stl_ioc(stl, (uint32_t)CSI_STL_IOC_STOP);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: ioc deinit
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline int32_t mipi_csi_stl_deinit(struct mipi_csi_stl_priv *stl) {
	return mipi_csi_stl_ioc(stl, (uint32_t)CSI_STL_IOC_DEINIT);
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: check if should be ignored or not now?
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline bool mipi_csi_stli_isignore(struct mipi_csi_stl_priv *stl) {
	return ((stl->ignore_ns == MIPI_CSI_NS_INVALID) ||
		(osal_time_get_ns() < stl->ignore_ns));
}
/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi csi stl call: check if should be invalided or not now?
 *
 * @param[in] stl: mipi stl struct pointer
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
static inline bool mipi_csi_stli_isinvalid(struct mipi_csi_stl_priv *stl) {
	return ((stl->invalid_ns == MIPI_CSI_NS_INVALID) ||
		(osal_time_get_ns() < stl->invalid_ns));
}

/* stl setup */
#ifdef CONFIG_HOBOT_MIPI_CSI_HOST_STL
extern int32_t mipi_host_stl_setup(struct mipi_csi_stl_priv *stl, struct mipi_csi_stl_setup_s *setup);
#endif
/* PRQA S 3451,3449 -- */

#endif //__HOBOT_MIPI_ CSI_STL_H__
