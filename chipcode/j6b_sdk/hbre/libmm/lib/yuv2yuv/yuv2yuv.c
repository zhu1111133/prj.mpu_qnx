/*
 ** Copyright (C) 2020 zutao.min <zutao.min@horizon.ai>
 **
 ** This file is use tranfer from yuv420nv12 to yuv422yuy2.
 **/

#define __USE_GNU
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include "include/yuv2yuv.h"
#ifndef CONFIG_HOBOT_CODEC_PAC
#include <arm_neon.h>
#endif

typedef struct {
	uint8_t *y_src;
	uint8_t *uv_src;
	uint8_t *dst_src;
	int32_t width;
	int32_t height;
} tran_frame_info_t;

#ifdef __linux__
#ifndef CONFIG_HOBOT_CODEC_PAC
static void *tranfer_fun(void *usr_data) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	tran_frame_info_t *info = (tran_frame_info_t *)usr_data;

	int32_t y, i;
    	uint32_t tmp = (uint32_t)info->width >> 4U;
	const int32_t dim16_n = (int32_t)tmp;
	const uint8_t *uvc_base = info->uv_src;
	const uint8_t *src = info->y_src;
	uint8_t *dst = info->dst_src;
	int32_t width = info->width;
	int32_t height = info->height;

    for (y = 0; y < height; y++) {
        uint8_t*idst = dst;
        const uint8_t *yc = src;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
        const uint8_t *uvc =  uvc_base + y/2 *width;

	    for (i = 0; i < dim16_n; i++) {
            //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
            //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
            //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            uint8x16_t y_tmp = vld1q_u8(yc+i*16); /*PRQA S ALL*/
            //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
            //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
            //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            uint8x16_t uv_tmp = vld1q_u8(uvc+i*16); /*PRQA S ALL*/
            //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
            //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
            //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
            uint8x16x2_t yuv_tmp = vzipq_u8(y_tmp, uv_tmp); /*PRQA S ALL*/
            //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
            //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
            //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            vst1q_u8(idst+i*32,  yuv_tmp.val[0]); /*PRQA S ALL*/
            //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
            //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            vst1q_u8(idst+i*32+16,  yuv_tmp.val[1]); /*PRQA S ALL*/
	    }

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
        src += width;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
        dst  += width*2;
    }
    return NULL;
}
#else
static void *tranfer_fun(void *usr_data) {
    return;
}
#endif /* end of CONFIG_HOBOT_CODEC_PAC */
#endif /* end of !__QNX__ */

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_nv12toyuy2_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1U;
    const int32_t chromWidth = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;

        for (y = 0; y < height; y++) {
            uint32_t *idst = (uint32_t *)dst;
            const uint8_t *yc = ySrc;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint32_t)yc[0] + ((uint32_t)uvc[0] << 8) +
			  ((uint32_t)yc[1] << 16) + ((uint32_t)uvc[1] << 24);
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uvc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uvc =  uvc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uvc[0] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)uvc[1] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_nv21toyvyu_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1;
    const int32_t chromWidth = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;

        for (y = 0; y < height; y++) {
            uint32_t *idst = (uint32_t *)dst;
            const uint8_t *yc = ySrc;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint32_t)yc[0] + ((uint32_t)uvc[0] << 8) +
                          ((uint32_t)yc[1] << 16) + ((uint32_t)uvc[1] << 24);
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uvc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uvc =  uvc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uvc[0] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)uvc[1] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

