/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2024 Bosch.
 * All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)		"[max96724_bosch_diag]:[%s][%d]" fmt, __func__, __LINE__

#include <stdio.h>
#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "./max_common.h"
#include "./max96724_bosch_diag.h"

static bool i2c_comms_failed[3] = {0};

static void set_i2c_comms_error(uint32_t bus, bool flag)
{
	i2c_comms_failed[bus] = flag;
}

int get_i2c_comms_error(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	uint32_t bus = max96724_info->bus_num;
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_I2C_COMMS_ERROR] = i2c_comms_failed[bus];
	if(i2c_comms_failed[bus])
		i2c_comms_failed[bus] = FALSE; //clear

	return HBN_STATUS_SUCESS;
}

int32_t bosch_deserial_read_register(uint32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = RET_OK, k;

	k = CAM_I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("deserial read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("deserial read 0x%2x fail \n", reg_addr);
		set_i2c_comms_error(bus, TRUE);
		return ret;
	}

	return ret;
}

int32_t bosch_deserial_write_register(uint32_t bus, uint8_t i2c_addr, uint32_t reg_addr, uint8_t data)
{
	int32_t ret = RET_OK, k;

	k = CAM_I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_write_reg16_data8(bus, i2c_addr,
						reg_addr, data);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("deserial write reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("deserial write 0x%2x fail \n", reg_addr);
		set_i2c_comms_error(bus, TRUE);
		return ret;
	}

	return ret;
}

int32_t bosch_deserial_write_readback(uint32_t bus, uint8_t i2c_addr, uint32_t reg_addr, uint8_t data, uint8_t mask)
{
	int32_t ret = RET_OK, k;
	uint8_t reg_val = 0;

	ret = bosch_deserial_write_register(bus, i2c_addr, reg_addr, data);
	if (ret < 0) {
		vin_err("deserial write 0x%2x fail \n", reg_addr);
		return ret;
	}

	ret = bosch_deserial_read_register(bus, i2c_addr, reg_addr);
	if (ret < 0) {
		vin_err("deserial read 0x%2x fail \n", reg_addr);
		return ret;
	}

	reg_val = (ret & 0xFF);

	if((data & mask) != (reg_val & mask))
	{
		vin_err("deserial readback 0x%2x fail, 0x%x != 0x%x, mask:0x%x \n", reg_addr, data, reg_val, mask);
		set_i2c_comms_error(bus, TRUE);
		return -1;
	}

	return ret;
}

static int write_register_bits(deserial_info_t *const max96724_info, uint16_t address,
							   uint8_t mask, uint8_t value)
{
	uint32_t bus, deserial_addr;
	uint8_t ret = 0, val = 0;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	val = bosch_deserial_read_register(bus, deserial_addr, address);
	if (val < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return val;
	}

	val = (val & ~mask) | (value & mask);

	ret = bosch_deserial_write_register(bus, deserial_addr,
					   address, val);
	if (ret < 0) {
		vin_err("deserial%d %s write reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}

	return HBN_STATUS_SUCESS;
}

//SM1、SM3、SM6
static int clear_rt_fault(deserial_info_t *const max96724_info)
{
	uint8_t ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t rt_gpio_addr[DESERIALIZER_MAX_NUM_LINK] = {0xA7, 0xAF, 0xB7, 0xBF};
	uint16_t rt_cc_addr[DESERIALIZER_MAX_NUM_LINK] = {0x507, 0x517, 0x527, 0x536};

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++)
	{
		//read for clear
		ret = bosch_deserial_read_register(bus, deserial_addr, rt_gpio_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, rt_gpio_addr[i]);
			return ret;
		}
		ret = bosch_deserial_read_register(bus, deserial_addr, rt_cc_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, rt_cc_addr[i]);
			return ret;
		}
	}
	return HBN_STATUS_SUCESS;
}
int get_rt_error(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x2E;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++) {
		deserializerErrorInfo->linkFailureType[i][MAX96724_GMSL2_LINK_ARQ_RETRANS_ERR] = ((ret & BIT(4+i))?1:0);
		deserializerErrorInfo->linkFailureType[i][MAX96724_GMSL2_LINK_MAX_RETRANS_ERR] = ((ret & BIT(i))?1:0);
	}

	//clear retransmission fault status
	if(ret != 0) {
		ret = clear_rt_fault(max96724_info);
		if (ret != 0) {
			vin_err("clera rt fault register failed !!!\n");
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}

int get_InitPhase_rt_error(deserial_info_t *const max96724_info,
						InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x2E;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	InitPhaseFailureType[MAX96724_GMSL2_LINKA_MAX_RETRANS_ERR] = ((ret & BIT(0))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKB_MAX_RETRANS_ERR] = ((ret & BIT(1))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKC_MAX_RETRANS_ERR] = ((ret & BIT(2))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKD_MAX_RETRANS_ERR] = ((ret & BIT(3))?1:0);
	return HBN_STATUS_SUCESS;
}
//SM2
int get_video_line_crc_error(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	//pipe 0
	address = 0x100;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[0][MAX96724_PIPELINE_LCRC_ERR] = ((ret & 0x80)?1:0);

	//pipe 1
	address = 0x112;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[1][MAX96724_PIPELINE_LCRC_ERR] = ((ret & 0x80)?1:0);

	//pipe 2
	address = 0x124;
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x124);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[2][MAX96724_PIPELINE_LCRC_ERR] = ((ret & 0x80)?1:0);

	//pipe 3
	address = 0x136;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[3][MAX96724_PIPELINE_LCRC_ERR] = ((ret & 0x80)?1:0);

	//read for clear
	address = 0x2A;//LCRC_ERR Main flag
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	return HBN_STATUS_SUCESS;
}

