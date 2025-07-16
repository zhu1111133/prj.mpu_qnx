/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ovx3cstd_bosch_diag]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./ovx3cstd_bosch_diag.h"
#include "./serial/max_serial.h"

SensorInitPhaseErrInfo InitPhaseErrInfo[SENSOR_MAX_INIT_FAILURE_TYPES] = {0};
#define MAX_I2C_BLOCK_SIZE 24
#define CRC_ARRY_LEN 4096
#define SCCB_CRC_REG 0x3180

#define MAX_SENS_PER_BUS 11
#define MAX_BUS_NUM 3
static uint8_t enable_sccb_crc_addr[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};
static uint8_t i2c_sccb_crc_error[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};
static uint8_t i2c_i2c_nack_error[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};

static void set_i2c_nack_error(uint32_t bus, uint8_t i2c_addr);
static int32_t get_i2c_nack_error(uint32_t bus, uint8_t i2c_addr);
static void set_sccb_crc_error(uint32_t bus, uint8_t i2c_addr);
static int32_t get_sccb_crc_error(uint32_t bus, uint8_t i2c_addr);


static uint32_t ReflectedData(uint32_t data, uint8_t mode)
{
	data = ((data & 0xffff0000) >> 16) | ((data & 0x0000ffff) << 16);
	data = ((data & 0xff00ff00) >> 8) | ((data & 0x00ff00ff) << 8);
	data = ((data & 0xf0f0f0f0) >> 4) | ((data & 0x0f0f0f0f) << 4);
	data = ((data & 0xcccccccc) >> 2) | ((data & 0x33333333) << 2);
	data = ((data & 0xaaaaaaaa) >> 1) | ((data & 0x55555555) << 1);

	switch (mode)
	{
		case 32:
		return data;
		case 16:
		return (data >> 16) & 0xffff;
		case 8:
		return (data >> 24) & 0xff;
		case 7:
		return (data >> 25) & 0x7f;
		case 6:
		return (data >> 26) & 0x7f;
		case 5:
		return (data >> 27) & 0x1f;
		case 4:
		return (data >> 28) & 0x0f;
	}
	return 0;
}

