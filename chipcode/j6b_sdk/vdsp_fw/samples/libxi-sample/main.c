/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2016-2024, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/

#include <hb_vdsp_common.h>
#include <hb_vdsp_log.h>
#include <hb_rpmsg_interface.h>
#include <hb_hardware_cfg.h>
#include <driver/platform.h>
#include <stdio.h>
#include <string.h>
#include <tileManager.h>
#include <tileManager_FIK_api.h>
#include <xi_tile_manager.h>
#include <xtensa/xos.h>
#include <xvf_api_ref.h>
#include "vdsp_sample.h"

/**
 * Image format
 */
typedef enum {
	HB_DSP_IMAGE_FORMAT_Y = 0,
	HB_DSP_IMAGE_FORMAT_NV12,	 /*YYYYYYYY... UVUV...*/
	HB_DSP_IMAGE_FORMAT_RGB_P,	/*RRRR...GGGG...BBBB...*/
	HB_DSP_IMAGE_FORMAT_RGB,	  /*RGBRGBRGB...(C3) or RGB_RGB_RGB_...(C4)*/
	HB_DSP_IMAGE_FORMAT_BGR_P,	/*BBBB...GGGG...RRRR*/
	HB_DSP_IMAGE_FORMAT_BGR,	  /*BGRBGRBGR...(C3) or BGR_BGR_BGR_...(C4)*/
	HB_DSP_IMAGE_FORMAT_YUV444,   /*YUVYUVYUV... or YUV_YUV_YUV_...*/
	HB_DSP_IMAGE_FORMAT_YUV444_P, /*YYYY...UUUU...VVVV...*/
	HB_DSP_IMAGE_FORMAT_YUV420	/*YYYY...U...V...*/
} hbDSPImageFormat;

/**
 * Image
 */
typedef struct {
	// image format
	uint8_t imageFormat;
	// image depth and channel .eg: For HB_DSP_IMAGE_FORMAT_RGB, channel = 3
	// which imageType shoud be HB_DSP_IMAGE_TYPE_U8C3, channel may > 3 which
	// means there exist extra space for alignment requirements, imageType
	// should be HB_DSP_IMAGE_TYPE_U8C4 (RRR_ GGG_ BBB_).
	uint8_t imageType;
	// image width
	int32_t width;
	// image height
	int32_t height;
	// image stride, measured in bytes
	int32_t stride;
	// virtual address for image data
	uint64_t dataVirAddr; // 8 bytes for void* on arm64 but 4 bytes on vdsp
	// physical address for image data
	uint64_t dataPhyAddr;
	// for uv data when image types is `HB_IMAGE_TYPE_NV12`
	uint64_t uvVirAddr; // 8 bytes for void* on arm64 but 4 bytes on vdsp
	// for uv data when image type is `HB_IMAGE_TYPE_NV12`
	uint64_t uvPhyAddr;
	// for uv data when image type is `HB_IMAGE_TYPE_NV12`
	int32_t uvStride;
} hbDSPImage;

#define SETUP_PARAM_FLIP_Y(param, src_, dst_)                 \
{                                                             \
	uint8_t *src_data = (uint8_t *)(src_)->dataVirAddr;       \
	uint8_t *dst_data = (uint8_t *)(dst_)->dataVirAddr;       \
	(param)->src = (void *)src_data;                          \
	(param)->dst = (void *)dst_data;                          \
	(param)->srcHeight = (src_)->height;                      \
	(param)->dstHeight = (dst_)->height;                      \
	(param)->srcWidth = (src_)->width;                        \
	(param)->dstWidth = (dst_)->width;                        \
	(param)->srcPitch = (src_)->stride;                       \
	(param)->dstPitch = (dst_)->stride;                       \
	(param)->bytesPerPel = 1;                                 \
	(param)->borderType = FRAME_ZERO_PADDING;                 \
	(param)->tileWidth = 192;                                 \
	(param)->tileHeight = 192;                                \
}

