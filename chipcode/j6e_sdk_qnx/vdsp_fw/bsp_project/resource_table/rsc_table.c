/*
 * Copyright (c) 2014, Mentor Graphics Corporation
 * All rights reserved.
 * Copyright (c) 2015 Xilinx, Inc. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of Mentor Graphics Corporation nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* This file populates resource table for BM remote
 * for use by the Linux Master */
#include "buildinfo.h"
#include "platform/j6/rpmsg_platform.h"
#include "hb_hardware_cfg.h"
#include "rsc_table.h"
#include "rsc_config.h"

/*
* Interpretation of QACwarning:
* This is third-party open source code
*/

/* Place resource table in special ELF section */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define HB_SECTION_T(S)          __attribute__((__section__(#S)))
#define HB_RESOURCE              HB_SECTION_T(.resource_table)
#define HB_IPCMEM                HB_SECTION_T(.ipcmem)

#define RPMSG_IPU_C0_FEATURES        (1U)

/* VirtIO rpmsg device id */
#define VIRTIO_ID_RPMSG_             (7U)

/* Remote supports Name Service announcement */
#define VIRTIO_RPMSG_F_NS            (0)

#define NUM_VRINGS                   (0x02)
//#define VRING_ALIGN                (CORE_COM_VRING_ALIGN)
#define RING_TX                      (CORE_COM_SHMEM_BASE_A_SIDE)
#define RING_RX                      (RING_TX+VRING_SIZE)
#define VRING_NUM                    (CORE_COM_TX_RX_BUFFER_NUM)
/*#define SHMEM_LEN ((CORE_COM_TX_RX_BUFFER_NUM*CORE_COM_TX_RX_DESC_SIZE)*2)+ \
					((CORE_COM_TX_RX_BUFFER_NUM*(CORE_COM_TX_RX_HEADER_SIZE+CORE_COM_TX_RX_PAYLOAD_SIZE))*2)
*/
#define SHMEM_LEN (VRING_SIZE*2)+ \
						((CORE_COM_TX_RX_BUFFER_NUM*(CORE_COM_TX_RX_HEADER_SIZE+CORE_COM_TX_RX_PAYLOAD_SIZE))*2)

#define NUM_TABLE_ENTRIES           (5U)

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
const struct remote_resource_table HB_RESOURCE resources = {
	/* Version */
	1,

	/* NUmber of table entries */
	NUM_TABLE_ENTRIES,
	/* reserved fields */
	{0x0, 0x0,},

	/* Offsets of rsc entries */
	{
	 //offsetof(struct remote_resource_table, rproc_mem),
	 offsetof(struct remote_resource_table, rproc_version),
	 offsetof(struct remote_resource_table, fw_chksum),
	 offsetof(struct remote_resource_table, ddr_devmem),
	 offsetof(struct remote_resource_table, tcm_devmem),
	 offsetof(struct remote_resource_table, rpmsg_vdev),
	 0,
	 0,
	 0,
	},

	{(uint32_t)RSC_VERSION, VDSP_VERSION, COMPILE_TIME, GIT_SHA_ID},
	//{RSC_RPROC_MEM, CORE_COM_SHMEM_BASE_A_SIDE, CORE_COM_SHMEM_BASE_A_SIDE, SHMEM_LEN, 0},

	/* firmware checksum */
	{(uint32_t)RSC_FW_CHKSUM, "sha256", {0}},
	/* ddr devmem entry */
	{(uint32_t)RSC_DEVMEM, VDSP_SYSTEM_RAM_BASE_ADDR, ARM_VDSP_DDR_BASE_ADDR, ARM_VDSP_DDR_SIZE, 0, 0, "ddr devmem"},

	/*tcm devmem entry */
	{(uint32_t)RSC_DEVMEM, VDSP_SYSTEM_TCM_BASE_ADDR, ARM_VDSP_TCM_BASE_ADDR, ARM_VDSP_TCM_SIZE, 0, 0, "tcm devmem"},

	/* Virtio device entry */
	{
	 (uint32_t)RSC_VDEV, VIRTIO_ID_RPMSG_, 0, RPMSG_IPU_C0_FEATURES, 0, (CORE_COM_TX_RX_HEADER_SIZE+CORE_COM_TX_RX_PAYLOAD_SIZE), 0, 0,
	 NUM_VRINGS, {0, 0},
	},

	/* Vring rsc entry - part of vdev rsc entry */
	{RING_TX, VRING_ALIGN, VRING_NUM, 1, VRING_SIZE, 0},
	{RING_RX, VRING_ALIGN, VRING_NUM, 2, VRING_SIZE, 0},
};
