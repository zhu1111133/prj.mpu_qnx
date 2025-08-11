/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef HB_VDSP_CONFIG_H
#define HB_VDSP_CONFIG_H

#include "hb_hardware_cfg.h"

#define CORE_COM_TX_RX_BUFFER_NUM       (16U)
#define CORE_COM_TX_RX_PAYLOAD_SIZE     (240U)
#define CORE_COM_TX_RX_HEADER_SIZE      (16)
#define CORE_COM_VRING_ALIGN            (16)

#define VDSP_SYSTEM_RAM_BASE_ADDR       (VDSP_RESERVED_IOVA_DDR)
#define VDSP_SYSTEM_TCM_BASE_ADDR       (VDSP_TCM_BASE_DEV_ADDR)

#define ARM_VDSP_DDR_BASE_ADDR          (ARM_RESERVED_PA_DDR)
#define ARM_VDSP_DDR_SIZE               (ARM_RESERVED_SIZE)
#define ARM_VDSP_TCM_BASE_ADDR          (VDSP_TCM_BASE_ADDR)
#define ARM_VDSP_TCM_SIZE               (VDSP_TCM_SIZE)

#define VDSP_ARM_ADDR_OFFSET			0

#define CORE_COM_SHMEM_BASE_A_SIDE ((VDSP_IPC_MEM_ADDR_ACORE) + (VDSP_ARM_ADDR_OFFSET))	//vdsp0

#endif
