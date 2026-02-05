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

#include <string.h>
#include "hb_camera_error.h"
#include "hb_cam_utility.h"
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
	EMDATA_ADD("TUNNEL B2X", max96717_TUNNEL_B2X_init_setting),
	EMDATA_ADD("TUNNEL B2Y", max96717_TUNNEL_B2Y_init_setting),
	EMDATA_ADD("TUNNEL B2U", max96717_TUNNEL_B2U_init_setting),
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
	TXSER_EMADD(MAX96717_TUNNEL_B2X, "0.0.1", &emode_data[MAX96717_TUNNEL_B2X]),
	TXSER_EMADD(MAX96717_TUNNEL_B2Y, "0.0.1", &emode_data[MAX96717_TUNNEL_B2Y]),
	TXSER_EMADD(MAX96717_TUNNEL_B2U, "0.0.1", &emode_data[MAX96717_TUNNEL_B2U]),
	TXSER_EMEND(),
};

/**
 * @var txser_dump_regs
 * txser dump registers for debug
 */
static const int32_t txser_dump_regs[] = MAX96717_DUMP_REGS;

#ifdef	CAM_DIAG
static void sub_node_init(txser_info_t *max96717_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = max96717_info->index;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			link = (sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_TXS_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL_FLAG : BIT(link-1);
			m_port_mask = 0x0F;
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96717_info->index, max96717_info->txser_name,
					sub_node.reg_addr, i);
				continue;
			}
			(void)memset((void *)sub_reg_node, 0, sizeof(diag_node_info_t));
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = max96717_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = max96717_info->txser_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			sub_reg_node->fault_clear = sub_node.fault_clear;
			sub_reg_node->cb_data = sub_node.cb_data;
			sub_reg_node->test_fault_inject = sub_node.test_fault_inject;
			if (sub_node.subtype == TXS_UNLOCK) {
				sub_reg_node->diag_info.t.reg.reg_active = 0;
				sub_reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
			} else if (sub_node.subtype == TXS_POST_ERR_FLAG) {
				sub_reg_node->diag_info.t.reg.reg_active = 0;
				sub_reg_node->diag_flag = DIAG_MON_DELAY | DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				sub_reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				sub_reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}
			cam_diag_add_subnode(parent_node, sub_reg_node);
			bit_field++;
		}
	}
}

static void node_init(txser_info_t *max96717_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node = NULL;
	entry_num = max96717_info->index;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			link = (node.subevent_id) ? (node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_TXS_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL_FLAG : BIT(link-1);
			m_port_mask = 0x0F;
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96717_info->index, max96717_info->txser_name,
					node.reg_addr, i);
				continue;
			}
			(void)memset((void *)reg_node, 0, sizeof(diag_node_info_t));
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = max96717_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = max96717_info->txser_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == TXS_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
			} else if ((node.subtype == TXS_VID_LOCK) || (node.subtype == TXS_POST_ERR_FLAG)) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_MON_DELAY | DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}
			cam_diag_node_register(reg_node);
			bit_field++;
		}
	}
}

#endif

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

#ifdef	CAM_DIAG

static void inject_pf(struct diag_node_info_s * node, int32_t inject)
{
	vin_info("diag_id 0x%x, %s\n", node->diag_id, inject ? "inject":"disable");
}

int32_t test_video_lock_inject(struct diag_node_info_s * node, int32_t inject)
{
	txser_info_t *max96717_info = (txser_info_t*)node->cb_data;
	uint16_t value, event_id, index, enable_pipe;

	event_id = DIAG_DEVINDEX(node->diag_id);
	index = event_id & 0x0fu;

	enable_pipe = (0x10u << (index - 1u)) | 0x3u;  // pipe enable
	inject_pf(node, inject);
	value = inject ? 0x03u : enable_pipe;
	vin_i2c_write_retry(max96717_info->bus_num,
			max96717_info->txser_addr,
			REG16_VAL8,
			0x02u,
			value);
	return 0;
}

static void video_lock_diag_init(txser_info_t *max96717_info)
{
	node_info_t node_info;
	uint32_t pipe_config_index = 0x4;
	uint32_t vid_lock_regs[4] = {0x102, 0x10a, 0x112, 0x11a};
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));

	for (uint32_t i = 0; i < PIPE_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			node_info.mask = 0x80;  // bit7, vid_lock
			node_info.reg_addr = vid_lock_regs[i];
			node_info.subid = MAX96717_VID_LOCK;
			node_info.subtype = TXS_VID_LOCK;
			node_info.subevent_id = i + 1;
			node_info.cb_data = (void*)max96717_info;
			node_info.test_fault_inject = test_video_lock_inject;
			node_init(max96717_info, node_info);
		}
	}
}

