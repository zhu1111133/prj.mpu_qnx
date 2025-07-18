/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __VIO_FULL_LINK_SAMPLE_H__
#define __VIO_FULL_LINK_SAMPLE_H__

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "log.h"
#include "logging.h"
#include "hbn_vpf_interface.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define vio_print_err(format, ...) android_printLog_err("[ERR] pym: " format, ##__VA_ARGS__)
#define vio_print_info(format, ...) android_printLog_info("[INFO] pym: " format, ##__VA_ARGS__)
#define vio_print_dbg(format, ...) android_printLog_dbg("[DBG] pym: " format, ##__VA_ARGS__)

#define android_printLog_dbg(fmt, ...) android_printLog(3, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...) android_printLog(4, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...) android_printLog(5, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...) android_printLog(6, NULL, fmt, ##__VA_ARGS__)

typedef enum PYM_LAYER_TYPE_S {
	PYM_DS0_DATA,
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA,
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