uint32_t crc32c_table[256]={
        0x00000000, 0x1EDC6F41, 0x3DB8DE82, 0x2364B1C3, 0x7B71BD04, 0x65ADD245, 0x46C96386, 0x58150CC7,
        0xF6E37A08, 0xE83F1549, 0xCB5BA48A, 0xD587CBCB, 0x8D92C70C, 0x934EA84D, 0xB02A198E, 0xAEF676CF,
        0xF31A9B51, 0xEDC6F410, 0xCEA245D3, 0xD07E2A92, 0x886B2655, 0x96B74914, 0xB5D3F8D7, 0xAB0F9796,
        0x05F9E159, 0x1B258E18, 0x38413FDB, 0x269D509A, 0x7E885C5D, 0x6054331C, 0x433082DF, 0x5DECED9E,
        0xF8E959E3, 0xE63536A2, 0xC5518761, 0xDB8DE820, 0x8398E4E7, 0x9D448BA6, 0xBE203A65, 0xA0FC5524,
        0x0E0A23EB, 0x10D64CAA, 0x33B2FD69, 0x2D6E9228, 0x757B9EEF, 0x6BA7F1AE, 0x48C3406D, 0x561F2F2C,
        0x0BF3C2B2, 0x152FADF3, 0x364B1C30, 0x28977371, 0x70827FB6, 0x6E5E10F7, 0x4D3AA134, 0x53E6CE75,
        0xFD10B8BA, 0xE3CCD7FB, 0xC0A86638, 0xDE740979, 0x866105BE, 0x98BD6AFF, 0xBBD9DB3C, 0xA505B47D,
        0xEF0EDC87, 0xF1D2B3C6, 0xD2B60205, 0xCC6A6D44, 0x947F6183, 0x8AA30EC2, 0xA9C7BF01, 0xB71BD040,
        0x19EDA68F, 0x0731C9CE, 0x2455780D, 0x3A89174C, 0x629C1B8B, 0x7C4074CA, 0x5F24C509, 0x41F8AA48,
        0x1C1447D6, 0x02C82897, 0x21AC9954, 0x3F70F615, 0x6765FAD2, 0x79B99593, 0x5ADD2450, 0x44014B11,
        0xEAF73DDE, 0xF42B529F, 0xD74FE35C, 0xC9938C1D, 0x918680DA, 0x8F5AEF9B, 0xAC3E5E58, 0xB2E23119,
        0x17E78564, 0x093BEA25, 0x2A5F5BE6, 0x348334A7, 0x6C963860, 0x724A5721, 0x512EE6E2, 0x4FF289A3,
        0xE104FF6C, 0xFFD8902D, 0xDCBC21EE, 0xC2604EAF, 0x9A754268, 0x84A92D29, 0xA7CD9CEA, 0xB911F3AB,
        0xE4FD1E35, 0xFA217174, 0xD945C0B7, 0xC799AFF6, 0x9F8CA331, 0x8150CC70, 0xA2347DB3, 0xBCE812F2,
        0x121E643D, 0x0CC20B7C, 0x2FA6BABF, 0x317AD5FE, 0x696FD939, 0x77B3B678, 0x54D707BB, 0x4A0B68FA,
        0xC0C1D64F, 0xDE1DB90E, 0xFD7908CD, 0xE3A5678C, 0xBBB06B4B, 0xA56C040A, 0x8608B5C9, 0x98D4DA88,
        0x3622AC47, 0x28FEC306, 0x0B9A72C5, 0x15461D84, 0x4D531143, 0x538F7E02, 0x70EBCFC1, 0x6E37A080,
        0x33DB4D1E, 0x2D07225F, 0x0E63939C, 0x10BFFCDD, 0x48AAF01A, 0x56769F5B, 0x75122E98, 0x6BCE41D9,
        0xC5383716, 0xDBE45857, 0xF880E994, 0xE65C86D5, 0xBE498A12, 0xA095E553, 0x83F15490, 0x9D2D3BD1,
        0x38288FAC, 0x26F4E0ED, 0x0590512E, 0x1B4C3E6F, 0x435932A8, 0x5D855DE9, 0x7EE1EC2A, 0x603D836B,
        0xCECBF5A4, 0xD0179AE5, 0xF3732B26, 0xEDAF4467, 0xB5BA48A0, 0xAB6627E1, 0x88029622, 0x96DEF963,
        0xCB3214FD, 0xD5EE7BBC, 0xF68ACA7F, 0xE856A53E, 0xB043A9F9, 0xAE9FC6B8, 0x8DFB777B, 0x9327183A,
        0x3DD16EF5, 0x230D01B4, 0x0069B077, 0x1EB5DF36, 0x46A0D3F1, 0x587CBCB0, 0x7B180D73, 0x65C46232,
        0x2FCF0AC8, 0x31136589, 0x1277D44A, 0x0CABBB0B, 0x54BEB7CC, 0x4A62D88D, 0x6906694E, 0x77DA060F,
        0xD92C70C0, 0xC7F01F81, 0xE494AE42, 0xFA48C103, 0xA25DCDC4, 0xBC81A285, 0x9FE51346, 0x81397C07,
        0xDCD59199, 0xC209FED8, 0xE16D4F1B, 0xFFB1205A, 0xA7A42C9D, 0xB97843DC, 0x9A1CF21F, 0x84C09D5E,
        0x2A36EB91, 0x34EA84D0, 0x178E3513, 0x09525A52, 0x51475695, 0x4F9B39D4, 0x6CFF8817, 0x7223E756,
        0xD726532B, 0xC9FA3C6A, 0xEA9E8DA9, 0xF442E2E8, 0xAC57EE2F, 0xB28B816E, 0x91EF30AD, 0x8F335FEC,
        0x21C52923, 0x3F194662, 0x1C7DF7A1, 0x02A198E0, 0x5AB49427, 0x4468FB66, 0x670C4AA5, 0x79D025E4,
        0x243CC87A, 0x3AE0A73B, 0x198416F8, 0x075879B9, 0x5F4D757E, 0x41911A3F, 0x62F5ABFC, 0x7C29C4BD,
        0xD2DFB272, 0xCC03DD33, 0xEF676CF0, 0xF1BB03B1, 0xA9AE0F76, 0xB7726037, 0x9416D1F4, 0x8ACABEB5
};

