#include "bosch_cam_deserial_lib.h"
#include "camera_mod_deserial.h"
#include "hb_camera_error.h"

int32_t
deserializer_read_register(deserial_info_t *const desInfo,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    if (NULL == desInfo || NULL == dataBuffer) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    deserial_module_t *deserializer_module = NULL;
    deserializer_module = DESERIAL_MODULE_T(desInfo->deserial_ops);
    if (NULL == deserializer_module) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    if (NULL == deserializer_module->read_register) {
        return -HBN_STATUS_CAM_NOT_SUPPORT;
    }

    status = deserializer_module->read_register(desInfo, registerAddr, dataLength, dataBuffer);

    return status;
}

int32_t
deserializer_write_register(deserial_info_t *const desInfo,
                            uint16_t const registerAddr,
                            uint16_t const dataLength,
                            uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    if (NULL == desInfo || NULL == dataBuffer) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    deserial_module_t *deserializer_module = NULL;
    deserializer_module = DESERIAL_MODULE_T(desInfo->deserial_ops);
    if (NULL == deserializer_module) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    if (NULL == deserializer_module->write_register) {
        return -HBN_STATUS_CAM_NOT_SUPPORT;
    }

    status = deserializer_module->write_register(desInfo, registerAddr, dataLength, dataBuffer);

    return status;
}
