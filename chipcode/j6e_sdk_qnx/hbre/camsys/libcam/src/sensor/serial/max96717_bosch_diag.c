/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max96717_bosch_diag]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./max_serial.h"
#include "./max96717_bosch_diag.h"

#define MAX_BUS_NUM 3
#define MAX_SER_PER_BUS 11
#define MAX_MSG_CNT 0x8FF0

static SerializerInitPhaseFailureType MAX96717SerInitErr[SERIALIZER_MAX_INIT_FAILURE_TYPES] = {0};

static uint16_t msg_cnt[MAX_BUS_NUM][MAX_SER_PER_BUS] = {0};
static uint8_t enable_i2c_crc_addr[MAX_BUS_NUM][MAX_SER_PER_BUS] = {0};

static uint8_t i2c_crc_error[MAX_BUS_NUM][MAX_SER_PER_BUS] = {0};
static uint8_t i2c_MsgCnt_error[MAX_BUS_NUM][MAX_SER_PER_BUS] = {0};

static void set_MsgCnt_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SER_PER_BUS; idx++) {
		if(enable_i2c_crc_addr[bus][idx] == i2c_addr) {
			i2c_MsgCnt_error[bus][idx] = 1;
			return;
		}
	}

	return;
}

static int32_t get_MsgCnt_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t MsgCnt_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SER_PER_BUS; idx++) {
		if(enable_i2c_crc_addr[bus][idx] == i2c_addr) {
			MsgCnt_error = i2c_MsgCnt_error[bus][idx];
			i2c_MsgCnt_error[bus][idx] = 0;
			return MsgCnt_error;
		}
	}

	return 0;
}

static void set_i2c_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SER_PER_BUS; idx++) {
		if(enable_i2c_crc_addr[bus][idx] == i2c_addr) {
			i2c_crc_error[bus][idx] = 1;
			return;
		}
	}
	return;
}

static int32_t get_i2c_transaction_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t crc_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SER_PER_BUS; idx++) {
		if(enable_i2c_crc_addr[bus][idx] == i2c_addr) {
			crc_error = i2c_crc_error[bus][idx];
			i2c_crc_error[bus][idx] = 0;
			return crc_error;
		}
	}

	return 0;
}


static uint8_t Max96717_Crc8(const uint8_t *buffer, uint32_t length)
{
	uint32_t i = 0;
	uint8_t crc = 0;

	while (length--)
	{
		crc ^= *buffer++;

		for (i = 0; i < 8; i++)
		{
			if (crc & 0x80)
			{
				crc <<= 1;
				crc ^= 0x4D;
			}
			else
			{
				crc <<= 1;
			}
		}
	}

	return crc ^ 0;
}


static int32_t serial_read_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
								uint16_t reg_addr, uint8_t idx)
{
	int32_t ret = RET_OK, k;
	uint8_t crc_arry[10] = {0};
	uint8_t data[4];
	uint8_t crc_cal;
	uint16_t cnt = 0;

	k = I2C_RETRY_MAX;
	do {
		ret = camera_i2c_read_block_reg16(bus, i2c_addr, reg_addr, data, 4);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("camera read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			msg_cnt[bus][idx] = msg_cnt[bus][idx] + 2;
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("camera read 0x%2x fail \n", reg_addr);
		return ret;
	}
	//vin_dbg("dump data: 0x%x, 0x%x, 0x%x, 0x%x\n", data[0], data[1], data[2], data[3]);
	cnt = ((uint16_t)data[0] << 8) + data[1];

	crc_arry[0] = i2c_addr*2;
	crc_arry[1] = (reg_addr & 0xFF00) >> 8;
	crc_arry[2] = reg_addr & 0xFF;
	crc_arry[3] = i2c_addr*2+1;
	crc_arry[4] = data[0]; //Msg counter MSB
	crc_arry[5] = data[1]; //Msg counter LSB
	crc_arry[6] = data[2]; //data

	crc_cal = Max96717_Crc8(crc_arry, 7);

	if(crc_cal != data[3])
	{
		vin_err("bus 0x%x, i2c_addr 0x%x, reg 0x%x, crc error: 0x%x != 0x%x\n", bus, i2c_addr,
												reg_addr, crc_cal, data[3]);
		set_i2c_crc_error(bus, i2c_addr);
		return -1;
	}
	msg_cnt[bus][idx] = msg_cnt[bus][idx] + 2;
	if(msg_cnt[bus][idx] != cnt) {
		if(reg_addr != 0x1D0B) {
			vin_err("bus 0x%x, i2c_addr 0x%x idx 0x%x , reg 0x%x, msg_cnt error: 0x%x != 0x%x\n", bus, i2c_addr,idx,
													reg_addr, msg_cnt[bus][idx], cnt);
			msg_cnt[bus][idx] = cnt;
			set_MsgCnt_error(bus, i2c_addr);
		} else {
			msg_cnt[bus][idx] = ((uint16_t)data[0] << 8) + data[1];
		}
	}

	/*vin_dbg("bus 0x%x, i2c_addr 0x%x idx 0x%x, reg 0x%x, cnt:0x%x, 0x%x, data:0x%x crc: 0x%x 0x%x\n", bus, i2c_addr, idx,
											reg_addr, msg_cnt[bus][idx], cnt, data[2], crc_cal, data[3]);*/
	return data[2];
}

static int32_t serial_write_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
									uint32_t reg_addr, uint8_t data, uint8_t idx)
{
	int32_t ret = RET_OK, k;
	uint8_t crc_arry[10] = {0};
	uint8_t send_data[4];

	msg_cnt[bus][idx]++;
	crc_arry[0] = i2c_addr*2;
	crc_arry[1] = (reg_addr & 0xFF00) >> 8;
	crc_arry[2] = reg_addr & 0xFF;
	crc_arry[3] = (msg_cnt[bus][idx] & 0xFF00) >> 8;
	crc_arry[4] = msg_cnt[bus][idx] & 0xFF;
	crc_arry[5] = data;

	send_data[0] = (msg_cnt[bus][idx] & 0xFF00) >> 8;
	send_data[1] = msg_cnt[bus][idx] & 0xFF;
	send_data[2] = data;
	send_data[3] = Max96717_Crc8(crc_arry, 6);

	/*vin_dbg("bus 0x%x, i2c_addr 0x%x idx 0x%x, reg 0x%x, cnt:0x%x crc: 0x%x\n", bus, i2c_addr, idx,
											reg_addr, msg_cnt[bus][idx], send_data[3]);*/
	k = I2C_RETRY_MAX;
	do {
		ret = camera_i2c_write_block_reg16(bus, i2c_addr, reg_addr, send_data, 4);

		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			//sync msg cnt, if i2c write failed
			serial_read_with_crc(bus, i2c_addr, reg_width, 0x1D0B, idx);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr, data);
		return ret;
	}

	return ret;
}