#ifndef CONFIG_HOBOT_CODEC_PAC
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hb_yuv2yuv_nv12toyuy2_neon(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    // const int chromWidth = width >> 1;
    uint32_t tmp = (uint32_t)width >> 4;
    int32_t sliceNum = (int32_t)tmp;
    tmp = 1U << 4U;
    int32_t unit = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;
        for (y = 0; y < height; y++) {
            uint8_t*idst = dst;
            const uint8_t *yc = ySrc;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y/2 *width;

            for (i = 0; i < sliceNum; i++) {
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                uint8x16_t y_tmp = vld1q_u8(yc+i*unit); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                uint8x16_t uv_tmp = vld1q_u8(uvc+i*unit); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                uint8x16x2_t yuv_tmp = vzipq_u8(y_tmp, uv_tmp); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                vst1q_u8(idst+i*unit*2,  yuv_tmp.val[0]); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                vst1q_u8(idst+i*unit*2+unit,  yuv_tmp.val[1]); /*PRQA S ALL*/
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst += width*2;
        }
    }
}

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hb_yuv2yuv_nv21toyvyu_neon(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    // const int chromWidth = width >> 1;
    uint32_t tmp = (uint32_t)width >> 4;
    int32_t sliceNum = (int32_t)tmp;
    tmp = (1U << 4U);
    int32_t unit = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;

        for (y = 0; y < height; y++) {
            uint8_t*idst = dst;
            const uint8_t *yc = ySrc;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y/2 *width;
            for (i = 0; i < sliceNum; i++) {
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uint8x16_t y_tmp = vld1q_u8(yc+i*unit); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uint8x16_t uv_tmp = vld1q_u8(uvc+i*unit); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                uint8x16x2_t yuv_tmp = vzipq_u8(y_tmp, uv_tmp); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                vst1q_u8(idst+i*unit*2,  yuv_tmp.val[0]); /*PRQA S ALL*/
                //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
                //coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                vst1q_u8(idst+i*unit*2+unit,  yuv_tmp.val[1]); /*PRQA S ALL*/
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst += width*2;
        }
    }
}
#else
void hb_yuv2yuv_nv12toyuy2_neon(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    return;
}

