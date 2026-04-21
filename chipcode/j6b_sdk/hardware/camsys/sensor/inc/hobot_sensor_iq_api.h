/**
 * @file hobot_sensor_iq_api.h
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#ifndef __HOBOT_SENSOR_IQ_API_H__
#define __HOBOT_SENSOR_IQ_API_H__  /* PRQA S 0603*/ /*macro*/

#include "osal.h"

/**
 * @struct _calib_table
 * Define the parameter look up table.
 * @NO{S10E02C09}
 */
typedef struct _calib_table {
	void *ptr;       /**< calibration data. */
	uint16_t rows;   /**< the rows of calibration lut. */
	uint16_t cols;   /**< the cols of calibration lut. */
	uint16_t width;  /**< the data width of calibration lut. */
} calib_table;

/**
 * @enum color_mode_e
 * Describe color mode
 */
typedef enum color_mode_e {
	RGB_Mode = 0,      /**< rgb mode */
	GREY_Mode = 1,     /**< grey mode */
} color_mode_t;

/**
 * @struct sensor_iq_ops_s
 * Define operation func table.
 * @NO{S10E02C09}
 */
struct sensor_iq_ops_s {
	int32_t (*p_sensor_iq_calib_name)(uint32_t flow_id, char *name, uint32_t size);
	int32_t (*p_sensor_iq_change_rgbir_mode)(uint32_t flow_id, color_mode_t mode);
	int32_t (*p_sensor_iq_get_calib_data)(uint32_t flow_id, uint32_t index, calib_table *lut);
	int32_t (*p_sensor_iq_api_calib)(uint32_t flow_id, uint32_t id, uint32_t direction, void *data, uint32_t data_size);
	int32_t (*p_sensor_iq_set_ir_remove_ratio)(uint32_t flow_id, uint32_t flag, uint32_t ratio_id);
	int32_t (*p_sensor_iq_set_fireware_status)(uint32_t flow_id, uint32_t status);
	uint32_t end_magic;
};

#define VIN_IQ_SUB_OPS_END_MAGIC(t)       ((0x26272829u) | (((uint32_t)t) & 0xfu))

#endif /* __HOBOT_SENSOR_IQ_API_H__ */
