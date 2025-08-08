/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file tmax96717.c
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[tmax96717]:" fmt

#include "hb_camera_error.h"
#include "camera_log.h"
#include "camera_reg.h"
#include "camera_i2c.h"
#include "camera_mod_txser.h"

#include "tmax96717.h"

/**
 * @var emode_data
 * txser extra mode struct
 */
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	EMDATA_ADD("NOP", max96717_NOP_init_setting),
	EMDATA_ADD("TUNNEL", max96717_TUNNEL_init_setting),
	EMDATA_ADD("B2X", max96717_B2X_init_setting),
	EMDATA_ADD("B2Y", max96717_B2Y_init_setting),
	EMDATA_ADD("B2Z", max96717_B2Z_init_setting),
	EMDATA_ADD("B2U", max96717_B2U_init_setting),
};

/**
 * @var txser_emode
 * txser extra mode struct
 */
static const txser_emode_type_t txser_emode[MODE_TYPE_NUM] = {
	TXSER_EMADD(MAX96717_NOP, "0.0.1", &emode_data[MAX96717_NOP]),
	TXSER_EMADD(MAX96717_TUNNEL, "0.0.1", &emode_data[MAX96717_TUNNEL]),
	TXSER_EMADD(MAX96717_B2X, "0.0.1", &emode_data[MAX96717_B2X]),
	TXSER_EMADD(MAX96717_B2Y, "0.0.1", &emode_data[MAX96717_B2Y]),
	TXSER_EMADD(MAX96717_B2Z, "0.0.1", &emode_data[MAX96717_B2Z]),
	TXSER_EMADD(MAX96717_B2U, "0.0.1", &emode_data[MAX96717_B2U]),
	TXSER_EMEND(),
};

/**
 * @var txser_dump_regs
 * txser dump registers for debug
 */
static const int32_t txser_dump_regs[] = MAX96717_DUMP_REGS;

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
			if (txser_addr != 0 && (i2c_slave == MAX96717_DEFAULT_ADDR))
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
			if ((txser_addr != 0) && (i2c_slave == MAX96717_DEFAULT_ADDR))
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
			case 0:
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
				case 0:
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

	if (modify) {
		if (txser_info->lane_mode) {
			max_setting_modify(pdata, setting_size, MAX96717_DEFAULT_ADDR, 0x383U, TXS_LANE_MODE_CPHY(txser_info->lane_mode) ? 0xFF : 0x00, 0x40U);
			max_setting_modify(pdata, setting_size, MAX96717_DEFAULT_ADDR, 0x331U, (TXS_LANE_MODE_LANE_NUMA(txser_info->lane_mode) - 1U) << 4, 0x30U);
			max_setting_modify(pdata, setting_size, MAX96717_DEFAULT_ADDR, 0x331U, TXS_LANE_MODE_DESKEW(txser_info->lane_mode) ? 0xFF : 0x00, 0x40U);
		}
	}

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
	uint8_t *pdata;
	int32_t setting_size;
	emode_data_t *emdata;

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

	cam_info("txser%d i2c%d@0x%02x init %d: %s\n",
		index, bus_num, txser_addr,
		txser_info->extra_mode, emdata->setting_name);

	if (!MAX96717_ATTR_RESET_DISABLE(txser_info)) {
		/* reset */
		ret = max_setting_write_regs(txser_info, 0,
			max96717_reset_setting, sizeof(max96717_reset_setting));
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x reset failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	if (!MAX96717_ATTR_CHECKID_ENABLE(txser_info)) {
		ret = max_read_reg_check(bus_num, txser_addr, MAXIM_DEV_ID_REG_ADDR, 0xFF, MAX96717_DEV_ID, 2);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x check id failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	} else {
		(void)max_read_reg_check(bus_num, txser_addr, MAXIM_DEV_ID_REG_ADDR, 0xFF, MAX96717_DEV_ID, 1);
	}

	/* speed setting */
	if (MAX96717_ATTR_REM_CC_DISABLE(txser_info) || MAX96717_ATTR_GMSL_CHANGE(txser_info)) {
		pdata = max96717_cc_link_speed_setting;
		setting_size = sizeof(max96717_cc_link_speed_setting);
		if (MAX96717_ATTR_REM_CC_DISABLE(txser_info)) {
			max_setting_modify(pdata, setting_size, MAX96717_DEFAULT_ADDR, 0x001U, 0x10, 0x10U);
		}
		if (MAX96717_ATTR_GMSL_CHANGE(txser_info)) {
			max_setting_modify(pdata, setting_size, MAX96717_DEFAULT_ADDR, 0x001U, 0x04, 0x0CU);
		}
		ret = max_setting_write_regs(txser_info, 0, pdata, setting_size);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x cc link failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	/* specified performance setting */
	if (MAX96717_ATTR_PERF_ENABLE(txser_info)) {
		pdata = max96717_enable_spec_perf_setting;
		setting_size = sizeof(max96717_enable_spec_perf_setting);
		ret = max_setting_write_regs(txser_info, 0, pdata, setting_size);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x spec perf failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	if (txser_info->lane_mode) {
		/* mipi lane mode */
		ret = max_setting_write_regs(txser_info, 1,
			max96717_mipi_lane_mode_setting, sizeof(max96717_mipi_lane_mode_setting));
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x lane mode failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	/* init setting */
	ret = max_setting_write_regs(txser_info, 1,
		emdata->setting_regs, emdata->setting_size);
	if (ret < 0) {
		cam_err("txser%d i2c%d@0x%02x init failed\n",
			index, bus_num, txser_addr);
		return ret;
	}

	if (MAX96717_ATTR_INDEPENT_VS(txser_info)) {
		/* indepent vs enable */
		ret = max_setting_write_regs(txser_info, 0,
			max96717_indepent_vs_setting, sizeof(max96717_indepent_vs_setting));
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x indepent vs failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	if (MAX96717_ATTR_HEARTBEAT_DISABLE(txser_info)) {
		/* heartbeat disable */
		ret = max_setting_write_regs(txser_info, 0,
			max96717_disable_heartbeat_setting, sizeof(max96717_disable_heartbeat_setting));
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x disable heartbeat failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	/* force csi setting */
	if (MAX96717_ATTR_FORCE_CSI_ENABLE(txser_info)) {
		pdata = max96717_enable_force_csi_setting;
		setting_size = sizeof(max96717_enable_force_csi_setting);
		ret = max_setting_write_regs(txser_info, 0, pdata, setting_size);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x force csi failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

	/* oneshot reset if need */
	if (!MAX96717_ATTR_RESET_DISABLE(txser_info) || MAX96717_ATTR_GMSL_CHANGE(txser_info)) {
		pdata = max96717_oneshot_reset_setting;
		setting_size = sizeof(max96717_oneshot_reset_setting);
		ret = max_setting_write_regs(txser_info, 0, pdata, setting_size);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x oneshot reset failed\n",
				index, bus_num, txser_addr);
			return ret;
		}
	}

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

	if (txser_info->txser_addr == INVALID_DEV_ADDR) {
		cam_dbg("txser%d deinit ignore\n", txser_info->index);
		return ret;
	}

	cam_info("txser%d deinit\n", txser_info->index);

	return ret;
}

TXSER_MODULE_EDF(tmax96717, txser_emode, txser_dump_regs, CAM_MODULE_FLAG_A16D8);
txser_module_t tmax96717 = {
	.module = TXSER_MNAME(tmax96717),
	.init = txser_init,
	.deinit = txser_deinit,
};