static int32_t mipi_err_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	unsigned char val[PHY_LP_ERR_MAX96717REG_N];
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	reg = PHY_LP_ERR_MAX96717REG;

	vin_i2c_read_block_retry(bus, dev, REG16_VAL8, reg, val, PHY_LP_ERR_MAX96717REG_N);
	return 0;
}

int32_t test_mipi_err_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	// TODO: mipi err inject?
	inject_pf(node, inject);
	return 0;
}

static void mipi_err_diag_init(txser_info_t *max96717_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x1;  // bit0, mipi_err
	sub_node_info.reg_addr = 0x1f;  // mipi_err
	sub_node_info.subid = MAX96717_MIPI_ERR;
	sub_node_info.subtype = TXS_MIPI_ERR_FLAG;
	sub_node_info.fault_clear = mipi_err_fault_clear;
	sub_node_info.cb_data = (void*)max96717_info;
	sub_node_info.test_fault_inject = test_mipi_err_fault_inject;
	if (parent_node == NULL) {
		node_init(max96717_info, sub_node_info);
	} else {
		sub_node_init(max96717_info, parent_node, sub_node_info);
	}
}

static int32_t post_err_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	reg = POST_MLBIST_MAX96717REG;

	// TODO: post err clear?
	vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
	return 0;
}

int32_t test_post_err_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	// TODO: post err inject?
	inject_pf(node, inject);
	return 0;
}

static void post_err_diag_init(txser_info_t *max96717_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0xe0;  // bit7~5, post done
	sub_node_info.reg_addr = 0x1d20;  // post done
	sub_node_info.subid = MAX96717_POST_ERR;
	sub_node_info.subtype = TXS_POST_ERR_FLAG;
	sub_node_info.fault_clear = post_err_fault_clear;
	sub_node_info.cb_data = (void*)max96717_info;
	sub_node_info.test_fault_inject = test_post_err_fault_inject;
	if (parent_node == NULL) {
		node_init(max96717_info, sub_node_info);
	} else {
		sub_node_init(max96717_info, parent_node, sub_node_info);
	}
}

static void link_lock_diag_init(txser_info_t *max96717_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linka
	sub_node_info.reg_addr = 0x13;  // link lock
	sub_node_info.subid = MAX96717_LOCK;
	sub_node_info.subtype = TXS_UNLOCK;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	if (parent_node != NULL) {
		sub_node_init(max96717_info, parent_node, sub_node_info);
	}
}

static void errb_diag_init(txser_info_t *max96717_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 4;  // bit3, linka
	sub_node_info.reg_addr = 0x13;  // link lock
	sub_node_info.subid = MAX96717_ERRB;
	sub_node_info.subtype = TXS_ERRB;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	if (parent_node != NULL) {
		sub_node_init(max96717_info, parent_node, sub_node_info);
	}
}

