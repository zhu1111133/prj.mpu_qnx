/**
 * @file regmap-ipc.h
 *
 * @NO{S18E15C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _REGMAP_IPC_H
#define _REGMAP_IPC_H

#if defined(REGMAP_QNX)
#else
#include <linux/device.h>
#include <linux/regmap.h>
#include <linux/fs.h>
#include <linux/list.h>
#include <linux/wait.h>
#include <linux/interval_tree.h>
#include <linux/kfifo.h>
#include <hb_ipc_interface.h>
#endif

#include <osal.h>

/**
 * @struct regmap_ipc_config
 * Describe config head of regmap ipc share memory
 * @NO{S18E15C01}
 */
struct regmap_ipc_config {
	volatile uint32_t entry_num;
	/**< total number of entry */
	volatile uint32_t active_idx;
	/**< which entry is active */
	volatile uint64_t send_count;
	/**< send count */
	volatile uint64_t receive_count;
	/**< receive count */
	volatile uint32_t reserved;
	/**< Reserve for future use */
	volatile uint32_t magic;
	/**< magic number */
};

/**
 * @struct regmap_ipc_entry
 * Describe the format for regmap entry, stored information for communication
 * @NO{S18E15C01}
 */
struct regmap_ipc_entry {
        volatile uint32_t                       addr;
        /**< (Physical) Address of operation
         * low 2 bit:
         * 00: read
         * 01: write
         * 10: update
         * 11: host done
         */
        volatile uint32_t                       value;
        /**< Value of operation, if read, is the buffer of read data;
             if write, is data to be wrote */
        volatile uint32_t                       mask;
        /**< When operation is update, is the mask of operation
         *   Host place operation result into mask.
         */
};

/**
 * @struct regmap_ipc_request_timestamp
 * Describe the format for timestamp, stored information for processing time
 * @NO{S18E15C01}
 */
struct regmap_ipc_request_timestamp {
	uint64_t send_count;
	/**< send count */
	uint64_t guest_request_sent;
	/**< guest request sent */
	uint64_t host_begin_handle;
	/**< host begin handle */
	uint64_t host_end_handle;
	/**< host end handle */
	uint64_t guest_receive_done;
	/**< guest receive done */
};

#define REGMAP_IPC_TIMESTAMP_SIZE (4U)

/**
 * @struct regmap_share_mem
 * Describe the format of regmap ipc share memory structure.
 * @NO{S18E15C01}
 */
struct regmap_share_mem {
	struct regmap_ipc_config config;
	/**< Config header of share memory */
	struct regmap_ipc_entry entry[];
	/**< Entry of share memory */
};

/**
 * @struct regmap_share_mem_debug_info
 * Describe the format of regmap ipc share memory debug information.
 * @NO{S18E15C01}
 */
struct regmap_share_mem_debug_info {
	struct regmap_ipc_request_timestamp timestamp[REGMAP_IPC_TIMESTAMP_SIZE];
	/**< Timestamp of share memory */
};

/**
* @struct regmap_ipc_core_data
* Contains the information of whole information of one method, e.g Acore to MCU
* @NO{S18E15C01}
*/
struct regmap_ipc_core_data {
	struct platform_device *pdev;
	/**< pointer of struct platform_device */
	osal_spinlock_t 			lock;
	/**< protect share mem header */
	struct regmap_share_mem		*share_mem;
	/**< Pointer of share memory */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct regmap_share_mem_debug_info *debug_info;
	/**< Pointer of share memory debug information */
	osal_spinlock_t __percpu 		*percpu_lock;
	/**< Lock for each cpu core */
	void __iomem *ipc_base;
	/**< Base regaddr of pl320 */
	uint32_t tx_chn_idx;
	/**< The offset of this tx channel in pl320 */
	uint32_t rx_chn_idx;
	/**< The offset of this rx channel in pl320 */
};

/**
 * @enum regmap_ipc_ops_type
 * The type of operation
 * @NO{S18E15C01}
 */
enum regmap_ipc_ops_type {
	REGMAP_OPS_READ		= 0,	/**< read data */
	REGMAP_OPS_WRITE 	= 1,	/**< write data */
	REGMAP_OPS_UPDATE 	= 2,	/**< update data */
};

/**
* @struct regmap_ipc_core_data
* Contains the information of whole information of one method, e.g Acore to MCU
* @NO{S18E15C01}
*/
struct regmap_ipc_per_dev_data {
	uint32_t addr;
	/**< The addr of reg */
	uint32_t size;
	/**< The length of reg */
};

#endif
