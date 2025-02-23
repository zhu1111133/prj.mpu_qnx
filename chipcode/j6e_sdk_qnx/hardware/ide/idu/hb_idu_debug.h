/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_IDU_DEBUG_H
#define HB_IDU_DEBUG_H
#include "hb_idu_drv.h"
extern struct hb_dc_debug_priv *g_idu_debug[IDU_DEV_NUM];
struct dentry *hb_dc_create_debugfs(struct hb_dc_debug_priv *debug_priv, uint8_t id);
#endif