#define SETUP_PARAM_FLIP_UV(param, src_, dst_)                \
{                                                             \
	uint8_t *src_data = (src_)->uvVirAddr;                    \
	uint8_t *dst_data = (dst_)->uvVirAddr;                    \
	(param)->src = (void *)src_data;                          \
	(param)->dst = (void *)dst_data;                          \
	(param)->srcHeight = ((src_)->height + 1) >> 1 /*can be odd numbers*/;  \
	(param)->dstHeight = ((dst_)->height + 1) >> 1 /*can be odd numbers*/;  \
	(param)->srcWidth = ((src_)->width + 1) >> 1 /*can be odd numbers*/;    \
	(param)->dstWidth = ((dst_)->width + 1) >> 1 /*can be odd numbers*/;    \
	(param)->srcPitch = ((src_)->uvStride) >> 1 /*must be even number*/;    \
	(param)->dstPitch = ((dst_)->uvStride) >> 1 /*must be even number*/;    \
	(param)->bytesPerPel = 2;                                 \
	(param)->borderType = FRAME_ZERO_PADDING;                 \
	(param)->tileWidth = 192;                                 \
	(param)->tileHeight = 64;                                 \
}

static void dump_vdsp_call_params(struct vdsp_call_params *params)
{
	DSP_INFO("vdsp_call_params:\n");
	DSP_INFO("\tcmd:%s\n", params->cmd);
	DSP_INFO("\ttype:%d\n", params->type);
	DSP_INFO("\tbuf_width:%d\n", params->buf_width);
	DSP_INFO("\tbuf_height:%d\n", params->buf_height);
	DSP_INFO("\tvdsp_buf0:0x%lx\n", params->vdsp_buf0);
	DSP_INFO("\tvdsp_buf1:0x%lx\n", params->vdsp_buf1);
}

static int32_t sample_lib_flip(uint8_t *buf_src, uint8_t *buf_dst, int32_t w, int32_t h, ssize_t size)
{
	int32_t ret = 0;
	int flipMode = 1; // 0: Vertical, 1: Horizontal
	hbDSPImage hb_src_img;
	hbDSPImage hb_dst_img;

	DSP_INFO("before flip-h: buf_src [%d][%d]=0x%02x [%d][%d]=0x%02x\n", 2, 2,
			 buf_src[2 * w + 2], 125, 2, buf_src[2 * w + 125]);
	DSP_INFO("before flip-h: buf_dst [%d][%d]=0x%02x [%d][%d]=0x%02x\n", 2, 2,
			 buf_dst[2 * w + 2], 125, 2, buf_dst[2 * w + 125]);

	hb_src_img.imageFormat = HB_DSP_IMAGE_FORMAT_NV12;
	hb_src_img.width = w;
	hb_src_img.height = h;
	hb_src_img.stride = w;
	hb_src_img.uvStride = w;
	hb_src_img.dataVirAddr = (uint32_t)buf_src;

	hb_dst_img.width = w;
	hb_dst_img.height = h;
	hb_dst_img.stride = w;
	hb_dst_img.uvStride = w;
	hb_dst_img.dataVirAddr = (uint32_t)buf_dst;

	xthal_dcache_region_writeback_inv(buf_src, size);
	xthal_dcache_region_writeback_inv(buf_dst, size);

	// only support Y and NV12 format
	if (flipMode == 0) {
		xvfFlipVertical_API_T flip_param;
		SETUP_PARAM_FLIP_Y(&flip_param, &hb_src_img, &hb_dst_img);
		ret = xvfFlipVertical_ref(&flip_param);
	} else {
		xvfFlipHorizontal_API_T flip_param;
		SETUP_PARAM_FLIP_Y(&flip_param, &hb_src_img, &hb_dst_img);
		ret = xvfFlipHorizontal_ref(&flip_param);
	}

	xthal_dcache_region_writeback_inv(buf_src, size);
	xthal_dcache_region_writeback_inv(buf_dst, size);

	DSP_INFO("after flip-h: buf_src [%d][%d]=0x%02x [%d][%d]=0x%02x\n", 2, 2,
			 buf_src[2 * w + 2], 125, 2, buf_src[2 * w + 125]);
	DSP_INFO("after flip-h: buf_dst [%d][%d]=0x%02x [%d][%d]=0x%02x\n", 2, 2,
			 buf_dst[2 * w + 2], 125, 2, buf_dst[2 * w + 125]);

	return 0;
}

