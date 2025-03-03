/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>
#include <string.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "flip_ivp.h"

#define IMAGE_FLIP_MODE		(1U)

int32_t flip_ivp_test(rpmsg_handle *handle_test, int32_t *param)
{
	uint8_t *ptr = 0, idx=0;
	int32_t ret = 0;
	// int32_t mWidth = param[2];
	// int32_t mHeight = param[3];
	int32_t mWidth = 128;
	int32_t mHeight = 128;
	uint8_t const flip_mode = IMAGE_FLIP_MODE;
	struct FlipSpec spec;
	hbDSPImage hb_src_img;
	hbDSPImage hb_dst_img;
	hb_src_img.imageFormat = HB_DSP_IMAGE_FORMAT_NV12;
	// hb_src_img.imageType
	hb_src_img.width = mWidth;
	hb_src_img.height = mHeight;
	hb_src_img.stride = mWidth;
	hb_src_img.uvStride = mWidth;
	hb_src_img.dataVirAddr = param[0];
	// hb_src_img.uvVirAddr = param[0]+mWidth*mHeight;

	hb_dst_img.width = mWidth;
	hb_dst_img.height = mHeight;
	hb_dst_img.stride = mWidth;
	hb_dst_img.uvStride = mWidth;
	hb_dst_img.dataVirAddr = param[1];
	// hb_dst_img.uvVirAddr = param[1]+mWidth*mHeight;

	DSP_INFO("flip_ivp_test param 0x%x 0x%x\n", param[0], param[1]);
	xthal_dcache_region_writeback_inv((void *)param[0], mWidth*mHeight);
	xthal_dcache_region_writeback_inv((void *)param[1], mWidth*mHeight);
	ptr = (uint8_t *)param[0];
	for (idx=0; idx<33; idx+=6)
		DSP_INFO("flip_ivp_test ptr-0-%d 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", idx, *(ptr+idx), *(ptr+idx+1), *(ptr+idx+2), *(ptr+idx+3), *(ptr+idx+4), *(ptr+idx+5));
	ptr = (uint8_t *)param[1];
	for (idx=0; idx<33; idx+=6)
		DSP_INFO("flip_ivp_test ptr-1-%d 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", idx, *(ptr+idx), *(ptr+idx+1), *(ptr+idx+2), *(ptr+idx+3), *(ptr+idx+4), *(ptr+idx+5));

	memcpy(&spec.src_img, &hb_src_img, sizeof(hbDSPImage));
	memcpy(&spec.dst_img, &hb_dst_img, sizeof(hbDSPImage));
	spec.flip_param.flipMode = flip_mode;

	ret = hb_dsp_flip(&spec, NULL, NULL);
	DSP_INFO("flip_ivp_test hb_dsp_flip %d\n", ret);

	xthal_dcache_region_writeback_inv((void *)param[0], mWidth*mHeight);
	xthal_dcache_region_writeback_inv((void *)param[1], mWidth*mHeight);
	ptr = (uint8_t *)param[0];
	for (idx=0; idx<33; idx+=6)
		DSP_INFO("flip_ivp_test ptr-02-%d 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", idx, *(ptr+idx), *(ptr+idx+1), *(ptr+idx+2), *(ptr+idx+3), *(ptr+idx+4), *(ptr+idx+5));
	ptr = (uint8_t *)param[1];
	for (idx=0; idx<33; idx+=6)
		DSP_INFO("flip_ivp_test ptr-12-%d 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", idx, *(ptr+idx), *(ptr+idx+1), *(ptr+idx+2), *(ptr+idx+3), *(ptr+idx+4), *(ptr+idx+5));

	return ret;
}
