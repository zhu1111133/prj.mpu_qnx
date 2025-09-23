/**
 * @file ddr-perf-monitor.h
 *
 * @NO{S03E05C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _DDR_PERF_MONITOR_H_
#define _DDR_PERF_MONITOR_H_

#ifdef __lnx__
#include <linux/types.h>
#include <linux/wait.h>
#include <linux/cdev.h>
#include <linux/units.h>
#endif
#ifdef __QNX__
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
#include "qnx_cdev.h"
#include <of_fdt.h>
#include "osal_log_ctx.h"

// memory
#define GFP_KERNEL OSAL_KMALLOC_KERNEL
#define kzalloc osal_kzalloc
#define kfree osal_kfree

// log
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...) osal_pr_dbg(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...) osal_pr_info(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...) osal_pr_warn(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...) osal_pr_err(fmt, ##__VA_ARGS__)

// mutex
// #define struct mutex osal_mutex_t
#define mutex_init osal_mutex_init
#define mutex_destroy osal_mutex_destroy
#define mutex_lock osal_mutex_lock
#define mutex_unlock osal_mutex_unlock
static inline int mutex_lock_interruptible(osal_mutex_t *lock)
{
	osal_mutex_lock(lock);
	return 0;
}

// spinlock
#define spinlock_t osal_spinlock_t
#define spin_lock_init osal_spin_init
#define spin_lock_irqsave(a, b) osal_spin_lock_irqsave((a), &(b))
#define spin_unlock_irqrestore(a, b) osal_spin_unlock_irqrestore((a), &(b))
#define spin_lock osal_spin_lock
#define spin_unlock osal_spin_unlock

// complete
#define complete osal_complete
#define init_completion osal_complete_init
#define wait_for_completion_interruptible osal_complete_wait_interruptible
#define wait_for_completion_timeout osal_complete_wait_interruptible_timeout
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define wait_for_completion_interruptible_timeout osal_complete_wait_interruptible_timeout
#define wait_queue_head_t osal_waitqueue_t
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define wait_event_interruptible osal_wait_event_interruptible
#define wake_up_interruptible osal_wake_up
#define init_waitqueue_head osal_waitqueue_init

// atomic
#define atomic_t osal_atomic_t
#define atomic_read osal_atomic_read
#define atomic_inc_return osal_atomic_inc_return
#define atomic_set osal_cmn_atomic_set

// sleep
#define msecs_to_jiffies(ms) (ms)
#define jiffies_to_msecs(j) (j)
#define msleep osal_msleep

// mem alloc
#define devm_kzalloc(d, s, f) osal_kzalloc(s, f)
#define devm_kfree(ptr) osal_kfree(ptr)
// #define copy_to_user memcpy

// time
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
#define osal_time_t uint64_t
#define ktime_get osal_time_get_ns
#define ktime_sub(a,b) ((a) - (b))
#define ktime_to_us(a) ((a)/1000U)

// pr_error
#define pr_err_ratelimited pr_err
#define pr_err_once pr_err

// test
#define set_bit osal_set_bit
#define test_bit osal_test_bit
#define clear_bit osal_clear_bit

// cdev
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
#define cdev qnx_cdev

#define PRINT_HERE() pr_err("")
// #define PRINT_HERE() pr_err("%s:%d", __func__, __LINE__)

#endif // __QNX__



/* constants */
#define HZ_PER_MHZ           1000000UL

/**
 * @def REG_PERF_MONITOR_ENABLE
 * ddr perf monitor's reg for enable monitor and port
*/
#define REG_PERF_MONITOR_ENABLE 0x20
/**
 * @def REG_PERF_MONITOR_ENABLE_GLOBAL_ENABLE
 * BIT in enable register to enable monitor
*/
#define REG_PERF_MONITOR_ENABLE_GLOBAL_ENABLE BIT(0)
/**
 * @def REG_PERF_MONITOR_ENABLE_DDRC_ENABLE
 * BIT in enable register to enable global status monitor
*/
#define REG_PERF_MONITOR_ENABLE_DDRC_ENABLE BIT(10)

