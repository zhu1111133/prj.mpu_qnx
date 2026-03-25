//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hb_vin.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */
#ifndef __HB_VIN_H__
#define __HB_VIN_H__

/* dummy for legacy header */
/* des pre operation for deserial lib */
#ifdef HOBOT_MCU_CAMSYS
/* request always return ok */
#define hb_vin_mipi_pre_request(entry_num, type, timeout) ({ \
				int32_t __ret = 0; \
				__ret; \
			})
/* result do nothing return ok for mcu */
#define hb_vin_mipi_pre_result(entry_num, type, result)	({ \
				int32_t __ret = 0; \
				__ret; \
			})
#else
#include "cam_runtime.h"
/* request always set no nouser_streaming and return ok */
#define hb_vin_mipi_pre_request(entry_num, type, timeout) ({ \
				int32_t __ret = 0; \
				if (type == 0) { \
					deserial_info_t *__des_if = NULL; \
					(void)camera_run_des_get(entry_num, NULL, NULL, &__des_if, NULL); \
					if (__des_if != NULL) \
						__des_if->user_streaming = 1; \
				} \
				__ret; \
			})
/* result auto set init_state if init done */
#define hb_vin_mipi_pre_result(entry_num, type, result)	({ \
				int32_t __ret = 0; \
				if ((type == 0) && (result == 0)) { \
					deserial_info_t *__des_if = NULL; \
					(void)camera_run_des_get(entry_num, NULL, NULL, &__des_if, NULL); \
					if (__des_if != NULL) \
						__des_if->init_state = 1; \
				} \
				__ret; \
			})
#endif

#endif
