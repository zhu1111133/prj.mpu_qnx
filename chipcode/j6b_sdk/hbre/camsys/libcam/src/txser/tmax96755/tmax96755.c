//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2025 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file tmax96755.c
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[tmax96755]:" fmt

#include "hb_camera_error.h"
#include "hb_cam_utility.h"
#include "camera_log.h"
#include "camera_reg.h"
#include "camera_i2c.h"
#include "camera_mod_txser.h"

#include "tmax96755.h"

/**
 * @var emode_data
 * txser extra mode struct
 */
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	EMDATA_ADD("NOP", max96755_NOP_init_setting),
	EMDATA_ADD("NOBURST", max96755_NOBURST_init_setting),
};

/**
 * @var txser_emode
 * txser extra mode struct
 */
static const txser_emode_type_t txser_emode[MODE_TYPE_NUM] = {
	TXSER_EMADD(MAX96755_NOP, "0.0.1", &emode_data[MAX96755_NOP]),
	TXSER_EMADD(MAX96755_NOBURST, "0.0.1", &emode_data[MAX96755_NOBURST]),
	TXSER_EMEND(),
};
/**
 * @var txser_dump_regs
 * txser dump registers for debug
 */
static const int32_t txser_dump_regs[] = {0x0};

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to write
 *
 * @param[in] bus: txser i2c bus number
 * @param[in] txser_addr: txser i2c addr
 * @param[in] modify: need to modify?
 * @param[in] pdata: setting array
 * @param[in] setting_size: setting array size
 *
 * @return 0:Success, <0:Failure
 */
