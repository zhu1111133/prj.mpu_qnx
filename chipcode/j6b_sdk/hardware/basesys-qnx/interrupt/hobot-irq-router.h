/**
 * @file hobot-irq-router.h
 *
 * @NO{S17E06C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __HOBOT_IRQ_ROUTER_H
#define __HOBOT_IRQ_ROUTER_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include "osal.h"

#define PATH_NAME_LEN 32

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "IRQROUTER"
#endif

#ifndef pr_err
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_warn
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_dbg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...)	(void)osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_info
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif

typedef struct irq_router_pthread {
    pthread_t pthread;
    int idx;
} irq_router_pthread_t;

/**
 * @enum hobot_irq_router_subsys_enum
 * Describe router subsys
 */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
enum hobot_irq_router_subsys_enum {
	ROUTER_MCUSYS_ENUM,		/**< mcusys index */
	ROUTER_MEDIATOPSYS_ENUM,	/**< mediatopsys index */
	ROUTER_NOCSYS_ENUM,		/**< nocsys index */
	ROUTER_SYS_MAX			/**< max number of sys index */
};
#else /* CONFIG_ARCH_HOBOT_SOC_SIGIB */
enum hobot_irq_router_subsys_enum {
	ROUTER_GPUSYS_ENUM,		/**< gpusys index */
	ROUTER_BPUSYS_ENUM,		/**< bpusys index */
	ROUTER_HSISSYS_ENUM,		/**< hsissys index */
	ROUTER_VDSPSYS_ENUM,		/**< vdspsys index */
	ROUTER_VIDEOSYS_ENUM,		/**< videosys index */
	ROUTER_CAMERASYS_ENUM,		/**< camerasys index */
	ROUTER_PERISYS_ENUM,		/**< perisys index */
	ROUTER_DDRSYS0_ENUM,		/**< ddrsys0 index */
	ROUTER_DDRSYS1_ENUM,		/**< ddrsys1 index */
	ROUTER_DDRSYS2_ENUM,		/**< ddrsys2 index */
	ROUTER_MCUSYS_ENUM,		/**< mcusys index */
	ROUTER_CPUSYS_ENUM,		/**< cpusys index */
	ROUTER_CMNSYS_ENUM,		/**< cmnsys index */
	ROUTER_MEDIATOPSYS_ENUM,	/**< mediatopsys index */
	ROUTER_MEDIABOTSYS_ENUM,	/**< mediabotsys index */
	ROUTER_SYS_MAX			/**< max number of sys index */
};
#endif

/**
* @struct hobot_irq_router
* Define the router device.
* @NO{S17E06C01}
*/
typedef struct hobot_irq_router {
	void __iomem	*router_base;
	/**< Virtual address of router reg. */
	enum hobot_irq_router_subsys_enum	sys;
	/**< The router's subsys. */
	osal_spinlock_t	lock;
	/**< Lock to protect register */

#if 0
    /* QNX */
	dispatch_t *dpp;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	iofunc_attr_t iofunc_attr;
	int32_t id;
	pthread_t thd;
#endif
} hobot_irq_router_t;


typedef struct irq_router_config {
    enum hobot_irq_router_subsys_enum sys;
    uint32_t group;
    uint32_t index;
} irq_router_config_t;

#define IRQROUTER_IOC_MAGIC 'I'

#define IRQROUTER_IOC_TRIG_SW_INT  _IOW(IRQROUTER_IOC_MAGIC, 0u, irq_router_config_t)
#define IRQROUTER_IOC_CLEAR_SW_INT _IOW(IRQROUTER_IOC_MAGIC, 1u, irq_router_config_t)
#define IRQROUTER_IOC_CHECK_SW_INT _IOW(IRQROUTER_IOC_MAGIC, 2u, irq_router_config_t)

/**
 * @NO{S17E06C01}
 * @ASIL{B}
 * @brief hobot irq router trigger software irq interface
 * provides the interface to other module to trigger specific software irq
 *
 * @param[in] sys: the router's subsys
 * @param[in] group: specific used which group in router
 * @param[in] index: specific which software to trigger in router's group
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
hobot_irq_router_trig_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
					uint32_t group, uint32_t index);

/**
 * @NO{S17E06C01}
 * @ASIL{B}
 * @brief hobot irq router clear software irq interface
 * provides the interface to other module to clear specific software irq
 *
 * @param[in] sys: the router's subsys
 * @param[in] group: specific used which group in router
 * @param[in] index: specific which software to clear in router's group
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
hobot_irq_router_clear_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
					uint32_t group, uint32_t index);

/**
 * @NO{S17E06C01I}
 * @ASIL{B}
 * @brief hobot irq router check software irq status interface
 * provides the interface to other module to check specific software irq status
 *
 * @param[in] sys: the router's subsys
 *		   range: [0, 11]; default: 0
 * @param[in] group: specific used which group in router
 *		     range: [0, 3]; default: 0
 * @param[in] index: specific which software to clear in router's group
 *		     range: [0, 15]; default: 0
 *
 * @retval "= 0": irq not triggered
  * @retval "= 1": irq triggered
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
hobot_irq_router_check_sw_interrupt_status(enum hobot_irq_router_subsys_enum sys,
					uint32_t group, uint32_t index);

#endif /* __HOBOT_IRQ_ROUTER_H */
