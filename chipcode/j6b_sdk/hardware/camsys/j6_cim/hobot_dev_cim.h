/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_DEV_CIM_H
#define HOBOT_DEV_CIM_H

#ifdef HOBOT_MCU_CAMSYS
#include "camsys_common.h"
#else
#ifdef __linux__
#include <uapi/linux/types.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>
#include <linux/kthread.h>
#include <linux/cdev.h>
#include <linux/wait.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/poll.h>
// #include <linux/hobot_diag.h>
#endif /* __linux__ */
#endif
#include "hbn_vin_cfg.h"
#include "hobot_dev_vin_node.h"
#include "vio_config.h"
#include "vio_framemgr.h"
#include "vio_node_api.h"
//#include "acamera_aframe.h"

#include "hobot_vpf_manager.h"
#include "osal.h"

#define CIM_PREINT_EN 0

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "CIM"
#endif

#ifdef __linux__
#ifndef HOBOT_MCU_CAMSYS
#ifdef CONFIG_HOBOT_GLOBAL_TIME
#ifdef CONFIG_HOBOT_CIM_PHC
#define CIM_TIME_SYNC
#endif  // CONFIG_HOBOT_CIM_PHC
#endif  // CONFIG_HOBOT_GLOBAL_TIME
#endif  // HOBOT_MCU_CAMSYS
#endif
/**
 * @def CIM_IPI_MAX_NUM
 * ipi max number
 * @NO{S10E04C01}
 */
#define CIM_MAX_HW_ID	6u
#define CIM_LITE_HW_ID	4u
#define CIM_IPI_MAX_NUM 4u
#define CIM_DEFALUT_CLK 600000000

/**
 * @def FIFO_CH_MAX_NUM
 * chn max number
 * @NO{S10E04C01}
 */
#define FIFO_CH_MAX_NUM 16u
#define FIFO_W_CHN_MAX	6u
#define FIFO_R_CHN_MAX	2u
#define FIFO_DMA_NUM	2u

#define SIGIB_CIM0_IPI_MAX_NUM	2u
#define SIGIB_CIM0_FIFO_DMA_NUM	1u

#define W_CHNS_EACH_IPI	3u

#define MAIN_WR_CH	0u
#define ROI_WR_CH	1u
#define EMB_WR_CH	2u
#define DDRIN_WR_CH	3u

#define MNR_TIMEOUT_PER_FRAME	1536u  /* 1536 * 1.67 * 0x10000 ns ~= 168ms */
#define MNR_TIMEOUT_FIRST_FRAME	10240u

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define MNR_TIMEOUT_NS(m)      (((m) * 1666u / 1000u * 0x10000u))
#define IPI_SUPPORT_DDRIN	3u
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define IPI_SUPPORT_DDRIN	2u
#define MNR_TIMEOUT_NS(m)      (((m) * 1486u / 1000u * 0x10000u))
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define IPI_SUPPORT_DDRIN	0xffu
#define MNR_TIMEOUT_NS(m)      (((m) * 1486u / 1000u * 0x10000u))
#endif

#define FIFO_DMA0_REG_OFFSET	0x1000u
#define FIFO_DMA1_REG_OFFSET	0x2000u
#define FIFO_DMA_REG_SIZE	0x1000u
#define FIFO_DMA_WCHN0_OFFSET	0x800u
#define FIFO_DMA_RCHN0_OFFSET	0xC00u
#define FIFO_DMA_CHN_REG_SIZE	0x40u

#define IPI0_REG_OFFSET		((u32)0x3000u)
#define IPI_REG_SIZE		((u32)0x3000u)

#define DPC_OFFSET		0x200u
#define RGBIR_OFFSET		0x400u
#define RAWS_OFFSET		0x600u
#define ISP_ROI_OFFSET		0x800u
#define ROI_OFFSET		0xA00u
#define EMB_OFFSET		0xC00u
#define DEC_OFFSET		0x1000u
#define CPD_OFFSET		0x2000u
#define CPD_REG_LEN		4096u

