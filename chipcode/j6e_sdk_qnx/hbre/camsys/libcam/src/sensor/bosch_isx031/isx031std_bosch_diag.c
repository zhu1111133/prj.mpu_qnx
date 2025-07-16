/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[isx031std_bosch_diag]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./isx031std_bosch_diag.h"
#include "./serial/max_serial.h"

SensorInitPhaseErrInfo InitPhaseErrInfo[SONY_SENSOR_MAX_INIT_FAILURE_TYPES] = {0};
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
static int32_t get_sensor_i2c_error(sensor_info_t *const sensorInfo, SensorErrorInfo *const ErrorInfo);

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
	uint8_t fault[EID_MAX] = {0};

	fault[E61] = raw_data[60];
	fault[E62] = raw_data[61];
	fault[E63] = raw_data[62];
	fault[E64] = raw_data[63];
	fault[E65] = raw_data[64];
	fault[E66] = raw_data[65];

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	// ErrorInfo->SensError[SONY_SENSOR_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CLOCK_MONITOR_ERROR] = ((fault[E61] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SEQUENCE_MONITOR_ERROR] = ((fault[E61] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SYNC_MONITOR_ERROR] = ((fault[E61] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = ((fault[E61] & BIT(4))?1:0) ||
															((fault[E61] & BIT(5))?1:0) ||
															((fault[E61] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SRAM_ECC_ERROR] = ((fault[E61] & BIT(7))?1:0) ||
														((fault[E62] & BIT(0))?1:0) ||
														((fault[E62] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROM_ECC_ERROR] = ((fault[E63] & BIT(1))?1:0) ||
														((fault[E63] & BIT(2))?1:0) ||
														((fault[E63] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ABIST_ERR] = ((fault[E63] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_PATH_TEST_ERROR] = ((fault[E63] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_REGISTER_MONITOR_ERROR] = ((fault[E64] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DUAL_LOCK_STEP_ERROR] = ((fault[E64] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_INTERNAL_BUS_MONITOR_ERROR] = ((fault[E64] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROW_COLUM_ID_CHECK_ERROR] = ((fault[E64] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_MONITOR_ERROR] = ((fault[E64] & BIT(3))?1:0) ||
															((fault[E64] & BIT(4))?1:0) ||
															((fault[E64] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_WATCHDOG_TIMER_ERROR] = ((fault[E65] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FLASH_CHECK_ERROR] = ((fault[E65] & BIT(1))?1:0) ||
															((fault[E65] & BIT(2))?1:0) ||
															((fault[E65] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CTRL_FLOW_ERROR] = ((fault[E61] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DMAC_MONITOR_ERROR] = ((fault[E65] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_SWITCH_MONITOR_ERROR] = ((fault[E65] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CCC_PEELING_CHECK_ERROR] = ((fault[E65] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_MEMORY_PROTECTION_ERROR] = ((fault[E66] & BIT(0))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_APPLICATION_LOCK_ERROR] = ((fault[5] & BIT(3))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_FSYNC_MONITOR_ERROR] = ((fault[5] & BIT(5))?1:0) || ((fault[5] & BIT(6))?1:0);

	//Init error
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_OTP_CRC_ERR] = ((fault[E62] & BIT(2))?1:0) ||
												((fault[E62] & BIT(3))?1:0) ||
												((fault[E62] & BIT(4))?1:0) ||
												((fault[E62] & BIT(5))?1:0) ||
												((fault[E62] & BIT(6))?1:0) ||
												((fault[E62] & BIT(7))?1:0);
	InitPhaseErrInfo[SONY_SENSOR_INIT_ROM_ECC_ERR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_LBIST_ERR] = ((fault[E63] & BIT(4))?1:0);
	ErrorInfo->InitPhaseErrInfo[SONY_SENSOR_INIT_MBIST_ERR] = ((fault[E63] & BIT(5))?1:0);

	ErrorInfo->SensError[SONY_SENSOR_I2C_CRC_ERROR] = ((fault[E64] & BIT(6))?1:0);

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_temperature_from_emb(char* raw_data, SensorErrorInfo *const ErrorInfo)
{
	uint8_t temperature[EID_MAX] = {0};
	int16_t temp_hi = 0, temp_lo = 0;
	int16_t temp_sensor1 = 0, temp_sensor2 = 0;

	temperature[E53] = raw_data[52];
	temperature[E54] = raw_data[53];
	temperature[E55] = raw_data[54];
	temperature[E56] = raw_data[55];

	temp_hi = temperature[E54];
	temp_lo = temperature[E53];
	temp_sensor1 = ((temp_hi << 8) + temp_lo) & 0xFFF;

	temp_hi = temperature[E56];
	temp_lo = temperature[E55];
	temp_sensor2 = ((temp_hi << 8) + temp_lo) & 0xFFF;

	ErrorInfo->AnalogData.sensor_temperature = temp_sensor1/16 - 50;
	ErrorInfo->AnalogData.sensor2_temperature = temp_sensor2/16 - 50;

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage_from_emb(char* raw_data, SensorErrorInfo *const ErrorInfo)
{
	uint8_t voltage[EID_MAX] = {0};
	int16_t vol_hi = 0, vol_lo = 0;

	voltage[E89] = raw_data[88];
	voltage[E90] = raw_data[89];
	voltage[E91] = raw_data[90];
	voltage[E92] = raw_data[91];
	voltage[E93] = raw_data[92];
	voltage[E94] = raw_data[93];

	//vddh
	vol_hi = voltage[E90];
	vol_lo = voltage[E89];
	ErrorInfo->AnalogData.voltage[0] = (float)((vol_hi << 8) + vol_lo);

	//vddm
	vol_hi = voltage[E92];
	vol_lo = voltage[E91];
	ErrorInfo->AnalogData.voltage[1]  = (float)((vol_hi << 8) + vol_lo);

	//vddl
	vol_hi = voltage[E94];
	vol_lo = voltage[E93];
	ErrorInfo->AnalogData.voltage[2]  = (float)((vol_hi << 8) + vol_lo);

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_i2c_error(sensor_info_t *const sensorInfo,
								SensorErrorInfo *const ErrorInfo)
{
	uint32_t bus = sensorInfo->bus_num;
	uint32_t sensor_addr = sensorInfo->sensor_addr;

	ErrorInfo->SensError[SONY_SENSOR_I2C_CRC_ERROR] = get_sccb_crc_error(bus, sensor_addr);
	// ErrorInfo->SensError[SONY_SENSOR_I2C_NACK_ERROR] = get_i2c_nack_error(bus, sensor_addr);

	return HBN_STATUS_SUCESS;
}

static void dump_error_info(sensor_info_t *const info, SensorErrorInfo *const ErrorInfo)
{
	for(uint32_t i = 0; i < SONY_SENSOR_LIST_MAX_NUM; i++)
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

	uint8_t buf_for_crc[1024] = {0};

	for(uint32_t i = 8, j = 0; i < 596; i++, j++)
	{
		buf_for_crc[j] = raw_data[i];
	}

	emb_crc_real = raw_data[596] | (raw_data[597] << 8u)
	| (raw_data[598] << 16u) | (raw_data[599] << 24u);

	emb_crc_cal = cal_emb_crc(buf_for_crc, 596 - 8);

	if(emb_crc_real != emb_crc_cal)
	{
		//embed_data->SensErrorInfo.SensError[SONY_SENSOR_EMB_CRC_ERROR] = 1;
		vin_err("Emb CRC ERROR, 0x%x != 0x%x\n", emb_crc_real, emb_crc_cal);
		return -1;
	}

	ret |= sensor_get_error_info_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_voltage_from_emb(raw_data, &embed_data->SensErrorInfo);
	ret |= get_sensor_temperature_from_emb(raw_data, &embed_data->SensErrorInfo);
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
	int16_t temp_hi = 0, temp_lo = 0;
	int16_t temp_sensor1 = 0, temp_sensor2 = 0;

	temp_hi = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1F40);
	temp_lo = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1F41);
	if ((temp_hi < 0) || (temp_lo < 0)) {
		vin_err("%s port [%d] read temperature1 reg fail\n",
			__func__, sensorInfo->port);
		return -1;
	}
	temp_sensor1 = ((temp_hi << 8) + temp_lo) & 0xFFF;

	temp_hi = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1F42);
	temp_lo = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1F43);
	if ((temp_hi < 0) || (temp_lo < 0)) {
		vin_err("%s port [%d] read temperature2 reg fail\n",
			__func__, sensorInfo->port);
		return -1;
	}
	temp_sensor2 = ((temp_hi << 8) + temp_lo) & 0xFFF;

	ErrorInfo->AnalogData.sensor_temperature = temp_sensor1/16 - 50;
	ErrorInfo->AnalogData.sensor2_temperature = temp_sensor2/16 - 50;

	// if(ErrorInfo->AnalogData.sensor_temperature > 125 || ErrorInfo->AnalogData.sensor_temperature < -45)
	// {
	// 	//ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_OVER_ERROR] = 1;
	// }

	return HBN_STATUS_SUCESS;
}

static int32_t get_sensor_voltage(sensor_info_t *const sensorInfo, SensorErrorInfo* ErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	int16_t vol_hi = 0, vol_lo = 0;
	//vddh
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E40);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E40);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E41);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E41);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[0] = (float)((vol_hi << 8) + vol_lo);

	//vddm
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E42);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E42);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E43);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E43);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[1] = (float)((vol_hi << 8) + vol_lo);

	//vddl
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E44);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E44);
		return ret;
	}
	vol_hi = (ret & 0x0F);
	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E45);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E45);
		return ret;
	}
	vol_lo = (ret & 0xFF);

	ErrorInfo->AnalogData.voltage[2] = (float)((vol_hi << 8) + vol_lo);
	return HBN_STATUS_SUCESS;
}


