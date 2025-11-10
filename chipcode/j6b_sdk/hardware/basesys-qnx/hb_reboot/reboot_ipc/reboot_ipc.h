/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: reboot_ipc.h
 * @NO{S15E05C01}
 * @ASIL{B}
 */
#ifndef __REBOOT_IPC_H__
#define __REBOOT_IPC_H__

#include <osal.h>

int32_t reboot_ipc_qga_probe(struct platform_device *pdev);

#endif