/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ovx3jstd_bosch_diag]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./ovx3jstd_bosch_diag.h"
#include "./serial/max_serial.h"

enum BMODE_TYPE {
	HIKVISION_M24F200D4_S2R5T8E3,	// 0
	DESAY_M24F200D4_S2R7T8E3,	// 1
	DESAY_M24B0F100D12_S2R7T8E3,	// 2
	DESAY_M24B0F106D12_S2R7T8E3, //3
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};


SensorInitPhaseErrInfo InitPhaseErrInfo[SENSOR_MAX_INIT_FAILURE_TYPES] = {0};
#define MAX_I2C_BLOCK_SIZE 24
#define CRC_ARRY_LEN 16384
#define SCCB_CRC_REG 0x2668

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
		0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7,
		0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C, 0xD1AD, 0xE1CE, 0xF1EF,
		0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294, 0x72F7, 0x62D6,
		0x9339, 0x8318, 0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF, 0xE3DE,
		0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4, 0x5485,
		0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D,
		0x3653, 0x2672, 0x1611, 0x0630, 0x76D7, 0x66F6, 0x5695, 0x46B4,
		0xB75B, 0xA77A, 0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC,
		0x48C4, 0x58E5, 0x6886, 0x78A7, 0x0840, 0x1861, 0x2802, 0x3823,
		0xC9CC, 0xD9ED, 0xE98E, 0xF9AF, 0x8948, 0x9969, 0xA90A, 0xB92B,
		0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71, 0x0A50, 0x3A33, 0x2A12,
		0xDBFD, 0xCBDC, 0xFBBF, 0xEB9E, 0x9B79, 0x8B58, 0xBB3B, 0xAB1A,
		0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60, 0x1C41,
		0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49,
		0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13, 0x2E32, 0x1E51, 0x0E70,
		0xFF9F, 0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78,
		0x9188, 0x81A9, 0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F,
		0x1080, 0x00A1, 0x30C2, 0x20E3, 0x5004, 0x4025, 0x7046, 0x6067,
		0x83B9, 0x9398, 0xA3FB, 0xB3DA, 0xC33D, 0xD31C, 0xE37F, 0xF35E,
		0x02B1, 0x1290, 0x22F3, 0x32D2, 0x4235, 0x5214, 0x6277, 0x7256,
		0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F, 0xD52C, 0xC50D,
		0x34E2, 0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
		0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E, 0xC71D, 0xD73C,
		0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634,
		0xD94C, 0xC96D, 0xF90E, 0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB,
		0x5844, 0x4865, 0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3,
		0xCB7D, 0xDB5C, 0xEB3F, 0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A,
		0x4A75, 0x5A54, 0x6A37, 0x7A16, 0x0AF1, 0x1AD0, 0x2AB3, 0x3A92,
		0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA, 0xAD8B, 0x9DE8, 0x8DC9,
		0x7C26, 0x6C07, 0x5C64, 0x4C45, 0x3CA2, 0x2C83, 0x1CE0, 0x0CC1,
		0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9, 0x9FF8,
		0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0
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