static int sensor_InitPhase_error_detect(sensor_info_t *const sensorInfo,
									SensorInitPhaseErrInfo *InitPhaseErrInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[SM_STATE_MAX] = {0};

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4D);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4D);
		return ret;
	}
	fault[SM_STATE_1E4D] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4E);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4E);
		return ret;
	}
	fault[SM_STATE_1E4E] = (uint8_t)ret;

	InitPhaseErrInfo[SONY_SENSOR_INIT_OTP_CRC_ERR] = ((fault[SM_STATE_1E4D] & BIT(2))?1:0) ||
												((fault[SM_STATE_1E4D] & BIT(3))?1:0) ||
												((fault[SM_STATE_1E4D] & BIT(4))?1:0) ||
												((fault[SM_STATE_1E4D] & BIT(5))?1:0) ||
												((fault[SM_STATE_1E4D] & BIT(6))?1:0) ||
												((fault[SM_STATE_1E4D] & BIT(7))?1:0);
	InitPhaseErrInfo[SONY_SENSOR_INIT_ROM_ECC_ERR] = ((fault[2] & BIT(4))?1:0) || ((fault[2] & BIT(5))?1:0);
	InitPhaseErrInfo[SONY_SENSOR_INIT_LBIST_ERR] = ((fault[SM_STATE_1E4E] & BIT(4))?1:0);
	InitPhaseErrInfo[SONY_SENSOR_INIT_MBIST_ERR] = ((fault[SM_STATE_1E4E] & BIT(5))?1:0);

	return HBN_STATUS_SUCESS;
}

