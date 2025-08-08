/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J5_VIO_UTILS_HB_UTILS_H_
#define J5_VIO_UTILS_HB_UTILS_H_

#include "cJSON.h"
#include "hb_vpm_common.h"
#include "log.h"
#include "logging.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include "hb_vpm_data_info.h"
#include "hbn_vpf_interface.h"
#include <errno.h>
#include "vpf_osal.h"

#define SUB_EVENT_NUMBER_1 (1u)
#define SUB_EVENT_NUMBER_2 (2u)
#define SUB_EVENT_NUMBER_3 (3u)
#define SUB_EVENT_NUMBER_4 (4u)
#define SUB_EVENT_NUMBER_5 (5u)
#define SUB_EVENT_NUMBER_6 (6u)
#define SUB_EVENT_NUMBER_7 (7u)
#define SUB_EVENT_NUMBER_8 (8u)
#define SUB_EVENT_NUMBER_9 (9u)
#define SUB_EVENT_NUMBER_10 (10u)
#define SUB_EVENT_NUMBER_11 (11u)
#define SUB_EVENT_NUMBER_12 (12u)
#define SUB_EVENT_NUMBER_13 (13u)
#define SUB_EVENT_NUMBER_14 (14u)
#define SUB_EVENT_NUMBER_15 (15u)
#define SUB_EVENT_NUMBER_16 (16u)
#define SUB_EVENT_NUMBER_17 (17u)
#define SUB_EVENT_NUMBER_18 (18u)
#define SUB_EVENT_NUMBER_19 (19u)
#define SUB_EVENT_NUMBER_20 (20u)
#define SUB_EVENT_NUMBER_21 (21u)
#define SUB_EVENT_NUMBER_22 (22u)
#define SUB_EVENT_NUMBER_23 (23u)
#define EVENT_ERROR_LEVEL_1 (1u)
#define EVENT_ERROR_LEVEL_2 (2u)
#define EVENT_ERROR_LEVEL_3 (3u)
#define EVENT_LOW_8_BIT_MASK (0x00ff)
#define EVENT_SHIFT_8_BIT (8u)
#define EVENT_MODULE_ID 239
#define EVENT_ENV_LEN 4
#define DIAG_ERR_STATUS_FAILED 3u
#define VPMC (0xff) //VPM common
#define EVENT_MAX_ID 256u
#define MAX_EVENT_NUMBER 100u

typedef enum vpm_err_event_id_s {
	EventIdVpmClearEventCount = 0,
	EventIdIspInitDeinitErr = 33,
	EventIdIspCheckAttrErr,
	EventIdIspAlgoErr,
	EventIdIspCalibErr,
	EventIdIspEntityInitDeinitErr,
	EventIdIspStringCopyErr,
	EventIdIspEntityParseCheckErr,
	EventIdIspEntityStartStopErr,
	EventIdIspBufInfoConvertErr,
	EventIdIspPutGetBufErr,
	EventIdIspProcessWrapperErr,
	EventIdIspGetParameterErr,
	EventIdIspGetBufTimeout,
	EventIdGdcBinaryErr,
	EventIdGdcEntityInitDeinitErr,
	EventIdGdcInfoCheckErr,
	EventIdGdcParseErr,
	EventIdGdcCaluateSizeErr,
	EventIdGdcBufManagerInitErr,
	EventIdGdcPutGetBufErr,
	EventIdGdcProcessErr,
	EventIdGdcForceStopErr,
	EventIdGdcParameterCheckErr,
	EventIdGdcBufFlashInvalidErr,
	EventIdGdcBufAttachErr,
	EventIdGdcGenCfgErr,
	EventIdVioPutDoneBufErr,
	EventIdVioQueueBufErr,
	EventIdVioDeQueueBufErr,
	EventIdVioDeQueueBufTimeoutErr,
	EventIdVioInfoTransErr,
	EventIdVioOpenInitErr,
	EventIdVioStreamErr,
	EventIdVioReqQueryBufErr,
	EventIdVioPutGetFreeBufErr,
	EventIdVioGetFreeBufTimeOutErr,
	EventIdVioFlushFrameBufErr,
	EventIdVioInvalidCacheBufErr,
	EventIdVioSetParameterErr,
	EventIdVioBindGroupErr,
	EventIdVioForceStopErr,
	EventIdVioEndStreamErr,
	EventIdUtilsGetJsonValueErr,
	EventIdMgrIonClientInitErr,
	EventIdMgInitErr,
	EventIdMgIonBufMapErr,
	EventIdMgIonBufFreeErr,
	EventIdMgIonBufAllocErr,
	EventIdMgBufferEnqDeqErr,
	EventIdMgBufferTransPeakErr,
	EventIdMgBufferFindPopErr,
	EventIdPymBufferTransferErr,
	EventIdPymInitDeinitErr,
	EventIdPymScaleRatioErr,
	EventIdPymInfoCheckErr,
	EventIdPymParseConfigErr,
	EventIdPymStartStopErr,
	EventIdPymPutGetBufErr,
	EventIdPymGetBufTimeoutErr,
	EventIdPymFlushCacheErr,
	EventIdPymProcessErr,
	EventIdPymProcessTimeoutErr,
	EventIdPymGetImageSizeErr,
	EventIdPymBufInfoAttachErr,
	EventIdVpmIntFaceInitDeinitErr,
	EventIdVpmIntFaceStartStopErr,
	EventIdVpmIntFaceSetCallbackErr,
	EventIdVpmIntFaceGetSetParaErr,
	EventIdVpmIntFaceGetDataErr,
	EventIdVpmIntFaceFreeBufErr,
	EventIdVpmIntFaceRunPymErr,
	EventIdVpmIntFaceSetGdcErr,
	EventIdVpmIntFaceRunGdcErr,
	EventIdVpmIntFaceRawDumpErr,
	EventIdVpmIntFaceRawFeedBackErr,
	EventIdVpmIntFaceRunRawErr,
	EventIdVpmIntFaceFlushCacheErr,
	EventIdVpmPipelineParseErr,
	EventIdVpmPipelineCreateErr,
	EventIdVpmPipelineInitDeinitErr,
	EventIdVpmPipelineStartStopErr,
	EventIdVpmPipelineInfoErr,
	EventIdVpmPipelineSetCbErr,
	EventIdVpmPipelineDataFreeErr,
	EventIdVpmPipelineBufCheckErr,
	EventIdVpmPipelinePymProcessErr,
	EventIdVpmPipelineSetGdcErr,
	EventIdVpmPipelineGdcProcessErr,
	EventIdVpmPipelineGetDataErr,
	EventIdVpmPipelineRunRawErr,
	EventIdVpmPipelineFlushCacheErr,
	EventIdVpmPipelineBufInfoGetErr,
	EventIdVpmEventIdMax = 255,
} vpm_err_event_id_e;

