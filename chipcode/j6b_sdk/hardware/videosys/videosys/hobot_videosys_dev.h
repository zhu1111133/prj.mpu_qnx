/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VIDEOSYS_DEV_H
#define HOBOT_VIDEOSYS_DEV_H

#include "osal.h"

#ifdef __linux__
#include <linux/cdev.h>
#include <linux/wait.h>
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#include <linux/hobot_diag.h>
#include <linux/semaphore.h>
#endif
#endif

#define VIDEOSYS_MODULE_VPU 0U
#define VIDEOSYS_MODULE_JPU 1U
#define VIDEOSYS_MODULE_MAX 2U

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MAX_NUM_JPU_RST 3
#define MAX_NUM_VPU_RST 3
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define MAX_NUM_JPU_RST 0
#define MAX_NUM_VPU_RST 1
#else
#define MAX_NUM_JPU_RST 1
#define MAX_NUM_VPU_RST 1
#endif

#ifdef __QNX__
enum VIDEOSYS_STATE {
	VIDEOSYS_STATE_READY = 0,
	VIDEOSYS_STATE_BUSY,
	VIDEOSYS_STATE_PRE_EXIT,
	VIDEOSYS_STATE_EXITED,
};
#endif

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
struct videosys_stl_support {
	uint32_t parity_decoder_enable;
	uint32_t fault_injection_en;
};

struct self_test_bit_info_s {
	uint32_t set_err;
	uint32_t po_bit_err;
	enum diag_videosys_module_eventid event_id;
	enum diag_msg_level err_level;
	int32_t subevent_err_id;
	const char *name;
};
#endif

struct videosys_dev {
	void __iomem *base_reg;
	resource_size_t regs_start;
	resource_size_t regs_end;
	// struct regmap *regmaps;
	osal_sem_t rst_sem;
	struct reset_control *vpu_rst[MAX_NUM_VPU_RST];
	struct reset_control *jpu_rst[MAX_NUM_JPU_RST];
#ifdef __QNX__
	volatile uint32_t state;
	osal_list_head_t client_list;
	osal_sem_t client_sem;
	uint32_t client_count[VIDEOSYS_MODULE_MAX];
	uint32_t total_client_count;
	osal_waitqueue_t client_exit_wait_q[VIDEOSYS_MODULE_MAX];
#endif
	/* fusa features */
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	uint32_t set_err_testing;
	osal_sem_t stl_sem;
	struct videosys_stl_support feature_support;
	struct videosys_stl_ops *hobot_videosys_stl_ops;
	struct self_test_bit_info_s mission_self_test;
	uint32_t inject_test_status;
	uint32_t test_type;
#endif
};

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
/* Helpers to program the hobot videosys fusa */
struct videosys_stl_ops {
	int32_t (*stl_init)(void *dev);
	int32_t (*stl_deinit)(const void *dev);
	int32_t (*stl_ioctl)(void *dev, void __user *data);
	int32_t (*stl_interrupt)(void *dev_id);
	void (*stl_rback_compare)(uint32_t value, uint32_t check_value, int32_t offset);
};
#endif

s32 videosys_set_module_reset(u32 hw_idx, u32 module);
#ifdef __QNX__
int32_t hobot_videosys_module_init(void);
int32_t hobot_videosys_register_submodule(void);
void videosys_prepare_for_clients(struct videosys_dev *videosys);
int32_t videosys_register_client(uint32_t modules, int32_t tgid);
int32_t videosys_unregister_client(uint32_t modules, int32_t tgid);
int32_t videosys_complete_module_exit(uint32_t modules);
#endif

#endif//HOBOT_VIDEOSYS_DEV_H