int get_video_seq_error(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	//pipe 0
	address = 0x108;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[0][MAX96724_PIPELINE_SEQ_ERR] = ((ret & BIT(4))?1:0);

	//pipe 1
	address = 0x11A;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[1][MAX96724_PIPELINE_SEQ_ERR] = ((ret & BIT(4))?1:0);

	//pipe 2
	address = 0x12C;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[2][MAX96724_PIPELINE_SEQ_ERR] = ((ret & BIT(4))?1:0);

	//pipe 3
	address = 0x13E;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[3][MAX96724_PIPELINE_SEQ_ERR] = ((ret & BIT(4))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM5
int get_decode_error(deserial_info_t *const max96724_info,
						 ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x26;
	uint16_t decode_errCnt_addr[DESERIALIZER_MAX_NUM_LINK] = {0x35, 0x36, 0x37, 0x38};

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++) {
		deserializerErrorInfo->linkFailureType[i][MAX96724_GMSL2_LINK_DEC_ERR] = ((ret & BIT(i))?1:0);
	}

	//read for clear
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++)
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, decode_errCnt_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, decode_errCnt_addr[i]);
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}

//SM5
static int get_InitPhase_decode_error(deserial_info_t *const max96724_info,
						 InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x26;
	uint16_t decode_errCnt_addr[DESERIALIZER_MAX_NUM_LINK] = {0x35, 0x36, 0x37, 0x38};

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	InitPhaseFailureType[MAX96724_GMSL2_LINKA_DEC_ERR] = ((ret & BIT(0))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKB_DEC_ERR] = ((ret & BIT(1))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKC_DEC_ERR] = ((ret & BIT(2))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKD_DEC_ERR] = ((ret & BIT(3))?1:0);

	//read for clear
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++)
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, decode_errCnt_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, decode_errCnt_addr[i]);
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}

//SM7
int get_ov_uv_voltage_flag(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//Over voltage
	address = 0x49;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//VDD18 Over Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDD18_OV] = ((ret & 0x01)?1:0);
	//VDDIO Over Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDDIO_OV] = ((ret & 0x02)?1:0);
	//VTERM Over Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VTERM_OV] = ((ret & 0x04)?1:0);
	//VDD_sw Over Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDDsw_OV_FLAG] = ((ret & 0x08)?1:0);

	//Under Voltage
	address = 0x12;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//VDD_sw Under Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDDsw_UV_FLAG] = !((ret & 0x04)?1:0);
	//VDD18 Under Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDD18_UV] = !((ret & 0x01)?1:0);
	//VDDIO Under Voltage
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VDDIO_UV] = !((ret & 0x02)?1:0);
	//VTERM Under Voltage
	address = 0x4B;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_VTERM_UV] = !((ret & 0x20)?1:0);
	return HBN_STATUS_SUCESS;
}