static int32_t write_register(uint32_t bus, uint32_t txser_addr, uint8_t *pdata, uint32_t setting_size)
{
	int32_t ret = RET_OK;
	uint8_t i2c_slave;
	uint16_t reg_addr, value, delay;
	int32_t i, len;

	for (i = 0; i < setting_size;) {
		len = pdata[i];
		if (len == 4) {
			i2c_slave = pdata[i + 1] >> 1;
			reg_addr = (pdata[i + 2] << 8) | pdata[i + 3];
			value = pdata[i + 4];
			if (txser_addr != 0 && (i2c_slave == MAX96755_DEFAULT_ADDR))
				i2c_slave = txser_addr;
			cam_dbg("write max ser %d@0x%02x: 0x%04x=0x%02x\n",
				bus, i2c_slave, reg_addr, value);
			ret = camera_reg_i2c_write_retry(bus, i2c_slave, REG16_VAL8, reg_addr, value);
			if (ret < 0) {
				cam_err("write max ser %d@0x%02x: 0x%04x=0x%02x error %d\n",
					bus, i2c_slave, reg_addr, value, ret);
				return ret;
			}
			i = i + len + 1;
		} else if (len == 3) {
			i2c_slave = pdata[i + 1] >> 1;
			reg_addr = pdata[i + 2];
			value = pdata[i + 3];
			if ((txser_addr != 0) && (i2c_slave == MAX96755_DEFAULT_ADDR))
				i2c_slave = txser_addr;
			cam_dbg("write max ser %d@0x%02x: 0x%02x=0x%02x\n",
				bus, i2c_slave, reg_addr, value);
			ret = camera_reg_i2c_write_retry(bus, i2c_slave, REG8_VAL8, reg_addr, value);
			if (ret < 0) {
				cam_err("write max ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
					bus, i2c_slave, reg_addr, value, ret);
				return ret;
			}
			i = i + len + 1;
		} else if (len == 0) {
			delay = pdata[i + 1];
			usleep(delay * 1000);
			i = i + 2;
		}
	}
	return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to modify
 *
 * @param[in] pdata: the setting regs data
 * @param[in] size: the setting regs size
 * @param[in] addr: reg addr to modify?
 * @param[in] v: reg value to set
 * @param[in] mask: reg value mask to set
 *
 * @return 0:Success, <0:Failure
 */
static void max_setting_modify(uint8_t *pdata, uint32_t size, uint8_t addr, uint16_t reg, uint16_t v, uint16_t mask)
{
	int32_t i, len;
	uint16_t r;

	mask = (mask) ? (mask) : 0xffff;
	v &= mask;
	for (i = 0; i < size;) {
		len = pdata[i];
		if (len == 0) {
			i += 2;
			continue;
		}
		if (pdata[i + 1] == (addr << 1)) {
			switch (len) {
			case 4:
			case 5:
				r = (pdata[i + 2] << 8) | (pdata[i + 3]);
				break;
			case 3:
				r = pdata[i + 2];
				break;
			default:
				r = 0xffff;
				break;
			}
			if (r == reg) {
				switch (len) {
				case 5:
					pdata[i + 4] &= ~(mask >> 8);
					pdata[i + 4] |= v >> 8;
					pdata[i + 5] &= ~(mask & 0xff);
					pdata[i + 5] |= v & 0xff;
					v = (pdata[i + 4] << 8) | pdata[i + 5];
					break;
				case 4:
					pdata[i + 4] &= ~(mask & 0xff);
					pdata[i + 4] |= v & 0xff;
					v = pdata[i + 4];
					break;
				case 3:
					pdata[i + 3] &= ~(mask & 0xff);
					pdata[i + 3] |= v & 0xff;
					v = pdata[i + 3];
					break;
				default:
					break;
				}
				cam_dbg("modify max ser(0x%02x) 0x%04x=0x%02x\n", addr, r, v);
				break;
			}
		}
		i += (len + 1);
	}
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser setting regs to modify and write
 *
 * @param[in] bus: txser i2c bus number
 * @param[in] txser_addr: txser i2c addr
 * @param[in] modify: need to modify?
 * @param[in] pdata: setting array
 * @param[in] setting_size: setting array size
 *
 * @return 0:Success, <0:Failure
 */
static int32_t max_setting_write_regs(txser_info_t *txser_info, int32_t modify, uint8_t *pdata, uint32_t setting_size)
{
	int32_t ret;
	uint32_t index = txser_info->index;
	uint32_t bus = txser_info->bus_num;
	uint32_t txser_addr = txser_info->txser_addr;
	uint16_t numa, numb;

	ret = write_register(bus, txser_addr, pdata, setting_size);

	return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief max serdes reg read and check
 *
 * @param[in] bus: i2c bus number
 * @param[in] addr: i2c dev addr
 * @param[in] reg: i2c reg addr to check
 * @param[in] check_mask: reg value mask to check
 * @param[in] check_val: reg value to check
 * @param[in] err_print: 0-no print, 1-print warn, 2-print err
 *
 * @return 0:Success, <0:Failure
 */
static int32_t max_read_reg_check(uint32_t bus, uint32_t addr, int32_t reg, int32_t check_mask, int32_t check_val, int32_t err_print)
{
	int32_t ret = RET_OK, get;

	get = camera_i2c_read_reg16_data8(bus, addr, reg);
	if (get >= 0) {
		if ((get & check_mask) != check_val)
			ret = -RET_ERROR;
	} else {
		ret = get;
	}
	if (ret < 0) {
		if (err_print > 1)
			cam_err("max reg %d@0x%02x 0x%04x=0x%02x & 0x%02x != 0x%02x ret %d\n",
				bus, addr, reg, get, check_mask, check_val, ret);
		else if (err_print > 0)
			cam_warn("max reg %d@0x%02x 0x%04x=0x%02x & 0x%02x != 0x%02x ret %d\n",
				bus, addr, reg, get, check_mask, check_val, ret);
	}

	return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser init operation: keep stream off after done
 *
 * @param[in] txser_info: txser module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t txser_init(txser_info_t *txser_info)
{
	int32_t ret = RET_OK;
	uint32_t index = txser_info->index;
	uint32_t bus_num = txser_info->bus_num;
	uint32_t txser_addr = txser_info->txser_addr;
	emode_data_t *emdata;
	uint8_t *pdata;
	int32_t setting_size;


	if (txser_addr == INVALID_DEV_ADDR) {
		cam_dbg("txser%d init ignore\n", txser_info->index);
		return ret;
	}

	emdata = (emode_data_t *)TXSER_EMODE_DATA(txser_info);
	if (emdata == NULL) {
		cam_err("txser%d i2c%d@0x%02x emdata NULL error\n",
			index, bus_num, txser_addr);
		return -RET_ERROR;
	}

	/* init setting */
	ret = max_setting_write_regs(txser_info, 0,
		emdata->setting_regs, emdata->setting_size);
	if (ret < 0) {
		cam_err("txser%d i2c%d@0x%02x init failed\n",
			index, bus_num, txser_addr);
		return ret;
	}

	cam_info("txser%d i2c%d@0x%02x init\n", txser_info->index,
		txser_info->bus_num, txser_info->txser_addr);
	return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief txser deinit operation: restore the status befor init
 *
 * @param[in] txser_info: txser module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t txser_deinit(txser_info_t *txser_info)
{
	int32_t ret = RET_OK;

	cam_info("txser%d deinit\n", txser_info->index);

	return ret;
}

TXSER_MODULE_EDF(tmax96755, txser_emode, txser_dump_regs, CAM_MODULE_FLAG_A16D8);
txser_module_t tmax96755 = {
	.module = TXSER_MNAME(tmax96755),
	.init = txser_init,
	.deinit = txser_deinit,
};
