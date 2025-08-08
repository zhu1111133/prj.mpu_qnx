/**
 * @file hb_hbm_firewall.c
 *
 * @NO{S06E05C12}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <string.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include "include/hb_hbm_firewall.h"
#include "include/hb_hbm_parser.h"

#define STUB
#ifdef STUB
extern uint64_t par_region_start_addr;
extern uint64_t inst_region_start_addr;
extern uint64_t total_inst_size;
extern uint64_t current_par_addr;
extern uint64_t current_inst_addr;
#define SZ_512M            0x20000000
#define phys_to_virt(x) (x)

#endif

void bpu_model_protect_enable(void)
{
	//mmio_write_32(REG_SECURITY_CTRL_REG_BPU_MODEL_PROT_ENABLE, 0x1);
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Disable the bpu model protect
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_model_protect_disable(void)
{
	//mmio_write_32(REG_SECURITY_CTRL_REG_BPU_MODEL_PROT_ENABLE, 0x0);
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Set the normal firewall range
 *
 * @param[in out] region_addr: firewall regions start addr
 * @param[in out] region_end: firewall regions end addr
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t set_normal_firewall(uint64_t region_addr, uint64_t region_end)
{
    (void)region_addr;
    (void)region_end;
    return 0;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Set the bpu protect object
 *
 * @param[in] inst_size:
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void set_bpu_protect(uint64_t inst_size)
{
    uint64_t start, size;
	total_inst_size += inst_size;
	get_ddr_size_and_start(&start, &size, NULL);
	set_bpu_model_start_addr(start + size + SZ_512M - total_inst_size - start);
	set_bpu_model_end_addr(size + SZ_512M);
	if (current_inst_addr == (uint64_t)phys_to_virt(inst_region_start_addr))
		bpu_model_protect_enable();
    return;
}