static int get_InitPhase_ov_uv_voltage_flag(deserial_info_t *const max96724_info,
						InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//Over voltage
	address = 0x49;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//VDD18 Over Voltage
	InitPhaseFailureType[MAX96724_VDD18_OV] = ((ret & 0x01)?1:0);
	//VDDIO Over Voltage
	InitPhaseFailureType[MAX96724_VDDIO_OV] = ((ret & 0x02)?1:0);
	//VTERM Over Voltage
	InitPhaseFailureType[MAX96724_VTERM_OV] = ((ret & 0x04)?1:0);
	//VDD_sw Over Voltage
	InitPhaseFailureType[MAX96724_VDDsw_OV_FLAG] = ((ret & 0x08)?1:0);

	//Under Voltage
	address = 0x12;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//VDD_sw Under Voltage
	InitPhaseFailureType[MAX96724_VDDsw_UV_FLAG] = !((ret & 0x04)?1:0);
	//VDD18 Under Voltage
	InitPhaseFailureType[MAX96724_VDD18_UV] = !((ret & 0x01)?1:0);
	//VDDIO Under Voltage
	InitPhaseFailureType[MAX96724_VDDIO_UV] = !((ret & 0x02)?1:0);
	//VTERM Under Voltage
	address = 0x4B;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	InitPhaseFailureType[MAX96724_VTERM_UV] = !((ret & 0x20)?1:0);
	return HBN_STATUS_SUCESS;
}

//SM8
int get_line_fault(deserial_info_t *const max96724_info,
						ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//Line fault 0~1
	address = 0xE1;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//Line_fault_0
	deserializerErrorInfo->linkFailureType[0][MAX96724_GMSL2_LINK_LINE_FAULT] = ((ret & 0x0F)==0x02)?0:1;
	//Line fault_1
	deserializerErrorInfo->linkFailureType[1][MAX96724_GMSL2_LINK_LINE_FAULT] = ((ret & 0xF0)==0x20)?0:1;

	//Line fault 2~3
	address = 0xE2;
	ret = bosch_deserial_read_register(bus, deserial_addr, 0xE2);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	//Line_fault_2
	deserializerErrorInfo->linkFailureType[2][MAX96724_GMSL2_LINK_LINE_FAULT] = ((ret & 0x0F)==0x02)?0:1;
	//Line fault_3
	deserializerErrorInfo->linkFailureType[3][MAX96724_GMSL2_LINK_LINE_FAULT] = ((ret & 0xF0)==0x20)?0:1;


	//read for clear
	address = 0x28;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	return HBN_STATUS_SUCESS;
}

//SM9
int get_idle_error(deserial_info_t *const max96724_info,
						 ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x2C;
	uint16_t idle_errCnt_addr[DESERIALIZER_MAX_NUM_LINK] = {0x39, 0x3A, 0x3B, 0x3C};

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++) {
		deserializerErrorInfo->linkFailureType[i][MAX96724_GMSL2_LINK_IDLE_ERR] = ((ret & BIT(i))?1:0);
	}

	//read for clear
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++)
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, idle_errCnt_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, idle_errCnt_addr[i]);
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}

