/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef SRC_HARDWARE_j6_RESMGR_LED_RESMGR_j6_H_
#define SRC_HARDWARE_j6_RESMGR_LED_RESMGR_j6_H_

#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <hw/inout.h>
#include <libgpio.h>

#include "of_fdt.h"
#include "osal.h"
#include "hw/led_common.h"

#define MAX_LED_COUNT 16
#define MAX_RESMGR_COUNT 16
#define MAX_NAME_LEN 20

// max size of a message, should be max(IOBUF, devctl_t)
#define MAX_MSG_SIZE        IOBUF_SIZE
// size of io_buffer used to for msg read/write with client
#define IOBUF_SIZE          (4 * 1024)

extern osal_list_head_t g_led_list; // used to save multi led resourse manager
extern uint32_t	resmgr_count;

typedef enum led_value {
	LED_OFF = 0,
	LED_ON = 1
} led_value_t;

enum {
	GPIO_ACTIVE_LOW,
	GPIO_ACTIVE_HIGH,
};


typedef struct j6_led_qnx {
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
	const char          *name;   /*name as who led_qnx_t is embeded in*/
	uint32_t            physbase;
	uintptr_t           regbase;
	uint32_t            regsize;
} led_qnx_t;

typedef struct led_request_head {
	struct list_head led_requested_head;
	pthread_spinlock_t lock;
} led_head_t;

typedef struct led_opt {
    uint32_t (*request)(void *led_resmgr, uint32_t led_n, void* led_request_head);
    uint32_t (*free)(void *led_resmgr, uint32_t led_n, void* led_request_head);
    uint32_t (*set_value)(void *led_resmgr, uint32_t led_n, uint32_t led_val);
    uint32_t (*get_value)(void *led_resmgr, uint32_t led_n);
    uint32_t (*get_stat)(void *led_resmgr);
} led_opt_t;

typedef struct led_resmgr {
    struct list_head	list;
	uint32_t		resmgr_id;
    osal_spinlock_t  bank_lock;
//    uintptr_t       base;
    uint32_t        led_count; // 每个resourse中led的数量
	uint32_t		led_gpionum[MAX_LED_COUNT];
	uint32_t		led_cur_mask; // 记录当前led的亮灭状态
	uint32_t		led_stat_mask; // 记录各led的gpio使能状态，（低电平亮还是高电平亮）
    uint32_t        led_used_mask; // 保存resourse中led的状态，（是否被用户程序占用）
    uint32_t        led_default_mask; // 保存resourse中led的默认状态，（亮或者灭）
    led_opt_t       *ops;
} led_resmgr_t;

typedef struct led_res_with_id{
	led_resmgr_t *res;
	char *led_name;
	uint32_t led_n;
	osal_timer_t *timer;
} led_res_with_id_t;

typedef struct led_requested {
	struct list_head list;
	uint32_t led;
	led_resmgr_t *res;
} led_requested_t;

typedef struct led_cdev {
	led_qnx_t       qnx_dev;
	led_resmgr_t    *led_res;
	led_head_t      *led_head;
	uint32_t        exit_flag;
} led_cdev_t;

typedef struct led_attr {
	struct _iofunc_attr attr_base;
	led_cdev_t *cdev;
} led_attr_t;


int led_probe(struct platform_device *pdev);

uint32_t register_led_dev(led_attr_t *led_attr);
uint32_t unregister_led_dev(led_attr_t *led_attr);
uint32_t led_stat_sync(led_resmgr_t *led_resmgr);//TODO: sync from gpio get direction and gpio get value

#endif // SRC_HARDWARE_j6_RESMGR_LED_RESMGR_j6_H_

