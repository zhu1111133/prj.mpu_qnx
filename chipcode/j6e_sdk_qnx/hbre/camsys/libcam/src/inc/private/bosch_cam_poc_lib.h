#ifndef __BOSCH_CAM_POC_LIB_H__
#define __BOSCH_CAM_POC_LIB_H__

#include <stdint.h>

#include "camera_mod_poc_data.h"
#include "bosch_camera_deserial_dev.h"
#include "bosch_cam_sensor_lib.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Read the data from the register.
 *
 * @param[in]   pocInfo          A pointer (of type @ref poc_info_t) to the poc information structure.
 *                               Valid value: [non-NULL]
 * @param[in]   registerAddr     The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength       Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[out]  dataBuff         Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
extern int32_t poc_read_register(deserial_info_t *const desInfo,
                                 uint16_t const registerAddr,
                                 uint16_t const dataLength,
                                 uint8_t *const dataBuffer);
/**
 * @brief Write the data from the register.
 *
 * @param[in]   desInfo          A pointer (of type @ref poc_info_t) to the poc information structure.
 *                               Valid value: [non-NULL]
 * @param[in]   registerAddr     The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength       Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[out]  dataBuff         Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
extern int32_t poc_write_register(deserial_info_t *const desInfo,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer);


#ifdef __cplusplus
}
#endif

#endif /* __BOSCH_CAM_POC_LIB_H__ */