static int32_t reset_message_counter(uint32_t bus, uint8_t i2c_addr, int32_t reg_width, uint8_t idx)
{
	int32_t ret = RET_OK;

	ret = serial_write_with_crc(bus, i2c_addr, reg_width, 0x1D08, 0x01, idx);
	if (ret < 0) {
		vin_err("serial_write_with_crc fail \n");
		return ret;
	}

	//update msg cnt
	ret = serial_read_with_crc(bus, i2c_addr, REG16_VAL8, 0x1D0B, idx);
	if (ret < 0) {
		vin_err("bosch_serial_read_with_crc fail \n");
		return ret;
	}

	vin_info("reset message counter done\n");
	return RET_OK;
}

int32_t bosch_serial_read_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
								uint16_t reg_addr)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SER_PER_BUS; i++)
	{
		if(enable_i2c_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = serial_read_with_crc(bus, i2c_addr, reg_width, reg_addr, i);
		if (ret < 0) {
			vin_err("serial_read_with_crc fail \n");
			return ret;
		}

		if(msg_cnt[bus][i] > MAX_MSG_CNT)
		{
			ret = reset_message_counter(bus, i2c_addr, reg_width, i);
			if (ret < 0) {
				vin_err("reset_message_counter fail \n");
				return ret;
			}
		}
	} else {
		ret = vin_i2c_read_retry(bus, i2c_addr, reg_width, reg_addr);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t bosch_serial_write_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
									uint32_t reg_addr, uint8_t data)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}

	for(i = 0; i < MAX_SER_PER_BUS; i++)
	{
		if(enable_i2c_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = serial_write_with_crc(bus, i2c_addr, reg_width, reg_addr, data, i);
		if (ret < 0) {
			vin_err("serial_write_with_crc fail \n");
			return ret;
		}

		if(msg_cnt[bus][i] > MAX_MSG_CNT)
		{
			ret = reset_message_counter(bus, i2c_addr, reg_width, i);
			if (ret < 0) {
				vin_err("reset_message_counter fail \n");
				return ret;
			}
		}
	} else {
		ret = vin_i2c_write_retry(bus, i2c_addr, reg_width, reg_addr, data);
		if (ret < 0) {
			vin_err("vin_i2c_write_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t bosch_serial_write_arry_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t psize, uint32_t *pdata)
{
	int32_t ret = RET_OK;

	for(uint32_t i = 0; i < psize; i++) {
		ret =  bosch_serial_write_with_crc(bus, i2c_addr, reg_width, pdata[i*2], pdata[i*2+1]);
		if (ret < 0) {
			vin_err("camera write arry 0x%2x fail \n", pdata[i*2]);
			return ret;
		}
	}

	return ret;
}

int32_t serial_i2c_crc_enbale(sensor_info_t *sensor_info)
{
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	int32_t ret;
	//enable i2c transaction crc and message counter
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0x04, 0x1F);
	if (ret < 0) {
		vin_err("serial_i2c_crc_enbale fail \n");
		return ret;
	}

	//record the serial addr which enable i2c transaciton
	enable_i2c_crc_addr[bus][sensor_info->port] = slave_addr;

	//update msg cnt
	ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, 0x1D0B);
	if (ret < 0) {
		vin_err("serial_i2c_crc_enbale fail \n");
		return ret;
	}

	vin_info("cam %d enable serial_i2c_crc\n");
	return ret;
}

int32_t max96717_diag_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint8_t serial_rclk_out = 0;

	serial_rclk_out = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_rclk_out;

	pdata = max96717_diag_setting;
	setting_size = sizeof(max96717_diag_setting)/sizeof(uint32_t)/2;

	ret = bosch_serial_write_arry_with_crc(bus, slave_addr, REG16_VAL8,
						  setting_size, pdata);
	if (ret < 0) {
		vin_err("serial %d@0x%02x pipeline init fail\n", bus, slave_addr);
		return ret;
	}

	if(serial_rclk_out)//Enable DPLL unlock to ERRB
	{
		uint8_t val;
		ret = bosch_serial_read_with_crc(sensor_info->bus_num, slave_addr, REG16_VAL8, 0x1A);
		if (ret < 0) {
			vin_err("sensor%d %s serial 0x%x read 0x1A reg fail\n",
				sensor_info->port, sensor_info->sensor_name, slave_addr);
			return -RET_ERROR;
		}
		val = (ret & 0xFF) | 0x80;
		ret = bosch_serial_write_with_crc(sensor_info->bus_num, slave_addr,
				REG16_VAL8, 0x1A, val);
		if (ret < 0) {
			vin_err("sensor%d %s serial 0x%x write 0x1A reg fail\n",
				sensor_info->port, sensor_info->sensor_name, slave_addr);
			return -RET_ERROR;
		}
		vin_info("bus:%d, slave_addr:%d %s diag init done\n",
				bus, slave_addr, sensor_info->sensor_name);
	}

    vin_info("bus:%d, slave_addr:%d %s diag init done\n",
                       bus, slave_addr, sensor_info->sensor_name);
	return HBN_STATUS_SUCESS;
}

int32_t max96717_clear_error_status(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	setting_size = sizeof(max96717_status_reg_clear)/sizeof(uint32_t);

	for(int i=0; i<setting_size; i++)
	{
		ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, max96717_status_reg_clear[i]);
		if (ret < 0) {
			vin_err("bus %d@0x%x clear_error_status failed\n", bus,
				slave_addr);
			return ret;
		}
	}

	return HBN_STATUS_SUCESS;
}