static int32_t get_sensor_temperature_from_emb(sensor_info_t *const sensorInfo, char* raw_data,
												SensorErrorInfo *const ErrorInfo)
{
	int16_t temp_hi = 0, temp_lo = 0;
	int32_t sensor_temp_raw = 0;
	if(sensorInfo->extra_mode == DESAY_M24F200D4_S2R7T8E3) {
		temp_hi = raw_data[25];
		temp_lo = raw_data[26];//Fractional part
	} else {
		temp_hi = raw_data[133];
		temp_lo = raw_data[135];//Fractional part
	}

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
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage_from_emb(sensor_info_t *const sensorInfo, char* raw_data,
											SensorErrorInfo *const ErrorInfo)
{
	uint16_t vol_hi[3] = {0};
	uint16_t vol_lo[3] = {0};
	if(sensorInfo->extra_mode == DESAY_M24F200D4_S2R7T8E3) {
		//DVDD
		vol_hi[0] = raw_data[33];
		vol_lo[0] = raw_data[34];
		//DOVDD
		vol_hi[1] = raw_data[31];
		vol_lo[1] = raw_data[32];
		//AVDD
		vol_hi[2] = raw_data[29];
		vol_lo[2] = raw_data[30];

	} else {
		//DVDD
		vol_hi[0] = raw_data[181];
		vol_lo[0] = raw_data[183];
		//DOVDD
		vol_hi[1] = raw_data[177];
		vol_lo[1] = raw_data[179];
		//AVDD
		vol_hi[2] = raw_data[173];
		vol_lo[2] = raw_data[175];
	}

	ErrorInfo->AnalogData.voltage[0] = ((float)((vol_hi[0] << 8) + vol_lo[0]))/4096*6;

	ErrorInfo->AnalogData.voltage[1] = ((float)((vol_hi[1] << 8) + vol_lo[1]))/4096*6;

	ErrorInfo->AnalogData.voltage[2] = ((float)((vol_hi[2] << 8) + vol_lo[2]))/4096*6;

	return HBN_STATUS_SUCESS;
}

static int32_t camera_read_retry(uint32_t bus, uint32_t i2c_addr, int32_t reg_width, uint32_t reg_addr)
{
	x2_camera_i2c_t i2c_cfg;
	int32_t ret = RET_OK, k;

	i2c_cfg.i2c_addr = i2c_addr & SHIFT_8BIT;
	i2c_cfg.reg_size = reg_width;
	i2c_cfg.reg = reg_addr;

	k = CAM_I2C_RETRY_MAX;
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
				i2c_cfg.reg, ret, CAM_I2C_RETRY_MAX + 1 - k);
		}
		usleep(20 * 1000);
	} while (k--); /* bad case: read 10 time in case of fail */

	if (ret < 0) {
		vin_err("camera read 0x%2x fail \n", i2c_cfg.reg);
	}
	return ret;
}


