/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_os.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifndef IPC_OS_H
#define IPC_OS_H

#if defined(IPC_LINUX_KERNEL)
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <asm/io.h>

#define DRIVER_NAME			"ipc-shm-dev"

#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <string.h>
#include "hb_mbox.h"
#elif defined(IPC_UBOOT)
#include <log.h>
#include <linux/errno.h>
#include <stdlib.h>
#include <string.h>
#include <cpu_func.h>
#include <linux/io.h>
#endif
#if defined(IPC_FREERTOS)
#include <stdbool.h>
#include "osal_cache.h"
#endif
#if defined(IPC_XOS)
#include "hb_vdsp_log.h"
#include "rpmsg_lib_internal.h"
#endif

#include "hb_ipc_interface.h"
#include "ipc_shm.h"
#include "ipc_queue.h"

#if defined(IPC_XOS)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define INS_ENABLE_NUM			(7)/**< enable ipc instance number*/
#define IPCFHAL_INS_NUM			(7U)/**< ipcfhal instance num*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define INS_ENABLE_NUM			(3)/**< enable ipc instance number*/
#define IPCFHAL_INS_NUM			(3U)/**< ipcfhal instance num*/
#endif
#elif defined(IPC_FREERTOS)
#define INS_ENABLE_NUM			(3)/**< enable ipc instance number*/
#define EXT_CPU_INS			(1)/**< cpu&bpu ipc instance*/
#elif defined(IPC_LINUX_KERNEL)
#define INS_ENABLE_NUM			(MAX_NUM_INSTANCE)/**< enable ipc instance number*/
#define MCU_INS_MAX			(14)/**< mcu instance max*/
#define BPU_INSTANCE			(32)/**< bpu instance*/
#elif defined(IPC_UBOOT)
#define INS_ENABLE_NUM			(1)/**< enable ipc instance number*/
#endif

/* softirq work budget used to prevent CPU starvation */
#define IPC_SOFTIRQ_BUDGET			128u

#if defined(IPC_XOS) || defined(IPC_FREERTOS)
/*ipc device*/
struct ipc_platform_device {
	int32_t instance;/**< instance id*/
	uint64_t data_local_addr;/**< address of data local share memory*/
	uint64_t data_remote_addr;/**< address of data remote share memory*/
	uint32_t data_size;/**< size of data share memory, remote size is equal to local size*/
	uint64_t ctrl_local_addr;/**< ctrl address of local share memory*/
	uint64_t ctrl_remote_addr;/**< ctrl address of remote share memory*/
	uint32_t ctrl_size;/**< size of ctrl share memory, remote size is equal to local size*/
	struct mbox_chan_dev *mcdev;/**< mailbox device*/
};
#endif

/*ipcfhal device*/
#if defined(IPC_XOS)
struct ipcfhal_platform_device {
	uint32_t num_chans;/**< number of channel, range(0, 16]*/
	uint32_t num_bufs;/**< number of buffer, range(0, 16]*/
	uint32_t buf_size;/**< size of buffer*/
	struct ipc_platform_device *ipc_dev;/**< ipc device*/
};

struct ipc_res_ddr {
	uint64_t start;/*start addr*/
	uint64_t end;/*end addr*/
};
#endif
#if defined(IPC_XOS) || defined(IPC_FREERTOS)
extern struct mbox_chan_dev g_mcdev[INS_ENABLE_NUM];
extern struct ipc_platform_device g_ipc_plat_dev[INS_ENABLE_NUM];
#endif
#if defined(IPC_XOS)
extern struct ipcfhal_platform_device g_ipcfhal_plat_dev[IPCFHAL_INS_NUM];
extern struct ipc_res_ddr ipc_vdsp_ddr_reserved;
#endif
#if defined(IPC_FREERTOS)
extern struct ipc_instance_cfg g_custom_cfg_instances[INS_ENABLE_NUM];
#endif

#define IPC_SHM_INSTANCE_DISABLED	0
#define IPC_SHM_INSTANCE_ENABLED	1
#ifndef BIT
#define BIT(n)				(1u << n)
#endif /*BIT*/

#if defined(IPC_LINUX_KERNEL)
#define IPC_VERSION_NO_MATCH 		(-1)
/* convenience wrappers for printing errors and debug messages */
#define ipc_fmt(fmt)			"ipc-drv: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_err(fmt, ...)		pr_err(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_warn(fmt, ...)		pr_warn(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_info(fmt, ...)		pr_info(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_dbg(fmt, ...)		pr_debug(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#elif defined(IPC_FREERTOS) || defined(IPC_UBOOT)
/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_err(fmt, ...)		printf("ipc: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_warn(fmt, ...)		printf("ipc: %s()[%d] warn: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_info(fmt, ...)		printf("ipc: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_dbg(fmt, ...)		printf("ipc: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define ipc_dbg(fmt, ...)
#endif
#elif defined(IPC_XOS)
/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_err(fmt, ...)		vdsp_log_print(ERR_TYPE_LEVEL, "ipc-drv: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_warn(fmt, ...)		vdsp_log_print(WARN_TYPE_LEVEL, "ipc-drv: %s()[%d] warn: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_info(fmt, ...)		vdsp_log_print(INFO_TYPE_LEVEL, "ipc-drv: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_dbg(fmt, ...)		vdsp_log_print(DBG_TYPE_LEVEL, "ipc-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#endif

/* function declarations */
int32_t ipc_os_init(int32_t instance, const struct ipc_instance_cfg *cfg,
		int32_t (*rx_cb)(int32_t, int32_t));
uint64_t ipc_os_get_data_local_shm(int32_t instance);
uint64_t ipc_os_get_data_remote_shm(int32_t instance);
uint64_t ipc_os_get_ctrl_local_shm(int32_t instance);
uint64_t ipc_os_get_ctrl_remote_shm(int32_t instance);
int32_t ipc_os_mbox_notify(int32_t instance);

int32_t ipc_os_free(int32_t instance);
int32_t ipc_os_get_def_shm_info(int32_t instance,
		struct ipc_instance_info *def_shm_info);

#if defined(IPC_UBOOT)
int32_t ipc_os_poll_channels(int32_t instance);
#endif

#if defined(IPC_XOS) || defined(IPC_FREERTOS)
int32_t hb_ipc_remove(struct ipc_platform_device *pdev);
int32_t hb_ipc_probe(struct ipc_platform_device *pdev);
#endif

#if defined(IPC_XOS)
void ipc_shm_clear_global_variables(void);
#endif

#if defined(IPC_LINUX_KERNEL) || defined(IPC_UBOOT)
static inline void ipc_os_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	const uint8_t *f = from;
	size_t i = 0;

	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		memcpy_toio(to + i, (const void *)(f + i), sizeof(uint8_t));
	}
}

static inline void ipc_os_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint8_t *t = to;
	size_t i = 0;

	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		memcpy_fromio((void *)(t + i), from + i, sizeof(uint8_t));
	}
}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
static inline void ipc_os_memcpy_toio(void *to, const void *from, uint32_t count)
{
	memcpy(to, from, count);
}

static inline void ipc_os_memcpy_fromio(void *to, void *from, uint32_t count)
{
	memcpy(to, from, count);
}
#endif

#endif /* IPC_OS_H */