static int mfp_open_detect(sensor_info_t *sensor_info, int32_t mfp)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
	uint8_t pu_val, pd_val;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint8_t backup_reg0, backup_reg1, reg_val;
	uint16_t mfp_base_addr = 0;

	mfp_base_addr = 0x2BE + mfp * 3;

	//backup register
	ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, mfp_base_addr);
		return ret;
	}
	backup_reg0 = ret;
	ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr+1);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, mfp_base_addr+1);
		return ret;
	}
	backup_reg1 = ret;

	reg_val = (backup_reg0 | 0x80);
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, mfp_base_addr, reg_val);
		return ret;
	}
	reg_val = ((backup_reg1 & 0x3F) | 0x40);
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr+1, reg_val);//PULL UP
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, mfp_base_addr+1, reg_val);
		return ret;
	}
	ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, mfp_base_addr);
		return ret;
	}
	pu_val = ((ret & 0x08)?1:0);
	vin_info("Serial_%d mfp_%d pu_val:%d\n", sensor_info->deserial_port, mfp, pu_val);

	reg_val = ((backup_reg1 & 0x3F) | 0x80);
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr+1, reg_val);//PULL UP
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, mfp_base_addr+1, reg_val);
		return ret;
	}
	ret = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, mfp_base_addr);
		return ret;
	}
	pd_val = ((ret & 0x08)?1:0);
	vin_info("Serial_%d mfp_%d pd_val:%d\n", sensor_info->deserial_port, mfp, pd_val);

	//restore backup register
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr, backup_reg0);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, mfp_base_addr, backup_reg0);
		return ret;
	}
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, mfp_base_addr+1, backup_reg1);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, mfp_base_addr+1, backup_reg1);
		return ret;
	}
	if(pd_val != pu_val){
		vin_info("Serial_%d mfp_%d pd_val != pu_val\n", sensor_info->deserial_port, mfp);
		return -1;
	} else {
		return HBN_STATUS_SUCESS;
	}
}