/**
 * @def REG_PERF_MONITOR_PERIOD
 * ddr perf monitor's reg for determine sample period, unit : pclk cycle
*/
#define REG_PERF_MONITOR_PERIOD 0x24U
/**
 * @def REG_PERF_MONITOR_SRCPND
 * When the performance monitor generates an interrupt, bit(0) in this register
 * will be set to "1" , writing “1” to this field will clear the interrupt state
*/
#define REG_PERF_MONITOR_SRCPND 0x28U
/**
 * @def REG_PERF_MONITOR_INTMASK
 * Performance monitor interrupt mask, if bit(0) is "1", the performance monitor
 * will not generate an interrupt.
*/
#define REG_PERF_MONITOR_INTMASK 0x2cU
/**
 * @def REG_PERF_MONITOR_SETMASK
 * Writing “1” to bit(0) will enable performance monitor interrupt mask , if bit(0) is written to "1",
 * the perf_monitor_int mask field will become "1", then the performance monitor will not generate an
 * interrupt.
*/
#define REG_PERF_MONITOR_SETMASK 0x30U
/**
 * @def REG_PERF_MONITOR_UNMASK
 * Writing “1” to bit(0) will disable performance monitor interrupt mask, if this bit is written to "1",
 * the perf_monitor_int mask field will become "0", then the performance monitor will generate an interrupt periodically.
*/
#define REG_PERF_MONITOR_UNMASK 0x34U

/**
 * @def MPXX_BASE_OFFSET
 * The register offset between ddr perf monitor's port register.
*/
#define MPXX_BASE_OFFSET 0x100U

/**
 * @def MASTER_RID_CFG_OFFSET
 * When the master id match this register, this ddr perf port will record the master's read status.
*/
#define MASTER_RID_CFG_OFFSET 0x04U
/**
 * @def RADDR_TX_NUM_OFFSET
 * Read transactions number of matched master id.
*/
#define RADDR_TX_NUM_OFFSET 0x10U
/**
 * @def RDATA_TX_NUM_OFFSET
 * Read data number of matched master id.
*/
#define RDATA_TX_NUM_OFFSET 0x14U
/**
 * @def RADDR_ST_CYC_OFFSET
 * The accumulated time when write requests are stalled. unit: aclk cycle.
*/
#define RADDR_ST_CYC_OFFSET 0x18U
/**
 * @def RA2LSTRD_LATENCY_OFFSET
 * For a single read transaction, ra2lstrd is defined as the time from
 * arvalid asserting to receiving the rlast response.
*/
#define RA2LSTRD_LATENCY_OFFSET 0x1cU

/**
 * @def MASTER_WID_CFG_OFFSET
 * When the master id match this register, this ddr perf port will
 * record the master's write status.
*/
#define MASTER_WID_CFG_OFFSET 0x34
/**
 * @def WADDR_TX_NUM_OFFSET
 * Write transactions number
*/
#define WADDR_TX_NUM_OFFSET 0x40
/**
 * @def WDATA_TX_NUM_OFFSET
 * Write data number
*/
#define WDATA_TX_NUM_OFFSET 0x44
/**
 * @def WADDR_ST_CYC_OFFSET
 * The accumulated time when write requests are stalled. unit: aclk cycle.
*/
#define WADDR_ST_CYC_OFFSET 0x48
/**
 * @def WA2BRESP_LATENCY_OFFSET
 * For a single WRITE transaction, ra2lstrd is defined as the time from awvalid
 * asserting to receiving the bvalid response.
*/
#define WA2BRESP_LATENCY_OFFSET 0x4c

/**
 * @def REG_RD_CMD_TX_NUM
 * The number of read command.
*/
#define REG_RD_CMD_TX_NUM 0x700
/**
 * @def REG_WR_CMD_TX_NUM
 * The number of write command
*/
#define REG_WR_CMD_TX_NUM 0x704
/**
 * @def REG_MWR_CMD_TX_NUM
 * The number of mask write command
*/
#define REG_MWR_CMD_TX_NUM 0x708
/**
 * @def REG_RDWR_SWITCH_NUM
 * The number of Read to Write and Write to Read bus-turn-around.
*/
#define REG_RDWR_SWITCH_NUM 0x70c

