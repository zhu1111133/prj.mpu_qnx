/**
 * @file: hobot_stitch_ops.h
 * @
 * @NO{S09E04C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_STITCH_OPS_H
#define HOBOT_STITCH_OPS_H
#include "hobot_dev_stitch.h"

struct stitch_cfg_word {
	union {
		u32 data;
		struct {
			u32 direct:2;
			u32 roi_h:13;
			u32 roi_w:13;
			u32 uv_en:1;
			u32 mode:3;
		}bites;
	}word0;

	union {
		u32 data;
		struct {
			u32 y_src0_addr;
		}bites;
	}word1;

	union {
		u32 data;
		struct {
			u32 y_src1_addr;
		}bites;
	}word2;

	union {
		u32 data;
		struct {
			u32 uv_src0_addr;
		}bites;
	}word3;

	union {
		u32 data;
		struct {
			u32 uv_src1_addr;
		}bites;
	}word4;

	union {
		u32 data;
		struct {
			u32 y_dst_addr;
		}bites;
	}word5;

	union {
		u32 data;
		struct {
			u32 uv_dst_addr;
		}bites;
	}word6;

	union {
		u32 data;
		struct {
			u32 alpha_addr;
		}bites;
	}word7;

	union {
		u32 data;
		struct {
			u32 beta_addr;
		}bites;
	}word8;

	union {
		u32 data;
		struct {
			u32 y_src1_stride:16;
			u32 y_src0_stride:16;
		}bites;
	}word9;

	union {
		u32 data;
		struct {
			u32 uv_src1_stride:16;
			u32 uv_src0_stride:16;
		}bites;
	}word10;

	union {
		u32 data;
		struct {
			u32 uv_dst_stride:16;
			u32 y_dst_stride:16;
		}bites;
	}word11;

	union {
		u32 data;
		struct {
			u32 margin_inv:16;
			u32 margin:16;
		}bites;
	}word12;

	union {
		u32 data;
		struct {
			u32 config_flag0:8;
			u32 src0_sel:2;
			u32 src1_gain_y:11;
			u32 src0_gain_y:11;
		}bites;
	}word13;

	union {
		u32 data;
		struct {
			u32 config_flag1:8;
			u32 src1_sel:2;
			u32 src1_gain_u:11;
			u32 src0_gain_u:11;
		}bites;
	}word14;

	union {
		u32 data;
		struct {
			u32 config_flag2:8;
			u32 reserve3:2;
			u32 src1_gain_v:11;
			u32 src0_gain_v:11;
		}bites;
	}word15;
};

s32 sth_open(struct vio_video_ctx *vctx, u32 rst_en);
s32 sth_close(struct vio_video_ctx *vctx, u32 rst_en);
void sth_handle_interrupt(struct hobot_stitch_dev *sth, u32 status);
s32 sth_set_init_attr(struct vio_video_ctx *vctx, unsigned long arg);
s32 sth_get_init_attr(struct vio_video_ctx *vctx, unsigned long arg);
s32 sth_set_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg);
s32 sth_set_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg);
s32 sth_cfg_buffer_alloc(struct hobot_stitch_dev *sth, struct sth_cfg_buf* cfg_buf);
void sth_cfg_buffer_free(struct hobot_stitch_dev *sth, struct sth_cfg_buf* cfg_buf);
void sth_judge_triger_worker(struct vio_subdev *vdev, struct vio_frame *frame);
s32 sth_generate_cfg_word(struct stitch_subnode *subnode);
s32 sth_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type);
s32 sth_backup_frame_alloc(struct hobot_stitch_dev *sth, struct vio_buffer *bkframe);
void sth_backup_frame_free(struct hobot_stitch_dev *sth, struct vio_buffer *bkframe);
osal_timer_fn_ret_t watchdog_timer_callback(void *data);
#endif