static int32_t gpio_open_detect(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t ret = RET_OK;
	vin_info("gpio_open_detect, sensor_name:%s\n", sensor_info->sensor_name);
	if(strcmp(sensor_info->sensor_name, "bosch_ox03c10") == 0)
	{
		vin_info("gpio_open_detect, is x3c\n");
		//VMERRB--MFP0
		ret = mfp_open_detect(sensor_info, 5);
		if(ret != 0) {
			SerInitErr[MAX96717F_VMERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//XERROR--MFP3
		ret = mfp_open_detect(sensor_info, 7);
		if(ret != 0) {
			SerInitErr[MAX96717F_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}
	} else if(strcmp(sensor_info->sensor_name, "bosch_ox08b40") == 0){
		vin_info("gpio_open_detect, is x8b\n");
		//VMERRB--MFP0
		ret = mfp_open_detect(sensor_info, 0);
		if(ret != 0) {
			SerInitErr[MAX96717F_VMERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//XERROR--MFP3
		ret = mfp_open_detect(sensor_info, 3);
		if(ret != 0) {
			SerInitErr[MAX96717F_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//PMIC_RESET--MFP7
		ret = mfp_open_detect(sensor_info, 7);
		if(ret != 0) {
			SerInitErr[MAX96717F_PMIC_RESET_PIN_OPEN_DETECT_ERR] = 1;
		}
	} else if(strcmp(sensor_info->sensor_name, "boschimx728") == 0){
		vin_info("gpio_open_detect, is imx728\n");
		//VMERRB--MFP0
		ret = mfp_open_detect(sensor_info, 7);
		if(ret != 0) {
			SerInitErr[MAX96717F_VMERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//XERROR--MFP3
		ret = mfp_open_detect(sensor_info, 5);
		if(ret != 0) {
			SerInitErr[MAX96717F_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//PMIC_RESET--MFP7
		ret = mfp_open_detect(sensor_info, 6);
		if(ret != 0) {
			SerInitErr[MAX96717F_PMIC_RESET_PIN_OPEN_DETECT_ERR] = 1;
		}

		//FSYNC--MFP4
		ret = mfp_open_detect(sensor_info, 4);
		if(ret != 0) {
			SerInitErr[MAX96717F_FSYNC_PIN_OPEN_DETECT_ERR] = 1;
		}
	} else if(strcmp(sensor_info->sensor_name, "boschovx3j10") == 0){
		vin_info("gpio_open_detect, is x3j\n");
		//VMERRB--MFP0
		ret = mfp_open_detect(sensor_info, 0);
		if(ret != 0) {
			SerInitErr[MAX96717F_VMERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//XERROR--MFP3
		ret = mfp_open_detect(sensor_info, 3);
		if(ret != 0) {
			SerInitErr[MAX96717F_ERRB_PIN_OPEN_DETECT_ERR] = 1;
		}

		//PMIC_RESET--MFP7
		ret = mfp_open_detect(sensor_info, 5);
		if(ret != 0) {
			SerInitErr[MAX96717F_PMIC_RESET_PIN_OPEN_DETECT_ERR] = 1;
		}

		//FSYNC--MFP4
		ret = mfp_open_detect(sensor_info, 8);
		if(ret != 0) {
			SerInitErr[MAX96717F_FSYNC_PIN_OPEN_DETECT_ERR] = 1;
		}
	}

	return HBN_STATUS_SUCESS;
}

//SM18、SM19
static int32_t get_BIST_status(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D20;
	uint8_t post_done = 0;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	post_done = ((val & BIT(7))?1:0);
	if(post_done) {
		//LBIST and MBIST Combine
		SerInitErr[MAX96717F_LOGIC_BIST] = ((val & BIT(5))?0:1);
		SerInitErr[MAX96717F_MEMORY_BIST] = ((val & BIT(6))?0:1);
	} else {
		//not run MBIST and LBIST, set error flag
		SerInitErr[MAX96717F_LOGIC_BIST] = 1;
		SerInitErr[MAX96717F_MEMORY_BIST] = 1;
	}

	return HBN_STATUS_SUCESS;
}

//SM28
static int get_temperature_sensor_selftest(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x513;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	SerInitErr[MAX96717F_SELFTEST_OF_TEMPERATURE_SENSOR] = ((val & BIT(1))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM29
static int get_efuse_crc_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1F;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	SerInitErr[MAX96717F_CRC_OF_NONVOLATILE_MEMORY] = ((val & BIT(4))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM24
static int get_over_temperature_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int ret = 0;
	int32_t t_est_out = 0, alt_t_est_out = 0, tmp = 0;
	uint8_t reg_val;
	uint16_t address = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	address = 0x1F;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}

	if(reg_val & 0x04)
	{
		address = 0x510;
		reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (reg_val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return reg_val;
		}

		address = 0x511;
		reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (reg_val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return reg_val;
		}
		serializerErrorInfo->SerErrIndex[SM24_SENSOR_OT_ERROR] = ((reg_val & BIT(0))?1:0);

		address = 0x512;
		reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (reg_val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return reg_val;
		}
		serializerErrorInfo->SerErrIndex[SM24_SENSOR_UT_ERROR] = ((reg_val & BIT(0))?1:0);

		//SM28
		address = 0x513;
		reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (reg_val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return reg_val;
		}
		serializerErrorInfo->SerErrIndex[SM28_SELFTEST_OF_TEMPERATURE_SENSOR] = ((reg_val & BIT(1))?1:0);
		return HBN_STATUS_SUCESS;

	} else {
		serializerErrorInfo->SerErrIndex[SM24_SENSOR_UT_ERROR] = 0;
		serializerErrorInfo->SerErrIndex[SM24_SENSOR_OT_ERROR] = 0;
	}
	return HBN_STATUS_SUCESS;
}

static int get_junction_temperature(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int ret = 0;
	int32_t t_est_out = 0, alt_t_est_out = 0, tmp = 0;
	uint8_t reg_val;
	uint16_t address = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	//clear ADC register
	address = 0x500;
	reg_val = 0x00;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, reg_val);
		return ret;
	}
	//Ensure temp cal is enabled
	address = 0x509;
	reg_val = 0x00;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, reg_val);
		return ret;
	}

	//Enable ADC clock
	address = 0x501;
	reg_val = 0x08;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, reg_val);
		return ret;
	}

	//E#Enable chargepump, ref buffer, input buffer and ADC powers up
	address = 0x500;
	reg_val = 0x1E;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, reg_val);
		return ret;
	}
	//delay 5ms
	usleep(5 *1000);

	address = 0x1D28;
	reg_val = 0x01;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, reg_val);//write 1 to res_cfg
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, reg_val);
		return ret;
	}

	//delay 5ms
	usleep(5 *1000);

	address = 0x1D3B;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	t_est_out = reg_val;

	address = 0x1D3D;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	alt_t_est_out = reg_val;

	address = 0x1D3C;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	//clc t_est_out
	tmp = reg_val;
	tmp = (tmp & 0xC0) << 2;
	t_est_out = tmp + t_est_out;
	t_est_out = (t_est_out / 2) - 273;
	//clc alt_t_test_out
	tmp = reg_val;
	tmp = (tmp & 0x03) << 8;
	alt_t_est_out = tmp + alt_t_est_out;
	alt_t_est_out = (alt_t_est_out / 2) - 273;

	serializerErrorInfo->AnalogData.junction_temperature = t_est_out;

	//SM28
	address = 0x513;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	serializerErrorInfo->SerErrIndex[SM28_SELFTEST_OF_TEMPERATURE_SENSOR] = ((reg_val & BIT(1))?1:0);
	return HBN_STATUS_SUCESS;
}


//SM3、SM5
static int32_t get_cc_rt_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	//MAX_RT_FLAG
	serializerErrorInfo->SerErrIndex[SM03_CRC_FOR_CONTROL_CHANNEL] = ((val & BIT(3))?1:0);

	//read for clear
	if(serializerErrorInfo->SerErrIndex[SM03_CRC_FOR_CONTROL_CHANNEL])
	{
		address = 0x87;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
		address = 0x8F;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
		address = 0x97;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
		address = 0xA7;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
		address = 0xAF;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_InitPhase_cc_rt_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	//MAX_RT_FLAG
	SerInitErr[MAX96717F_CRC_FOR_CONTROL_CHANNEL] = ((val & BIT(3))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM15、SM16
static int32_t parse_reg0x1F_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1F;

	//read clear register, only read once
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	//SM16
	serializerErrorInfo->SerErrIndex[SM16_EVALUATE_CSI2_ECC_CRC] = ((val & BIT(0))?1:0);

	//SM15
	serializerErrorInfo->SerErrIndex[SM15_VDDCMP_UV_FLAG] = ((val & BIT(7))?1:0);
	serializerErrorInfo->SerErrIndex[SM15_PORZ_UV_FLAG] = ((val & BIT(6))?1:0);
	serializerErrorInfo->SerErrIndex[SM15_VDDBAD_INT_FLAG] = ((val & BIT(5))?1:0);

	//read for clear
	if(serializerErrorInfo->SerErrIndex[SM16_EVALUATE_CSI2_ECC_CRC])
	{
		address = 0x33C;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}

		address = 0x33E;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}

		address = 0x344;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}

		address = 0x343;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
	}
	return HBN_STATUS_SUCESS;
}

static int32_t get_InitPhase_voltage_monitor_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1F;

	//read clear register, only read once
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	//SM15
	SerInitErr[MAX96717F_VDDCMP_UV_FLAG] = ((val & BIT(7))?1:0);
	SerInitErr[MAX96717F_PORZ_UV_FLAG] = ((val & BIT(6))?1:0);
	SerInitErr[MAX96717F_VDDBAD_INT_FLAG] = ((val & BIT(5))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM17
static int32_t get_overflow_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x112;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	serializerErrorInfo->SerErrIndex[SM17_FIFO_OVERFLOW_DETECTION] = ((val & BIT(5))?1:0);

	return HBN_STATUS_SUCESS;
}

static int32_t test_ADC_BIST(sensor_info_t *sensor_info, uint8_t adc_channel)
{
	int32_t ret = 0;
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0;
	uint16_t adc_max = 0, adc_min = 0;

	if(adc_channel > 2)
		return -1;

	address = 0x501;
	val = 0x08;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x500;
	val = 0x1E;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x53E;
	if(0 == adc_channel)
	{
		val = 0x01;
	} else if(1 == adc_channel)
	{
		val = 0x02;
	} else if(2 == adc_channel)
	{
		val = 0x04;
	}
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x502;
	val = 0x01;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x501;
	if(0 == adc_channel)
	{
		val = 0x08;
	} else if(1 == adc_channel)
	{
		val = 0x18;
	} else if(2 == adc_channel)
	{
		val = 0x28;
	}
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x509;
	val = 0x80;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x1D28;
	val = 0x10;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x1D37;
	if(0 == adc_channel)
	{
		val = 0xFE;
	} else if(1 == adc_channel)
	{
		val = 0xFD;
	} else if(2 == adc_channel)
	{
		val = 0xFB;
	}
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x500;
	val = 0x1F;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	//delay 5ms
	usleep(5 *1000);

	address = 0x509;
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	adc_min = (val & 0x03);
	adc_min = adc_min << 8;

	address = 0x508;
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	adc_min += val;
	if(adc_min > 15)
	{
		vin_err("adc_channel %d BIST failed, adc_min:0x%x\n", adc_channel, adc_min);
		return -1;
	}

	address = 0x1D37;
	if(0 == adc_channel)
	{
		val = 0x01;
	} else if(1 == adc_channel)
	{
		val = 0x02;
	} else if(2 == adc_channel)
	{
		val = 0x04;
	}
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}

	address = 0x500;
	val = 0x1F;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	//delay 5ms
	usleep(5 *1000);

	address = 0x509;
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	adc_max = (val & 0x03);
	adc_max = adc_max << 8;

	address = 0x508;
	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	adc_max += val;
	if(adc_max > (15+0x3FF) || adc_max < (0x3FF-15))
	{
		vin_err("adc_channel %d BIST failed, adc_max:0x%x\n", adc_channel, adc_max);
		return -1;
	}
	vin_info("test_ADC_BIST adc_channel:%d adc_min:0x%x, adc_max:0x%x\n", adc_channel, adc_min, adc_max);

	return HBN_STATUS_SUCESS;
}