uint16_t crc16_table[256]={
		0x0000, 0x8005, 0x800F, 0x000A, 0x801B, 0x001E, 0x0014, 0x8011,
		0x8033, 0x0036, 0x003C, 0x8039, 0x0028, 0x802D, 0x8027, 0x0022,
		0x8063, 0x0066, 0x006C, 0x8069, 0x0078, 0x807D, 0x8077, 0x0072,
		0x0050, 0x8055, 0x805F, 0x005A, 0x804B, 0x004E, 0x0044, 0x8041,
		0x80C3, 0x00C6, 0x00CC, 0x80C9, 0x00D8, 0x80DD, 0x80D7, 0x00D2,
		0x00F0, 0x80F5, 0x80FF, 0x00FA, 0x80EB, 0x00EE, 0x00E4, 0x80E1,
		0x00A0, 0x80A5, 0x80AF, 0x00AA, 0x80BB, 0x00BE, 0x00B4, 0x80B1,
		0x8093, 0x0096, 0x009C, 0x8099, 0x0088, 0x808D, 0x8087, 0x0082,
		0x8183, 0x0186, 0x018C, 0x8189, 0x0198, 0x819D, 0x8197, 0x0192,
		0x01B0, 0x81B5, 0x81BF, 0x01BA, 0x81AB, 0x01AE, 0x01A4, 0x81A1,
		0x01E0, 0x81E5, 0x81EF, 0x01EA, 0x81FB, 0x01FE, 0x01F4, 0x81F1,
		0x81D3, 0x01D6, 0x01DC, 0x81D9, 0x01C8, 0x81CD, 0x81C7, 0x01C2,
		0x0140, 0x8145, 0x814F, 0x014A, 0x815B, 0x015E, 0x0154, 0x8151,
		0x8173, 0x0176, 0x017C, 0x8179, 0x0168, 0x816D, 0x8167, 0x0162,
		0x8123, 0x0126, 0x012C, 0x8129, 0x0138, 0x813D, 0x8137, 0x0132,
		0x0110, 0x8115, 0x811F, 0x011A, 0x810B, 0x010E, 0x0104, 0x8101,
		0x8303, 0x0306, 0x030C, 0x8309, 0x0318, 0x831D, 0x8317, 0x0312,
		0x0330, 0x8335, 0x833F, 0x033A, 0x832B, 0x032E, 0x0324, 0x8321,
		0x0360, 0x8365, 0x836F, 0x036A, 0x837B, 0x037E, 0x0374, 0x8371,
		0x8353, 0x0356, 0x035C, 0x8359, 0x0348, 0x834D, 0x8347, 0x0342,
		0x03C0, 0x83C5, 0x83CF, 0x03CA, 0x83DB, 0x03DE, 0x03D4, 0x83D1,
		0x83F3, 0x03F6, 0x03FC, 0x83F9, 0x03E8, 0x83ED, 0x83E7, 0x03E2,
		0x83A3, 0x03A6, 0x03AC, 0x83A9, 0x03B8, 0x83BD, 0x83B7, 0x03B2,
		0x0390, 0x8395, 0x839F, 0x039A, 0x838B, 0x038E, 0x0384, 0x8381,
		0x0280, 0x8285, 0x828F, 0x028A, 0x829B, 0x029E, 0x0294, 0x8291,
		0x82B3, 0x02B6, 0x02BC, 0x82B9, 0x02A8, 0x82AD, 0x82A7, 0x02A2,
		0x82E3, 0x02E6, 0x02EC, 0x82E9, 0x02F8, 0x82FD, 0x82F7, 0x02F2,
		0x02D0, 0x82D5, 0x82DF, 0x02DA, 0x82CB, 0x02CE, 0x02C4, 0x82C1,
		0x8243, 0x0246, 0x024C, 0x8249, 0x0258, 0x825D, 0x8257, 0x0252,
		0x0270, 0x8275, 0x827F, 0x027A, 0x826B, 0x026E, 0x0264, 0x8261,
		0x0220, 0x8225, 0x822F, 0x022A, 0x823B, 0x023E, 0x0234, 0x8231,
		0x8213, 0x0216, 0x021C, 0x8219, 0x0208, 0x820D, 0x8207, 0x0202
};


static uint8_t CheckCrc8(uint8_t poly, uint8_t init, bool refIn, bool refOut, uint8_t xorOut,
								const uint8_t *buffer, uint32_t length)
{
	uint32_t i = 0;
	uint8_t crc = init;

	while (length--)
	{
		if (refIn == true)
		{
			crc ^= ReflectedData(*buffer++, 8);
		}
		else
		{
			crc ^= *buffer++;
		}

		for (i = 0; i < 8; i++)
		{
			if (crc & 0x80)
			{
				crc <<= 1;
				crc ^= poly;
			}
			else
			{
				crc <<= 1;
			}
		}
	}

	if (refOut == true)
	{
		crc = ReflectedData(crc, 8);
	}

	return crc ^ xorOut;
}


static uint16_t CheckCrc16(uint16_t *crc16table, uint16_t init, bool refIn, bool refOut, uint16_t xorOut,
							const uint8_t *buffer, uint32_t length)
{
	int i;
	uint16_t crc = init;
	uint8_t tempData;
	uint8_t index;
	/* calculate CRC */
	for (i = 0; i < length; i++){
		if (refIn) {
			tempData = ReflectedData(buffer[i], 8);
		}else{
			tempData = buffer[i];
		}
		index = ((crc >> (16 - 8)) ^ tempData) & 0xFF;
		crc = (crc16table[index]) ^ (crc << 8);
    }
    /* XOR the output value */
	if (refOut) {
        crc = ReflectedData(crc, 16);
    }
	return crc^xorOut;
}


