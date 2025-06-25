/*************************************************************
  ****                    COPYRIGHT NOTICE
  ****            Copyright      2020 Horizon Robotics, Inc.
  ****                    All rights reserved.
  *************************************************************/

#ifndef HOBOT_LPWM_DEV_J6_H_
#define HOBOT_LPWM_DEV_J6_H_

#include <osal.h>
#include "hobot_lpwm_dev_os.h"
#include "hobot_vin_common.h"
#include "hbn_vin_cfg.h"
#include "pwm.h"

#define LPWM_NAME		"hobot-lpwm"	/**< Name of lpwm */
#define LPWM_CNUM		4U		/**< Core number of lpwm */
#ifdef LPWM_J6E
#define LPWM_INUM		3U		/**< Instance number of lpwm */
#else
#define LPWM_INUM		4U		/**< Instance number of lpwm */
#endif
#define LPWM_ID_MAX 		(LPWM_INUM * LPWM_CNUM)
#define INS_ID(id)		((id) / LPWM_CNUM)
#define COR_ID(id)		((id) % LPWM_CNUM)
#define LPWM_TO_CHANNELID(i, c)	(((i) * LPWM_CNUM) + (c))
#define LPWM_CHANNELID_CHECK(c)	((c) >= LPWM_ID_MAX)

#define LPWM_ATTR_MAX_SIZE	256U		/**< Max size to snprintf */
#define LPWM_RET_OK		0

#ifdef IP_NAME
#undef IP_NAME
#endif
#define IP_NAME "LPWM"

/**
 * @struct lpwm_chip_cdev
 * Define the descriptor of lpwm char device
 * @NO{S10E05C01}
 */
struct lpwm_chip_cdev {
	char			name[16];	/**< Name of lpwm */
	unsigned int			major;		/**< Major of devid */
	unsigned int			minor;		/**< Minor of devid */
#if defined __linux__
	struct cdev		chip_cdev;		/**< Struct of char dev */
#elif defined __QNX__
	struct qnx_cdev chip_cdev;
#endif
	struct device		*dev;		/**< Pointer of dev */
	dev_t			devt;		/**< ID of dev */
	struct hobot_lpwm_ins	*lpwm;		/**< Pointer of lpwm instance */
};

/**
 * @enum chip_type
 * List the current type of lpwm
 * @NO{S10E05C01}
 */
typedef enum chip_type {
	INIT_STATE,
	CAMSYS,
	BACKLIGHT,
} chip_type_t;

/**
 * @struct hobot_lpwm_ins
 * Define the descriptor of lpwm instance device
 * @NO{S10E05C01}
 */
struct hobot_lpwm_ins {
	// struct osctx		osctx;
	struct pwm_chip		chip;			/**< Struct of pwm chip dev */
	char			name[16];		/**< Name of lpwm */
	struct clk		*lpwm_clk;			/**< Pointer of lpwm clock */
	void __iomem		*base;			/**< The virtual address of base */
	lpwm_chn_attr_t		lpwm_attr[LPWM_CNUM];	/**< Struct of lpwm attr */
	struct pinctrl		*lpwm_pinctrl;		/**< Pointer of pinctrl */
	struct pinctrl_state	*pins_default;		/**< Pointer of pinctrl state */
	struct lpwm_chip_cdev	*lpwm_cdev;		/**< Pointer of char dev */
	osal_atomic_t		rcount[LPWM_CNUM];	/**< request count */
	osal_atomic_t		enable_cnt[LPWM_CNUM];	/**< enable count */
	uint32_t			irq;			/**< Interrupt id */
	int32_t			dev_idx;		/**< instance id */
	chip_type_t		utype;			/**< which sys occupy lpwm */
	osal_mutex_t		con_lock;		/**< protect lpwm_attr */
	osal_timer_t		swtrigger_timer;	/**< software trigger timer struct */
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	struct vio_callback_ops	*cim_cops;		/**< callback ops register by cim */
	int32_t valid_chn[LPWM_CNUM];		// lpwm channel index 4.
};

extern struct hobot_lpwm_ins *lpwm_ins_ptr(uint32_t i_id);

#endif  // HOBOT_LPWM_DEV_J6_H_
