/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */


/*
 * hobot J6 processor with ARMv8
 */

#ifndef __BOARD_H_INCLUDED
#define __BOARD_H_INCLUDED

#include "hobotj6x.h"

#define HOBOT_DEBUG_PORT               (HOBOT_J6X_DEBUG_PORT)
#define HOBOT_BOARD_NAME               (HOBOT_J6X_BOARD_NAME)

#define HOBOT_SDRAM_BASE               (HOBOT_J6X_SDRAM_ADDR_0)
#define HOBOT_STARTUP_SDRAM_SIZE       (HOBOT_J6X_SDRAM_SIZE_0)

#define HOBOT_GICD_ADDR                (HOBOT_J6X_GICD_ADDR)
#define HOBOT_GICR_ADDR                (HOBOT_J6X_GICR_ADDR)

#define HOBOT_NUM_CPUS                 (HOBOT_J6X_NUM_CPUS)

#define HOBOT_RESERVE_RAM
#define MEM_REGION_NAME_SIZE (32)

typedef struct {
    paddr_t  base;
    unsigned irq;
} dev_info_t;

struct mem_region {
    paddr_t paddr;
    size_t  size;
    char name[MEM_REGION_NAME_SIZE];
};

#ifdef  HOBOT_RESERVE_RAM
#define HOBOT_RESERVE_RAM_SIZE          (32U)
#define MAX_RAM_REGIONS 16UL
#define SCI_BOOT_FLAGS_BASE 0xa0000000

enum atf_partition_running_type {

	/*! Hypervisor running type. */
	HB_ATF_RUNNING_TYPE_HYPER = 0,
	/*! Partition running type. */
	HB_ATF_RUNNING_TYPE_PARTITION,
	/*! This type for J6E. */
	HB_ATF_RUNNING_TYPE_J6E,
	/*! Max terminator. */
	HB_ATF_RUNNING_TYPE_MAX,
};
struct j6_ddr_info {
	uint64_t start;            /**< ddr start address */
	uint64_t size;             /**< ddr size */
	uint32_t info;        /**< ddr infomation bit[0~7] ddr vendor bit[8~15] ddr type bit[16~31] ddr freq*/
	uint32_t other;
};
struct sci_boot_flags {

	union {
		struct {
			uint64_t magic; /**< boot flags magic */
			uint64_t partition_offset; /**< partition offset */
			enum atf_partition_running_type run_mode;
			uint64_t bl32_entry;
			uint64_t bl33_entry;
			uint64_t dtb_entry;
			uint64_t bl32_entry_alt;
			struct j6_ddr_info ddr_bank[MAX_RAM_REGIONS];
			uint32_t scmi_shm_base;
			uint32_t scmi_shm_size;
		};
		uint32_t reserved1[0x200 / 4];
	};
} __attribute__((__aligned__(8)));

//extern struct mem_region mem_rsvd[HOBOT_RESERVE_RAM_SIZE];
extern struct mem_region ram_rgns[MAX_RAM_REGIONS];
#endif

extern struct callout_rtn reboot_psci_smc;

extern uint32_t aarch64_midr(void);
extern uint32_t aarch64_mpidr(void);

//extern char *hobot_machine_string;
//extern unsigned long cpu_freq;
//extern void init_board_early(void);

#endif /* __BOARD_H_INCLUDED */
