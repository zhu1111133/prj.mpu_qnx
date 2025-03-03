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
#ifndef __BPU_FW_LOAD_H__
#define __BPU_FW_LOAD_H__


void setup_fw_addr(bpu_core_hw_inst_t *core_inst, struct bpu_core_hp *core_hp, uint32_t split_pos);
void bc_reg_init(struct bpu_core_hp *core_hp);
void bc_rst_assert(struct bpu_core_hp *core_hp);
void bc_rst_deassert(struct bpu_core_hp *core_hp);
int32_t load_fw_to_core(bpu_core_hw_inst_t *core_inst, struct bpu_core *core,
	struct bpu_core_hp *core_hp);

#endif