#define HB_TIME_CALCULATE_UNIT_1000 1000
#define HB_TIME_CALCULATE_UNIT_1000000 1000000
#define HB_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f
#define MAX_FILE_NAME 100u

#define min_value(a, b) ((a) < (b) ? (a) : (b))

#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))
#define ALIGN_DOWN(a, size) ((a) & (~((size)-1u)))

#define ALIGN_UP2(d) ALIGN_UP(d, (uint32_t)2)
#define ALIGN_UP4(d) ALIGN_UP(d, (uint32_t)4)
//#define //ALIGN_UP16(d)  ALIGN_UP(d, (uint32_t)16)
#define ALIGN_UP32(d) ALIGN_UP(d, (uint32_t)32)
#define ALIGN_UP64(d) ALIGN_UP(d, (uint32_t)64)

#define ALIGN_DOWN2(d) ALIGN_DOWN(d, (uint32_t)2)
#define ALIGN_DOWN4(d) ALIGN_DOWN(d, (uint32_t)4)
#define ALIGN_DOWN16(d) ALIGN_DOWN(d, (uint32_t)16)
#define ALIGN_DOWN32(d) ALIGN_DOWN(d, (uint32_t)32)
#define ALIGN_DOWN64(d) ALIGN_DOWN(d, (uint32_t)64)
#define SCALE3_2(a) ((a * 3) >> 1)

typedef int BOOL;
#define TRUE ((BOOL)1)
#define FALSE ((BOOL)0)

#define MAX_VPM_PRINT_LENGTH 512 /**< max vpm print length  @NO{S09E06C01U} */
#define MAX_VPM_LARGE_PRINT_LENGTH 1024 /**< max vpm print large length @NO{S09E06C01U} */

/**
 * @enum vpm_log_level
 * vpm log level  @NO{S09E06C01U}
 */
typedef enum vpm_log_level { NONE = 0, VPM_ERR, VPM_WARN, VPM_INFO, VPM_DEBUG, MAX_VPM_LOG_LEVEL } vpm_log_level_e;

// #define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
#define __FILENAME__ (&strrchr("/" __FILE__, (int)'/')[1])
#define vpm_pr_fmt(fmt) "[%s]:[%s][%d]" fmt "\n", __FILENAME__, __func__, __LINE__

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define vio_err(fmt, ...) hb_utils_log_warpper(VPM_ERR, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define vio_warn(fmt, ...) hb_utils_log_warpper(VPM_WARN, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define vio_dbg(fmt, ...) hb_utils_log_warpper(VPM_DEBUG, vpm_pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define vio_log(fmt, ...) hb_utils_log_warpper(VPM_INFO, vpm_pr_fmt(fmt), ##__VA_ARGS__)

#if 1
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_dbg(fmt, ...) android_printLog(3, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_info(fmt, ...) android_printLog(4, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_warn(fmt, ...) android_printLog(5, NULL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_err(fmt, ...) android_printLog(6, NULL, fmt, ##__VA_ARGS__)
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_dbg(fmt, ...) printf(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_info(fmt, ...) printf(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_warn(fmt, ...) printf(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS]
#define android_printLog_err(fmt, ...) printf(fmt, ##__VA_ARGS__)
#endif

int32_t hb_utils_format_convert_to_vps(int32_t *img_format);
int32_t hb_utils_vio_buffer_to_vnode_image(hbn_vnode_image_t *dst_img, const hb_vio_buffer_t *src_buf);
int32_t hb_utils_vnode_image_to_vio_buffer(hb_vio_buffer_t *dst_buf, const hbn_vnode_image_t *src_img, uint32_t pipe_id,
					   VIO_DATA_TYPE_E data_type);
int32_t hb_utils_buf_cache_flush(const hb_vio_buffer_t *buf);
int32_t hb_utils_buf_cache_invalid(const hb_vio_buffer_t *buf);
int64_t hb_utils_get_cost_time_ms(const struct timeval *start, const struct timeval *end);
int32_t hb_utils_get_json_value(const cJSON *node, const char *json_string);
int32_t cjson_string_cpy(char *dst_string, const char *src_string, uint32_t dst_size);
void hb_utils_send_sfmu_msg(vpm_err_event_id_e eventId, uint32_t line_number, uint8_t sub_event_number,
			    uint8_t err_level, uint32_t pipe_id);
void hb_utils_log_warpper(vpm_log_level_e level, const char *format, ...); //no need return value for check

#endif //J5_VIO_UTILS_HB_UTILS_H_