void hb_yuv2yuv_nv21toyvyu_neon(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    return;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_420ptoyuyv_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1;
    const int32_t chromWidth = (int32_t)tmp;
    if (bytePerPix == 1) {
        const uint8_t *uc_base = cbSrc;
        const uint8_t *vc_base = crSrc;
        for (y = 0; y < height; y++) {
            int32_t *idst = (int32_t *)dst;
            const uint8_t *yc = ySrc;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uc =  uc_base + y/4 *width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *vc =  vc_base + y/4 *width;

            for (i = 0; i < chromWidth; i++) {
                 tmp = (uint32_t)yc[0] + ((uint32_t)uc[0] << 8) +
                    ((uint32_t)yc[1] << 16) + ((uint32_t)vc[0] << 24);
                 *idst++ = (int32_t)tmp;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 yc += 2;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 uc += 1;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 vc += 1;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *vc_base = (uint16_t *)crSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uc =  uc_base + y/4 *width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *vc =  vc_base + y/4 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uc[0] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)vc[0] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uc += 1;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                vc += 1;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_422ptoyuyv_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1U;
    const int32_t chromWidth = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uc_base = cbSrc;
        const uint8_t *vc_base = crSrc;

        for (y = 0; y < height; y++) {
            int32_t *idst = (int32_t *)dst;
            //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
            const uint8_t *yc = ySrc;

            //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uc =  uc_base + y/2 *width;
            //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *vc =  vc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                 tmp = (uint32_t)yc[0] + ((uint32_t)uc[0] << 8) +
                         ((uint32_t)yc[1] << 16) + ((uint32_t)vc[0] << 24);
                 *idst++ = (int32_t)tmp;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 yc += 2;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 uc += 1;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 vc += 1;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *vc_base = (uint16_t *)crSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uc =  uc_base + y/2 *width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *vc =  vc_base + y/2 *width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uc[0] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)vc[0] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uc += 1;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                vc += 1;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_nv16toyuyv_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1U;
    const int32_t chromWidth = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;

        for (y = 0; y < height; y++) {
            int *idst = (int32_t *)dst;
            const uint8_t *yc = ySrc;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y * width;

            for (i = 0; i < chromWidth; i++) {
                 tmp = (uint32_t)yc[0] + ((uint32_t)uvc[0] << 8) +
                         ((uint32_t)yc[1] << 16) + ((uint32_t)uvc[1] << 24);
                 *idst++ = (int32_t)tmp;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 yc += 2;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uvc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uvc =  uvc_base + y * width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uvc[0] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)uvc[1] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_yuv2yuv_nv61toyuyv_c(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height, int32_t bytePerPix) {
    int32_t y, i;

    uint32_t tmp = (uint32_t)width >> 1U;
    const int32_t chromWidth = (int32_t)tmp;

    if (bytePerPix == 1) {
        const uint8_t *uvc_base = cbSrc;

        for (y = 0; y < height; y++) {
            int32_t *idst = (int32_t *)dst;
            const uint8_t *yc = ySrc;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint8_t *uvc =  uvc_base + y * width;

            for (i = 0; i < chromWidth; i++) {
                 tmp = (uint32_t)yc[0] + ((uint32_t)uvc[1] << 8) +
                         ((uint32_t)yc[1] << 16) + ((uint32_t)uvc[0] << 24);
                 *idst++ = (int32_t)tmp;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 yc += 2;
                 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                 uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            ySrc += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width*2;
        }
    } else if (bytePerPix == 2) {
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        const uint16_t *uvc_base = (uint16_t *)cbSrc;
        //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
        uint16_t *yLuma_base = (uint16_t *)ySrc;

        for (y = 0; y < height; y++) {
            uint64_t *idst = (uint64_t *)dst;
            const uint16_t *yc = yLuma_base;

            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            const uint16_t *uvc =  uvc_base + y * width;

            for (i = 0; i < chromWidth; i++) {
                *idst++ = (uint64_t)yc[0] +
                        ((uint64_t)uvc[1] << (8U * (uint32_t)bytePerPix)) +
                        ((uint64_t)yc[1] << (16U * (uint32_t)bytePerPix)) +
                        ((uint64_t)uvc[0] << (24U * (uint32_t)bytePerPix));
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                yc += 2;
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
                uvc += 2;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            yLuma_base += width;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            dst  += width *2 * bytePerPix;
        }
    } else {
	printf("Invalid pixel format, bytePerPix: %d!\n", bytePerPix);
    }
}

#ifdef __linux__

// Need to modify the cbcr address
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_yuv2yuv_nv12toyuy2_multithread_neon(const uint8_t *ySrc,
         const uint8_t *cbSrc, const uint8_t *crSrc,
         uint8_t *dst, int32_t width, int32_t height) {
    pthread_t multi_thread_1;
    pthread_t multi_thread_2;
    pthread_t multi_thread_3;
    pthread_t multi_thread_4;

    pthread_attr_t attr1;
    pthread_attr_t attr2;
    pthread_attr_t attr3;
    pthread_attr_t attr4;

    tran_frame_info_t pth_arg1;
    tran_frame_info_t pth_arg2;
    tran_frame_info_t pth_arg3;
    tran_frame_info_t pth_arg4;

    uint32_t tmp;
    int32_t y_w = width;
    int32_t y_h = height;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
    uint8_t *yuv420_src = (uint8_t*)ySrc;
    uint8_t *yuy2_dst = dst;

    pthread_attr_init(&attr1);
    pthread_attr_init(&attr2);
    pthread_attr_init(&attr3);
    pthread_attr_init(&attr4);

    cpu_set_t cpu_info;
    CPU_ZERO(&cpu_info);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    CPU_SET(0, &cpu_info);
    if (0 != pthread_attr_setaffinity_np(&attr1, sizeof(cpu_set_t),
                                         &cpu_info)) {
        printf("set attr1 affinity failed");
        return -1;
    }

    CPU_ZERO(&cpu_info);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    CPU_SET(1, &cpu_info);
    if (0 != pthread_attr_setaffinity_np(&attr2, sizeof(cpu_set_t),
                                         &cpu_info)) {
        printf("set attr2 affinity failed");
        return -1;
    }

    CPU_ZERO(&cpu_info);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    CPU_SET(2, &cpu_info);
    if (0 != pthread_attr_setaffinity_np(&attr3, sizeof(cpu_set_t),
                                         &cpu_info)) {
        printf("set attr3 affinity failed");
        return -1;
    }

    CPU_ZERO(&cpu_info);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    CPU_SET(3, &cpu_info);
    if (0 != pthread_attr_setaffinity_np(&attr4, sizeof(cpu_set_t),
                                         &cpu_info)) {
        printf("set attr4 affinity failed");
        return -1;
    }

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg1.y_src = yuv420_src;
    pth_arg1.uv_src = yuv420_src + y_w*y_h;
    pth_arg1.dst_src = yuy2_dst;
    pth_arg1.width = y_w;
    tmp = (uint32_t)y_h >> 2; 
    pth_arg1.height = (int32_t)tmp;
    if (0 != pthread_create(&multi_thread_1, &attr1,
                            tranfer_fun, (void*)(&pth_arg1))) {
        printf("Create YUV Tranfer Thread1 failed:%s!\n", strerror(errno));
        return -1;
    }

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg2.y_src = yuv420_src + (uint32_t)y_w*((uint32_t)y_h >> 2);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg2.uv_src = yuv420_src + ((uint32_t)y_w*(uint32_t)y_h) + (uint32_t)y_w*((uint32_t)y_h >> 3);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg2.dst_src = yuy2_dst + (uint32_t)y_w*((uint32_t)y_h >> 1);
    pth_arg2.width = y_w;
    tmp = (uint32_t)y_h >> 2;
    pth_arg2.height = (int32_t)tmp;
    if (0 != pthread_create(&multi_thread_2, &attr2,
                            tranfer_fun, (void*)(&pth_arg2))) {
        printf("Create YUV Tranfer Thread2 failed:%s!\n", strerror(errno));
        pthread_join(multi_thread_1, NULL);
        return -1;
    }

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg3.y_src = yuv420_src + (uint32_t)y_w*((uint32_t)y_h >> 1);;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg3.uv_src = yuv420_src + ((uint32_t)y_w*(uint32_t)y_h) + (uint32_t)y_w*((uint32_t)y_h >> 2);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg3.dst_src = yuy2_dst + ((uint32_t)y_w*(uint32_t)y_h);
    pth_arg3.width = y_w;
    tmp = (uint32_t)y_h >> 2;
    pth_arg3.height = (int32_t)tmp;
    if (0 != pthread_create(&multi_thread_3, &attr3,
                            tranfer_fun, (void*)(&pth_arg3))) {
        printf("Create YUV Tranfer Thread failed:%s!\n", strerror(errno));
        pthread_join(multi_thread_1, NULL);
        pthread_join(multi_thread_2, NULL);
        return -1;
    }

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg4.y_src = yuv420_src + y_w*(y_h * 3 / 4);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg4.uv_src = yuv420_src + y_w*y_h + y_w*(y_h * 3 / 8);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    pth_arg4.dst_src = yuy2_dst + y_w*y_h*3/2;
    pth_arg4.width = y_w;
    tmp = (uint32_t)y_h >> 2;
    pth_arg4.height = (int32_t)tmp;
    if (0 != pthread_create(&multi_thread_4, &attr4,
                            tranfer_fun, (void*)(&pth_arg4))) {
        printf("Create YUV Tranfer Thread4 failed:%s!\n", strerror(errno));
        pthread_join(multi_thread_1, NULL);
        pthread_join(multi_thread_2, NULL);
        pthread_join(multi_thread_3, NULL);
        return -1;
    }

    pthread_join(multi_thread_1, NULL);
    pthread_join(multi_thread_2, NULL);
    pthread_join(multi_thread_3, NULL);
    pthread_join(multi_thread_4, NULL);

    return 0;
}

#endif /* end of !__QNX__ */