static uint32_t CheckCrc32(uint32_t *crc32table, uint32_t poly, uint32_t init, bool refIn, bool refOut, uint32_t xorOut,
							const uint8_t *buffer, uint32_t length)
{
	int i;
	uint32_t crc = init;
	uint8_t tempData;
	uint8_t index;
	/* calculate CRC */
	for (i = 0; i < length; i++){
		if (refIn) {
			tempData = ReflectedData(buffer[i], 8);
		}else{
			tempData = buffer[i];
		}
		index = (uint8_t)((crc >> 24) ^ tempData);
		crc = (crc32table[index]) ^ (crc << 8);
    }
    /* XOR the output value */
	if (refOut) {
        crc = ReflectedData(crc, 32);
    }
	return crc^xorOut;
}

//Get errorinfo from emb

static uint32_t cal_emb_crc(const uint8_t *buffer, uint32_t length)
{
	uint32_t poly = 0x1EDC6F41, init = 0xFFFFFFFF, xorOut = 0xFFFFFFFF;
	bool refIn = true, refOut = true;
	return CheckCrc32(crc32c_table, poly, init, refIn, refOut, xorOut, buffer, length);
}

static int32_t get_sensor_temperature_from_emb(char* raw_data, SensorErrorInfo *const ErrorInfo)
{
	int16_t temp_hi = 0, temp_lo = 0;
	int32_t sensor_temp_raw = 0;

	temp_hi = raw_data[599];
	temp_lo = raw_data[607];//Fractional part

	sensor_temp_raw = (temp_hi << 8) + temp_lo;

	if(sensor_temp_raw > 0xC000)
	{
		ErrorInfo->AnalogData.sensor_temperature = -((temp_hi & 0x7F) + temp_lo/256);
	} else
	{
		ErrorInfo->AnalogData.sensor_temperature = ((temp_hi & 0x7F) + temp_lo/256);
	}

	if(ErrorInfo->AnalogData.sensor_temperature > 125 || ErrorInfo->AnalogData.sensor_temperature < -45)
	{
		ErrorInfo->SensError[SENSOR_TEMPERATURE_OVER_ERROR] = 1;
		vin_info("Sensor temperature over %d\n", ErrorInfo->AnalogData.sensor_temperature);
	}else {
		ErrorInfo->SensError[SENSOR_TEMPERATURE_OVER_ERROR] = 0;
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage_from_emb(char* raw_data, SensorErrorInfo *const ErrorInfo)
{
	int16_t vol_hi = 0, vol_lo = 0;
	//DVDD
	vol_hi = raw_data[839];
	vol_lo = raw_data[847];

	ErrorInfo->AnalogData.voltage[0] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//DOVDD
	vol_hi = raw_data[823];
	vol_lo = raw_data[831];

	ErrorInfo->AnalogData.voltage[1] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//AVDD
	vol_hi = raw_data[807];
	vol_lo = raw_data[815];

	ErrorInfo->AnalogData.voltage[2] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	return HBN_STATUS_SUCESS;
}

static int32_t camera_read_retry(uint32_t bus, uint32_t i2c_addr, int32_t reg_width, uint32_t reg_addr)
{
	x2_camera_i2c_t i2c_cfg;
	int32_t ret = RET_OK, k;

	i2c_cfg.i2c_addr = i2c_addr & SHIFT_8BIT;
	i2c_cfg.reg_size = reg_width;
	i2c_cfg.reg = reg_addr;

	k = I2C_RETRY_MAX;
	do {
		if (i2c_cfg.reg_size == REG16_VAL16) {
			ret = hb_vin_i2c_read_reg16_data16(bus, i2c_cfg.i2c_addr, i2c_cfg.reg);
		} else if (i2c_cfg.reg_size == REG16_VAL8) {
			ret = hb_vin_i2c_read_reg16_data8(bus, i2c_cfg.i2c_addr, i2c_cfg.reg);
		} else {
			ret = hb_vin_i2c_read_reg8_data8(bus, i2c_cfg.i2c_addr, i2c_cfg.reg);
		}

		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("camera read reg 0x%2x ret %d for the %d time\n",
				i2c_cfg.reg, ret, I2C_RETRY_MAX + 1 - k);
		}
		usleep(20 * 1000);
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("camera read 0x%2x fail \n", i2c_cfg.reg);
	}
	return ret;
}

static int32_t refresh_sensor_fault_reg(sensor_info_t *const sensorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	SensorErrorInfo* ErrorInfo = (SensorErrorInfo *)sensorInfo;

	ret = camera_read_retry(sensorInfo->bus_num, sensorInfo->sensor_addr,
		REG16_VAL8, 0x4F0C);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	return ret;
}

static int32_t sensor_get_error_info_from_emb(char* raw_data,
								SensorErrorInfo *const ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[3] = {0};
	uint8_t latch_fault[3] = {0};

	fault[0] = raw_data[655];//0x4F0B
	fault[1] = raw_data[647];//0x4F0A
	fault[2] = raw_data[639];//0x4F09

	latch_fault[0] = raw_data[631];//0x4F08
	latch_fault[1] = raw_data[623];//0x4F07
	latch_fault[2] = raw_data[615];//0x4F06

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SENSOR_ERRB_ERROR] = ((fault[2] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_ERROR] = ((fault[2] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_I2C_READBACK_ERROR] = ((fault[1] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_PIXEL_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ANALOG_TEST_PATTERN_ROW_ERROR] = ((fault[1] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_COLUMN_ID_ERROR] = ((fault[1] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_ROW_ID_ERROR] = ((fault[2] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_X_DECODER_CHECKER_ERROR] = ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_MONITOR_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_SYNC_CHECK_ERROR] = (((fault[1] & BIT(4))?1:0) || ((fault[2] & BIT(4))?1:0));
	ErrorInfo->SensError[SENSOR_DIGITAL_ROW_CHECKER_ERROR] = ((fault[1] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_BLC_CHECKER_ERROR] = ((fault[1] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_PLL_MONITOR_ERROR] = ((fault[0] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_PLL_UNLOCK_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_VFIFO_CRC_ERROR] = ((fault[1] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_GRF_ERROR] = ((fault[2] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_TEMPERATURE_SENSOR_ERROR] = ((fault[0] & BIT(6))?1:0);

	//Init error
	ErrorInfo->InitPhaseErrInfo[SENSOR_OTP_CRC_ERR] = ((latch_fault[0] & BIT(7))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_ROM_CRC_ERR] = ((latch_fault[0] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_MBIST_ERR] = ((latch_fault[0] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_I2C_READBACK_INIT_ERROR] = (((latch_fault[1] & BIT(0))?1:0) || ((latch_fault[0] & BIT(5))?1:0));

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_i2c_error(sensor_info_t *const sensorInfo,
								SensorErrorInfo *const ErrorInfo)
{
	uint32_t bus = sensorInfo->bus_num;
	uint32_t sensor_addr = sensorInfo->sensor_addr;

	ErrorInfo->SensError[SENSOR_SCCB_CRC_ERROR] = get_sccb_crc_error(bus, sensor_addr);
	ErrorInfo->SensError[SENSOR_I2C_NACK_ERROR] = get_i2c_nack_error(bus, sensor_addr);

	return HBN_STATUS_SUCESS;
}

static void dump_error_info(sensor_info_t *const info, SensorErrorInfo *const ErrorInfo)
{
	for(uint32_t i = 0; i < SENSOR_LIST_MAX_NUM; i++)
	{
		vin_info("SensError dump port_%d: index[%d]=%d\n", info->port, i, ErrorInfo->SensError[i]);
	}

	vin_info("port_%d voltage:%f %f %f\n", info->port, ErrorInfo->AnalogData.voltage[0],
									ErrorInfo->AnalogData.voltage[1], ErrorInfo->AnalogData.voltage[2]);

	vin_info("port_%d temperature:%d\n", info->port, ErrorInfo->AnalogData.sensor_temperature);
}

int32_t verify_and_parse_emb_error_info(sensor_info_t *const sensorInfo, char* raw_data, struct embed_data_info_s* embed_data)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint32_t emb_crc_cal = 0;
	uint32_t emb_crc_real = 0;
	uint8_t buf_for_crc[EMB_DATA_LEN/EMB_UNIT_LEN] = {0};

	for(uint32_t i = 0, j = 0; i < EMB_DATA_LEN; i=i+8, j++)
	{
		buf_for_crc[j] = raw_data[i+7];
	}
	emb_crc_real = (raw_data[871] << 24u) | (raw_data[869] << 16u) | (raw_data[867] << 8u) | (raw_data[865] << 0u);
	emb_crc_cal = cal_emb_crc(buf_for_crc, (EMB_DATA_LEN / EMB_UNIT_LEN));

	if(emb_crc_real != emb_crc_cal)
	{
		embed_data->SensErrorInfo.SensError[SENSOR_EMB_CRC_ERROR] = 1;
		vin_err("Emb CRC ERROR, 0x%x != 0x%x\n",emb_crc_real, emb_crc_cal);
		return -1;
	}

	ret |= sensor_get_error_info_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_voltage_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_temperature_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_i2c_error(sensorInfo, &embed_data->SensErrorInfo);

	if(raw_data[655] || raw_data[647] || raw_data[639])
	{
		refresh_sensor_fault_reg(sensorInfo);
	}

#define DUMP_ERROR_INFO 0
	if(DUMP_ERROR_INFO) {
		dump_error_info(sensorInfo, &embed_data->SensErrorInfo);
	}

	return ret;
}


static int32_t cam_setting_to_crc(int32_t reg_width, int32_t setting_size,
									uint32_t *cam_setting, uint8_t *crc_array)
{
    int32_t i, len;
    if (reg_width == REG16_VAL16) {
        for (i = 0; i < setting_size; i++) {
            crc_array[4*i] = cam_setting[2*i] >> 8;
            crc_array[4*i+1] = cam_setting[2*i] & 0xff;
            crc_array[4*i+2] = cam_setting[2*i+1] >> 8;
            crc_array[4*i+3] = cam_setting[2*i+1] & 0xff;
        }
        len = setting_size >> 2;
    } else if (reg_width == REG16_VAL8) {
        for (i = 0; i < setting_size; i++) {
            crc_array[3*i] = cam_setting[2*i] >> 8;
            crc_array[3*i+1] = cam_setting[2*i] & 0xff;
            crc_array[3*i+2] = cam_setting[2*i+1];
        }
        len = setting_size * 3;
    } else {
        for (i = 0; i < setting_size; i++) {
            crc_array[2*i] = cam_setting[2*i];
            crc_array[2*i+1] = cam_setting[2*i+1];
        }
        len = setting_size * 2;
    }
    return len;
}

static uint16_t sccb_crc_cal(uint8_t const *buffer, uint32_t len)
{
	uint16_t poly = 0x8005, init = 0xFFFF, xorOut = 0x0000;
	bool refIn = false, refOut = false;

	return CheckCrc16(crc16_table, init, refIn, refOut, xorOut, buffer, len);
}

static void set_sccb_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_sccb_crc_addr[bus][idx] == i2c_addr) {
			i2c_sccb_crc_error[bus][idx] = 1;
			return;
		}
	}

	return;
}

static int32_t get_sccb_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t MsgCnt_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_sccb_crc_addr[bus][idx] == i2c_addr) {
			MsgCnt_error = i2c_sccb_crc_error[bus][idx];
			i2c_sccb_crc_error[bus][idx] = 0;
			return MsgCnt_error;
		}
	}

	return 0;
}

static void set_i2c_nack_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_sccb_crc_addr[bus][idx] == i2c_addr) {
			i2c_i2c_nack_error[bus][idx] = 1;
			return;
		}
	}
	return;
}

static int32_t get_i2c_nack_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t crc_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_sccb_crc_addr[bus][idx] == i2c_addr) {
			crc_error = i2c_i2c_nack_error[bus][idx];
			i2c_i2c_nack_error[bus][idx] = 0;
			return crc_error;
		}
	}

	return 0;
}