/**
 * @def REG_ACT_CMD_NUM
 *  The number of activitate command
*/
#define REG_ACT_CMD_NUM 0x710
/**
 * @def REG_ACT_CMD_FOR_RD_TX_NUM
 * The number of read activitate command
*/
#define REG_ACT_CMD_FOR_RD_TX_NUM 0x714
/**
 * @def REG_WAR_HAZARD_NUM
 * The number of Write-after-Read collision
*/
#define REG_WAR_HAZARD_NUM 0x718
/**
 * @def REG_RAW_HAZARD_NUM
 * The number of Read-after-Write collision
*/
#define REG_RAW_HAZARD_NUM 0x71c
/**
 * @def REG_WAW_HAZARD_NUM
 * The number of Write-after-Write collision
*/
#define REG_WAW_HAZARD_NUM 0x720
/**
 * @def REG_PRECHARGE_CMD_TX_NUM
 * The number of Precharge command
*/
#define REG_PRECHARGE_CMD_TX_NUM 0x724
/**
 * @def REG_PRECHARGE_CMD_FOR_RDWR_TX_NUM
 * The number of Precharge that is issued for Read or Write commands
*/
#define REG_PRECHARGE_CMD_FOR_RDWR_TX_NUM 0x728
/**
 * @def REG_DFI_WR_DATA_CYCLES_NUM
 * The number of write data beat transfer on the DFI interface going to  
*/
#define REG_DFI_WR_DATA_CYCLES_NUM 0x72C
/**
 * @def REG_DFI_RD_DATA_CYCLES_NUM
 * The number of read data beat transfer on the DFI interface coming from DRAM
*/
#define REG_DFI_RD_DATA_CYCLES_NUM 0x730
/**
 * @def REG_CAS_NUM
 * The number of CAS command that is issued by the controller
*/
#define REG_CAS_NUM 0x734
/**
 * @def REG_CAS_WS_NUM
 * The number of CAS-WS_RD/CAS-WS_WR/CAS-WS_FS that is issued by the controller
*/
#define REG_CAS_WS_NUM 0x738
/**
 * @def REG_CAS_WS_OFF_NUM
 * The number of CAS-WS_OFF that is issued by the controller
*/
#define REG_CAS_WS_OFF_NUM 0x73c
/**
 * @def REG_CAS_WCK_SUS_NUM
 * The number of CAS_WCK_SUSPEND that is issued by the controller
*/
#define REG_CAS_WCK_SUS_NUM 0x740
/**
 * @def REG_RFM_NUM
 * The number of RFM that is issued by the controller
*/
#define REG_RFM_NUM 0x744
/**
 * @def REG_IE_BLK_HAZARD_NUM
 * The number of BLock Address collision (Inline ECC) that happens in the controller
*/
#define REG_IE_BLK_HAZARD_NUM 0x748
/**
 * @def REG_REFRESH_NUM
 * The number of Refresh command that is issued by the controller after initialization is complete
*/
#define REG_REFRESH_NUM 0x74c
/**
 * @def REG_CRIT_REF_NUM
 * The number of critical Refresh command that is issued by the controller
*/
#define REG_CRIT_REF_NUM 0x750
/**
 * @def REG_SPEC_REF_NUM
 * The number of  speculative Refresh command that is issued by the controller
*/
#define REG_SPEC_REF_NUM 0x754
/**
 * @def REG_BG_DIFF_NUM
 * Different bank group number  between two continuous operation through CAM path
*/
#define REG_BG_DIFF_NUM 0x758
/**
 * @def REG_SELFREF_MODE_RANK0_NUM
 * The number of entire duration for which the controller stays in Self-Refresh mode of rank0
*/
#define REG_SELFREF_MODE_RANK0_NUM 0x75c
/**
 * @def REG_ENTER_SELFREF_RANK0_NUM
 * The number of entry into Self-Refresh mode for rank0
*/
#define REG_ENTER_SELFREF_RANK0_NUM 0x760
/**
 * @def REG_SELFREF_MODE_RANK1_NUM
 * The number of entire duration for which the controller stays in Self-Refresh mode of rank1
*/
#define REG_SELFREF_MODE_RANK1_NUM 0x764
/**
 * @def REG_ENTER_SELFREF_RANK1_NUM
 * The number of entry into Self-Refresh mode for rank1
*/
#define REG_ENTER_SELFREF_RANK1_NUM 0x768

