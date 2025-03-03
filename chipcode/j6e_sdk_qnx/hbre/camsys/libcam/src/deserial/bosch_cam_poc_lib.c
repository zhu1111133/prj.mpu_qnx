#include "bosch_cam_poc_lib.h"
#include "hb_camera_error.h"
#include "camera_log.h"
#include "bosch_power_switch/bosch_power_switch.h"

int32_t
poc_read_register(deserial_info_t *const desInfo,
                  uint16_t const registerAddr,
                  uint16_t const dataLength,
                  uint8_t *const dataBuffer)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;
    PocAccessControl I2cAccess;

	if((desInfo == NULL) || (desInfo->deserial_ops == NULL) || (dataBuffer == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)desInfo->index;
	dname = desInfo->deserial_name;
	m = DESERIAL_MODULE_T(desInfo->deserial_ops);

	if ((m->do_poc_command == NULL))
	{
		cam_err("deserial%d %s %s do_poc_command %s\n",
			dindex, dname, (m->do_poc_command != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
    I2cAccess.registerAddr = registerAddr;
    I2cAccess.dataLength = dataLength;
    I2cAccess.dataBuffer = dataBuffer;
	ret = m->do_poc_command(desInfo, -1, CMD_GET_POC_REGISTER, (void*)&I2cAccess);
	return ret;
}

int32_t
poc_write_register(deserial_info_t *const desInfo,
                   uint16_t const registerAddr,
                   uint16_t const dataLength,
                   uint8_t *const dataBuffer)
{
	int32_t ret = RET_OK;
	deserial_module_t *m;
	int32_t dindex;
	char *dname;
    PocAccessControl I2cAccess;

	if((desInfo == NULL) || (desInfo->deserial_ops == NULL) || (dataBuffer == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	dindex = (int32_t)desInfo->index;
	dname = desInfo->deserial_name;
	m = DESERIAL_MODULE_T(desInfo->deserial_ops);

	if ((m->do_poc_command == NULL))
	{
		cam_err("deserial%d %s %s do_poc_command %s\n",
			dindex, dname, (m->do_poc_command != NULL) ? "has" : "no");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
    I2cAccess.registerAddr = registerAddr;
    I2cAccess.dataLength = dataLength;
    I2cAccess.dataBuffer = dataBuffer;
	ret = m->do_poc_command(desInfo, -1, CMD_SET_POC_REGISTER, (void*)&I2cAccess);
	return ret;
}