static int32_t sensor_write(uint32_t bus, uint8_t i2c_addr,
									uint32_t reg_addr, uint8_t reg_val)
{
	int32_t ret = RET_OK, k;
	uint32_t reg_setting[2] = {0}, crc_array_len = 0;
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};

	//clear SCCB crc
	ret |= hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);

	ret |=  camera_i2c_write_block_reg16(bus, i2c_addr, reg_addr, &reg_val, 1);

	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		return ret;
	}

	ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);
	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		return ret;
	}

	crc16 = ret & 0xFFFF;
	reg_setting[0] = reg_addr;
	reg_setting[1] = reg_val;
	crc_array_len = cam_setting_to_crc(REG16_VAL8, 1, reg_setting, crc_array);
	crc16_cal = sccb_crc_cal(crc_array, crc_array_len);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, sccb crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x 0x%x 0x%x, sccb crc 0x%x 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);*/
	return ret;
}

static int32_t sensor_read(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr)
{
	int32_t ret = RET_OK, k;

	k = I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("sensor read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, I2C_RETRY_MAX + 1 - k);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		set_i2c_nack_error(bus, i2c_addr);
		return ret;
	}

	return ret;
}

static int32_t sensor_read16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr)
{
	int32_t ret = RET_OK, k;

	k = I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("sensor read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, I2C_RETRY_MAX + 1 - k);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		set_i2c_nack_error(bus, i2c_addr);
		return ret;
	}

	return ret;
}

