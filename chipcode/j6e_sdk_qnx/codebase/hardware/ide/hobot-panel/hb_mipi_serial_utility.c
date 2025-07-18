/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include "hb_mipi_serial_utility.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t panel_max9295_A2Z_yuv422_init_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0xF0,
	0x0, 0x15,
	0x04, 0x80, 0x00, 0x02, 0x63,		// Enable pipes Z
	0x04, 0x80, 0x03, 0x30, 0x84,		// CSI enable: PORTA
	0x04, 0x80, 0x03, 0x08, 0x50,		// Pipes Z pull clock from port A
	0x04, 0x80, 0x03, 0x11, 0x06,		// Pipes Z pull data from port A

	0x04, 0x80, 0x03, 0x0B, 0x01,		// Pipe Y pulls VC0
	0x04, 0x80, 0x03, 0x0C, 0x00,
	0x04, 0x80, 0x03, 0x16, 0x6C,		// Pipe Y pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x17, 0x5E,		// Pipe Y pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x03, 0x0D, 0x01,		// Pipe Z pulls VC0
	0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,		// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,		// Pipe Z pulls YUV422(DT 0x1E)
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t panel_max9295_B2Z_yuv422_init_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0xF0,
	0x0, 0x15,
	0x04, 0x80, 0x00, 0x02, 0x63,		// Enable pipes B
	0x04, 0x80, 0x03, 0x30, 0x85,		// CSI enable: PORTB
	0x04, 0x80, 0x03, 0x08, 0x6F,		// Pipes Z pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0x60,		// Pipes Z pull data from port B

	0x04, 0x80, 0x03, 0x0B, 0x01,		// Pipe Y pulls VC0
	0x04, 0x80, 0x03, 0x0C, 0x00,
	0x04, 0x80, 0x03, 0x16, 0x6C,		// Pipe Y pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x17, 0x5E,		// Pipe Y pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x03, 0x0D, 0x01,		// Pipe Z pulls VC0
	0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,		// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,		// Pipe Z pulls YUV422(DT 0x1E)
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t panel_max9295_A2XY_B2ZU_yuv422_init_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0xF0,
	0x0, 0x15,
	0x04, 0x80, 0x00, 0x02, 0x63,		// Enable pipes Y Z
	0x04, 0x80, 0x03, 0x30, 0x86,		// CSI enable: PORTA+PORTB
	0x04, 0x80, 0x03, 0x08, 0x7C,		// Pipes X Y pull clock from port A, Z U pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0xC3,		// Pipes X Y pull data from port A, Z U pull data from port B

	0x04, 0x80, 0x03, 0x0B, 0x01,		// Pipe Y pulls VC0
	0x04, 0x80, 0x03, 0x0C, 0x00,
	0x04, 0x80, 0x03, 0x16, 0x6C,		// Pipe Y pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x17, 0x5E,		// Pipe Y pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x03, 0x0D, 0x01,		// Pipe Z pulls VC0
	0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,		// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,		// Pipe Z pulls YUV422(DT 0x1E)
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t panel_max9295_dual_yuv422_init_setting[] = {
	0x04, 0x80, 0x00, 0x02, 0x63,		// Enable pipes Y Z
	0x04, 0x80, 0x03, 0x30, 0x86,		// CSI enable: PORTA+PORTB
	0x04, 0x80, 0x03, 0x08, 0x7C,		// Pipes X Y pull clock from port A, Z U pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0xC3,		// Pipes X Y pull data from port A, Z U pull data from port B

	0x04, 0x80, 0x03, 0x0B, 0x01,		// Pipe Y pulls VC0
	0x04, 0x80, 0x03, 0x0C, 0x00,
	0x04, 0x80, 0x03, 0x16, 0x6C,		// Pipe Y pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x17, 0x5E,		// Pipe Y pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x03, 0x0D, 0x01,		// Pipe Z pulls VC0
	0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,		// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,		// Pipe Z pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x00, 0x10, 0x15,
	0x00, 0xFF,
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t panel_max9295_stop_setting[] = {
	0x04, 0x80, 0x03, 0x30, 0x00,
};

int32_t board_i2c_open(struct serial_board_adapt *board, uint32_t bus_num, uint32_t serial_addr)
{
	int32_t ret = 0;
	struct i2c_adapter *adap;
	struct i2c_client *client;

	if (board == NULL) {
		return -EINVAL;
	}

	osal_mutex_lock(&board->bus_lock);

	if (board->client != NULL) {
		osal_mutex_unlock(&board->bus_lock);
		return 0;
	}

	adap = i2c_get_adapter((int32_t)bus_num);
	if (adap == NULL) {
		ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto i2c_open_err_unlock;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	board->info.addr = serial_addr;
	strncpy(board->info.type, board->serial_name, sizeof(board->info.type));
	client = i2c_new_client_device(adap, &board->info);
	if (IS_ERR_OR_NULL(client)) {
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto i2c_open_err_put;
	}

	board->client = client;
	i2c_put_adapter(adap);
	osal_mutex_unlock(&board->bus_lock);

	return 0;

i2c_open_err_put:
	i2c_put_adapter(adap);
i2c_open_err_unlock:
	osal_mutex_unlock(&board->bus_lock);

	return ret;
}

int32_t board_i2c_release(struct serial_board_adapt *board)
{
	if (board == NULL) {
		return -EINVAL;
	}

	osal_mutex_lock(&board->bus_lock);
	if (board->client == NULL) {
		osal_mutex_unlock(&board->bus_lock);
		return 0;
	}

	i2c_unregister_device(board->client);
	board->client = NULL;
	osal_mutex_unlock(&board->bus_lock);

	return 0;

}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t board_i2c_read(struct serial_board_adapt *board, uint32_t reg_addr, uint32_t width, char *buf, uint32_t count)
{
	uint32_t bus;
	uint32_t ser_addr;
	uint8_t tmp[4];
	struct i2c_msg msg[2];
	struct i2c_client *client;
	struct i2c_adapter *adap;
	int32_t ret = 0;

	if (board == NULL) {
		return -EINVAL;
	}

	if (board->bus_num == INVALID_BUS_NUM) {
		return 0;
	}

	if (board->serial_addr == INVALID_SERIAL_ADDR) {
		return 0;
	}

	bus = board->bus_num;
	ser_addr = board->serial_addr;

	switch (width) {
		case 8:
			tmp[0] = (uint8_t)(reg_addr & 0xFFu);
			msg[0].len = 1;
			break;
		case 16:
			tmp[0] = (uint8_t)((reg_addr >> 8) & 0xFFu);
			tmp[1] = (uint8_t)(reg_addr & 0xFFu);
			msg[0].len = 2;
			break;
		case 32:
			tmp[0] = (uint8_t)((reg_addr >> 24) & 0xFFu);
			tmp[1] = (uint8_t)((reg_addr >> 16) & 0xFFu);
			tmp[2] = (uint8_t)((reg_addr >> 8) & 0xFFu);
			tmp[3] = (uint8_t)(reg_addr & 0xFFu);
			msg[0].len = 4;
			break;
		default:
			return -EINVAL;
	}

	osal_mutex_lock(&board->bus_lock);

	client = board->client;
	if (client == NULL || client->adapter == NULL) {
		osal_mutex_unlock(&board->bus_lock);
		return -ENODEV;
	}

	adap = client->adapter;

	msg[0].addr = client->addr;
	msg[0].flags = client->flags & (uint16_t)I2C_M_TEN;
	msg[0].buf = tmp;

	msg[1].addr = client->addr;
	msg[1].flags = client->flags & (uint16_t)I2C_M_TEN;
	msg[1].flags |= (uint16_t)I2C_M_RD;
	msg[1].len = (uint16_t)count;
	msg[1].buf = buf;

	ret = i2c_transfer(adap, msg, 2);
	if (ret != 2) {
		pr_err("%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s error %d\n",
			board->serial_name, bus, ser_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (char)0, (count > 2u) ? " ..." : "", ret);
		osal_mutex_unlock(&board->bus_lock);
		return -EIO;
	}
	osal_mutex_unlock(&board->bus_lock);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t board_i2c_write(struct serial_board_adapt *board, uint32_t reg_addr, uint32_t width, char *buf, uint32_t count)
{
	int32_t bus;
	uint32_t ser_addr;
	struct i2c_client *client;
	uint8_t tmp[PANEL_I2C_BYTE_MAX + 4];
	int32_t wcount = 0;
	int32_t ret = 0;

	if (board == NULL) {
		return -EINVAL;
	}

	if (board->bus_num == INVALID_BUS_NUM) {
		return 0;
	}

	if (board->serial_addr == INVALID_SERIAL_ADDR) {
		return 0;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	bus = board->bus_num;
	ser_addr = board->serial_addr;

	switch (width) {
		case 8:
			tmp[0] = (uint8_t)(reg_addr & (uint32_t)0xFF);
			//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
			memcpy(&tmp[1], buf, count);
			wcount = 1 + (int32_t)count;
			break;
		case 16:
			tmp[0] = (uint8_t)((reg_addr >> (uint32_t)8) & (uint32_t)0xFF);
			tmp[1] = (uint8_t)(reg_addr & (uint32_t)0xFF);
			//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
			memcpy(&tmp[2], buf, count);
			wcount = 2 + (int32_t)count;
			break;
		case 32:
			tmp[0] = (uint8_t)((reg_addr >> (uint32_t)24) & (uint32_t)0xFF);
			tmp[1] = (uint8_t)((reg_addr >> (uint32_t)16) & (uint32_t)0xFF);
			tmp[2] = (uint8_t)((reg_addr >> (uint32_t)8) & (uint32_t)0xFF);
			tmp[3] = (uint8_t)(reg_addr & (uint32_t)0xFF);
			//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
			memcpy(&tmp[4], buf, count);
			wcount = 4 + (int32_t)count;
			break;
		default:
			return -EINVAL;
	}

	osal_mutex_lock(&board->bus_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	client = board->client;
	if (client == NULL) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		pr_err("%s i2c%d@0x%02x W 0x%04x[%d]: 0x%02x 0x%02x%s client NULL error\n",
			board->serial_name, bus, ser_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "");
		osal_mutex_unlock(&board->bus_lock);
		return -ENODEV;
	}

	ret = i2c_master_send(client, tmp, wcount);
	if (ret != wcount) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		pr_err("%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s error %d\n",
			board->serial_name, bus, ser_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "", ret);
		osal_mutex_unlock(&board->bus_lock);
		return -EIO;
	}
	osal_mutex_unlock(&board->bus_lock);

	return 0;
}

static int32_t board_write(struct serial_board_adapt *board, uint32_t reg, uint32_t val)
{
	char buf[1];
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	buf[0] = val & 0xffU;
	ret = board_i2c_write(board, reg, 16, buf, 1);

	return ret;
}

static int32_t board_read(struct serial_board_adapt *board, uint32_t reg)
{
	char buf[1] = {0};
	int32_t ret = 0;

	board_i2c_read(board, reg, 16, buf, 1);
	ret = (int32_t)buf[0];

	return ret;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hb_serial_i2c_write_register_table(struct serial_board_adapt *board, uint32_t *pdata, int setting_size)
{
	int32_t		ret = 0;
	uint16_t	reg_addr, value;
	int32_t		i, len, delay;

	for (i = 0; i < setting_size;) {
		len = (int32_t)pdata[i];
		if (len == 4) {
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)pdata[i + 4];
			ret = board_write(board, reg_addr, (uint8_t)value);
			if (ret < 0) {
				pr_err("write max9295_init_setting error\n");
				return ret;
			}
			i = i + len + 1;
		} else if (len == 5) {
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)board_read(board, reg_addr);
			value |= (uint16_t)pdata[i + 4];

			ret = board_write(board, reg_addr, (uint8_t)value);
			if (ret < 0) {
				pr_err("write max9295_init_setting error\n");
				return ret;
			}
			i = i + len + 1;
		} else if (len == 0) {
			delay = (int32_t)pdata[i + 1] * 1000;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			osal_usleep(delay);
			i = i + 2;
		} else {
			pr_err("error len:%d\n", len);
		}
	}

	return ret;
}

int32_t hb_mipi_serial_config(struct serial_board_adapt *board)
{
        uint32_t setting_size = 0;
	uint32_t *setting_table = NULL;

        if (board == NULL) {
		return -EINVAL;
	}

        switch (board->serial_mode) {
		case 0:
			setting_table = panel_max9295_A2Z_yuv422_init_setting;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			setting_size = ARRAY_SIZE(panel_max9295_A2Z_yuv422_init_setting);
			break;
		case 1:
			setting_table = panel_max9295_B2Z_yuv422_init_setting;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			setting_size = ARRAY_SIZE(panel_max9295_B2Z_yuv422_init_setting);
			break;
		case 2:
			setting_table = panel_max9295_A2XY_B2ZU_yuv422_init_setting;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			setting_size = ARRAY_SIZE(panel_max9295_A2XY_B2ZU_yuv422_init_setting);
			break;
		case 3:
			setting_table = panel_max9295_dual_yuv422_init_setting;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			setting_size = ARRAY_SIZE(panel_max9295_dual_yuv422_init_setting);
			break;
		default:
			/* nothing to do */
			;
			break;
	}

	if (setting_size != 0U) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		hb_serial_i2c_write_register_table(board, setting_table, setting_size);
	}

        return 0;
}