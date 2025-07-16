/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[imx728std_bosch_diag]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./imx728std_bosch_diag.h"
#include "./serial/max_serial.h"

SonySensorInitPhaseErrInfo InitPhaseErrInfo[SONY_SENSOR_MAX_INIT_FAILURE_TYPES] = {0};

static uint8_t enable_i2c_crc_sensor_addr[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};
static uint8_t i2c_crc_error[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};
static uint8_t i2c_nack_error[MAX_BUS_NUM][MAX_SENS_PER_BUS] = {0};

static void set_i2c_nack_error(uint32_t bus, uint8_t i2c_addr);
static int32_t get_i2c_nack_error(uint32_t bus, uint8_t i2c_addr);
static void set_i2c_crc_error(uint32_t bus, uint8_t i2c_addr);
static int32_t get_i2c_crc_error(uint32_t bus, uint8_t i2c_addr);
static int32_t get_sensor_i2c_error(sensor_info_t *const sensorInfo,
	SensorErrorInfo *const ErrorInfo);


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
		0x00000000, 0x04C11DB7, 0x09823B6E, 0x0D4326D9, 0x130476DC, 0x17C56B6B, 0x1A864DB2, 0x1E475005,
		0x2608EDB8, 0x22C9F00F, 0x2F8AD6D6, 0x2B4BCB61, 0x350C9B64, 0x31CD86D3, 0x3C8EA00A, 0x384FBDBD,
		0x4C11DB70, 0x48D0C6C7, 0x4593E01E, 0x4152FDA9, 0x5F15ADAC, 0x5BD4B01B, 0x569796C2, 0x52568B75,
		0x6A1936C8, 0x6ED82B7F, 0x639B0DA6, 0x675A1011, 0x791D4014, 0x7DDC5DA3, 0x709F7B7A, 0x745E66CD,
		0x9823B6E0, 0x9CE2AB57, 0x91A18D8E, 0x95609039, 0x8B27C03C, 0x8FE6DD8B, 0x82A5FB52, 0x8664E6E5,
		0xBE2B5B58, 0xBAEA46EF, 0xB7A96036, 0xB3687D81, 0xAD2F2D84, 0xA9EE3033, 0xA4AD16EA, 0xA06C0B5D,
		0xD4326D90, 0xD0F37027, 0xDDB056FE, 0xD9714B49, 0xC7361B4C, 0xC3F706FB, 0xCEB42022, 0xCA753D95,
		0xF23A8028, 0xF6FB9D9F, 0xFBB8BB46, 0xFF79A6F1, 0xE13EF6F4, 0xE5FFEB43, 0xE8BCCD9A, 0xEC7DD02D,
		0x34867077, 0x30476DC0, 0x3D044B19, 0x39C556AE, 0x278206AB, 0x23431B1C, 0x2E003DC5, 0x2AC12072,
		0x128E9DCF, 0x164F8078, 0x1B0CA6A1, 0x1FCDBB16, 0x018AEB13, 0x054BF6A4, 0x0808D07D, 0x0CC9CDCA,
		0x7897AB07, 0x7C56B6B0, 0x71159069, 0x75D48DDE, 0x6B93DDDB, 0x6F52C06C, 0x6211E6B5, 0x66D0FB02,
		0x5E9F46BF, 0x5A5E5B08, 0x571D7DD1, 0x53DC6066, 0x4D9B3063, 0x495A2DD4, 0x44190B0D, 0x40D816BA,
		0xACA5C697, 0xA864DB20, 0xA527FDF9, 0xA1E6E04E, 0xBFA1B04B, 0xBB60ADFC, 0xB6238B25, 0xB2E29692,
		0x8AAD2B2F, 0x8E6C3698, 0x832F1041, 0x87EE0DF6, 0x99A95DF3, 0x9D684044, 0x902B669D, 0x94EA7B2A,
		0xE0B41DE7, 0xE4750050, 0xE9362689, 0xEDF73B3E, 0xF3B06B3B, 0xF771768C, 0xFA325055, 0xFEF34DE2,
		0xC6BCF05F, 0xC27DEDE8, 0xCF3ECB31, 0xCBFFD686, 0xD5B88683, 0xD1799B34, 0xDC3ABDED, 0xD8FBA05A,
		0x690CE0EE, 0x6DCDFD59, 0x608EDB80, 0x644FC637, 0x7A089632, 0x7EC98B85, 0x738AAD5C, 0x774BB0EB,
		0x4F040D56, 0x4BC510E1, 0x46863638, 0x42472B8F, 0x5C007B8A, 0x58C1663D, 0x558240E4, 0x51435D53,
		0x251D3B9E, 0x21DC2629, 0x2C9F00F0, 0x285E1D47, 0x36194D42, 0x32D850F5, 0x3F9B762C, 0x3B5A6B9B,
		0x0315D626, 0x07D4CB91, 0x0A97ED48, 0x0E56F0FF, 0x1011A0FA, 0x14D0BD4D, 0x19939B94, 0x1D528623,
		0xF12F560E, 0xF5EE4BB9, 0xF8AD6D60, 0xFC6C70D7, 0xE22B20D2, 0xE6EA3D65, 0xEBA91BBC, 0xEF68060B,
		0xD727BBB6, 0xD3E6A601, 0xDEA580D8, 0xDA649D6F, 0xC423CD6A, 0xC0E2D0DD, 0xCDA1F604, 0xC960EBB3,
		0xBD3E8D7E, 0xB9FF90C9, 0xB4BCB610, 0xB07DABA7, 0xAE3AFBA2, 0xAAFBE615, 0xA7B8C0CC, 0xA379DD7B,
		0x9B3660C6, 0x9FF77D71, 0x92B45BA8, 0x9675461F, 0x8832161A, 0x8CF30BAD, 0x81B02D74, 0x857130C3,
		0x5D8A9099, 0x594B8D2E, 0x5408ABF7, 0x50C9B640, 0x4E8EE645, 0x4A4FFBF2, 0x470CDD2B, 0x43CDC09C,
		0x7B827D21, 0x7F436096, 0x7200464F, 0x76C15BF8, 0x68860BFD, 0x6C47164A, 0x61043093, 0x65C52D24,
		0x119B4BE9, 0x155A565E, 0x18197087, 0x1CD86D30, 0x029F3D35, 0x065E2082, 0x0B1D065B, 0x0FDC1BEC,
		0x3793A651, 0x3352BBE6, 0x3E119D3F, 0x3AD08088, 0x2497D08D, 0x2056CD3A, 0x2D15EBE3, 0x29D4F654,
		0xC5A92679, 0xC1683BCE, 0xCC2B1D17, 0xC8EA00A0, 0xD6AD50A5, 0xD26C4D12, 0xDF2F6BCB, 0xDBEE767C,
		0xE3A1CBC1, 0xE760D676, 0xEA23F0AF, 0xEEE2ED18, 0xF0A5BD1D, 0xF464A0AA, 0xF9278673, 0xFDE69BC4,
		0x89B8FD09, 0x8D79E0BE, 0x803AC667, 0x84FBDBD0, 0x9ABC8BD5, 0x9E7D9662, 0x933EB0BB, 0x97FFAD0C,
		0xAFB010B1, 0xAB710D06, 0xA6322BDF, 0xA2F33668, 0xBCB4666D, 0xB8757BDA, 0xB5365D03, 0xB1F740B4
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