/**
 * @def IOCTL_DDR_MONITOR_REG_READ
 * IOCTL operation for read register
*/
#define IOCTL_DDR_MONITOR_REG_READ (uint32_t)_IOR('m', 0U, struct ddr_perf_mon_reg)
/**
 * @def IOCTL_DDR_MONITOR_REG_WRITE
 * IOCTL operation for write register
*/
#define IOCTL_DDR_MONITOR_REG_WRITE (uint32_t)_IOW('m', 1U, struct ddr_perf_mon_reg)
/**
 * @def IOCTL_DDR_MONITOR_CUR_GET
 * IOCTL operation for get current data
*/
#define IOCTL_DDR_MONITOR_CUR_GET (uint32_t)_IOR('m', 2U, struct ddr_perf_mon_data)
/**
 * @def IOCTL_DDR_MONITOR_SAMPLE_SET
 * IOCTL operation for get current data
*/
#define IOCTL_DDR_MONITOR_SAMPLE_SET (uint32_t)_IOW('m', 3U, struct ddr_perf_mon_sample)
/**
 * @def IOCTL_DDR_MONITOR_PORT_SET
 * IOCTL operation for set port information
*/
#define IOCTL_DDR_MONITOR_PORT_SET (uint32_t)_IOW('m', 4U, struct ddr_perf_mon_port_info)
/**
 * @def IOCTL_DDR_MONITOR_PORT_GET
 * IOCTL operation for set port info
*/
#define IOCTL_DDR_MONITOR_PORT_GET (uint32_t)_IOWR('m', 5U, struct ddr_perf_mon_port_info)
/**
 * @def IOCTL_DDR_MONITOR_START
 * IOCTL operation for start ddr monitor
*/
#define IOCTL_DDR_MONITOR_START (uint32_t)_IO('m', 6U)
/**
 * @def IOCTL_DDR_MONITOR_STOP
 * IOCTL operation for stop ddr monitor
*/
#define IOCTL_DDR_MONITOR_STOP (uint32_t)_IO('m', 7U)
/**
 * @def IOCTL_DDR_MONITOR_GLOBAL_GET
 * IOCTL operation for get ddr global status(except port status)
*/
#define IOCTL_DDR_MONITOR_GLOBAL_GET \
	(uint32_t)_IOR('m', 8U, struct ddr_perf_mon_global_info)

/**
 * @def MAX_SAMPLE_CNT
 * The max number of sample buffer
*/
#define MAX_SAMPLE_CNT 400U

/**
 * @def DEV_NAME_LEN
 * The max number of device name buffer
*/
#define DEV_NAME_LEN 20U

/**
 * @def SYS_PCLK_HZ
 * The clk of system, this will affect period.
 * TODO: GET CLOCK DYNAMICLLY AND confirm J6 clock
*/
#define SYS_PCLK_HZ (400UL * HZ_PER_MHZ)

/**
 * @enum ddr_perf_monitor_num
 * Define max number of monitor in system.
 * TODO: Confirm monitor number in J6P & J6E
 */
enum ddr_perf_monitor_num {
	DDR0_MONITOR, /**< first monitor */
	DDR1_MONITOR, /**< second monitor */
	DDR2_MONITOR, /**< third monitor */
	DDR3_MONITOR, /**< forth monitor */
	DDR4_MONITOR, /**< fifth monitor */
	DDR5_MONITOR, /**< sixth monitor */
	DDR_MONITOR_CNT /**< the max number of monitor */
};

/**
 * @def PORT_NUM_PER_MONITOR
 * port num the monitor can use the same time
*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define PORT_NUM_PER_MONITOR (3U)
#else
#define PORT_NUM_PER_MONITOR (1U)
#endif



/**
 * @enum port_type
 * Define the port type of a specific monitor
 */
