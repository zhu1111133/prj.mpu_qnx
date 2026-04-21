/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2024-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_vdsp_qnx.h
 *
 * @NO{S05E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2025 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef HOBOT_VDSP_QNX_H
#define HOBOT_VDSP_QNX_H

#if defined __QNX__

#include <mbox_os.h>
#include <hobot_remoteproc_compat_qnx.h>

int vdsp_resmgr_main();
void vdsp_dev_notify_trigger(struct file *filp);

extern const struct attribute_group vdsp_ctrl_attr_group;
extern struct platform_driver hobot_vdsp_driver;

#endif

#endif
