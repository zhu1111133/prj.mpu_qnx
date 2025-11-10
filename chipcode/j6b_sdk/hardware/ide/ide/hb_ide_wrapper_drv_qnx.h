/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDE_WRAPPER_DRV_QNX_H
#define HB_IDE_WRAPPER_DRV_QNX_H
#include "hb_ide_wrapper_drv.h"

int32_t ide_wrapper_probe_os(struct platform_device *pdev);
int32_t ide_wrapper_remove(struct platform_device *pdev);

#endif
