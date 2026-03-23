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
#include <linux/interrupt.h>
#include <asm/io.h>
#include <osal.h>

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
#elif defined(__QNX__)
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <osal.h>
#include <qh/log.h>
#endif
#if defined(IPC_FREERTOS)
#include <stdbool.h>
#include "osal_cache.h"
#endif

#include "hb_ipc_interface.h"
#include "ipc_shm.h"
#include "ipc_queue.h"

#if defined(IPC_XOS)
#define INS_ENABLE_NUM			(7)/**< enable ipc instance number*/
#define IPCFHAL_INS_NUM			(7U)/**< ipcfhal instance num*/
#elif defined(IPC_FREERTOS)
#define INS_ENABLE_NUM			(3)/**< enable ipc instance number*/
#define EXT_CPU_INS			(1)/**< cpu&bpu ipc instance*/
#elif defined(IPC_LINUX_KERNEL) || defined(__QNX__)
#define INS_ENABLE_NUM			(MAX_NUM_INSTANCE)/**< enable ipc instance number*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MCU_INS_EXTERNAL_MIN		(0)/**< mcu instance external max*/
#define MCU_INS_EXTERNAL_MAX		(19)/**< mcu instance external max*/
#define MCU_INS_INTERNAL_MIN		(50)/**< mcu instance internal min*/
#define MCU_INS_INTERNAL_MAX		(63)/**< mcu instance internal max*/
#define BPU_INS_MIN			(32)/**< bpu instance min*/
#define BPU_INS_MAX			(41)/**< bpu instance max*/
#else
#define MCU_INS_EXTERNAL_MIN		(0)/**< mcu instance external max*/
#define MCU_INS_EXTERNAL_MAX		(10)/**< mcu instance external max*/
#define MCU_INS_INTERNAL_MIN		(11)/**< mcu instance internal min*/
#define MCU_INS_INTERNAL_MAX		(14)/**< mcu instance internal max*/
#define BPU_INS_MIN			(32)/**< bpu instance min*/
#define BPU_INS_MAX			(35)/**< bpu instance max*/
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define MCU_FUSA_CF_INS			(13)/**< fusa cf instance*/
#define MCU_FUSA_NCF_INS		(14)/**< fusa ncf instance*/
#endif
#elif defined(IPC_UBOOT)
#define INS_ENABLE_NUM			(1)/**< enable ipc instance number*/
#endif

/* softirq work budget used to prevent CPU starvation */
#define IPC_SOFTIRQ_BUDGET			128u

#if defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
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

#ifdef __QNX__

#define ___GFP_IO		0x40u
#define ___GFP_FS		0x80u
#define ___GFP_DIRECT_RECLAIM	0x400000u
#define ___GFP_KSWAPD_RECLAIM	0x1000000u

#define __GFP_IO	((gfp_t)___GFP_IO)
#define __GFP_FS	((gfp_t)___GFP_FS)
#define __GFP_RECLAIM ((gfp_t)(___GFP_DIRECT_RECLAIM|___GFP_KSWAPD_RECLAIM))

#if !defined GFP_KERNEL
#define GFP_KERNEL	(__GFP_RECLAIM | __GFP_IO | __GFP_FS)
#endif

#define MBOX_TX_QUEUE_LEN	(20U)
#define enable_irq(irq)						\
	do {							\
		if (find_irq_param(irq) != NULL) {		\
			osal_enable_irq(irq);			\
		}						\
	} while(0)
#define disable_irq(irq)					\
	do {							\
		if (find_irq_param(irq) != NULL) {		\
			osal_disable_irq(irq);			\
		}						\
	} while(0)

struct mbox_client {
	struct device *dev;
	bool tx_block;
	unsigned long tx_tout;
	bool knows_txdone;

	void (*rx_callback)(struct mbox_client *cl, void *mssg);
	void (*tx_prepare)(struct mbox_client *cl, void *mssg);
	void (*tx_done)(struct mbox_client *cl, void *mssg, int r);
};

struct mbox_chan {
	struct mbox_controller *mbox;
	unsigned txdone_method;
	struct mbox_client *cl;
	osal_complete_t tx_complete;
	void *active_req;
	unsigned msg_count, msg_free;
	void *msg_data[MBOX_TX_QUEUE_LEN];
	osal_spinlock_t lock; /* Serialise access to the channel */
	void *con_priv;
};

struct mbox_chan_ops {
	int (*send_data)(struct mbox_chan *chan, void *data);
	int (*flush)(struct mbox_chan *chan, unsigned long timeout);
	int (*startup)(struct mbox_chan *chan);
	void (*shutdown)(struct mbox_chan *chan);
	bool (*last_tx_done)(struct mbox_chan *chan);
	bool (*peek_data)(struct mbox_chan *chan);
};

struct mbox_controller {
	struct device *dev;
	uint32_t ipcm_id;
	const struct mbox_chan_ops *ops;
	struct mbox_chan *chans;
	int num_chans;
	bool txdone_irq;
	bool txdone_poll;

	struct mbox_chan *(*of_xlate)(struct mbox_controller *mbox,
				      const struct of_phandle_args *spec);
	osal_list_head_t node;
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

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
#define IPC_VERSION_NO_MATCH 		(-1)
/* convenience wrappers for printing errors and debug messages */
#define ipc_fmt(fmt)			"ipc-drv: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_err(fmt, ...)		osal_pr_err(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_warn(fmt, ...)		osal_pr_warn(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_info(fmt, ...)		osal_pr_info(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ipc_dbg(fmt, ...)		osal_pr_debug(ipc_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#elif defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(IPC_UBOOT)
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
#elif defined(__QNX__)
int32_t hb_ipc_remove(struct platform_device *pdev);
int32_t hb_ipc_probe(struct platform_device *pdev);
#endif

#if defined(IPC_XOS)
void ipc_shm_clear_global_variables(void);
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
uint32_t ipc_os_get_ins_irq(int32_t instance);
#endif

#if defined(IPC_LINUX_KERNEL) || defined(IPC_UBOOT) || defined(__QNX__)
static inline bool ipc_os_check_bpuins(int32_t ins)
{
	return ins >= BPU_INS_MIN && ins <= BPU_INS_MAX;
}

static inline bool ipc_os_check_mcuins(int32_t ins)
{
	return (ins >= MCU_INS_EXTERNAL_MIN && ins <= MCU_INS_EXTERNAL_MAX) ||
		(ins >= MCU_INS_INTERNAL_MIN && ins <= MCU_INS_INTERNAL_MAX);
}
#endif

#if defined(__QNX__)
bool is_instance_enabled(int32_t instance);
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
#elif defined(__QNX__)
static inline void ipc_os_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	const uint8_t *f = from;
	size_t i = 0;

	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		iowrite8(*(f + i), to + i);
	}
}

static inline void ipc_os_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint8_t *t = to;
	size_t i = 0;

	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		*(t + i) = ioread8(from + i);
	}
}
#endif

#endif /* IPC_OS_H */