//SM25
static int32_t get_ADC_BIST_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t ret = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0;


	ret |= test_ADC_BIST(sensor_info, 0);
	ret |= test_ADC_BIST(sensor_info, 1);
	ret |= test_ADC_BIST(sensor_info, 2);

	if(ret == HBN_STATUS_SUCESS) {
		SerInitErr[MAX96717F_ADC_BIST] = 0;
	} else {
		SerInitErr[MAX96717F_ADC_BIST] = 1;
	}

	return HBN_STATUS_SUCESS;
}

static int set_temperature_threshold(sensor_info_t *sensor_info)
{
	int ret = 0;
	uint32_t dadc_thot = 0, vbg_thot = 0, thot = 0;
	float adc_hot = 0, trim = 0;
	float temp_upper_limit = 125, temp_lower_limit = -40;
	uint32_t adc_temp_low = 0, adc_temp_high = 0;
	uint8_t val = 0;
	uint32_t temp_data = 0;
	uint8_t reg_val;
	uint16_t address = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	address = 0x1C2D;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	dadc_thot = (reg_val & 0xFF);

	address = 0x1C2E;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	temp_data = (reg_val & 0x7F);
	dadc_thot = dadc_thot + (temp_data*256);

	address = 0x1C26;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	vbg_thot = (reg_val & 0xFF);

	address = 0x1C27;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	temp_data = (reg_val & 0x7F);
	vbg_thot = vbg_thot + (temp_data*256);

	address = 0x1C2A;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	thot = (reg_val & 0xFF);

	address = 0x1C2B;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	temp_data = (reg_val & 0x07);
	thot = thot + (temp_data*256);

	adc_hot = (16777216.0f / (float)dadc_thot) * ((float)vbg_thot / 20480.0f);
	trim = ((float)thot / 4.0f);

	adc_temp_low = (uint32_t)((adc_hot/trim) * (temp_lower_limit + 273.15f));
	adc_temp_high = (uint32_t)((adc_hot/trim) * (temp_upper_limit + 273.15f));

	vin_info("thot: %d %d %d\n", dadc_thot, vbg_thot, thot);
	vin_info("%f %f  limit: %d %d\n", adc_hot, trim, adc_temp_low, adc_temp_high);

	//Set ADC_CH0 Low limit threshold
	address = 0x514;
	val = 0;
	val = adc_temp_low & 0xFF;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	address = 0x515;
	val = (uint8_t)((adc_temp_low & 0x300)>>8);
	val = val | (uint8_t)((adc_temp_high & 0x0F)<<4);
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	address = 0x516;
	val = 0;
	val = val | (uint8_t)((adc_temp_high & 0x3F0)>>4);
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//Select temperature channel for ADC
	address = 0x517;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	vin_info("read reg 0x%x val 0x%x\n", address, reg_val);
	val = (reg_val & 0xF0) | 0x0B;

	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//ADC Channel low limit
	address = 0x50D;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	vin_info("read reg 0x%x val 0x%x\n", address, reg_val);
	val = reg_val|0x01;

	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//ADC Channel high limit
	address = 0x50E;
	reg_val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (reg_val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return reg_val;
	}
	vin_info("read reg 0x%x val 0x%x\n", address, reg_val);
	val = reg_val|0x01;

	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//ADC Channel high/low limit to ADC_INIT
	address = 0x50C;
	val = 0x0C;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//RUN ADC accuracy in round robin
	address = 0x1D28;
	val = 0x80;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	//Set ADC sample cycle 5s
	address = 0x536;
	val = 0x6B;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	address = 0x537;
	val = 0x2D;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);


	address = 0x534;
	val = 0x01;
	ret = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
			slave_addr, address, val);
		return ret;
	}
	vin_info("write reg 0x%x val 0x%x\n", address, val);

	return HBN_STATUS_SUCESS;
}