static int32_t sensor_write16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr, uint32_t reg_val)
{
	int32_t ret = RET_OK, k;
	uint32_t reg_setting[4] = {0}, crc_array_len = 0;
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};

	//clear SCCB crc
	ret |= hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);

	ret |=  hb_vin_i2c_write_reg16_data16(bus, i2c_addr, reg_addr, reg_val);

	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		return ret;
	}

	ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);
	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		return ret;
	}

	crc16 = ret & 0xFFFF;
	reg_setting[0] = reg_addr;
	reg_setting[1] = (reg_val >> 8) & 0xFF;
	reg_setting[2] = reg_addr + 1;
	reg_setting[3] = reg_val & 0xFF;
	crc_array_len = cam_setting_to_crc(REG16_VAL8, 2, reg_setting, crc_array);
	crc16_cal = sccb_crc_cal(crc_array, crc_array_len);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, sccb crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x 0x%x 0x%x, sccb crc 0x%x 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);*/
	return ret;
}

static int32_t sensor_write_array(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t psize, uint32_t *pdata)
{
	int32_t ret = RET_OK, k;
	uint32_t crc_array_len = 0;
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};

	if(psize * 3 >= CRC_ARRY_LEN)
	{
		vin_err("excced max size of crc array, size 0x%x\n", psize * 3);
		return -1;
	}

	//clear SCCB crc
	ret |= hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);

	ret |=  camera_reg_i2c_write_array(bus, i2c_addr, reg_width, psize, pdata);

	if (ret < 0) {
		vin_err("camera write array fail \n");
		return ret;
	}

	ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, SCCB_CRC_REG);
	if (ret < 0) {
		vin_err("camera write array fail \n");
		return ret;
	}

	crc16 = ret & 0xFFFF;
	crc_array_len = cam_setting_to_crc(REG16_VAL8, psize, pdata, crc_array);
	crc16_cal = sccb_crc_cal(crc_array, crc_array_len);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x , sccb crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x, sccb crc 0x%x 0x%x\n", bus, i2c_addr,
								crc16, crc16_cal);*/
	return ret;
}

