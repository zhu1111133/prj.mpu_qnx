/** 
 * @file: hobot_ynr_ops.h
 * @
 * @NO{S090E01C01I}
 * @ASIL{B}
 * @Copyright (c) 2024 by horizon, All Rights Reserved. 
 */
/**
 * @file: hobot_ynr_ops.h
 * @
 * @NO{S09E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef HOBOT_YNR_OPS_H
#define HOBOT_YNR_OPS_H
#include "hobot_dev_ynr.h"

s32 ynr_open(struct vio_video_ctx *vctx, u32 rst_en);
s32 ynr_close(struct vio_video_ctx *vctx, u32 rst_en);
s32 ynr_start(struct vio_video_ctx *vctx);
s32 ynr_stop(struct vio_video_ctx *vctx);
s32 ynr_video_set_attr(struct vio_video_ctx *vctx, unsigned long arg);
void ynr_frame_work(struct vio_node *vnode);

void ynr_handle_interrupt(struct hobot_ynr_dev *ynr, u32 int_status);

void ynr_reference_worker(struct vio_subdev *vdev, struct vio_frame *frame);
s32 ynr_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type);

void ynr_set_recovery(struct vio_node *vnode);
#endif /*HOBOT_YNR_OPS_H*/