int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
								void *const SensErrorInfo)
{
	int32_t ret = HBN_STATUS_SUCESS;
	uint8_t fault[SM_STATE_MAX] = {0};
	SensorErrorInfo* ErrorInfo = (SensorErrorInfo *)ErrorInfo;

	//refresh_sensor_fault_reg(sensorInfo);

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4C);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4C);
		return ret;
	}
	fault[SM_STATE_1E4C] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4D);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4D);
		return ret;
	}
	fault[SM_STATE_1E4D] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4E);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4E);
		return ret;
	}
	fault[SM_STATE_1E4E] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E4F);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E4F);
		return ret;
	}
	fault[SM_STATE_1E4F] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E50);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E50);
		return ret;
	}
	fault[SM_STATE_1E50] = (uint8_t)ret;

	ret = bosch_sensor_read(sensorInfo->bus_num, sensorInfo->sensor_addr, 0x1E51);
	if (ret < 0) {
		vin_err("%s port [%d] read reg 0x%x failed\n",
			__func__, sensorInfo->port, 0x1E51);
		return ret;
	}
	fault[SM_STATE_1E51] = (uint8_t)ret;

	memset(ErrorInfo, 0, sizeof(SensorErrorInfo));
	// ErrorInfo->SensError[SONY_SENSOR_ERROR] = ((fault[5] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CLOCK_MONITOR_ERROR] = ((fault[SM_STATE_1E4C] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SEQUENCE_MONITOR_ERROR] = ((fault[SM_STATE_1E4C] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SYNC_MONITOR_ERROR] = ((fault[SM_STATE_1E4C] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_TEMPERATURE_ERROR] = ((fault[SM_STATE_1E4C] & BIT(4))?1:0) ||
															((fault[SM_STATE_1E4C] & BIT(5))?1:0) ||
															((fault[SM_STATE_1E4C] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_SRAM_ECC_ERROR] = ((fault[SM_STATE_1E4C] & BIT(7))?1:0) || 
														((fault[SM_STATE_1E4D] & BIT(0))?1:0) ||
														((fault[SM_STATE_1E4D] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROM_ECC_ERROR] = ((fault[SM_STATE_1E4E] & BIT(1))?1:0) ||
														((fault[SM_STATE_1E4E] & BIT(2))?1:0) ||
														((fault[SM_STATE_1E4E] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ABIST_ERR] = ((fault[SM_STATE_1E4E] & BIT(6))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DATA_PATH_TEST_ERROR] = ((fault[SM_STATE_1E4E] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_REGISTER_MONITOR_ERROR] = ((fault[SM_STATE_1E4F] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DUAL_LOCK_STEP_ERROR] = ((fault[SM_STATE_1E4F] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_INTERNAL_BUS_MONITOR_ERROR] = ((fault[SM_STATE_1E4F] & BIT(1))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_ROW_COLUM_ID_CHECK_ERROR] = ((fault[SM_STATE_1E4F] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_MONITOR_ERROR] = ((fault[SM_STATE_1E4F] & BIT(3))?1:0) ||
															((fault[SM_STATE_1E4F] & BIT(4))?1:0) ||
															((fault[SM_STATE_1E4F] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_WATCHDOG_TIMER_ERROR] = ((fault[SM_STATE_1E50] & BIT(0))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_FLASH_CHECK_ERROR] = ((fault[SM_STATE_1E50] & BIT(1))?1:0) ||
															((fault[SM_STATE_1E50] & BIT(2))?1:0) ||
															((fault[SM_STATE_1E50] & BIT(3))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CTRL_FLOW_ERROR] = ((fault[SM_STATE_1E4C] & BIT(2))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_DMAC_MONITOR_ERROR] = ((fault[SM_STATE_1E50] & BIT(4))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_POWER_SWITCH_MONITOR_ERROR] = ((fault[SM_STATE_1E50] & BIT(5))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_CCC_PEELING_CHECK_ERROR] = ((fault[SM_STATE_1E50] & BIT(7))?1:0);
	ErrorInfo->SensError[SONY_SENSOR_MEMORY_PROTECTION_ERROR] = ((fault[SM_STATE_1E51] & BIT(0))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_APPLICATION_LOCK_ERROR] = ((fault[5] & BIT(3))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_DATA_RANGE_ERROR] = ((fault[5] & BIT(4))?1:0);
	// ErrorInfo->SensError[SONY_SENSOR_FSYNC_MONITOR_ERROR] = ((fault[5] & BIT(5))?1:0) || ((fault[5] & BIT(6))?1:0);
	get_sensor_temperature(sensorInfo, ErrorInfo);
	get_sensor_voltage(sensorInfo, ErrorInfo);
	get_sensor_i2c_error(sensorInfo, ErrorInfo);

	ret = sensor_InitPhase_error_detect(sensorInfo, ErrorInfo->InitPhaseErrInfo);
	if (ret < 0) {
		vin_err("%s port [%d] sensor_InitPhase_error_detect failed\n",
			__func__, sensorInfo->port);
		return ret;
	}
	return HBN_STATUS_SUCESS;
}