//SM26
static int32_t get_mem_ecc_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D13;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	serializerErrorInfo->SerErrIndex[SM26_MEMORY_2BIT_ECC] = ((val & BIT(5))?1:0);
	serializerErrorInfo->SerErrIndex[SM26_MEMORY_1BIT_ECC] = ((val & BIT(4))?1:0);

	if(serializerErrorInfo->SerErrIndex[SM26_MEMORY_2BIT_ECC] || serializerErrorInfo->SerErrIndex[SM26_MEMORY_1BIT_ECC])
	{
		address = 0x1D14;

		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
		if(serializerErrorInfo->SerErrIndex[SM26_MEMORY_2BIT_ECC])
		{
			val = val | 0x02;
		}
		if(serializerErrorInfo->SerErrIndex[SM26_MEMORY_1BIT_ECC])
		{
			val = val | 0x01;
		}

		address = 0x1D14;
		val = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
				slave_addr, address, val);
		}
	}
	return HBN_STATUS_SUCESS;
}

//SM27
static int32_t get_cfg_register_ecc_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D13;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	serializerErrorInfo->SerErrIndex[SM27_CONFIGURATION_REGISTER_CRC] = ((val & BIT(0))?1:0);

	if(serializerErrorInfo->SerErrIndex[SM27_CONFIGURATION_REGISTER_CRC])
	{
		address = 0x1D00;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}

		address = 0x1D00;
		val = val | 0x01;
		val = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
				slave_addr, address, val);
		}
	}
	return HBN_STATUS_SUCESS;
}

