/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_RESMGR_j6_H_
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_RESMGR_j6_H_

#include <sys/resmgr.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <hw/inout.h>

#include "public/hw/gpio_common.h"
#include "of_fdt.h"
#include "osal.h"
#include "gpio_osdep.h"

typedef struct j6_gpio_qnx {
	resmgr_connect_funcs_t co_funcs;/* our connect functions */
	resmgr_io_funcs_t   io_funcs;/* our io functions */
	resmgr_attr_t       rattr; /* our dispatch, resource manager and iofunc variables */
	iofunc_attr_t       hdr; /*handle*/
	dispatch_t          *dpp;
	dispatch_context_t  *ctp;
	uint32_t            id; /*id when attouched */
	iofunc_notify_t     notify[3]; /*notification list only used by iofunc_notify*()*/
	uint32_t            irq;
	uint32_t            version;
	const char          *name;   /*name as who gpio_qnx_t is embeded in*/
	uint32_t            physbase;
	uintptr_t           regbase;
	uint32_t            regsize;
} gpio_qnx_t;


typedef struct _gpio_request_head {
	struct list_head *gpio_requested_head;
	pthread_spinlock_t lock;
} gpio_head_t;

typedef struct _gpio_ops {
	int32_t (*get_direction)(void *gpio_res, uint32_t gpio);
	int32_t (*get_value)(void *gpio_res, uint32_t gpio);
	int32_t (*get_output_value)(void *gpio_res, uint32_t gpio);
	int32_t (*set_value)(void *gpio_res, uint32_t gpio, uint32_t val);
	int32_t (*direction_input)(void *gpio_res, uint32_t gpio);
	int32_t (*direction_output)(void *gpio_res, uint32_t gpio, uint32_t val);
	int32_t (*intr_trigger_mode_cfg)(void *gpio_res, uint32_t gpio, uint32_t val);
	int32_t (*intr_enable)(void *gpio_res, uint32_t gpio, uint32_t enable);
	int32_t (*intr_enable_get)(void *gpio_res, uint32_t gpio);
	int32_t (*intrnum_get)(void *gpio_res, uint32_t gpio);
	int32_t (*intr_mode_get)(void *gpio_res, uint32_t gpio);
	int32_t (*request)(void *gpio_res, uint32_t gpio, void *gpio_request_head);
	int32_t (*free)(void *gpio_res, uint32_t gpio, void *gpio_request_head);
} gpio_ops_t;

typedef struct _child_irq {
	int32_t	(*handle)(void *data);
	void *data;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	int32_t gpio_num;
} child_irq_t;

typedef struct _gpio_res {
	struct list_head list;
	osal_spinlock_t  bank_lock;
	uintptr_t    		base;
	uint32_t			gpio_nr;
	uint32_t            size;
	uint32_t            irq;
	uint32_t			gpio;
	uint32_t            gpio_requested_flag[GPIO_PER_PORT];// 1 has been requested; 0 has not been requested.
	gpio_ops_t			*ops;
	child_irq_t			*child_irq;
	void				*parent_gpio_res;
	int32_t				gpio_coid[GPIO_PER_PORT][MAX_RETRIES];
	osal_atomic_t		enable_cnt;
	uint32_t			index;
	void				*reserved;
} gpio_res_t;

typedef struct _gpio_requested {
	struct list_head list;
	gpio_res_t *res;
	uint32_t gpio;
} gpio_requested_t;

typedef struct _gpio_irq {
	struct list_head list;
	gpio_res_t *res;
	uint32_t index;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	uint32_t gpio_num;
} gpio_irq_t;

typedef struct _gpio_cdev {
	gpio_qnx_t			qnx_dev;
	gpio_res_t          *gpio_res;
	gpio_head_t         *gpio_head;
	struct list_head    request_list_h;
	osal_mutex_t        request_list_lock;
	struct list_head    irq_list_h;
	osal_mutex_t        irq_list_lock;
	osal_atomic_t       usr_cnt;
	uint32_t            exit_flag;
} gpio_cdev_t;

typedef struct _gpio_file {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	gpio_cdev_t *cdev;
} gpio_file_t;

typedef struct _gpio_attr {
	struct _iofunc_attr attr_base;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	gpio_cdev_t *cdev;
}gpio_attr_t;

extern osal_list_head_t g_gpio_list;

#define writel(v, a)   out32(a, v)
#define readl(a)       in32(a)

// max size of a message, should be max(IOBUF, devctl_t)
#define MAX_MSG_SIZE        IOBUF_SIZE
// size of io_buffer used to for msg read/write with client
#define IOBUF_SIZE          (4 * 1024)

int32_t gpio_init(void);
int32_t register_gpio_dev(gpio_attr_t *gpio_attr);
int32_t unregister_gpio_dev(gpio_attr_t *gpio_attr);

int pca953x_probe(struct platform_device *pdev);
int pca953x_release(gpio_res_t *gpio_res);
int gpio_probe(struct platform_device *pdev);

int32_t gpio_debugfs_init(struct dentry *dentryp);
void gpio_debugfs_remove(struct dentry *dentry);
#endif // SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_RESMGR_j6_H_

