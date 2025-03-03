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

#include <osal.h>

extern int32_t hb_reboot_reason_probe(struct platform_device *pdev);
int32_t reboot_ipc_qga_probe(struct platform_device *pdev);