/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Bosch, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file bosch_camera_deserial_lib.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_mod	"deserial_dev"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_env.h"
#include "bosch_camera_deserial_dev.h"
#include "bosch_cam_sensor_lib.h"

#include "cam_runtime.h"
#include "cam_module.h"
#include "cam_vpf.h"

#include "camera_i2c.h"
#include "../legacy/camera_legacy.h"

static int32_t deserial_test_gpio[MAX_TEST_GPIO_ID] = { 451, 448, 441, 498, 449, 450,
                                         455, 452, 477, 475, 453, 454,
                                         445, 463, 462, 446, 447,
                                         485, 486};

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Reads all link status from deserializer
 *
 * @param[in] des_if: deserial info struct
 * @param[out] lock_status    Store the deserializer lock status. Field description show below:
 *                             -isLockPinAsserted: Bool value. Set to true if deserializer lock pin asserted.
 *                             -linkEnableMask: Mask for link enable state.
 *                             -lockStatus: For each bit, 0: not locked, 1: locked. [0:3]: Link Lock, [4:7] Video Lock
 * @retval E_OK      On success
 * @retval E_NOT_OK  Error codes returned by driver implementations. (Failure)
 *
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_deserial_get_link_status(deserial_info_t *const des_if, void *const lock_status)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;

	if((des_if == NULL) || (des_if->deserial_ops == NULL) || (lock_status == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if ((m->get_lock_status == NULL))
	{
		cam_err("deserial%d %s %s get_lock_status %s\n",
			dindex, dname, (m->get_lock_status != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	ret = m->get_lock_status(des_if, lock_status);
	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Do poc operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] cmd_type: command type
 * @param[out] data Pointer to a structure that stores the chennel voltage、current and state result.

 * @retval E_OK      On success
 * @retval E_NOT_OK  Error codes returned by driver implementations. (Failure)
 *
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_deserial_do_poc_command(deserial_info_t *const des_if, int32_t const link, uint8_t const cmd_type, void *const data)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;

	if((des_if == NULL) || (des_if->deserial_ops == NULL) || (data == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if ((m->do_poc_command == NULL))
	{
		cam_err("deserial%d %s %s do_poc_command %s\n",
			dindex, dname, (m->do_poc_command != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	ret = m->do_poc_command(des_if, link, cmd_type, data);
	return ret;
}

/**
 * @brief read the deserializer errb state.
 *
 * This function read the deserializer errb state by `desIdx
 * and stores the result in the `errbStatus` structure.
 *
 * @param[in] des_if: deserial info struct
 * @param[out] DesErrbStatus Stores the errb state.The fileds include blow:
 *                              -isErrbAsserted: Bool value. Set to true if deserializer errb asserted.
                                -isRemoteError: Bool value. Set to true if remote serializer error detected.
                                -linkErrorMask: Mask for link error state. Valid range: [0x0000, 0x1111].
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t camera_deserial_get_errb_status(deserial_info_t *const des_if, void *const DesErrbStatus)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;

	if((des_if == NULL) || (des_if->deserial_ops == NULL) || (DesErrbStatus == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if ((m->des_get_errb_status == NULL))
	{
		cam_err("deserial%d %s %s des_get_errb_status %s\n",
			dindex, dname, (m->des_get_errb_status != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	ret = m->des_get_errb_status(des_if, DesErrbStatus);
	return ret;
}


/**
 * @brief Get generic deserializer error information
 * This method queries the driver for detailed error information and populates a provided buffer
 * for the deserializer associated with the device index.
 * The contents, size written, and order are determined by the driver.
 *
 * @param[in] des_if: deserial info struct
 * @param[out] deserializerErrorInfo    ErrorDetails buffer to populate
 *                                      with error information
 *                                      and the size of data written.
 *                                      Zero size means that no valid data was written.
 * @param[out] isRemoteError            uint8_t to store remote (serializer) error state.
 * @param[out] linkErrorMask            uint8_t to store link mask for link error state
 *                                      (1 in index position indicates error;
 *                                      all 0 means no link error detected).
 */
int32_t camera_deserial_get_error_info(deserial_info_t *const des_if,
                              void *const deserializerErrorInfo,
                              void *const isRemoteError,
                              void *const linkErrorMask)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;

	if((des_if == NULL) || (des_if->deserial_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if ((m->des_get_error_info == NULL))
	{
		cam_err("deserial%d %s %s des_get_error_info %s\n",
			dindex, dname, (m->des_get_error_info != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	ret = m->des_get_error_info(des_if, deserializerErrorInfo, isRemoteError, linkErrorMask);
	return ret;
}

/**
 * @brief Get generic deserializer error information
 * This method queries the driver for detailed error information and populates a provided buffer
 * for the deserializer associated with the device index.
 * The contents, size written, and order are determined by the driver.
 *
 * @param[out] deserializerPinState  Buffer to populate with deserializer Pin level
 */
int32_t camera_deserial_get_pin_state(void *const deserializerPinState)
{
	int32_t ret = RET_OK;
	int8_t *state = (int8_t*)deserializerPinState;
	uint32_t pin_value = 0;
	memset(deserializerPinState, 0, MAX_TEST_GPIO_ID * sizeof(int8_t));
	int32_t gpio_id = 0;

	vin_gpio_lock();
	for(int32_t i = 0; i < MAX_TEST_GPIO_ID; i++) {
		gpio_id = deserial_test_gpio[i];
		if(gpio_id != -1) {
			ret |= vin_gpio_get_value(gpio_id, &pin_value);
			if(ret == RET_OK)
				state[i] = pin_value;
			else
				state[i] = -1;
		}
	}
	vin_gpio_unlock();
	return ret;
}