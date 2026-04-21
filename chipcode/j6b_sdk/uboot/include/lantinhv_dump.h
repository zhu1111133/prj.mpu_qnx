/*
 * Copyright (C) 2023 Hobot Incorporated - hobot.ai
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 */
#ifndef __LANTINHV_DUMP_H
#define __LANTINHV_DUMP_H

struct lantinhv_log_cfg {
	uint64_t base;  /* memory-region 基地址 */
	uint64_t size;  /* memory-region 总大小 */

	uint64_t log_paddr;
	uint32_t log_size;

	uint64_t vcpu_context_paddr;
	uint32_t vcpu_context_size;
};

int32_t lantinhv_dump_get_vcpu_context(uint8_t **buf_addr, uint32_t *len);
int32_t lantinhv_dump_get_log(uint8_t **buf_addr, uint32_t *len);

#endif
