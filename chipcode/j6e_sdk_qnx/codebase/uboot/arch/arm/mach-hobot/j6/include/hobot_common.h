// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Linaro Limited
 */

#ifndef __HOBOT_BOARD_H__
#define __HOBOT_BOARD_H__

uint64_t hb_board_get_usable_ram_top(void);
void *hb_get_fdt_addr(void);
void memdump_userdata(void);
void eval_memdump(void);
#endif /* __HOBOT_BOARD_H__ */