static int32_t sample_lib_flip_type0(struct vdsp_call_params *params)
{
	int32_t ret = 0;
	int32_t w = 128;
	int32_t h = 128;
	size_t size = w * h * 1.5;

	uint8_t *buf_src = (uint8_t *)malloc(size);
	uint8_t *buf_dst = (uint8_t *)malloc(size);

	// initial buf
	memset(buf_src, 0x80, size);
	memset(buf_dst, 0x80, size);
	for (size_t h_idx = 0; h_idx < h; h_idx++) {
		for (size_t w_idx = 0; w_idx < w; w_idx++) {
			buf_src[w * h_idx + w_idx] = w_idx;
		}
	}

	ret = sample_lib_flip(buf_src, buf_dst, w, h, size);

	free(buf_src);
	free(buf_dst);

	return ret;
}

static int32_t sample_lib_flip_type1(struct vdsp_call_params *params)
{
	int32_t ret = 0;
	int32_t w = params->buf_width;
	int32_t h = params->buf_height;
	size_t size = w * h * 1.5;

	uint8_t *buf_src = (uint8_t *)params->vdsp_buf0;
	uint8_t *buf_dst = (uint8_t *)params->vdsp_buf1;

	ret = sample_lib_flip(buf_src, buf_dst, w, h, size);

	return ret;
}

static int32_t vdsp_handle_call_xi_sample_flip(struct vdsp_call_params *params)
{
	int32_t ret = -1;

	dump_vdsp_call_params(params);

	if (0 == params->type) {
		ret = sample_lib_flip_type0(params);
	} else if (1 == params->type) {
		ret = sample_lib_flip_type1(params);
	} else {
		;
	}

	return ret;
}

static struct {
	const char *cmd;
	int32_t (*handler)(struct vdsp_call_params *params);
} handler_tbl[] = {
	{"xi-sample-flip", vdsp_handle_call_xi_sample_flip},
	{"flip_stress", vdsp_handle_call_flip_stress},
	{"flops_stress", vdsp_handle_call_flops_stress},
};

static int32_t handle_vdsp_call(struct vdsp_call_params *params)
{
	int32_t ret = -1;

	for (uint32_t i = 0; i < sizeof(handler_tbl)/sizeof(handler_tbl[0]); ++i) {
		if (0 == strcmp(params->cmd, handler_tbl[i].cmd)) {
			ret = handler_tbl[i].handler(params);
			break;
		}
	}

	return ret;
}

static int32_t sample_thread_func(void *arg, int32_t unused)
{
	int32_t ret;
	rpmsg_handle *rpmsg_hndl;

	ret = hb_rpmsg_start_server("dcore%d_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &rpmsg_hndl);
	if (ret != 0) {
		DSP_ERR("rpmsg start server fail: %d\n", ret);
	}
	else
    {
        DSP_INFO("=======================================================\n");
        DSP_INFO("rpmsg start server success: %d\n", ret);
        DSP_INFO("=======================================================\n");
    }

	ret = vdsp_server_ready(BOOT_COMPLETE_EVENT_MASK_BIT1 | BOOT_COMPLETE_EVENT_MASK_BIT2);

	while (hb_is_thread_stop() != 1) {
		struct vdsp_call_params call_params;

		ret = hb_rpmsg_recv(rpmsg_hndl, (char *)&call_params, sizeof(call_params));

		ret = handle_vdsp_call(&call_params);

		char send_buf[128] = {};
		(void)snprintf(send_buf, sizeof(send_buf), "%d", ret);
		ret = hb_rpmsg_send(rpmsg_hndl, send_buf, sizeof(send_buf));
	}

	return 0;
}

static struct thread_cxt_s sample_th_cxt = {
		.th_name = "sample",
		.stack_track = true,
		.prio = 6,
		.th_func = sample_thread_func,
};

static int start_sample_thread()
{
	return xos_thread_create(
		&sample_th_cxt.th, XOS_NULL, sample_th_cxt.th_func,
		XOS_NULL, sample_th_cxt.th_name, sample_th_cxt.stack,
		sizeof(sample_th_cxt.stack), sample_th_cxt.prio,
		XOS_NULL, 0);
}

int main(int argc, char **argv)
{
	int32_t ret;

	ret = hb_platform_init();

	start_sample_thread();

	xos_start(0);

	// Should never get here
	return ret;
}
