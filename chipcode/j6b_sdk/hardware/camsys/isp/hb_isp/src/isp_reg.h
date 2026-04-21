/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_REG_H__
#define __ISP_REG_H__ /*PRQA S 0603*/

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define ISP_REG_PIPE_LINE_FRONTEND_0 0x0000c

#define ISP_REG_TOP_0_WIDTH 0x0e010
#define ISP_REG_TOP_1_HEIGHT 0x0e014

#define ISP_REG_PIPE_BYPASS_OFFSET 0x0e040u
#define ISP_REG_PIPE_RAW_BYPASS_OFFSET 0x0e044u

#define ISP_REG_PIPE_AWB_POSTION 0x0e04c
#define ISP_REG_PIPE_HIST_POSTION 0x0e050

#define ISP_REG_VIDEO_TEST_GEN_0 0x0e160

#define ISP_REG_OUT_FORMAT_AXI_OUTPUT1 0x0e720
#define ISP_REG_OUT_FORMAT_AXI_OUTPUT2 0x0e728
#define ISP_REG_OUT_FORMAT_AXI_OUTPUT3 0x0e730

#define ISP_REG_OUT_FORMAT_OUTPUT1 0x0e738u
#define ISP_REG_OUT_FORMAT_OUTPUT2 0x0e740u
#define ISP_REG_OUT_FORMAT_OUTPUT3 0x0e748u

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
