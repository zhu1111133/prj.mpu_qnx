//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef VDSP_INTERNAL_H
#define VDSP_INTERNAL_H

#include <stdint.h>
#include <pthread.h>
#include <logging.h>
#include "utils/rb_tree.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define VDSP0_IDX				(0)
#define VDSP1_IDX				(1)
#define VDSP_NUM				(2)

/**
 * @struct vdsp_mgr_ctx_t
 * Define the descriptor of vdsp management ctx.
 * @NO{S05E06C01U}
 */
typedef struct vdsp_mgr_ctx_t {
	int32_t dsp_id;				/**< the vdsp id.*/
	int32_t vdsp_fd;			/**< the open vdsp fd.*/
	int32_t open_cnt;			/**< the manager ctx open count.*/
	int32_t ref_cnt;			/**< the manager ctx reference count.*/
	vdsp_rb_tree_root_t vdsp_rbtree_root;	/**< rbtree root.*/
} vdsp_mgr_ctx_t;

// #define DEBUG

#ifdef DEBUG
#define VDSP_FMT(fmt) "%s:%s-%d: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGE(fmt, ...)  printf(VDSP_FMT(fmt), LOG_TAG, __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGI(fmt, ...)  printf(VDSP_FMT(fmt), LOG_TAG, __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGW(fmt, ...)  printf(VDSP_FMT(fmt), LOG_TAG, __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGD(fmt, ...)  printf(VDSP_FMT(fmt), LOG_TAG, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define VDSP_FMT(fmt) "%s-%d: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGE(fmt, ...)  pr_err(VDSP_FMT(fmt), __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGI(fmt, ...)  pr_info(VDSP_FMT(fmt), __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGW(fmt, ...)  pr_warn(VDSP_FMT(fmt), __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_ALOGD(fmt, ...)  pr_debug(VDSP_FMT(fmt), __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* VDSP_INTERNAL_H */
