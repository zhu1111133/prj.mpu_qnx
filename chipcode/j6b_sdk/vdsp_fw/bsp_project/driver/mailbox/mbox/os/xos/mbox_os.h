/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file mbox_os.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifndef MBOX_OS_H
#define MBOX_OS_H

#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <xtensa/xos.h>

#include "mbox_platform.h"

// #define DEBUG
/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_err(fmt, ...)		printf("mbox-drv: [DSP%u] %s()[%d] error: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_warn(fmt, ...)		printf("mbox-drv: [DSP%u] %s()[%d] warn: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_info(fmt, ...)		printf("mbox-drv: [DSP%u] %s()[%d] info: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_dbg(fmt, ...)		printf("mbox-drv: [DSP%u] %s()[%d] debug: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
#else
#define mbox_dbg(fmt, ...)
#endif

#ifndef BIT
#define BIT(n)			(1ul << n)
#endif /*BIT*/

struct user_chan_cfg;
int32_t os_mbox_open_chan(uint8_t ipcm_id, uint8_t chan_id, struct user_chan_cfg *ucfg);
int32_t os_mbox_close_chan(uint8_t ipcm_id, uint8_t chan_id);
int32_t os_mbox_send(uint8_t ipcm_id, uint8_t chan_id, void *data);
int32_t os_mbox_flush(uint8_t ipcm_id, uint8_t chan_id, uint32_t timeout);
int32_t os_mbox_init(void);
void os_mbox_deinit(void);

static inline uint32_t os_read_register(uint8_t *addr)
{
	return (*(volatile uint32_t *)(addr));
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	*(volatile uint32_t *)(addr) = (val);
}

#endif /*MBOX_OS_H*/
