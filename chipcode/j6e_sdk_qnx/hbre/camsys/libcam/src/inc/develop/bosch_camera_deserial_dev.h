/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Bosch, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_deserial_dev.h
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#ifndef __BOSCH_CAMERA_DESERIAL_DEV_H__
#define __BOSCH_CAMERA_DESERIAL_DEV_H__

#include <stdint.h>
#include <stdbool.h>
#ifndef HOBOT_MCU_CAMSYS
#include <sys/ioctl.h>
#endif

#include "camera_mod_deserial_data.h"
#include "hobot_deserial_uapi.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DES1_SENSOR_SIOD_GPIO_ID,
    DES1_SENSOR_SIOA_GPIO_ID,
    DES1_LOCK_GPIO_ID,
    DES1_ERRB_GPIO_ID,
    DES1_SENSOR_SIOB_GPIO_ID,
    DES1_SENSOR_SIOC_GPIO_ID,

    DES2_SENSOR_SIOD_GPIO_ID,
    DES2_SENSOR_SIOA_GPIO_ID,
    DES2_LOCK_GPIO_ID,
    DES2_ERRB_GPIO_ID,
    DES2_SENSOR_SIOB_GPIO_ID,
    DES2_SENSOR_SIOC_GPIO_ID,

    DES0_SENSOR_SIOA_GPIO_ID,
    DES0_LOCK_GPIO_ID,
    DES0_ERRB_GPIO_ID,
    DES0_SENSOR_SIOB_GPIO_ID,
    DES0_SENSOR_SIOC_GPIO_ID,

    SER2_LOCK_GPIO_ID,
    SER2_ERRB_GPIO_ID,
    MAX_TEST_GPIO_ID,
}DESERIAL_GPIO_ID;

static int32_t deserial_test_gpio[MAX_TEST_GPIO_ID] = { 451, 448, 441, 498, 449, 450,
                                         455, 452, 477, 475, 453, 454,
                                         445, 463, 462, 446, 447,
                                         485, 486};
typedef struct {
    bool isLockPinAsserted; // Bool value. Set to true if deserializer lock pin asserted.
    uint8_t linkEnableMask; // Mask for link enable state. bit [0:3] means link enable status.1: link enable, 0:link disable.
    uint8_t lockStatus;     // For each bit, 0: not locked, 1: locked. [0:3]: Link Lock, [4:7] Video Lock
} DeserializerLockStatus;

typedef struct {
	bool isErrbAsserted;  // Bool value. Set to true if deserializer errb asserted.
	bool isRemoteError;   // Bool value. Set to true if remote serializer error detected.
	uint16_t linkErrorMask;  // Mask for link error state. Valid range: [0x0000, 0x1111].
} DeserializerErrbStatus;

typedef struct {
	bool isSnrErrbAsserted; //Bool value. Sensor errb asserted
	bool isSerErrbAsserted; //Bool value. Serializer errb asserted
	bool isPoCErrbAsserted; //Bool value. PMIC errb asserted
} CameraModuleErrbStatus;

typedef enum {
    CAM_MODULE_ERROR_READ_SENSOR,
    CAM_MODULE_ERROR_READ_SERIALIZER,
    CAM_MODULE_ERROR_READ_ALL,
} ModuleErrorReadFlag;

extern int32_t camera_deserial_get_link_status(deserial_info_t *const des_if, void *const lock_status);

int32_t camera_deserial_do_poc_command(deserial_info_t *const des_if, int32_t const link, uint8_t const cmd_type, void *const data);

int32_t camera_deserial_get_errb_status(deserial_info_t *const des_if, void *const DesErrbStatus);

int32_t camera_deserial_get_error_info(deserial_info_t *const des_if, void *const deserializerErrorInfo,
                                        void *const isRemoteError, void *const linkErrorMask);

int32_t camera_deserial_get_pin_state(void *const deserializerPinState);
#ifdef __cplusplus
}
#endif

#endif /* __BOSCH_CAMERA_DESERIAL_DEV_H */