#define CIM_ISP_COPS
#define CIM_SENSOR_COPS

#define CIM_RAWDS_WEIGHT_0_G0		0x1339u
#define CIM_RAWDS_WEIGHT_0_G1		0x3193u
#define CIM_RAWDS_WEIGHT_0_G2		0x3913u
#define CIM_RAWDS_WEIGHT_0_G3		0x9331u
#define CIM_RAWDS_WEIGHT_1		0x4444u


#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define RTC_CLK_CYCLE  		31250u  /* 1 / 32000Hz */
#else
#define RTC_CLK_CYCLE  		30518u  /* 1 / 32768Hz */
#endif

#define XGMAC_CLK_CYCLE  	16384u
#define XGMAC_INDEX_BEGIN	3u
#define XGMAC_INDEX_END		5u

#define CIM_THREAD_PRIORITY	30u
#define CIM_SEM_TIMEOUT		1000u

#define CIM_IPI_STL_PASSWD		0x95F2D303u

#define CIM_ERR_OVERFLOW	(1u << 0u)
#define CIM_ERR_WIDTH		(1u << 1u)
#define CIM_ERR_HEIGHT		(1u << 2u)
#define CIM_ERR_EMB_WIDTH	(1u << 3u)
#define CIM_ERR_EMB_HEIGHT	(1u << 4u)
#define CIM_ERR_IPI_TIMEOUT	(1u << 5u)

#define MAX_BUF_NUM_IN_PROCESS	2u

#define MAX_SHIFT_BITS		24u

#define CIM_PERIODIC_CHECK_INTERVAL	(100u * 1000u * 1000u)  /* 100ms */
#define CIM_SYNC_THRESHOLD		(10u * 1000u * 1000u)   /* 10ms */

#define CIM_UPPER_16BITS(n)	((u16)((n) >> 16u))
#define CIM_LOWER_16BITS(n)	((u16)((n) & 0xffffu))

struct cim_statistics {
	u64 fs_cnt;
	u64 fe_cnt;
	u64 dma_done_cnt[W_CHNS_EACH_IPI];
	u64 dma_drop_cnt[W_CHNS_EACH_IPI];
	u64 rdma_done_cnt;
	u64 dma_disable_cnt[W_CHNS_EACH_IPI];
	u64 ipi_drop_cnt;
	u64 ipi_drop_done_cnt;
	u64 w_err_cnt;
	u64 h_err_cnt;
	u64 emb_err_cnt;
};

struct cim_capacity {
	u32 max_frequency;
	u32 max_width[CIM_IPI_MAX_NUM];
	u32 rdma_support[CIM_IPI_MAX_NUM];
	u32 rgbir_support[CIM_IPI_MAX_NUM];
	u32 dpc_support[CIM_IPI_MAX_NUM];
	u32 dec_support[CIM_IPI_MAX_NUM];
	u32 cpd_support[CIM_IPI_MAX_NUM];
};

struct j6_cim_dev {
#ifdef HOBOT_MCU_CAMSYS
#else
	/**
	 * @var j6_cim_dev:s*pdev
	 * pointers to platform device drivers.
	 * range:N/A; default: N/A
	 */
	struct platform_device *pdev;
#if defined __linux__
	/**
	 * @var j6_cim_dev:*class
	 * device classes.
	 * range:N/A; default: N/A
	 */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct class *class;
	/**
	 * @var j6_cim_dev:cdev
	 * char device.
	 * range:N/A; default: N/A
	 */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct cdev cdev;
	/**
	 * @var j6_cim_dev:devno
	 * devno.
	 * range:N/A; default: N/A
	 */
	dev_t devno;
	/**
	  * @var j6_cim_dev::*base_reg
	  * ynr register base address.
	  * range:N/A; default: N/A
	  */
#endif  /* __linux__ */
#endif
	void __iomem *base_reg;
	u32 stl_drop_flag;
	u32 stl_selfcheck;
	/**
	 * @var j6_cim_dev:regs_start
	 * The starting address of the cimdma register.
	 * range:N/A; default: N/A
	 */
	resource_size_t regs_start;
	/**
	 * @var j6_cim_dev:regs_end
	 * The end address of the cimdma register.
	 * range:N/A; default: N/A
	 */
	resource_size_t regs_end;
	/**
	 * @var j6_cim_dev:irq
	 * The interrupt number of the cimdma register.
	 * range:N/A; default: N/A
	 */
	s32 irq;
	/**
	 * @var j6_cim_dev:hw_id
	 * cimdma's hardware id, not used.
	 * range:N/A; default: N/A
	 */
	u32 hw_id;
	/**
	 * @var j6_cim_dev:state
	 * cimdma's working status.
	 * range:N/A; default: N/A
	 */
	u64 state;