static int get_InitPhase_idle_error(deserial_info_t *const max96724_info,
						 InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x2C;
	uint16_t idle_errCnt_addr[DESERIALIZER_MAX_NUM_LINK] = {0x39, 0x3A, 0x3B, 0x3C};

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	InitPhaseFailureType[MAX96724_GMSL2_LINKA_IDLE_ERR] = ((ret & BIT(0))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKB_IDLE_ERR] = ((ret & BIT(1))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKC_IDLE_ERR] = ((ret & BIT(2))?1:0);
	InitPhaseFailureType[MAX96724_GMSL2_LINKD_IDLE_ERR] = ((ret & BIT(3))?1:0);

	//read for clear
	for(int i = 0; i < DESERIALIZER_MAX_NUM_LINK; i++)
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, idle_errCnt_addr[i]);
		if (ret < 0) {
			vin_err("deserial%d %s read reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, idle_errCnt_addr[i]);
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}
//SM11
#define PHY_1X4B_MODE 0x10
#define PHY_1X4A_MODE 0x08
#define PHY_2X4_MODE 0x04
#define PHY_4X2_MODE 0x01
int get_dpll_lock_state(deserial_info_t *const max96724_info,
						 ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint8_t phy_mode = 0;
	uint32_t bus, deserial_addr;
	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	uint16_t address = 0;

	address = 0x8A0;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	phy_mode = (ret & 0x1F);

	address = 0x400;
	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	if(PHY_2X4_MODE == phy_mode) {
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL0_UNLOCK] = 0;
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL1_UNLOCK] = !((ret & BIT(5))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL2_UNLOCK] = !((ret & BIT(6))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL3_UNLOCK] = 0;
	} else if(PHY_1X4A_MODE == phy_mode) {
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL0_UNLOCK] = 0;
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL1_UNLOCK] = !((ret & BIT(5))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL2_UNLOCK] = !((ret & BIT(6))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL3_UNLOCK] = !((ret & BIT(7))?1:0);
	} else if(PHY_1X4B_MODE == phy_mode) {
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL0_UNLOCK] = !((ret & BIT(4))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL1_UNLOCK] = !((ret & BIT(5))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL2_UNLOCK] = !((ret & BIT(6))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL3_UNLOCK] = 0;
	} else { //PHY 4X2 Mode
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL0_UNLOCK] = !((ret & BIT(4))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL1_UNLOCK] = !((ret & BIT(5))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL2_UNLOCK] = !((ret & BIT(6))?1:0);
		deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_CSIDPLL3_UNLOCK] = !((ret & BIT(7))?1:0);
	}
	return HBN_STATUS_SUCESS;
}
//SM12、SM14
int get_lm_cmd_overflow_error(deserial_info_t *const max96724_info,
						 ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x40A;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[0][MAX96724_PIPELINE_LMO_OVERFLOW_ERR] = ((ret & BIT(0))?1:0);
	deserializerErrorInfo->pipelineFailureType[1][MAX96724_PIPELINE_LMO_OVERFLOW_ERR] = ((ret & BIT(1))?1:0);
	deserializerErrorInfo->pipelineFailureType[2][MAX96724_PIPELINE_LMO_OVERFLOW_ERR] = ((ret & BIT(2))?1:0);
	deserializerErrorInfo->pipelineFailureType[3][MAX96724_PIPELINE_LMO_OVERFLOW_ERR] = ((ret & BIT(3))?1:0);

	deserializerErrorInfo->pipelineFailureType[0][MAX96724_PIPELINE_CMD_OVERFLOW_ERR] = ((ret & BIT(4))?1:0);
	deserializerErrorInfo->pipelineFailureType[1][MAX96724_PIPELINE_CMD_OVERFLOW_ERR] = ((ret & BIT(5))?1:0);
	deserializerErrorInfo->pipelineFailureType[2][MAX96724_PIPELINE_CMD_OVERFLOW_ERR] = ((ret & BIT(6))?1:0);
	deserializerErrorInfo->pipelineFailureType[3][MAX96724_PIPELINE_CMD_OVERFLOW_ERR] = ((ret & BIT(7))?1:0);
	return HBN_STATUS_SUCESS;
}