static int32_t sensor_write_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *buf, uint32_t size)
{
	int32_t ret = RET_OK;

	for(uint32_t i = 0; i < size; i++) {
		ret =  bosch_sensor_write(bus, i2c_addr, reg_addr+i, buf[i]);
		if (ret < 0) {
			vin_err("camera write array 0x%2x 0x%xfail \n", reg_addr, buf[i]);
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_read_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *reg_val, uint32_t size)
{
	int32_t ret = RET_OK, k;

	k = I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, reg_addr, reg_val, size);

		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("camera write %d for the %d time\n",
				ret, I2C_RETRY_MAX + 1 - k);
		}
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("camera write array fail \n");
		set_i2c_nack_error(bus, i2c_addr);
		return ret;
	}
	return ret;
}

int32_t bosch_sensor_read(uint32_t bus, uint8_t i2c_addr,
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
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = sensor_read(bus, i2c_addr, reg_addr);
		if (ret < 0) {
			vin_err("serial_read fail \n");
			return ret;
		}
	} else {
		ret = hb_vin_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t bosch_sensor_write(uint32_t bus, uint8_t i2c_addr,
									uint32_t reg_addr, uint8_t data)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_write(bus, i2c_addr, reg_addr, data);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
	} else {
		ret = hb_vin_i2c_write_reg16_data8(bus, i2c_addr, reg_addr, data);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_sccb_crc_error(bus, i2c_addr);
	}
	return ret;
}

int32_t bosch_sensor_read16(uint32_t bus, uint8_t i2c_addr,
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
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = sensor_read16(bus, i2c_addr, reg_addr);
		if (ret < 0) {
			vin_err("serial_read fail \n");
			return ret;
		}
	} else {
		ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t bosch_sensor_write16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr, uint32_t reg_val)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_write16(bus, i2c_addr, reg_addr, reg_val);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
	} else {
		ret = hb_vin_i2c_write_reg16_data16(bus, i2c_addr, reg_addr, reg_val);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_sccb_crc_error(bus, i2c_addr);
	}
	return ret;
}

int32_t bosch_sensor_write_array(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t psize, uint32_t *pdata)
{

	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_write_array(bus, i2c_addr, reg_width, psize, pdata);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg ret %d for the %d time\n",
					ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
	} else {
		ret = camera_reg_i2c_write_array(bus, i2c_addr, reg_width, psize, pdata);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_sccb_crc_error(bus, i2c_addr);
	}
	return ret;

}

int32_t bosch_sensor_write_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *buf, uint32_t size)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_write_block(bus, reg_width, i2c_addr, reg_addr, buf, size);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
	} else {
		ret = vin_i2c_write_block(bus, reg_width, i2c_addr, reg_addr, buf, size);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_sccb_crc_error(bus, i2c_addr);
	}
	return ret;
}

