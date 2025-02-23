#ifndef __BOSCH_CAM_MOD_POC_H__
#define __BOSCH_CAM_MOD_POC_H__

#include <stdint.h>

#include "camera_mod_poc_data.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOSCH_POC_FUNC \
    int32_t (*read_register)(poc_info_t *const pocInfo,     \
                             uint16_t const registerAddr,   \
                             uint16_t const dataLength,     \
                             uint8_t *const dataBuffer);    \
    int32_t (*write_register)(poc_info_t *const pocInfo,    \
                              uint16_t const registerAddr,  \
                              uint16_t const dataLength,    \
                              uint8_t *const dataBuffer);   \

#ifdef __cplusplus
}
#endif

#endif /* __BOSCH_CAM_MOD_POC_H__ */