//SM17
static int mfp_open_detect(deserial_info_t *const max96724_info, int32_t mfp)
{
	int deserial_idx, ret = 0;
	uint8_t pu_val, pd_val;
	uint32_t bus, deserial_addr;
	uint16_t mfp_base_addr = 0;
	uint8_t backup_reg0, backup_reg1;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	deserial_idx = max96724_info->index;
	mfp_base_addr = 0x300 + mfp * 3;

	//backup register
	ret = bosch_deserial_read_register(bus, deserial_addr, mfp_base_addr);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr);
		return ret;
	}
	backup_reg0 = ret;
	ret = bosch_deserial_read_register(bus, deserial_addr, mfp_base_addr+1);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr+1);
		return ret;
	}
	backup_reg1 = ret;

	ret = write_register_bits(max96724_info, mfp_base_addr, 0x80, 0x80);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr);
		return ret;
	}

	ret = write_register_bits(max96724_info, mfp_base_addr+1, 0xC0, 0x40);//PULL UP
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr+1);
		return ret;
	}
	ret = bosch_deserial_read_register(bus, deserial_addr, mfp_base_addr);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr, mfp);
		return ret;
	}

	pu_val = ((ret & 0x08)?1:0);
	vin_info("desIdx_%d mfp_%d pu_val:%d\n", deserial_idx, mfp, pu_val);

	ret = write_register_bits(max96724_info, mfp_base_addr+1, 0xC0, 0x80);//PULL DOWN
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr+1);
		return ret;
	}
	ret = bosch_deserial_read_register(bus, deserial_addr, mfp_base_addr);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr);
		return ret;
	}
	pd_val = ((ret & 0x08)?1:0);
	vin_info("desIdx_%d mfp_%d pd_val:%d\n", deserial_idx, mfp, pd_val);

	//restore backup register
	ret = bosch_deserial_write_register(bus, deserial_addr, mfp_base_addr, backup_reg0);
	if (ret < 0) {
		vin_err("deserial%d %s write reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr);
		return ret;
	}
	ret = bosch_deserial_write_register(bus, deserial_addr, mfp_base_addr+1, backup_reg1);
	if (ret < 0) {
		vin_err("deserial%d %s write reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, mfp_base_addr+1);
		return ret;
	}
	if(pd_val != pu_val){
		vin_info("desIdx_%d mfp_%d pd_val != pu_val\n", deserial_idx, mfp);
		return -1;
	} else {
		return HBN_STATUS_SUCESS;
	}
}

//SM17
static int gpio_diag_open_detect(deserial_info_t *const max96724_info,
					InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int deserial_idx;
	int ret = 0;

	deserial_idx = max96724_info->index;
	if(0 == deserial_idx) {
		//LOCK PIN-MFP4
		ret = mfp_open_detect(max96724_info, 4);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_LOCK_PIN_OPEN_DETECT_ERR] = 1;
		}
		//ERRB PIN-MFP5
		ret = mfp_open_detect(max96724_info, 5);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}
		//Sensor Error pin
		//SIOA_ERR
		ret = mfp_open_detect(max96724_info, 3);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOA_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
		//SIOB_ERR
		ret = mfp_open_detect(max96724_info, 7);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOB_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
		//SIOC_ERR
		ret = mfp_open_detect(max96724_info, 8);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOC_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
	} else if(1 == deserial_idx || 4 == deserial_idx) {
		//LOCK PIN-MFP4
		ret = mfp_open_detect(max96724_info, 4);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_LOCK_PIN_OPEN_DETECT_ERR] = 1;
		}
		//ERRB PIN-MFP5
		ret = mfp_open_detect(max96724_info, 5);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}
		//Sensor Error pin
		//SIOA_ERR
		ret = mfp_open_detect(max96724_info, 3);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOA_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
		//SIOB_ERR
		ret = mfp_open_detect(max96724_info, 7);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOB_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
		//SIOC_ERR
		ret = mfp_open_detect(max96724_info, 8);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOC_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
		//SIOD_ERR
		ret = mfp_open_detect(max96724_info, 2);
		if(ret != 0) {
			InitPhaseFailureType[MAX96724_SIOD_ERR_PIN_OPEN_DETECT_ERR] = 1;
		}
	}else {
		return -1;
	}
	vin_info("gpio_diag_open_detect done\n");
	return HBN_STATUS_SUCESS;
}

//SM19
static int get_efuse_error(deserial_info_t *const max96724_info,
					InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint16_t address = 0x4E;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, address);
	if (ret < 0) {
		vin_err("deserial%d %s read reg 0x%x fail\n",
			max96724_info->index, max96724_info->deserial_name, address);
		return ret;
	}
	InitPhaseFailureType[MAX96724_EFUSE_CRC] = ((ret & BIT(4))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM22
int get_sram_line_crc_error(deserial_info_t *const max96724_info,
					ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, 0x458);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	deserializerErrorInfo->pipelineFailureType[0][MAX96724_PIPELINE_MEM_ERR] = ((ret & BIT(0))?1:0);
	deserializerErrorInfo->pipelineFailureType[1][MAX96724_PIPELINE_MEM_ERR] = ((ret & BIT(1))?1:0);
	deserializerErrorInfo->pipelineFailureType[2][MAX96724_PIPELINE_MEM_ERR] = ((ret & BIT(2))?1:0);
	deserializerErrorInfo->pipelineFailureType[3][MAX96724_PIPELINE_MEM_ERR] = ((ret & BIT(3))?1:0);

	return HBN_STATUS_SUCESS;
}

//errb state
int get_errb_state(deserial_info_t *const max96724_info,
					ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint32_t bus, deserial_addr;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//ErrB
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x1A);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}

	deserializerErrorInfo->globalFailureType[MAX96724_GLOBAL_ERR] = ((ret & BIT(2))?1:0);

	return HBN_STATUS_SUCESS;
}

//remote error
int get_remote_error(deserial_info_t *const max96724_info, uint8_t *const isRemoteError)
{
	int ret = 0;
	uint32_t bus, deserial_addr;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//Remote ErrB
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x2A);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}

	*isRemoteError = ((ret & 0x02)?1:0);

	return HBN_STATUS_SUCESS;
}