static int32_t imx728_vin_write_array(uint32_t bus, uint32_t i2c_addr,
	int reg_width, int setting_size, uint32_t *cam_setting)
{
	int32_t ret = RET_OK, i, k;
	uint16_t reg_addr = 0;
	uint8_t data = 0;

	for(i = 0; i < setting_size; i++) {
		reg_addr = cam_setting[2 * i];
		data = cam_setting[2 * i + 1];
		if (IMX728_DELAY_FLAG == reg_addr) {
			usleep((uint32_t)data * 1000U);
			continue;
		}

		if (reg_width == REG16_VAL16) {
			ret = hb_vin_i2c_write_reg16_data16(
				(uint32_t)bus, (uint8_t)i2c_addr, reg_addr, data);
		} else if (reg_width == REG16_VAL8) {
			ret = hb_vin_i2c_write_reg16_data8(
				(uint32_t)bus, (uint8_t)i2c_addr, reg_addr, data);
		} else {
			ret = hb_vin_i2c_write_reg8_data8(
				(uint32_t)bus, (uint8_t)i2c_addr, reg_addr, data);
		}

		if (ret < 0) {
			vin_err("imx728 write 0x%2x fail \n", reg_addr);
			break;
		}
	}
	return ret;
}

static int32_t sensor_get_error_info_from_emb(sensor_info_t *const sensorInfo, char* raw_data,
											SensorErrorInfo *const ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint32_t fault[8] = {0};

	fault[0] = ((raw_data[152] >> 4u) | ((raw_data[153] & 0x0F) << 4u));//E77
	fault[1] = ((raw_data[154] >> 4u) | ((raw_data[155] & 0x0F) << 4u));//E78
	fault[2] = ((raw_data[156] >> 4u) | ((raw_data[157] & 0x0F) << 4u));//E79
	fault[3] = ((raw_data[158] >> 4u) | ((raw_data[159] & 0x0F) << 4u));//E80
	fault[4] = ((raw_data[160] >> 4u) | ((raw_data[161] & 0x0F) << 4u));//E81
	fault[5] = ((raw_data[162] >> 4u) | ((raw_data[163] & 0x0F) << 4u));//E82
	fault[6] = ((raw_data[167] >> 4u) | ((raw_data[165] & 0x0F) << 4u));//E83
	fault[7] = ((raw_data[166] >> 4u) | ((raw_data[167] & 0x0F) << 4u));//E84

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SONY_SENSOR_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CLOCK_MONITOR_ERROR] = ((fault[0] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SEQUENCE_MONITOR_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SYNC_MONITOR_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = ((fault[0] & BIT(4))?1:0) || ((fault[0] & BIT(5))?1:0)
															|| ((fault[1] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SRAM_ECC_ERROR] = ((fault[1] & BIT(2))?1:0) || ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROM_ECC_ERROR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ABIST_ERR] = ((fault[3] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_PATH_TEST_ERROR] = ((fault[3] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_REGISTER_MONITOR_ERROR] = ((fault[3] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DUAL_LOCK_STEP_ERROR] = ((fault[4] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_INTERNAL_BUS_MONITOR_ERROR] = ((fault[3] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROW_COLUM_ID_CHECK_ERROR] = ((fault[3] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_MONITOR_ERROR] = ((fault[3] & BIT(5))?1:0) || ((fault[3] & BIT(6))?1:0)||
														((fault[3] & BIT(7))?1:0) || ((fault[4] & BIT(0))?1:0)||
														((fault[4] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_WATCHDOG_TIMER_ERROR] = ((fault[4] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FLASH_CHECK_ERROR] = ((fault[4] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CTRL_FLOW_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DMAC_MONITOR_ERROR] = ((fault[4] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_SWITCH_MONITOR_ERROR] = ((fault[5] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CCC_PEELING_CHECK_ERROR] = ((fault[5] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_MEMORY_PROTECTION_ERROR] = ((fault[5] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_APPLICATION_LOCK_ERROR] = ((fault[5] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FSYNC_MONITOR_ERROR] = ((fault[5] & BIT(5))?1:0) || ((fault[5] & BIT(6))?1:0);
	get_sensor_i2c_error(sensorInfo, ErrorInfo);

	//Init Phase Errors
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_OTP_CRC_ERR] = ((fault[1] & BIT(4))?1:0) || ((fault[1] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_ROM_ECC_ERR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_LBIST_ERR] = ((fault[2] & BIT(6))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_MBIST_ERR] = ((fault[2] & BIT(7))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_CLOCK_MONITOR_ERROR] = ((fault[0] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SEQUENCE_MONITOR_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SYNC_MONITOR_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_TEMPERATURE_ERROR] = ((fault[0] & BIT(4))?1:0) || ((fault[0] & BIT(5))?1:0)
																	|| ((fault[1] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DUAL_LOCK_STEP_ERROR] = ((fault[4] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SRAM_ECC_ERROR] = ((fault[1] & BIT(2))?1:0) || ((fault[1] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_REGISTER_MONITOR_ERROR] = ((fault[3] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_INTERNAL_BUS_MONITOR_ERROR] = ((fault[3] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_POWER_MONITOR_ERROR] = ((fault[3] & BIT(5))?1:0) || ((fault[3] & BIT(6))?1:0)||
														((fault[3] & BIT(7))?1:0) || ((fault[4] & BIT(0))?1:0)||
														((fault[4] & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_WATCHDOG_TIMER_ERROR] = ((fault[4] & BIT(4))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_FLASH_CHECK_ERROR] = ((fault[4] & BIT(6))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_CTRL_FLOW_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DMAC_MONITOR_ERROR] = ((fault[4] & BIT(7))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_POWER_MONITOR_ERROR] = ((fault[5] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_MEMORY_PROTECTION_ERROR] = ((fault[5] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_temperature_from_emb(char* raw_data, SensorErrorInfo *const ErrorInfo)
{
	int16_t temp_hi = 0, temp_lo = 0;
	int32_t sensor_temp_raw = 0;

	sensor_temp_raw = ((raw_data[136] >> 4u) | ((raw_data[137] & 0x0F) << 4u)
			| (((raw_data[138] >> 4u) | ((raw_data[139] & 0x0F) << 4u)) << 8u)) & 0x0FFF;
	ErrorInfo->AnalogData.sensor_temperature = ((float)sensor_temp_raw / 16) - 50u;

	sensor_temp_raw = (((raw_data[140] >> 4u) | ((raw_data[141] & 0x0F) << 4u))
			| (((raw_data[142] >> 4u) | ((raw_data[143] & 0x0F) << 4u)) << 8u)) & 0x0FFF;
	ErrorInfo->AnalogData.sensor2_temperature = ((float)sensor_temp_raw / 16) - 50u;

#if 0
	if(ErrorInfo->AnalogData.sensor_temperature > 125 || ErrorInfo->AnalogData.sensor_temperature < -40)
	{
		ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = 1;
	}
#endif
	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_i2c_error(sensor_info_t *const sensorInfo,
								SensorErrorInfo *const ErrorInfo)
{
	uint32_t bus = sensorInfo->bus_num;
	uint32_t sensor_addr = sensorInfo->sensor_addr;

	ErrorInfo->SensError[SONY_SENSOR_I2C_CRC_ERROR] = get_i2c_crc_error(bus, sensor_addr);
	ErrorInfo->SensError[SONY_SENSOR_I2C_NACK_ERROR] = get_i2c_nack_error(bus, sensor_addr);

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

int32_t verify_and_parse_emb_error_info(sensor_info_t *const sensorInfo, char* raw_data, struct embed_data_info_s* embed_data)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint32_t emb_crc_cal = 0;
	uint32_t emb_crc_real = 0;

	uint8_t buf_for_crc[EMB_DATA_LEN] = {0};

	for(uint32_t i = EMB_HEADER_LEN, j = 0; i < EMB_DATA_LEN; i=i+EMB_CRC_UNIT_LEN, j++)
	{
		buf_for_crc[j] = ((raw_data[i] >> 4u) | ((raw_data[i+1] & 0x0F) << 4u));
	}

	emb_crc_real = ((raw_data[1800] >> 4u) | ((raw_data[1801] & 0x0F) << 4u))
					| (((raw_data[1802] >> 4u) | ((raw_data[1803] & 0x0F) << 4u)) << 8u)
					| (((raw_data[1804] >> 4u) | ((raw_data[1805] & 0x0F) << 4u)) << 16u)
					| (((raw_data[1806] >> 4u) | ((raw_data[1807] & 0x0F) << 4u)) << 24u);

	emb_crc_cal = cal_emb_crc(buf_for_crc, (EMB_DATA_LEN-EMB_HEADER_LEN)/EMB_CRC_UNIT_LEN);

	if(emb_crc_real != emb_crc_cal)
	{
		//embed_data->SensErrorInfo.SensError[SONY_SENSOR_EMB_CRC_ERROR] = 1;
		vin_err("Emb CRC ERROR, 0x%x != 0x%x\n",emb_crc_real, emb_crc_cal);
		return -1;
	}

	ret |= sensor_get_error_info_from_emb(sensorInfo, raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_temperature_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_i2c_error(sensorInfo, &embed_data->SensErrorInfo);
	if (ret < 0) {
		vin_err("port [%d] verify_and_parse_emb_error_info failed\n",
				sensorInfo->port);
		return ret;
	}
#define DUMP_ERROR_INFO 0
	if(DUMP_ERROR_INFO) {
		dump_error_info(sensorInfo, &embed_data->SensErrorInfo);
	}

	return ret;
}


static int32_t cam_setting_to_crc(int32_t setting_size, uint32_t *cam_setting, uint8_t *crc_array)
{
    int32_t i, len=0;
	for(int i=0; i < setting_size; i++)
	{
		if(cam_setting[2*i] == IMX728_DELAY_FLAG)//skip
			continue;

		crc_array[len] = 0x34;
		crc_array[len+1] = (cam_setting[2*i] >> 8) & 0xFF;
		crc_array[len+2] = cam_setting[2*i] & 0xFF;
		crc_array[len+3] = cam_setting[2*i+1];
		vin_dbg("crc_array[%d-%d]: 0x%x 0x%x 0x%x 0x%x\n", len, len+3, crc_array[len], crc_array[len+1], crc_array[len+2],
													crc_array[len+3]);
		len=len+4;
	}
	vin_dbg("len:%d byte\n", len);
    return len;
}

static uint16_t i2c_crc_cal(uint8_t const *buffer, uint32_t len)
{
	uint16_t poly = 0x1021, init = 0xFFFF, xorOut = 0x0000;
	bool refIn = true, refOut = true;

	return CheckCrc16(crc16_table, init, refIn, refOut, xorOut, buffer, len);
}

static void set_i2c_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_i2c_crc_sensor_addr[bus][idx] == i2c_addr) {
			i2c_crc_error[bus][idx] = 1;
			return;
		}
	}

	return;
}

static int32_t get_i2c_crc_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t MsgCnt_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_i2c_crc_sensor_addr[bus][idx] == i2c_addr) {
			MsgCnt_error = i2c_crc_error[bus][idx];
			i2c_crc_error[bus][idx] = 0;
			return MsgCnt_error;
		}
	}

	return 0;
}

static void set_i2c_nack_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_i2c_crc_sensor_addr[bus][idx] == i2c_addr) {
			i2c_nack_error[bus][idx] = 1;
			return;
		}
	}
	return;
}

static int32_t get_i2c_nack_error(uint32_t bus, uint8_t i2c_addr)
{
	uint8_t crc_error = 0, idx = 0;

	for(idx = 0; idx < MAX_SENS_PER_BUS; idx++) {
		if(enable_i2c_crc_sensor_addr[bus][idx] == i2c_addr) {
			crc_error = i2c_nack_error[bus][idx];
			i2c_nack_error[bus][idx] = 0;
			return crc_error;
		}
	}

	return 0;
}

static int32_t sensor_write(uint32_t bus, uint8_t i2c_addr,
									uint32_t reg_addr, uint8_t reg_val)
{
	int32_t ret = RET_OK, k;
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};
	uint8_t data[8] = {0};

	//clear I2C crc
	hb_vin_i2c_lock(bus);
	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);

	ret |=  camera_i2c_write_block_reg16(bus, i2c_addr, reg_addr, &reg_val, 1);

	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);

	crc16 = (((uint16_t)data[5]) << 8 | data[4]);
	crc_array[0] = 0x34;//Sony use default iic address
	crc_array[1] = (reg_addr >> 8) & 0xFF;
	crc_array[2] = reg_addr & 0xFF;
	crc_array[3] = reg_val & 0xFF;
	crc16_cal = i2c_crc_cal(crc_array, 4);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc 0x%x 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);*/
	return ret;
}

static int32_t sensor_read(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr)
{
	int32_t ret = RET_OK, k;
	int32_t reg_data = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t data[8] = {0};

	//clear I2C crc
	hb_vin_i2c_lock(bus);
	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", I2C_READ_CRC_RESULT);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = hb_vin_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	reg_data = ret;

	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);

	crc16 = (((uint16_t)data[1]) << 8 | data[0]);
	crc_array[0] = 0x34;//Sony use default iic address
	crc_array[1] = (reg_addr >> 8) & 0xFF;
	crc_array[2] = reg_addr & 0xFF;
	crc_array[3] = 0x35;//Sony use default iic address
	crc_array[4] = reg_data & 0xFF;
	crc16_cal = i2c_crc_cal(crc_array, 5);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_data, crc16, crc16_cal);
		return -1;
	}

	return reg_data;
}

static int32_t sensor_read16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr)
{
	int32_t ret = RET_OK, k;
	uint16_t reg_data = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t data[8] = {0};

	//clear I2C crc
	hb_vin_i2c_lock(bus);
	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", I2C_READ_CRC_RESULT);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = hb_vin_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	reg_data = ret;

	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("sensor read 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);

	crc16 = (((uint16_t)data[1]) << 8 | data[0]);
	crc_array[0] = 0x34;//Sony use default iic address
	crc_array[1] = (reg_addr >> 8) & 0xFF;
	crc_array[2] = reg_addr & 0xFF;
	crc_array[3] = 0x35;//Sony use default iic address
	crc_array[4] = (reg_data >> 8) & 0xFF;
	crc_array[5] = reg_data & 0xFF;
	crc16_cal = i2c_crc_cal(crc_array, 6);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_data, crc16, crc16_cal);
		return -1;
	}

	return reg_data;
}

static int32_t sensor_write16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr, uint32_t reg_val)
{
	int32_t ret = RET_OK, k;
	uint16_t crc16 = 0, crc16_cal = 0;
	uint8_t crc_array[CRC_ARRY_LEN] = {0};
	uint8_t data[8] = {0};

	//clear i2c crc
	hb_vin_i2c_lock(bus);
	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);

	ret |=  hb_vin_i2c_write_reg16_data16(bus, i2c_addr, reg_addr, reg_val);

	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("camera write 0x%2x fail \n", reg_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);

	crc16 = (((uint16_t)data[5]) << 8 | data[4]);
	crc_array[0] = 0x34;//Sony use default iic address
	crc_array[1] = (reg_addr >> 8) & 0xFF;
	crc_array[2] = reg_addr & 0xFF;
	crc_array[3] = (reg_val >> 8) & 0xFF;
	crc_array[4] = reg_val & 0xFF;
	crc16_cal = i2c_crc_cal(crc_array, 5);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc error crc 0x%x != 0x%x\n", bus, i2c_addr,
								reg_addr, reg_val, crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x 0x%x 0x%x, i2c crc 0x%x 0x%x\n", bus, i2c_addr,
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
	uint8_t data[8] = {0};

	if(psize * 4 >= CRC_ARRY_LEN)
	{
		vin_err("excced max size of crc array, size 0x%x\n", psize * 4);
		return -1;
	}

	//clear i2c crc
	hb_vin_i2c_lock(bus);
	ret |= hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);

	ret |=  imx728_vin_write_array(bus, i2c_addr, reg_width, psize, pdata);
	if (ret < 0) {
		vin_err("camera write array fail \n");
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, I2C_READ_CRC_RESULT, data, 8);
	if (ret < 0) {
		vin_err("camera write array fail \n");
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);

	crc16 = (((uint16_t)data[5]) << 8 | data[4]);
	crc_array_len = cam_setting_to_crc(psize, pdata, crc_array);
	crc16_cal = i2c_crc_cal(crc_array, crc_array_len);

	if(crc16 != crc16_cal)
	{
		vin_err("i2c 0x%x 0x%x , i2c crc error crc 0x%x != 0x%x\n", bus, i2c_addr, crc16, crc16_cal);
		return -1;
	}
	/*vin_dbg("i2c 0x%x 0x%x, i2c crc 0x%x 0x%x\n", bus, i2c_addr,
	crc16, crc16_cal);*/
	return ret;
}

static int32_t sensor_write_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *buf, uint32_t size)
{
	int32_t ret = RET_OK;

	for(uint32_t i = 0; i < size; i++) {
		ret =  sensor_write(bus, i2c_addr, reg_addr+i, buf[i]);
		if (ret < 0) {
			vin_err("camera write array 0x%2x 0x%xfail \n", reg_addr, buf[i]);
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_read_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *buf, uint32_t size)
{
	int32_t ret = RET_OK, k;

	for(uint32_t i = 0; i < size; i++) {
		ret =  sensor_read(bus, i2c_addr, reg_addr+i);
		if (ret < 0) {
			vin_err("sensor_read_block 0x%2x 0x%xfail \n", reg_addr, buf[i]);
			return ret;
		}
		buf[i] = ret & 0xFF;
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_read(bus, i2c_addr, reg_addr);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera read reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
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
		set_i2c_crc_error(bus, i2c_addr);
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		int32_t k = I2C_RETRY_MAX;
		do {
			ret = sensor_read16(bus, i2c_addr, reg_addr);
			if (ret >= RET_OK) {
				break;
			} else {
				vin_warn("camera write reg 0x%2x ret %d for the %d time\n",
					reg_addr, ret, I2C_RETRY_MAX + 1 - k);
			}
		} while (k--);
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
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
		set_i2c_crc_error(bus, i2c_addr);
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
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
		ret = imx728_vin_write_array(bus, i2c_addr, reg_width, psize, pdata);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_i2c_crc_error(bus, i2c_addr);
	}
	return ret;

}

int32_t bosch_sensor_write_block(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = sensor_write_block(bus, reg_width, i2c_addr, reg_addr, buf, size);
		if (ret < 0) {
			vin_err("sensor_write_block reg 0x%x, ret %d fail \n", reg_addr, ret);
		}
	} else {
		ret = hb_vin_i2c_write_block_reg16(bus, i2c_addr, reg_addr, buf, size);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	if(ret < 0)
	{
		set_i2c_nack_error(bus, i2c_addr);
		set_i2c_crc_error(bus, i2c_addr);
	}
	return ret;
}

int32_t bosch_sensor_read_block(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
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
		if(enable_i2c_crc_sensor_addr[bus][i] == i2c_addr) {
			i2c_crc = 1;
			break;
		}
	}

	if(i2c_crc == 1){
		ret = sensor_read_block(bus, reg_width, i2c_addr, reg_addr, buf, size);
		if (ret < 0) {
			vin_err("serial_read fail \n");
			return ret;
		}
	} else {
		ret = hb_vin_i2c_read_block_reg16(bus, i2c_addr, reg_addr, buf, size);
		if (ret < 0) {
			vin_err("vin_i2c_read_retry fail \n");
			return ret;
		}
	}

	return ret;
}

int32_t sensor_i2c_crc_verify_enable(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t bus = sensor_info->bus_num;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	int32_t setting_size = 0;

	setting_size = sizeof(imx728_i2c_crc_enable) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			REG16_VAL8, setting_size, imx728_i2c_crc_enable);
	if (ret < 0) {
		vin_err("sensor_%d %s write I2C CRC enable setting error\n",
				sensor_info->port, sensor_info->sensor_name);
		return ret;
	}
	//record the sensor addr which enable i2c transaciton
	enable_i2c_crc_sensor_addr[bus][sensor_info->port] = sensor_addr;

	//clear
	get_i2c_crc_error(bus, sensor_addr);
	get_i2c_nack_error(bus, sensor_addr);

	vin_info("sensor %d addr 0x%x enable i2c crc\n", sensor_info->port,
						enable_i2c_crc_sensor_addr[bus][sensor_info->port]);
	return ret;
}

//Get errorinfo from register
static int32_t get_sensor_temperature(sensor_info_t *const sensorInfo, SensorErrorInfo* ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	int32_t temp_i = 0, temp_f = 0;
	int32_t sensor_temp_raw = 0;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CC0);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_f = ret & 0xFF;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CC1);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_i = (ret & 0x0F);
	sensor_temp_raw = (temp_i << 8) | temp_f;

	ErrorInfo->AnalogData.sensor_temperature = ((float)sensor_temp_raw/ 16) - 50u;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CC6);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_f = ret & 0xFF;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CC7);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	temp_i = (ret & 0x0F);
	sensor_temp_raw = (temp_i << 8) | temp_f;

	ErrorInfo->AnalogData.sensor2_temperature = ((float)sensor_temp_raw/ 16) - 50u;

#if 0
	if(ErrorInfo->AnalogData.sensor_temperature > 125 || ErrorInfo->AnalogData.sensor_temperature < -40)
	{
		ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = 1;
	}
#endif
	return HBN_STATUS_SUCESS;
}



int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
								void *const SensErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[6] = {0};
	SensorErrorInfo* ErrorInfo = (SensorErrorInfo *)SensErrorInfo;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CE8);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[0] = (uint8_t)ret;//0x2CE8
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CE9);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[1] = (uint8_t)ret;//0x2CE9
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CEA);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[2] = (uint8_t)ret;//0x2CEA
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CEB);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[3] = (uint8_t)ret;//0x2CEB
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CEC);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[4] = (uint8_t)ret;//0x2CEC
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x2CED);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	fault[5] = (uint8_t)ret;//0x2CED

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	ErrorInfo->SensError[SONY_SENSOR_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CLOCK_MONITOR_ERROR] = ((fault[0] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SEQUENCE_MONITOR_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SYNC_MONITOR_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = ((fault[0] & BIT(4))?1:0) || ((fault[0] & BIT(5))?1:0)
															|| ((fault[1] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SRAM_ECC_ERROR] = ((fault[1] & BIT(2))?1:0) || ((fault[1] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROM_ECC_ERROR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ABIST_ERR] = ((fault[3] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_PATH_TEST_ERROR] = ((fault[3] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_REGISTER_MONITOR_ERROR] = ((fault[3] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DUAL_LOCK_STEP_ERROR] = ((fault[4] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_INTERNAL_BUS_MONITOR_ERROR] = ((fault[3] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROW_COLUM_ID_CHECK_ERROR] = ((fault[3] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_MONITOR_ERROR] = ((fault[3] & BIT(5))?1:0) || ((fault[3] & BIT(6))?1:0)||
														((fault[3] & BIT(7))?1:0) || ((fault[4] & BIT(0))?1:0)||
														((fault[4] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_WATCHDOG_TIMER_ERROR] = ((fault[4] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FLASH_CHECK_ERROR] = ((fault[4] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CTRL_FLOW_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DMAC_MONITOR_ERROR] = ((fault[4] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_SWITCH_MONITOR_ERROR] = ((fault[5] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CCC_PEELING_CHECK_ERROR] = ((fault[5] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_MEMORY_PROTECTION_ERROR] = ((fault[5] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_APPLICATION_LOCK_ERROR] = ((fault[5] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FSYNC_MONITOR_ERROR] = ((fault[5] & BIT(5))?1:0) || ((fault[5] & BIT(6))?1:0);
	get_sensor_i2c_error(sensorInfo, ErrorInfo);
	ret = get_sensor_temperature(sensorInfo, ErrorInfo);
	if (ret < 0) {
		vin_err("%s port [%d] get_sensor_temperature failed\n",
			__func__, sensorInfo->port);
		return ret;
	}

	//Init Phase Errors
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_OTP_CRC_ERR] = ((fault[1] & BIT(4))?1:0) || ((fault[1] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_ROM_ECC_ERR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_LBIST_ERR] = ((fault[2] & BIT(6))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_MBIST_ERR] = ((fault[2] & BIT(7))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_CLOCK_MONITOR_ERROR] = ((fault[0] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SEQUENCE_MONITOR_ERROR] = ((fault[0] & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SYNC_MONITOR_ERROR] = ((fault[0] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_TEMPERATURE_ERROR] = ((fault[0] & BIT(4))?1:0) || ((fault[0] & BIT(5))?1:0)
																	|| ((fault[1] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DUAL_LOCK_STEP_ERROR] = ((fault[4] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_SRAM_ECC_ERROR] = ((fault[1] & BIT(2))?1:0) || ((fault[1] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_REGISTER_MONITOR_ERROR] = ((fault[3] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_INTERNAL_BUS_MONITOR_ERROR] = ((fault[3] & BIT(3))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_POWER_MONITOR_ERROR] = ((fault[3] & BIT(5))?1:0) || ((fault[3] & BIT(6))?1:0)||
														((fault[3] & BIT(7))?1:0) || ((fault[4] & BIT(0))?1:0)||
														((fault[4] & BIT(1))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_WATCHDOG_TIMER_ERROR] = ((fault[4] & BIT(4))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_FLASH_CHECK_ERROR] = ((fault[4] & BIT(6))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_CTRL_FLOW_ERROR] = ((fault[0] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DMAC_MONITOR_ERROR] = ((fault[4] & BIT(7))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_POWER_MONITOR_ERROR] = ((fault[5] & BIT(0))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_MEMORY_PROTECTION_ERROR] = ((fault[5] & BIT(2))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);

	return HBN_STATUS_SUCESS;
}