	/**
	 * @var j6_cim_dev:vin_node_dev
	 * point to vin_node_dev
	 * range:N/A; default: N/A
	 */
	void *vin_node_dev;
	//void *vnode[MAX_CHN_DEVICE];
	osal_atomic_t flow_id;
	/**
	 * @var j6_cim_dev:rsccount
	 * The number of times dimdma was started.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t rsccount;
	/**
	 * @var j6_cim_dev:open_cnt
	 * The number of times dimdma was opened.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t open_cnt;
	/**
	 * @var j6_cim_dev:slock
	 * slock.
	 * range:N/A; default: N/A
	 */
	osal_spinlock_t		slock;
	/**
	 * @var j6_cim_dev:mlock
	 * mutex lock.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock;
	/**
	 * @var j6_cim_dev:vnode
	 * point to the vin_node's vnode
	 * range:N/A; default: N/A
	 */
	struct vio_node *vnode[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_cim_dev:stat
	 * record cim statistics
	 * range:N/A; default: N/A
	 */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct cim_statistics stat[CIM_IPI_MAX_NUM];
	struct vio_callback_ops *sensor_cops;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	struct vio_callback_ops *isp_cops;
	u32 global_time_type;
	u32 phc_index;
	struct vio_stl stl;
	osal_thread_t thread;
	int32_t thread_run;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	osal_sem_t sem;
	struct cim_capacity cim_cap;
	osal_complete_t stop_complete[CIM_IPI_MAX_NUM];
	u8 frame_done_checker[CIM_IPI_MAX_NUM];//check last frame done when stop;
	u64 hw_timestamps[CIM_IPI_MAX_NUM];
	u32 hw_frame_id[CIM_IPI_MAX_NUM];
	struct frame_id_desc last_sw_frameid[CIM_IPI_MAX_NUM];
	osal_spinlock_t ipi_slock[CIM_IPI_MAX_NUM];
	u32 process_limit[CIM_IPI_MAX_NUM];
	u64 timestamps_checker[CIM_IPI_MAX_NUM];
	u32 slave_flow_id;
	u32 master_flow_id;
	u8 dma_en_record[CIM_IPI_MAX_NUM];// record which dma ch enable for next frame;
	u8 dma_en_checker[CIM_IPI_MAX_NUM]; //Add flag to handle frame done or frame drop once in one frame time
	u8 ipi_reset_done[CIM_IPI_MAX_NUM];
	u8 ipi_ready_flag[CIM_IPI_MAX_NUM];
};
struct j6_cim_dev *cim_get_dev(u32 hw_id);
u32 cim_get_clk_freq(void);
u32 cim_get_phase_th(void);
s32 cim_set_clk_enable(struct j6_cim_dev *cim, u32 enable);
void cim_set_dev(struct j6_cim_dev *cim_dev, u32 hw_id);
s32 j6_cim_device_node_init(void);
irqreturn_t cim_isr(int irq, void *data);
extern struct attribute_group cim_attr_group;
#endif/*HOBOT_DEV_CIM_H*/