//SM18
int get_unlock_state(deserial_info_t *const max96724_info,
						 ErrorStatusDeserializer *const deserializerErrorInfo)
{
	int ret = 0;
	uint8_t lock_en = 0;
	uint32_t bus, deserial_addr;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//lock enable
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x06);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	lock_en = (ret & 0x0F);

	if(lock_en & 0x01)//LINK A
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, 0x1A);
		if (ret < 0) {
			vin_err("deserial%d %s read reg %d fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
		deserializerErrorInfo->linkFailureType[0][MAX96724_GMSL2_LINK_UNLOCK_ERR] = !((ret & BIT(3))?1:0);
	}
	if(lock_en & 0x02)//LINK B
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, 0x0A);
		if (ret < 0) {
			vin_err("deserial%d %s read reg %d fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
		deserializerErrorInfo->linkFailureType[1][MAX96724_GMSL2_LINK_UNLOCK_ERR] = !((ret & BIT(3))?1:0);
	}
	if(lock_en & 0x04)//LINK C
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, 0x0B);
		if (ret < 0) {
			vin_err("deserial%d %s read reg %d fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
		deserializerErrorInfo->linkFailureType[2][MAX96724_GMSL2_LINK_UNLOCK_ERR] = !((ret & BIT(3))?1:0);
	}
	if(lock_en & 0x08)//LINK D
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, 0x0C);
		if (ret < 0) {
			vin_err("deserial%d %s read reg %d fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
		deserializerErrorInfo->linkFailureType[3][MAX96724_GMSL2_LINK_UNLOCK_ERR] = !((ret & BIT(3))?1:0);
	}
	return HBN_STATUS_SUCESS;
}


//link error mask
int get_link_error_mask(deserial_info_t *const max96724_info, uint8_t *const linkErrorMask)
{
	int ret = 0;
	uint32_t bus, deserial_addr;
	uint8_t error_mask = 0;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	//link A ERRB Rx
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x30);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	error_mask |= ((!((ret & 0x40)?1:0)) << 0);
	//link B ERRB Rx
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x31);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	error_mask |= ((!((ret & 0x40)?1:0)) << 1);
	//link C ERRB Rx
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x32);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	error_mask |= ((!((ret & 0x40)?1:0)) << 2);
	//link D ERRB Rx
	ret = bosch_deserial_read_register(bus, deserial_addr, 0x33);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	error_mask |= ((!((ret & 0x40)?1:0)) << 3);

	*linkErrorMask = error_mask;

	return HBN_STATUS_SUCESS;
}

int32_t get_init_phase_error(deserial_info_t *const max96724_info,
					InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType)
{
	int ret = HBN_STATUS_SUCESS;

	memset(InitPhaseFailureType, 0, sizeof(InitPhaseFailureTypeMAX96724));

	ret |= gpio_diag_open_detect(max96724_info, InitPhaseFailureType);
	ret |= get_InitPhase_ov_uv_voltage_flag(max96724_info, InitPhaseFailureType);
	ret |= get_InitPhase_idle_error(max96724_info, InitPhaseFailureType);
	ret |= get_InitPhase_decode_error(max96724_info, InitPhaseFailureType);
	ret |= get_efuse_error(max96724_info, InitPhaseFailureType);

	return ret;
}

int clear_errb_state(deserial_info_t *const max96724_info)
{
	int ret = 0;
	uint8_t errb_assert = 0;
	uint32_t bus, deserial_addr;
	uint8_t errb_cfg;

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;

	ret = bosch_deserial_read_register(bus, deserial_addr, 0x1A);
	if (ret < 0) {
		vin_err("deserial%d %s read reg %d fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}

	errb_assert = ((ret & BIT(2))?1:0);

	if(errb_assert)
	{
		ret = bosch_deserial_read_register(bus, deserial_addr, 0x05);
		if (ret < 0) {
			vin_err("deserial%d %s read reg %d fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
		errb_cfg = ret | 0x08;

		ret = bosch_deserial_write_register(bus, deserial_addr, 0x05, errb_cfg);
		if (ret < 0) {
			vin_err("deserial%d %s write reg 0x%x fail\n",
				max96724_info->index, max96724_info->deserial_name, 0x05);
			return ret;
		}
		vin_info("clear errb state\n");
	}
	return HBN_STATUS_SUCESS;
}