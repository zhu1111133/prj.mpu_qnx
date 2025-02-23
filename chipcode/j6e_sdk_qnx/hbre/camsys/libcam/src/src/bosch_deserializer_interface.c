#include "hb_camera_error.h"
#include "cam_runtime.h"
#include "camera_mod_deserial_data.h"

#include "bosch_deserializer_interface.h"
#include "bosch_cam_poc_lib.h"
#include "bosch_cam_deserial_lib.h"


int32_t
hbn_des_set_register_value(uint32_t const deviceIndex,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    deserial_info_t *des_info = NULL;
    status = camera_run_des_get(deviceIndex, NULL, NULL, &des_info, NULL);
    if (status < 0 || NULL == des_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = deserializer_write_register(des_info, registerAddr, dataLength, dataBuffer);

    return status;
}

int32_t
hbn_des_get_register_value(uint32_t const deviceIndex,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    deserial_info_t *des_info = NULL;
    status = camera_run_des_get(deviceIndex, NULL, NULL, &des_info, NULL);
    if (status < 0 || NULL == des_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = deserializer_read_register(des_info, registerAddr, dataLength, dataBuffer);

    return status;
}

int32_t
hbn_poc_set_register_value(uint32_t const deviceIndex,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    deserial_info_t *des_info = NULL;
    status = camera_run_des_get(deviceIndex, NULL, NULL, &des_info, NULL);
    if (status < 0 || NULL == des_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = poc_write_register(des_info, registerAddr, dataLength, dataBuffer);

    return status;
}

int32_t
hbn_poc_get_register_value(uint32_t const deviceIndex,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    deserial_info_t *des_info = NULL;
    status = camera_run_des_get(deviceIndex, NULL, NULL, &des_info, NULL);
    if (status < 0 || NULL == des_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = poc_read_register(des_info, registerAddr, dataLength, dataBuffer);

    return status;
}