enum port_type {
	TYPE_0, /**< first port */
	TYPE_1, /**< second port */
	TYPE_2, /**< third port */
	TYPE_3, /**< forth port */
	TYPE_4, /**< fifth port */
	TYPE_5, /**< sixth port */
	TYPE_6, /**< seventh port */
	TYPE_7, /**< eighth port */
	TYPE_CNT /**< the max number of port */
};

/*
 * @raddr_tx_num: Read transactions number
 * @rdata_tx_num: Read data number
 * @raddr_st_cyc: The accumulated time when write requests are stalled. unit: aclk cycle
 * @ra2lstrd_lanency:
 *
 * @wa2bresp_latency: For a single read transaction, wa2bresp is defined as
 *		      the time from awvalid asserting to receiving the bvalid response.
 */

/**
* @struct port_data
* Store a ddr port's data
* @NO{S03E05C01}
*/
struct ddr_perf_port_data {
	uint32_t master_rid_cfg; /**< master read cfg */
	uint32_t raddr_tx_num; /**< Read transactions number */
	uint32_t rdata_tx_num; /**< Read data number */
	uint32_t raddr_st_cyc; /**< The accumulated time when write requests are stalled. unit: aclk cycle */
	uint32_t ra2lstrd_lanency;
	/**< For a single read transaction, ra2lstrd is defined as
	* the time from arvalid asserting to receiving the rlast response.
	*/
	uint32_t master_wid_cfg; /**< master write cfg */
	uint32_t waddr_tx_num; /**< Write transactions number */
	uint32_t wdata_tx_num; /**< Write data number */
	uint32_t waddr_st_cyc; /**< The accumulated time when write requests are stalled. unit: aclk cycle */
	uint32_t wa2bresp_latency;
	/**< For a single WRITE transaction, ra2lstrd is defined as
	* the time from awvalid asserting to receiving the bvalid response.
	*/
};

/**
* @struct ddr_perf_mon_data
* Stores a specific monitor data
* @NO{S03E05C01}
*/
struct ddr_perf_mon_data {
	uint64_t elapsed_time;
	/**< Pass time to start measure */
	struct ddr_perf_port_data pdata[PORT_NUM_PER_MONITOR];
	/**< Save port data */
	uint32_t enable_status;
	/**< Save ddr perf monitor's enable status */
	uint32_t rd_cmd_tx_num;
	/**< The number of read command */
	uint32_t wr_cmd_tx_num;
	/**< The number of write command */
	uint32_t mwr_cmd_tx_num;
	/**< The number of mask write command */
	uint32_t rdwr_switch_num;
	/**< The number of Read to Write and Write to Read bus-turn-around */
	uint32_t act_cmd_num;
	/**< The number of activitate command */
	uint32_t act_cmd_for_rd_tx_num;
	/**< The number of read activitate command */
	uint32_t war_hazardz_num;
	/**< The number of Write-after-Read collision */
	uint32_t raw_hazard_num;
	/**< The number of Read-after-Write collision */
	uint32_t waw_hazard_num;
	/**< The number of Write-after-Write collision */
	uint32_t precharge_cmd_tx_num;
	/**< the number of Precharge command; */
	uint32_t precharge_cmd_for_rdwr_tx_num;
	/**< The number of Precharge that is issued for Read or Write commands */
	uint32_t dfi_wr_data_cycles_num;
	/**< The number of write data beat transfer on the DFI interface going to DRAM */
	uint32_t dfi_rd_data_cycles_num;
	/**< The number of read data beat transfer on the DFI interface coming from DRAM */
	uint32_t cas_num;
	/**< The number of CAS command that is issued by the controller */
	uint32_t cas_ws_num;
	/**< The number of CAS-WS_RD/CAS-WS_WR/CAS-WS_FS that is issued by the controller */
	uint32_t cas_ws_off_num;
	/**< The number of CAS-WS_OFF that is issued by the controller */
	uint32_t cas_wck_sus_num;
	/**< The number of CAS_WCK_SUSPEND that is issued by the controller */
	uint32_t rfm_num;
	/**< The number of RFM that is issued by the controller */
	uint32_t ie_blk_hazard_num;
	/**< The number of BLock Address collision (Inline ECC) that happens in the controller */
	uint32_t refresh_num;
	/**< The number of Refresh command that is issued by the controller after initialization is complete */
	uint32_t crit_ref_num;
	/**< The number of critical Refresh command that is issued by the controller */
	uint32_t spec_ref_num;
	/**< The number of  speculative Refresh command that is issued by the controller */
	uint32_t bg_diff_num;
	/**< Different bank group number  between two continuous operation through CAM path */
	uint32_t selfref_mode_rank0_num;
	/**< The number of entire duration for which the controller stays in Self-Refresh mode of rank0 */
	uint32_t enter_selfref_rank0_num;
	/**< The number of entry into Self-Refresh mode for rank0 */
	uint32_t selfref_mode_rank1_num;
	/**< The number of entire duration for which the controller stays in Self-Refresh mode of rank1 */
	uint32_t enter_selfref_rank1_num;
	/**< The number of entry into Self-Refresh mode for rank1 */
};

