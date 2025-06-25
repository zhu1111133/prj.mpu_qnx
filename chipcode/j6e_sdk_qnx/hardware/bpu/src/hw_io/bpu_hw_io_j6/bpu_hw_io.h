/*
 * Copyright (C) 2023 Horizon Robotics
 *
 * Zhang Guoying <guoying.zhang horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */
#ifndef __BPU_HW_IO_H__
#define __BPU_HW_IO_H__
#include "bpu_core.h"
#include "bpu_tmu_reg.h"

#define BPU_PRIO_NUM			(3u)
#define BPU_TASK_SIZE				(2048u)
#define TASK_MAX_DEPTH			(64u)
#define PRIO_ID_MASK	((uint32_t)0x3FF)
#define PRIO_ID_SHIFT	(10)
#define HW_ID_MAX				0x03FF
#define J6_BPU_IPC_CTRL_SIZE         (0x80)/**< num_chans = 1, num_bufs = 2*/
uint32_t bpu_core_reg_read(const bpu_core_hw_inst_t *core, uint32_t offset);
void bpu_core_reg_write(const bpu_core_hw_inst_t *core,
		uint32_t offset, uint32_t val);
int32_t bpu_load_fw(bpu_core_hw_inst_t *core);

static uint32_t inline bpu_lower32(uint64_t val)
{
	return (uint32_t)(val & 0xFFFFFFFFU);
}

static uint32_t inline bpu_upper32(uint64_t val)
{
	return (uint32_t)((val >> 32) & 0xFFFFFFFFU);
}

int32_t bpu_ipc_init(bpu_core_hw_inst_t *core);
int32_t bpu_ipc_get_instance_num(struct bpu_core *core);
int bpu_hw_io_init(void);
void bpu_hw_io_exit(void);
int32_t bpu_ipc_probe(void);

#endif
