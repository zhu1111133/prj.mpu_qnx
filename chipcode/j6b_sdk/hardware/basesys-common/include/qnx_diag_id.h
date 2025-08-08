/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: junhui.wang<junhui.wang@horizon.cc>
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *  Author: jiahua.zhang<jiahua.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef HOBOT_DIAG_ID_QNX_H_
#define HOBOT_DIAG_ID_QNX_H_


/** @brief Autogen:typedef_ModuleId_QNX */
typedef enum {
    ModuleDiag_APPStart = 0x1000,        /*4096 Don't change this enum!!!*/
    ModuleId_APPInitrc = 0x1001,        /*4097 For Initrc */
    ModuleDiag_APPMax = 0x1FFF,
}Hobot_ModuleId_QNX;

#endif /*ifndef HOBOT_DIAG_ID_QNX_H_*/