/**
* @struct ddr_perf_mon_sample
* Stores the sample period and sample count defined by user.
* @NO{S03E05C01}
*/
struct ddr_perf_mon_sample {
	uint32_t period;
	/**< The sample time interval(us) defined by user, perf monitor will trigger
	* interrupt periodically at this time interval
	*/
	uint32_t count;
	/**< When sample data number bigger than this number, driver will
	* copy samples into user buffer, this number is defined by user.
	*/
};

/**
* @struct ddr_perf_mon_reg
* The offset and value of register to operate
* @NO{S03E05C01}
*/
struct ddr_perf_mon_reg {
	uint32_t offset; /**< The offset of register to operate(from base) */
	uint32_t value; /**< The value of register to write*/
};

/**
* @struct ddr_perf_mon_port_info
* The information of port
* @NO{S03E05C01}
*/
struct ddr_perf_mon_port_info {
	uint32_t idx; /**< port idx */
	uint32_t port_start;
	uint32_t port_sel;
	uint32_t read_low_bound;
	uint32_t read_up_bound;
	uint32_t write_low_bound;
	uint32_t write_up_bound;
};

/**
* @struct ddr_perf_mon_global_info
* The global information of ddr perf monitor
* @NO{S03E05C01}
*/
struct ddr_perf_mon_global_info {
	uint32_t enable;
	struct ddr_perf_mon_sample sample;
};

/**
* @struct ddr_perf_monitor
* Describe a specific ddr perf monitor
* @NO{S03E05C01}
*/
struct ddr_perf_monitor {
	// coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	struct platform_device *pdev; /**< Pointer of platform_device */
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct cdev cdev; /**< Char device of monitor */
	struct device *char_dev; /**< Pointer of monitor's char device */
	void __iomem *base; /**< The register base of this monitor */
	int32_t irq; /**< Virtual irq number requested */
	uint32_t index; /**< Index of perf monitor */
	dev_t devt; /**< Device number of char device */
	wait_queue_head_t wq_head; /**< Wait queue of read operation */
	struct devfreq_event_dev *edev; /**< Pointer of devfreq_event_dev */
	spinlock_t lock; /**< Lock to protect critical resource */
	atomic_t rec_cnt; /**< Count of record stored */
	uint32_t write_index;
	/**< Index of buffer to write, when reach the max count,
	* it will turn to 0 to start a new round.
	*/
	int dev_start; /**< Device run status */
	ktime_t ktime_start; /**< Time of sample start */
	struct ddr_perf_mon_sample sample; /**< Pointer of ddr_perf_mon_data */
	struct ddr_perf_mon_data*
		record_buffer; /**< Pointer of ddr_perf_mon_data */
	struct ddr_perf_mon_data*
		all_record; /**< Pointer of ddr_perf_mon_data */
	struct ddr_perf_mon_port_info
		port_info[TYPE_CNT]; /**< store all port information */
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	osal_mutex_t		mutex;	/* mutex protecting buffer */
	int 				opened_cnt; /* opened cnt */
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	pid_t				pid; /* pid */

#ifdef TIMER_TRIGGER
	struct timer_list timer;
	unsigned long timer_data;
#endif
};

#endif /* _DDR_PERF_MONITOR_H_ */