//SM27
static int32_t get_InitPhase_cfg_register_ecc_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D13;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	SerInitErr[MAX96717F_CONFIGURATION_REGISTER_CRC] = ((val & BIT(0))?1:0);
	return HBN_STATUS_SUCESS;
}

//SM36、SM33
static int32_t get_decode_idle_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1B;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	serializerErrorInfo->SerErrIndex[SM36_DECODE_ERROR] = ((val & BIT(0))?1:0);
	serializerErrorInfo->SerErrIndex[SM36_IDLE_ERROR] = ((val & BIT(2))?1:0);

	if(serializerErrorInfo->SerErrIndex[SM36_DECODE_ERROR])
	{
		address = 0x22;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
	}

	if(serializerErrorInfo->SerErrIndex[SM36_IDLE_ERROR])
	{
		address = 0x24;
		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}
	}


	return HBN_STATUS_SUCESS;
}

static int32_t get_InitPhase_decode_idle_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1B;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	SerInitErr[MAX96717F_DECODE_ERROR] = ((val & BIT(0))?1:0);
	SerInitErr[MAX96717F_IDLE_ERROR] = ((val & BIT(2))?1:0);

	return HBN_STATUS_SUCESS;
}

//SM31
static int32_t get_DPLL_unlock_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x3F0;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	if(((val & BIT(0))?1:0)) {//PLL clock enable ?
		serializerErrorInfo->SerErrIndex[SM31_DPLL_UNLOCK_INDICATOR] = !((val & BIT(7))?1:0);
	} else {
		serializerErrorInfo->SerErrIndex[SM31_DPLL_UNLOCK_INDICATOR] = 0;
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_InitPhase_DPLL_unlock_error(sensor_info_t *sensor_info,
						SerializerInitPhaseFailureType *const SerInitErr)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x3F0;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}
	if(((val & BIT(0))?1:0)) {//PLL clock enable ?
		SerInitErr[MAX96717F_DPLL_UNLOCK_INDICATOR] = !((val & BIT(7))?1:0);
	} else {
		SerInitErr[MAX96717F_DPLL_UNLOCK_INDICATOR] = 0;
	}

	return HBN_STATUS_SUCESS;
}
//SM21、SM22
static int32_t get_i2c_crc_error(sensor_info_t *sensor_info,
						SerializerErrorInfo *const serializerErrorInfo)
{
	int32_t val = 0;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	uint16_t address = 0x1D13;

	val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, address);
		return val;
	}

	serializerErrorInfo->SerErrIndex[SM22_MESSAGE_COUNTER] = ((val & BIT(7))?1:0) ||
															get_MsgCnt_error(bus, slave_addr);

	serializerErrorInfo->SerErrIndex[SM21_CRC_ON_I2C_UART_TRANSACTIONS] = ((val & BIT(6))?1:0) ||
															get_i2c_transaction_crc_error(bus, slave_addr);

	if(serializerErrorInfo->SerErrIndex[SM22_MESSAGE_COUNTER] ||
		serializerErrorInfo->SerErrIndex[SM21_CRC_ON_I2C_UART_TRANSACTIONS])
	{
		address = 0x1D09;

		val = bosch_serial_read_with_crc(bus, slave_addr, REG16_VAL8, address);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, address);
			return val;
		}

		if(serializerErrorInfo->SerErrIndex[SM22_MESSAGE_COUNTER])
		{
			val = val | 0x02;
		}
		if(serializerErrorInfo->SerErrIndex[SM21_CRC_ON_I2C_UART_TRANSACTIONS])
		{
			val = val | 0x01;
		}

		address = 0x1D09;
		val = bosch_serial_write_with_crc(bus, slave_addr, REG16_VAL8, address, val);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x write 0x%x fail\n", bus,
				slave_addr, address, val);
		}
	}
	return HBN_STATUS_SUCESS;
}