int32_t bosch_sensor_read_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *reg_val, uint32_t size)
{
	uint8_t i2c_crc = 0;
	int32_t ret = 0;
	uint8_t i = 0;

	if(bus >= MAX_BUS_NUM) {
		vin_info("exceed max bus number, failed!\n");
		return -1;
	}
	//match the idx by i2c_addr
	for(i = 0; i < MAX_SENS_PER_BUS; i++)
	{
		if(enable_sccb_crc_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = sensor_read_block(bus, reg_width, i2c_addr, reg_addr, reg_val, size);
		if (ret < 0) {
			vin_err("serial_read fail \n");
			return ret;
		}
	} else {
		ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, reg_addr, reg_val, size);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t sensor_sccb_with_crc_enable(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t reg_val;
	uint32_t bus = sensor_info->bus_num;
	uint32_t sensor_addr = sensor_info->sensor_addr;

	//record the sensor addr which enable i2c transaciton
	enable_sccb_crc_addr[bus][sensor_info->port] = sensor_addr;

	vin_info("cam %d addr 0x%x enable sccb crc\n", sensor_info->port,
						enable_sccb_crc_addr[bus][sensor_info->port]);
	return ret;
}

//Get errorinfo from register
static int32_t get_sensor_temperature(sensor_info_t *const sensorInfo, SensorErrorInfo* ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	int16_t temp_hi = 0, temp_lo = 0;
	int32_t sensor_temp_raw = 0;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x4D2A);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_hi = (ret & 0xFF);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x4D2B);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_lo = ((ret & 0xFF));//Fractional part

	sensor_temp_raw = (temp_hi << 8) + temp_lo;

	if(sensor_temp_raw > 0xC000)
	{
		ErrorInfo->AnalogData.sensor_temperature = -((temp_hi & 0x7F) + temp_lo/256);
	} else
	{
		ErrorInfo->AnalogData.sensor_temperature = ((temp_hi & 0x7F) + temp_lo/256);
	}

	if(ErrorInfo->AnalogData.sensor_temperature > 125 || ErrorInfo->AnalogData.sensor_temperature < -45)
	{
		ErrorInfo->SensError[SENSOR_TEMPERATURE_OVER_ERROR] = 1;
		vin_info("Sensor temperature over %d\n", ErrorInfo->AnalogData.sensor_temperature);
	}else {
		ErrorInfo->SensError[SENSOR_TEMPERATURE_OVER_ERROR] = 0;
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage(sensor_info_t *const sensorInfo, SensorErrorInfo* ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	int16_t vol_hi = 0, vol_lo = 0;
	//DVDD
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A4);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A5);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[0] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//DOVDD
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A2);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A3);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[1] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//AVDD
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[2] = ((float)((vol_hi << 8) + vol_lo))/4096*6;
	return HBN_STATUS_SUCESS;
}


static int sensor_InitPhase_error_detect(sensor_info_t *const sensorInfo,
									SensorInitPhaseErrInfo *InitPhaseErrInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[3] = {0};

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_LATCH_0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[0] = ret;//0x4F0B

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_LATCH_1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[1] = ret;//0x4F07


	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_LATCH_2);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[2] = ret;//0x4F06

	InitPhaseErrInfo[SENSOR_OTP_CRC_ERR] = ((fault[0] & BIT(7))?1:0);
	InitPhaseErrInfo[SENSOR_ROM_CRC_ERR] = ((fault[0] & BIT(5))?1:0);
	InitPhaseErrInfo[SENSOR_MBIST_ERR] = ((fault[0] & BIT(0))?1:0);
	InitPhaseErrInfo[SENSOR_I2C_READBACK_INIT_ERROR] = (((fault[1] & BIT(0))?1:0) || ((fault[0] & BIT(5))?1:0));

	return HBN_STATUS_SUCESS;
}

int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
								void *const SensErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[3] = {0};
	SensorErrorInfo* ErrorInfo = (SensorErrorInfo *)SensErrorInfo;

	refresh_sensor_fault_reg(sensorInfo);

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[0] = (uint8_t)ret;//0x4F0B
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[1] = (uint8_t)ret;//0x4F0A
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, FAULT_2);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[2] = (uint8_t)ret;//0x4F09

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SENSOR_ERRB_ERROR] = ((fault[2] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_ERROR] = ((fault[2] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_I2C_READBACK_ERROR] = ((fault[1] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_PIXEL_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ANALOG_TEST_PATTERN_ROW_ERROR] = ((fault[1] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_COLUMN_ID_ERROR] = ((fault[1] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_ROW_ID_ERROR] = ((fault[2] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_X_DECODER_CHECKER_ERROR] = ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_MONITOR_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_SYNC_CHECK_ERROR] = (((fault[1] & BIT(4))?1:0) || ((fault[2] & BIT(4))?1:0));
	ErrorInfo->SensError[SENSOR_DIGITAL_ROW_CHECKER_ERROR] = ((fault[1] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_BLC_CHECKER_ERROR] = ((fault[1] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_PLL_MONITOR_ERROR] = ((fault[0] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_PLL_UNLOCK_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_VFIFO_CRC_ERROR] = ((fault[1] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_GRF_ERROR] = ((fault[2] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_TEMPERATURE_SENSOR_ERROR] = ((fault[0] & BIT(6))?1:0);
	get_sensor_temperature(sensorInfo, ErrorInfo);
	get_sensor_voltage(sensorInfo, ErrorInfo);
	get_sensor_i2c_error(sensorInfo, ErrorInfo);

	sensor_InitPhase_error_detect(sensorInfo, ErrorInfo->InitPhaseErrInfo);
	if (ret < 0) {
		vin_err("%s port [%d] sensor_InitPhase_error_detect failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	return HBN_STATUS_SUCESS;
}