static int32_t serial_diag_nodes_init(txser_info_t *max96717_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t gpio_index = -1;
	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("txser%d %s diag init\n",
		max96717_info->index, max96717_info->txser_name);

	// ret = max96712_diag_enable(max96712_info);
	// if(ret < 0) {
	// 	vin_err("deserial%d %s diag init fail\n",
	// 		max96712_info->index, max96712_info->deserial_name);
	// 	return ret;
	// }
	// /****************************errb*************************/
	// gpio_index = ERRB_PIN(max96712_info);
	// entry_num = get_enrty_num_of_sen(max96712_info);
	// entry_num = (entry_num < 0) ? 0xf : entry_num;
	entry_num = max96717_info->index;

	ret = camera_reg_i2c_write_retry(max96717_info->bus_num, max96717_info->txser_addr,
					 REG16_VAL8, MAXIM_DIAG_EN_ADDR, MAXIM_DIAG_EN_VAL);
	if (ret < 0) {
		cam_err("write max ser %d@0x%02x: 0x%04x=0x%02x error %d\n",
			max96717_info->bus_num, max96717_info->txser_addr, MAXIM_DIAG_EN_ADDR, MAXIM_DIAG_EN_VAL, ret);
		return ret;
	}

	gpio_index = TXS_ERRB_PIN(max96717_info);
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_TXS_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, TXS_ERRB, MAX96717_ERRB);
			// parent_node1->port_mask = vin_port_mask_of_des(max96712_info, LINK_MASK_ALL);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("txser%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				max96717_info->index, max96717_info->txser_name,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}
	mipi_err_diag_init(max96717_info, parent_node);
	post_err_diag_init(max96717_info, parent_node);

	gpio_index = TXS_LOCK_PIN(max96717_info);
	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			parent_node1->diag_id = \
			CAM_TXS_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, TXS_UNLOCK, MAX96717_LOCK);
			// parent_node1->port_mask = vin_port_mask_of_des(max96712_info, LINK_MASK_ALL);
			parent_node1->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node1);
			vin_dbg("txser%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				max96717_info->index, max96717_info->txser_name,
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	link_lock_diag_init(max96717_info, parent_node1);

	video_lock_diag_init(max96717_info);

	vin_info("txser%d %s diad init end\n",
		max96717_info->index, max96717_info->txser_name);
	return ret;
}
#endif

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
	int32_t valget;
	uint32_t index = txser_info->index;
	uint32_t bus_num = txser_info->bus_num;
	uint32_t txser_addr = txser_info->txser_addr;
	uint32_t default_txser_addr = 0, new_txser_addr = 0;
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

	default_txser_addr = MAX96717_ATTR_INIT_ADDR(txser_info);
	if (default_txser_addr != 0 && default_txser_addr != txser_addr) {
		new_txser_addr = txser_info->txser_addr;
		txser_info->txser_addr = default_txser_addr;
		txser_addr = default_txser_addr;
	}

	/* quick init? */
	if (MAX96717_ATTR_QUICK_INIT_ENABLE(txser_info)) {
		ret = max_read_reg_check(bus_num, txser_addr, MAX96717_VIDEO_TX2, MAXIM_VIDEO_TX2_PCLKDET, MAXIM_VIDEO_TX2_PCLKDET, 0);
		if (ret < 0) {
			cam_info("txser%d i2c%d@0x%02x pclkdet not detected to init\n",
				index, bus_num, txser_addr);
		} else {
			cam_info("txser%d i2c%d@0x%02x pclkdet detected to ignore\n",
				index, bus_num, txser_addr);
			return ret;
		}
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

	if (default_txser_addr != 0 && default_txser_addr != new_txser_addr) {
		ret = camera_reg_i2c_write_retry(bus_num, default_txser_addr, REG16_VAL8, 0x00u, (uint8_t)(new_txser_addr << 1u));
		if (ret < 0) {
			cam_err("Change ser addr %d@0x%02x: 0x%04x=0x%02x error %d\n",
				bus_num, default_txser_addr, 0x00u, new_txser_addr << 1u, ret);
			return ret;
		}
		cam_info("Change txser addr 0x%02x => 0x%02x\n", default_txser_addr, new_txser_addr);
		txser_info->txser_addr = new_txser_addr;
		txser_addr = new_txser_addr;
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

	/* spread spectrum setting */
	valget = camera_i2c_read_reg16_data8(bus_num, txser_addr, MAX96717_SSC_ENREG);
	ret = camera_i2c_write_reg16_data8(bus_num, txser_addr, MAX96717_SSC_ENREG, (uint8_t)(valget | 0x01));
	if (ret < 0) {
			cam_err("write max ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
					bus_num, txser_addr, MAX96717_SSC_ENREG, valget, ret);
	}

	valget = camera_i2c_read_reg16_data8(bus_num, txser_addr, MAX96717_SSC_MODE);
	ret = camera_i2c_write_reg16_data8(bus_num, txser_addr, MAX96717_SSC_MODE, (uint8_t)(valget | 0x03));
	if (ret < 0) {
			cam_err("write max ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
					bus_num, txser_addr, MAX96717_SSC_MODE, valget, ret);
	}

	ret = max_setting_write_regs(txser_info, 1, max96717_spread_spectrum_setting, sizeof(max96717_spread_spectrum_setting));
	if (ret < 0) {
		cam_err("txser%d i2c%d@0x%02x spec perf failed\n",
			index, bus_num, txser_addr);
		return ret;
	}

	valget = camera_i2c_read_reg16_data8(bus_num, txser_addr, MAX96717_SSC_ENREG);
	ret = camera_i2c_write_reg16_data8(bus_num, txser_addr, MAX96717_SSC_ENREG, (uint8_t)(valget | 0x01));
	if (ret < 0) {
			cam_err("write max ser %d@0x%02x: 0x%02x=0x%02x error %d\n",
					bus_num, txser_addr, MAX96717_SSC_ENREG, valget, ret);
	}
	

	if (MAX96717_ATTR_LANE_SWAP_ENABLE(txser_info)) {
		/* mipi lane swap setting */
		ret = max_setting_write_regs(txser_info, 1,
			max96717_LANE_SWAP_init_setting, sizeof(max96717_LANE_SWAP_init_setting));
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x lane swap failed\n",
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

	/* mipi reset at last */
	if (!MAX96717_ATTR_MIPI_RESET_DISABLE(txser_info)) {
		pdata = max96717_mipi_reset_setting;
		setting_size = sizeof(max96717_mipi_reset_setting);
		ret = max_setting_write_regs(txser_info, 0, pdata, setting_size);
		if (ret < 0) {
			cam_err("txser%d i2c%d@0x%02x mipi reset failed\n",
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
#ifdef	CAM_DIAG
	.diag_nodes_init = serial_diag_nodes_init,
#endif
};