static int32_t sensor_get_error_info_from_emb(sensor_info_t *const sensorInfo, char* raw_data,
								SensorErrorInfo *const ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[13] = {0};
	uint8_t boot_flag = 0;

	if(sensorInfo->extra_mode == DESAY_M24F200D4_S2R7T8E3) {
		fault[0] = raw_data[4];//0xA3C5
		fault[1] = raw_data[5];//0xA3C6
		fault[2] = raw_data[6];//0xA3C7
		fault[3] = raw_data[11];//0xA3CC
		fault[4] = raw_data[15];//0xA3D0
		fault[5] = raw_data[16];//0xA3D1
		fault[6] = raw_data[17];//0xA3D2
		fault[7] = raw_data[18];//0xA3D3
		fault[8] = raw_data[19];//0xA3D4
		fault[9] = raw_data[20];//0xA3D5
		fault[10] = raw_data[21];//0xA3D6
		fault[11] = raw_data[22];//0xA3D7
		fault[12] = raw_data[14];//0xA3CF
		boot_flag = raw_data[23];//0x1782
	} else {
		fault[0] = raw_data[187];//0xA3C5
		fault[1] = raw_data[189];//0xA3C6
		fault[2] = raw_data[191];//0xA3C7
		fault[3] = raw_data[201];//0xA3CC
		fault[4] = raw_data[137];//0xA3D0
		fault[5] = raw_data[139];//0xA3D1
		fault[6] = raw_data[141];//0xA3D2
		fault[7] = raw_data[143];//0xA3D3
		fault[8] = raw_data[145];//0xA3D4
		fault[9] = raw_data[147];//0xA3D5
		fault[10] = raw_data[149];//0xA3D6
		fault[11] = raw_data[151];//0xA3D7
		fault[12] = raw_data[207];//0xA3CF
		boot_flag = raw_data[209];//0x1782
	}


	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SENSOR_ERRB_ERROR] = ((fault[11] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_ERROR] = ((fault[11] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_I2C_READBACK_ERROR] = ((fault[6] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_PIXEL_ERROR] = ((fault[8] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ANALOG_TEST_PATTERN_ROW_ERROR] = ((fault[9] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_COLUMN_ID_ERROR] = ((fault[9] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_ROW_ID_ERROR] = ((fault[9] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_X_DECODER_CHECKER_ERROR] = ((fault[8] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_MONITOR_ERROR] = ((fault[9] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_SYNC_CHECK_ERROR] = ((fault[8] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_ROW_CHECKER_ERROR] = ((fault[8] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_BLC_CHECKER_ERROR] = (((fault[8] & 0x0C) != 0x00)?1:0);
	ErrorInfo->SensError[SENSOR_PLL_MONITOR_ERROR] = ((((fault[6]) & 0x1C) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_VFIFO_CRC_ERROR] = ((fault[10] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_TEMPERATURE_SENSOR_ERROR] = ((fault[8] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_ARRAY_ROW_CONTROL_CHECK_ERROR] = ((fault[8] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_CPU_WATCHDOG_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_PROGRAM_FLOW_CTRL_ERROR] = ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_STACK_MONITOR_ERROR] = ((fault[1] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_LATENCE_CHECK_ERROR] = ((fault[1] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_FRAME_RATE_CHECK_ERROR] = ((fault[1] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_CMD_CHECK_ERROR] = ((fault[0] & BIT(1))?1:0) || ((fault[0] & BIT(2))?1:0) ||
													((fault[1] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_REGISTER_CRC_CHECK_ERROR] = ((fault[2] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_DEFAULT_REGISTER_CRC_CHECK_ERROR] = ((fault[12] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_SIGNAL_INTEGRITY_CHECK_ERROR] = ((fault[8] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_EMB_INTERNAL_ERROR] = ((fault[10] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_MIPI_PHY_ERROR] = ((fault[10] & BIT(5))?1:0) || ((fault[11] & BIT(5))?1:0) ||
									((((fault[10]) & 0xC0) != 0)?1:0) || (((fault[11] & 0x07) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_SOFTWARE_SELF_CHECK_ERROR] = ((((fault[5]) & 0x0F) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_CLOCK_MONITOR_ERROR] = (((fault[6] & 0xE0) != 0)?1:0) || (((fault[7] & 0x7F) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_ROM_EDC_ERROR] = ((fault[4] & BIT(4))?1:0) || ((fault[4] & BIT(5))?1:0)||
												((((fault[4]) & 0x0C) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_SRAM_CRC_EDC_ERROR] = ((fault[4] & BIT(6))?1:0) || ((fault[9] & BIT(7))?1:0)
														|| ((fault[9] & BIT(4))?1:0) || ((fault[9] & BIT(5))?1:0)
														|| ((fault[10] & BIT(0))?1:0) || ((fault[5] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_SENSOR_BIST_ERROR] = ((fault[7] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_OSD_CHECKER_ERROR] = ((fault[10] & BIT(1))?1:0);

	//Init phase errors
	ErrorInfo->InitPhaseErrInfo[SENSOR_CPU_WATCHDOG_INIT_ERROR] = ((fault[5] & BIT(5))?1:0);;
	ErrorInfo->InitPhaseErrInfo[SENSOR_CLOCK_MONITOR_INIT_ERROR] = (((fault[6] & 0xE0) != 0)?1:0) || (((fault[7] & 0x7F) != 0)?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_PLL_MONITOR_INIT_ERROR] = ((((fault[6]) & 0x1C) != 0)?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_ROM_BIST_ERR] = ((((fault[4]) & BIT(0)))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_OTP_CRC_ERR] = ((((fault[3]) & BIT(1)))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_MBIST_ERR] = (((fault[4]) & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_I2C_READBACK_INIT_ERROR] = ((fault[6] & BIT(1))?1:0);

	if((boot_flag != 0x0F)) {
		ErrorInfo->InitPhaseErrInfo[SENSOR_SPI_FIRMWARE_CRC_INIT_ERROR] = 1;
		ErrorInfo->InitPhaseErrInfo[SENSOR_BOOT_STATUS_CHECK_ERROR] = 1;
	} else {
		ErrorInfo->InitPhaseErrInfo[SENSOR_SPI_FIRMWARE_CRC_INIT_ERROR] = 0;
		ErrorInfo->InitPhaseErrInfo[SENSOR_BOOT_STATUS_CHECK_ERROR] = 0;
	}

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
	for(uint32_t i = 0; i < SENSOR_INIT_ERROR_MAX; i++)
	{
		vin_info("Sens_Init_Error dump port_%d: index[%d]=%d\n", info->port, i, ErrorInfo->InitPhaseErrInfo[i]);
	}

	vin_info("port_%d voltage:%f %f %f\n", info->port, ErrorInfo->AnalogData.voltage[0],
									ErrorInfo->AnalogData.voltage[1], ErrorInfo->AnalogData.voltage[2]);

	vin_info("port_%d temperature:%d\n", info->port, ErrorInfo->AnalogData.sensor_temperature);
}

static int32_t verify_emb_crc(sensor_info_t *const sensorInfo, char* raw_data, struct embed_data_info_s* embed_data)
{
	uint32_t emb_crc_cal = 0;
	uint32_t emb_crc_real = 0;
	uint8_t buf_for_crc[500] = {0};
	int32_t emb_data_len = 0;

	if(sensorInfo->extra_mode == DESAY_M24F200D4_S2R7T8E3) {
		emb_data_len = 120;
		for(uint32_t i = 0, j = 0; i < emb_data_len; i++, j++)
		{
			buf_for_crc[j] = raw_data[i];
		}
		emb_crc_real = (raw_data[123] << 24u) | (raw_data[122] << 16u) | (raw_data[121] << 8u) | (raw_data[120] << 0u);
		emb_crc_cal = cal_emb_crc(buf_for_crc, emb_data_len);
	} else {
		emb_data_len = 216;
		for(uint32_t i = 1, j = 0; i < emb_data_len; i=i+2, j++)
		{
			buf_for_crc[j] = raw_data[i];
		}
		emb_crc_real = (raw_data[223] << 24u) | (raw_data[221] << 16u) | (raw_data[219] << 8u) | (raw_data[217] << 0u);
		emb_crc_cal = cal_emb_crc(buf_for_crc, emb_data_len/2);
	}

	if(emb_crc_real != emb_crc_cal)
	{
		embed_data->SensErrorInfo.SensError[SENSOR_EMB_CRC_ERROR] = 1;
		vin_err("Emb CRC ERROR, 0x%x != 0x%x\n",emb_crc_real, emb_crc_cal);
		return -1;
	}
	return 0;
}

int32_t verify_and_parse_emb_error_info(sensor_info_t *const sensorInfo, char* raw_data, struct embed_data_info_s* embed_data)
{
	int32_t ret = HBN_STATUS_SUCESS;

	ret = verify_emb_crc(sensorInfo, raw_data, embed_data);
	if(ret != 0)
	{
		return ret;
	}
	ret |= sensor_get_error_info_from_emb(sensorInfo, raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_voltage_from_emb(sensorInfo, raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_temperature_from_emb(sensorInfo, raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_i2c_error(sensorInfo, &embed_data->SensErrorInfo);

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
	uint16_t poly = 0x1021, init = 0x0000, xorOut = 0x0000;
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
	crc16 = ( (crc16>>8) & 0xFF ) | ( (crc16<<8) & 0xFF00 );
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

	k = CAM_I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("sensor read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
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

	k = CAM_I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("sensor read reg 0x%2x ret %d for the %d time\n",
				reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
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
	crc16 = ( (crc16>>8) & 0xFF ) | ( (crc16<<8) & 0xFF00 );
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
	crc16 = ( (crc16>>8) & 0xFF ) | ( (crc16<<8) & 0xFF00 );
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

	k = CAM_I2C_RETRY_MAX;
	do {
		ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, reg_addr, reg_val, size);

		if (ret >= RET_OK) {
			break;
		} else {
			vin_warn("camera write %d for the %d time\n",
				ret, CAM_I2C_RETRY_MAX + 1 - k);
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
		int32_t k = CAM_I2C_RETRY_MAX;
		do {
			ret = sensor_write(bus, i2c_addr, reg_addr, data);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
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
		int32_t k = CAM_I2C_RETRY_MAX;
		do {
			ret = sensor_write16(bus, i2c_addr, reg_addr, reg_val);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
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
		int32_t k = CAM_I2C_RETRY_MAX;
		do {
			ret = sensor_write_array(bus, i2c_addr, reg_width, psize, pdata);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg ret %d for the %d time\n",
					ret, CAM_I2C_RETRY_MAX + 1 - k);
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
		int32_t k = CAM_I2C_RETRY_MAX;
		do {
			ret = sensor_write_block(bus, reg_width, i2c_addr, reg_addr, buf, size);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, CAM_I2C_RETRY_MAX + 1 - k);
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

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x4D4E);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_hi = (ret & 0xFF);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x4D4F);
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
	}

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage(sensor_info_t *const sensorInfo, SensorErrorInfo* ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	int16_t vol_hi = 0, vol_lo = 0;
	//DVDD
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A6);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x45A7);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[0] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//DOVDD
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

	ErrorInfo->AnalogData.voltage[1] = ((float)((vol_hi << 8) + vol_lo))/4096*6;

	//AVDD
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

	ErrorInfo->AnalogData.voltage[2] = ((float)((vol_hi << 8) + vol_lo))/4096*6;
	return HBN_STATUS_SUCESS;
}


static int sensor_InitPhase_error_detect(sensor_info_t *const sensorInfo,
									SensorInitPhaseErrInfo *InitPhaseErrInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[5] = {0};

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3CC);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[0] = ret;//0xA3CC

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[1] = ret;//0xA3D0


	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[2] = ret;//0xA3D1

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D5);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[3] = ret;//0xA3D5

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D6);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[4] = ret;//0xA3D6

	InitPhaseErrInfo[SENSOR_OTP_CRC_ERR] = ((fault[0] & BIT(1))?1:0);
	InitPhaseErrInfo[SENSOR_ROM_CRC_ERR] = ((fault[0] & BIT(0))?1:0) || ((fault[0] & BIT(5))?1:0) ||
									((fault[0] & BIT(4))?1:0) || ((((fault[0] >> 2) & 0x03) == 1)?1:0);
	InitPhaseErrInfo[SENSOR_MBIST_ERR] = ((fault[1] & BIT(1))?1:0) || ((fault[1] & BIT(6))?1:0) ||
										((fault[3] & BIT(7))?1:0) || ((fault[3] & BIT(4))?1:0) ||
										((fault[3] & BIT(5))?1:0) || ((fault[4] & BIT(0))?1:0) ||
										((fault[3] & BIT(6))?1:0) || ((fault[1] & BIT(4))?1:0);
	InitPhaseErrInfo[SENSOR_I2C_READBACK_INIT_ERROR] = (((fault[1] & BIT(0))?1:0) || ((fault[0] & BIT(5))?1:0));

	return HBN_STATUS_SUCESS;
}

int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
								void *const SensErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[13] = {0};
	SensorErrorInfo* ErrorInfo = (SensorErrorInfo *)SensErrorInfo;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3C5);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[0] = (uint8_t)ret;//0xA3C5

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3C6);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[1] = (uint8_t)ret;//0xA3C6

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3C7);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[2] = (uint8_t)ret;//0xA3C7

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3CC);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[3] = (uint8_t)ret;//0xA3CC

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[4] = (uint8_t)ret;//0xA3D0

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[5] = (uint8_t)ret;//0xA3D1

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D2);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[6] = (uint8_t)ret;//0xA3D2

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D3);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[7] = (uint8_t)ret;//0xA3D3

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D4);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[8] = (uint8_t)ret;//0xA3D4

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D5);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[9] = (uint8_t)ret;//0xA3D5

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D6);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[10] = (uint8_t)ret;//0xA3D6

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3D7);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[11] = (uint8_t)ret;//0xA3D7

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0xA3CF);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[12] = (uint8_t)ret;//0xA3CF

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SENSOR_ERRB_ERROR] = ((fault[11] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_ERROR] = ((fault[11] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_I2C_READBACK_ERROR] = ((fault[6] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_PIXEL_ERROR] = ((fault[8] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_ANALOG_TEST_PATTERN_ROW_ERROR] = ((fault[9] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_COLUMN_ID_ERROR] = ((fault[9] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_ROW_ID_ERROR] = ((fault[9] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_X_DECODER_CHECKER_ERROR] = ((fault[8] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_MONITOR_ERROR] = ((fault[9] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_SYNC_CHECK_ERROR] = ((fault[8] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_DIGITAL_ROW_CHECKER_ERROR] = ((fault[8] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_BLC_CHECKER_ERROR] = (((fault[8] & 0x0C) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_PLL_MONITOR_ERROR] = ((((fault[6]) & 0x1C) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_VFIFO_CRC_ERROR] = ((fault[10] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_TEMPERATURE_SENSOR_ERROR] = ((fault[8] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_ARRAY_ROW_CONTROL_CHECK_ERROR] = ((fault[8] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_CPU_WATCHDOG_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_PROGRAM_FLOW_CTRL_ERROR] = ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SENSOR_STACK_MONITOR_ERROR] = ((fault[1] & BIT(1))?1:0);
	ErrorInfo->SensError[SENSOR_LATENCE_CHECK_ERROR] = ((fault[1] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_FRAME_RATE_CHECK_ERROR] = ((fault[1] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_CMD_CHECK_ERROR] = ((fault[0] & BIT(1))?1:0) || ((fault[0] & BIT(2))?1:0) ||
													((fault[1] & BIT(6))?1:0);
	ErrorInfo->SensError[SENSOR_ONLINE_REGISTER_CRC_CHECK_ERROR] = ((fault[2] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_DEFAULT_REGISTER_CRC_CHECK_ERROR] = ((fault[12] & BIT(0))?1:0);
	ErrorInfo->SensError[SENSOR_SIGNAL_INTEGRITY_CHECK_ERROR] = ((fault[8] & BIT(5))?1:0);
	ErrorInfo->SensError[SENSOR_EMB_INTERNAL_ERROR] = ((fault[10] & BIT(2))?1:0);
	ErrorInfo->SensError[SENSOR_MIPI_PHY_ERROR] = ((fault[10] & BIT(5))?1:0) || ((fault[11] & BIT(5))?1:0) ||
									((((fault[10]) & 0xC0) != 0)?1:0) || (((fault[11] & 0x07) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_SOFTWARE_SELF_CHECK_ERROR] = ((((fault[5]) & 0x0F) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_CLOCK_MONITOR_ERROR] = (((fault[6] & 0xE0) != 0)?1:0) || (((fault[7] & 0x7F) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_ROM_EDC_ERROR] = ((fault[4] & BIT(4))?1:0) || ((fault[4] & BIT(5))?1:0)||
												((((fault[4]) & 0x0C) != 0)?1:0);
	ErrorInfo->SensError[SENSOR_SRAM_CRC_EDC_ERROR] = ((fault[4] & BIT(6))?1:0) || ((fault[9] & BIT(7))?1:0)
														|| ((fault[9] & BIT(4))?1:0) || ((fault[9] & BIT(5))?1:0)
														|| ((fault[10] & BIT(0))?1:0) || ((fault[5] & BIT(4))?1:0);
	ErrorInfo->SensError[SENSOR_VOLTAGE_SENSOR_BIST_ERROR] = ((fault[7] & BIT(7))?1:0);
	ErrorInfo->SensError[SENSOR_OSD_CHECKER_ERROR] = ((fault[10] & BIT(1))?1:0);
	get_sensor_temperature(sensorInfo, ErrorInfo);
	get_sensor_voltage(sensorInfo, ErrorInfo);
	get_sensor_i2c_error(sensorInfo, ErrorInfo);

	ErrorInfo->InitPhaseErrInfo[SENSOR_CPU_WATCHDOG_INIT_ERROR] = ((fault[5] & BIT(5))?1:0);;
	ErrorInfo->InitPhaseErrInfo[SENSOR_CLOCK_MONITOR_INIT_ERROR] = (((fault[6] & 0xE0) != 0)?1:0) || (((fault[7] & 0x7F) != 0)?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_PLL_MONITOR_INIT_ERROR] = ((((fault[6]) & 0x1C) != 0)?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_ROM_BIST_ERR] = ((((fault[4]) & BIT(0)))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_OTP_CRC_ERR] = ((((fault[3]) & BIT(1)))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_MBIST_ERR] = (((fault[4]) & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SENSOR_I2C_READBACK_INIT_ERROR] = ((fault[6] & BIT(1))?1:0);

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1782);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	if(ret == 0x0F) {
		ErrorInfo->InitPhaseErrInfo[SENSOR_SPI_FIRMWARE_CRC_INIT_ERROR] = 0;
		ErrorInfo->InitPhaseErrInfo[SENSOR_BOOT_STATUS_CHECK_ERROR] = 0;
	} else {
		ErrorInfo->InitPhaseErrInfo[SENSOR_SPI_FIRMWARE_CRC_INIT_ERROR] = 1;
		ErrorInfo->InitPhaseErrInfo[SENSOR_BOOT_STATUS_CHECK_ERROR] = 1;
	}

	return HBN_STATUS_SUCESS;
}