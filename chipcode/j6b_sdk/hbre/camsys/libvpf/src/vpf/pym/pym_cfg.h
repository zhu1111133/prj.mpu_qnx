//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#ifndef __HBN_PYM_CFG_INTERFACE_H__
#define __HBN_PYM_CFG_INTERFACE_H__

#include <stdint.h>
#include "hbn_pym_cfg.h"


#define MAX_FRAME_NUM 8u
#define MAX_SHADOW_NUM 8u

#define MAX_BL_NUM 5u

#define PYM_MIN_HEIGHT 32u
#define PYM_MIN_WIDTH 32u
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define PYM_MAX_HEIGHT 4096u
#define PYM_MAX_WIDTH 4096u
#else
#define PYM_MAX_HEIGHT 5696u
#define PYM_MAX_WIDTH 5696u
#endif
#define PYM_SUFFIX_HB_MAX 152u
#define PYM_SUFFIX_HB_MIN 16u
#define PYM_PREFIX_HB_MAX 2u
#define PYM_PREFIX_HB_MIN 0u
#define PYM_SUFFIX_VB_MAX 20u
#define PYM_SUFFIX_VB_MIN 0u
#define PYM_PREFIX_VB_MAX 2u
#define PYM_PREFIX_VB_MIN 0u

#define DEF_PIX_NUM_BF_SOL 2
#define DEF_SUFFIX_HB 100
#define DEF_PREFIX_HB 2
#define DEF_SUFFIX_VB 10
#define DEF_PREFIX_VB 0
#define DEF_BL_MAX_EN 5

#define PYM_STEP_PREC 16u
#define PYM_STEP_PREC_SIZE 65535
#define PYM_SIZ_DIVIDE_2 2u
#define PYM_SIZ_DIVIDE_16 16u

#define PYM_DS_ROI_CFG_SEL_MAX 2u
#define PRE_INT_0_SET 0
#define PRE_INT_1_SET 1
#define PRE_INT_2_SET 2
#define PRE_INT_3_SET 3
#define PRE_INT_4_SET 4
#define PRE_INT_5_SET 5
#define PRE_INT_6_SET 6
#define PRE_INT_7_SET 7
#define PYM4_HW_ID 4u
#define PYM_MAX_HW_ID 6u

#define PYM_MAX_TIMEOUT 10000u
#define PYM_MAX_BUF_NUM 64u
#define PYM_MAX_ADJUST_SRC_BUFFER_NUM 16u

#define PYM_SIGIB_IN_TYPE_DEFAULT_VAL 0u    //0x0 8bit; 0x1 10bit; 0x2 12bit
#define PYM_SIGIB_OUT_TYPE_DEFAULT_VAL 0u

#define SIGIB_PYM0_BL_MAX_LAYER 4u
#define SIGIB_PYM0_DS_MAX_LAYER_MASK 0x1Fu

#define SIGIB_PYM4_BL_MAX_LAYER 3u
#define SIGIB_PYM4_DS_MAX_LAYER_MASK 0x7u

#define PYM_SIGIB_10BIT_FORMAT 1u
#define PYM_SIGIB_12BIT_FORMAT 2u
int32_t pym_node_parser_config(const void *root, pym_cfg_t *pym_cfg);
#endif //__HBN_PYM_CFG_INTERFACE_H__
