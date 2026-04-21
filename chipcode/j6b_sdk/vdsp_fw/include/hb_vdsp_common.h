/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_common.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef HB_VDSP_COMMON_H
#define HB_VDSP_COMMON_H

#include <stdint.h>
#include <sys/time.h>
#include <xtensa/xos.h>
#include <xtensa/xos_common.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define HB_THREAD_STACK_SIZE_0				(XCHAL_TOTAL_SA_SIZE + 0x400)
#define HB_THREAD_STACK_SIZE_1				(XOS_STACK_MIN_SIZE + 0x10000)

#define VDSP_WAITI_TIME						(5)

/* error code */
#define VDSP_OK							(0)
#define VDSP_ERR_INVALID_PARAMS					(-1)
#define VDSP_ERR_FAULT						(-2)
#define VDSP_ERR_TIMEOUT					(-3)

struct thread_cxt_s {
	XosThread th;
	const char *th_name;
	int32_t (*th_func)(void *arg, int32_t data);
	int8_t prio;
	uint8_t stack_track;
	uint8_t stack[HB_THREAD_STACK_SIZE_1] __attribute__((aligned(8)));
};

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief Enable stack trace.
 *
 * @param[in] stack: stack address
 * @param[in] cnt: stack size
 *
 * @retval "0": successful
 * @retval XOS_ERR_INTERNAL_ERROR: internal error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_enable_stack_track(uint8_t * stack, uint32_t cnt);

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief Initialize platform environment.
 *
 * @retval "0": successful
 * @retval XOS_ERR_INTERNAL_ERROR: internal error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_platform_init(void);

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define __DECLARE_UNIQUE_VAR(x, y) x##y
#define _DECLARE_UNIQUE_VAR(x, y) __DECLARE_UNIQUE_VAR(x, y)
void __setup_check(const char *str, void (*fn)(char *));
#define __setup(str, fn) __attribute__((constructor(101)))              \
    static void _DECLARE_UNIQUE_VAR(fn, __LINE__)() { __setup_check(str, fn); }

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_VDSP_COMMON_H */
