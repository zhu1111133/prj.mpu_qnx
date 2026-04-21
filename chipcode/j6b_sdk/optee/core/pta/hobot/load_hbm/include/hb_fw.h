/*
 * hb_diag.h --- Horizon Diag SIP Header
 *
 * Copyright (C) 2022, Horizon.AI, all rights reserved.
 * Author: Zhaohui Shi <zhaohui.shi@horizon.ai>
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef HB_DT_BINDINGS_FW_H
#define HB_DT_BINDINGS_FW_H

/**
 * J6E master ID: https://horizonrobotics.feishu.cn/sheets/shtcn9nj4bXBMChmEwVNqxD0ZLh
 */

#define MFW_DISABLE_NONSEC_READ			0x01
#define MFW_DISABLE_NONSEC_WRITE		0x02

/* CPUSYS */
#define MASTER_ID_CORESIGHT_CMN                                     0xEB
#define MASTER_ID_GICD0                                             0xEC
#define MASTER_ID_MSI_GEN                                           0xEF
#define MASTER_ID_DSU0_CORE0                                        0xF0
#define MASTER_ID_DSU0_CORE1                                        0xF1
#define MASTER_ID_DSU0_CORE2                                        0xF2
#define MASTER_ID_DSU0_CORE3                                        0xF3
#define MASTER_ID_DSU1_CORE4                                        0xF4
#define MASTER_ID_DSU1_CORE5                                        0xF5

/* AON SYS */
#define MFW_MASTER_ID_MSTAR			0x02
#define MFW_MASTER_ID_BIFSPI0			0x03
#define MFW_MASTER_ID_BIFSPI1			0x04
#define MFW_MASTER_ID_DMA			0x05
#define MFW_MASTER_ID_ETH0			0x06

/* PERI SYS */
#define MFW_MASTER_ID_CSIGHT			0x08
#define MFW_MASTER_ID_PCIE			0x09
#define MFW_MASTER_ID_ETH1			0x0a
#define MFW_MASTER_ID_EMMC0			0x0b
#define MFW_MASTER_ID_EMMC1			0x0c
#define MFW_MASTER_ID_DMA1			0x0d
#define MFW_MASTER_ID_SPACC			0x0e

/* Camera SYS */
#define MFW_MASTER_ID_IAR0			0x10
#define MFW_MASTER_ID_IAR1			0x11
#define MFW_MASTER_ID_CIM			0x12
#define MFW_MASTER_ID_ISP0			0x14
#define MFW_MASTER_ID_IPU0			0x15
#define MFW_MASTER_ID_PYD0			0x16
#define MFW_MASTER_ID_MSTAR2			0x17
#define MFW_MASTER_ID_ISP1			0x18
#define MFW_MASTER_ID_IPU1			0x19
#define MFW_MASTER_ID_PYD1			0x1a
#define MFW_MASTER_ID_MSTAR3			0x1b

/* Video SYS */
#define MFW_MASTER_ID_CODEC			0x20
#define MFW_MASTER_ID_MJPEG			0x21

/* CV SYS */
#define MFW_MASTER_ID_OF			0x24
#define MFW_MASTER_ID_VDSP0			0x25
#define MFW_MASTER_ID_VDSP1			0x26

/* BPU SYS0 */
#define MFW_MASTER_ID_BPU0_D			(0x31)
#define MFW_MASTER_ID_BPU0_I			(0x32)
#define MFW_MASTER_ID_BPU1_D			(0x39)
#define MFW_MASTER_ID_BPU1_I			(0x3a)

#define MASTER_ID_TO_MASK(id)			(1UL << id)

#define HB_SIP_FW_LOCK               (0x01)

#ifndef __ASSEMBLER__


#include <stdint.h>

#define HB_FW_MAX_MASTERS  256
#define HB_FW_MAX_IDREMAP  31

/**
 * @brief hb_fw_region
 *
 * @memberof master_read_disable/master_read_disable
 * master_xx_disable[i] = i, means disable master i
 * master_xx_disable[i] = 256, means enable master i
 */
struct hb_fw_region {
	uintptr_t region_addr;
	uintptr_t region_end;
	uint32_t security_cfg;
	uint32_t master_read_disable[HB_FW_MAX_MASTERS];
	uint32_t master_write_disable[HB_FW_MAX_MASTERS];
	uint16_t id_remap;
} __attribute__((__packed__)) __attribute__((__aligned__(sizeof(uint64_t))));

#define HB_SIP_FW_VERSION_MAGIC          0xdead0000
#define HB_SIP_FW_VERSION_MASK           0xffff0000

#define HB_SIP_FW_VERSION_MINOR(minor)   ((ver) & 0xff)
#define HB_SIP_FW_VERSION_MAJOR(major)   (((ver) >> 8) & 0xff)
#define HB_SIP_FW_CURRENT_VERSION         (0xdead0001)

#endif


/**
 * @x0: function id
 * @x1: command
 * @x2~@x7:  parameters
 */
#define HB_SIP_FW                    0x82000102

/**
 * x1: Get firewall services version
 *
 * return: a0: status, a1: version
 */
#define HB_SIP_FW_VERSION            0x00000000

/**
 * x1: Get firewall region count
 *
 * return: a0: status, a1: total count
 */
#define HB_SIP_FW_REGION_COUNT       0x00000001

/**
 * x1: Get a firewall region
 * @x2: region index
 * @x3: struct hb_fw_region phys address
 *
 * return: a0: status, a1: reg[31:0], a2: reg[63:32]
 */
#define HB_SIP_FW_REGION_GET         0x00000002

/**
 * x1: Set firewall region
 * @x2: lock region, 0: don't lock, lock otherwise
 * @x3: reg index
 *
 * return: a0: status, a1: return value
 */
#define HB_SIP_FW_PROTECT_REGION     0x00000003

/**
 * x1: clear a firewall region
 * @x2:region index
 *
 * return: a0: status
 */
#define HB_SIP_FW_CLEAR_REGION     0x00000004

#endif