int32_t max96717_InitPhase_error_detect(sensor_info_t *sensor_info)
{
	int ret = HBN_STATUS_SUCESS;

	memset(MAX96717SerInitErr, 0, sizeof(MAX96717SerInitErr));

	ret |= get_InitPhase_cc_rt_error(sensor_info, MAX96717SerInitErr);
	ret |= get_temperature_sensor_selftest(sensor_info, MAX96717SerInitErr);
	ret |= get_BIST_status(sensor_info, MAX96717SerInitErr);
	ret |= get_efuse_crc_error(sensor_info, MAX96717SerInitErr);
	ret |= gpio_open_detect(sensor_info, MAX96717SerInitErr);
	ret |= get_ADC_BIST_error(sensor_info, MAX96717SerInitErr);
	ret |= get_InitPhase_voltage_monitor_error(sensor_info, MAX96717SerInitErr);
	ret |= set_temperature_threshold(sensor_info);
	return ret;
}

int32_t serial_get_error_info(sensor_info_t *const sensorInfo,
								void *const serializerErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	SerializerErrorInfo *p = (SerializerErrorInfo*)serializerErrorInfo;

	memset(serializerErrorInfo, 0, sizeof(SerializerErrorInfo));

	ret |= parse_reg0x1F_error(sensorInfo, serializerErrorInfo);
	ret |= get_over_temperature_error(sensorInfo, serializerErrorInfo);
	//ret |= get_junction_temperature(sensorInfo, serializerErrorInfo);
	ret |= get_cc_rt_error(sensorInfo, serializerErrorInfo);
	ret |= get_overflow_error(sensorInfo, serializerErrorInfo);
	ret |= get_mem_ecc_error(sensorInfo, serializerErrorInfo);
	ret |= get_cfg_register_ecc_error(sensorInfo, serializerErrorInfo);
	ret |= get_decode_idle_error(sensorInfo, serializerErrorInfo);
	ret |= get_DPLL_unlock_error(sensorInfo, serializerErrorInfo);
	ret |= get_i2c_crc_error(sensorInfo, serializerErrorInfo);

	for(int i =  0; i < SERIALIZER_MAX_INIT_FAILURE_TYPES; i++)
	{
		p->SerInitErr[i] = MAX96717SerInitErr[i];
	}
	return ret;
}