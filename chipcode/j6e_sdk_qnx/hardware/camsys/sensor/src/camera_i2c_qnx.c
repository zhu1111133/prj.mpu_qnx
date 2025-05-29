/*   Copyright (C) 2018 Horizon Inc.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/**
 * @file camera_i2c.c
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#include "hobot_sensor_ops.h"
#include "camera_i2c.h"

/* #include "inc/camera_dev.h" */
/* #include "inc/camera_subdev.h" */
/* #include "inc/camera_i2c.h" */

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera driver i2c open: new i2c client
 *
 * @param[in] sen: the sensor driver struct
 * @param[in] bus_num: the i2c bus number
 * @param[in] sensor_name: the sensor name string
 * @param[in] sensor_addr: the sensor addr
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t camera_i2c_open(struct sensor_device_s *sen, uint32_t bus_num, char *sensor_name, uint32_t sensor_addr)
{
	int32_t ret = 0;
	struct sensor_miscdev_s *mdev;
	struct os_dev* dev;
	struct i2c_client *client;
	int32_t bus = (int32_t)bus_num;
	char str[10] = {0};

	if (sen == NULL)
		return -ENODEV;
	if (sensor_name == NULL)
		return -EINVAL;
	mdev = &sen->mdev;
	dev = &sen->osdev;

	if (sensor_addr == SENSOR_ADDR_IGNORE) {
		sen_info(dev, "%s open i2c%d@0x%02x ignore\n",
			sensor_name, bus, sensor_addr);
		mdev->dummy_sensor = 1;
		return 0;
	}

	osal_mutex_lock(&mdev->bus_mutex);
	if (dev->client != NULL) {
		if ((mdev->bus_num == (int32_t)bus_num) && (mdev->addr == (int32_t)sensor_addr)) {
			sen_debug(dev, "%s client has ready\n",
				sensor_name);
			osal_mutex_unlock(&mdev->bus_mutex);
			return 0;
		}
		close(dev->client->adapter);
		osal_free(dev->client);
		sen_info(dev, "%s release last client\n",
			sensor_name);
		dev->client= NULL;
		mdev->client = NULL;
		mdev->client_name = NULL;
	}

	mdev->dummy_sensor = 0;
	mdev->bus_num = (int32_t)bus_num;
	mdev->addr = (int32_t)sensor_addr;
	strncpy(dev->board_info.type, sensor_name, sizeof(dev->board_info.type) - 1UL);
	dev->board_info.type[sizeof(dev->board_info.type) - 1UL] = '\0';
	dev->board_info.addr = (uint16_t)sensor_addr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	client = (struct i2c_client *)osal_calloc(1, sizeof(struct i2c_client));
	if (client == NULL) {
		sen_err(dev, "i2c client malloc fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto i2c_open_err_unlock;
	}

	(void)snprintf(str, sizeof(str), "/dev/i2c%d", bus);

	client->adapter = open(str, O_RDWR);
	if (client->adapter < 0) {
		sen_err(dev, "open %s failed %d\n", str, client->adapter);
		ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto i2c_open_err_unlock;
	}
	dev->client = client;
	mdev->client = client;
	mdev->client_name = dev->board_info.type;
	osal_mutex_unlock(&mdev->bus_mutex);
	return ret;

i2c_open_err_unlock:
	if (client != NULL) {
		osal_free(client);
	}
	osal_mutex_unlock(&mdev->bus_mutex);

	return ret;
}


/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera driver i2c release: free i2c client
 *
 * @param[in] sen: the sensor driver struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_i2c_release(struct sensor_device_s *sen)
{

	struct sensor_miscdev_s *mdev;
	struct os_dev* dev;
	int32_t bus;
	uint32_t sensor_addr;
	char *sensor_name;

	if (sen == NULL)
		return -ENODEV;
	mdev = &sen->mdev;
	dev = &sen->osdev;
	bus = mdev->bus_num;
	sensor_addr = dev->board_info.addr;
	sensor_name = dev->board_info.type;

	osal_mutex_lock(&mdev->bus_mutex);
	if (dev->client == NULL) {
		sen_info(dev, "%s release client NULL\n",
			sensor_name);
		osal_mutex_unlock(&mdev->bus_mutex);
		return 0;
	}

	close(dev->client->adapter);
	osal_free(dev->client);
	sen_info(dev, "%s release i2c%d@0x%02x\n",
		sensor_name, bus, sensor_addr);
	dev->client = NULL;
	mdev->client = NULL;
	mdev->client_name = NULL;
	osal_mutex_unlock(&mdev->bus_mutex);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief get the camera sensor is dummy?
 *
 * @param[in] sen: the sensor driver struct
 *
 * @return 0:No, 1:Yes
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_i2c_isdummy(struct sensor_device_s *sen)
{
	return ((sen != NULL) ? (sen->mdev.dummy_sensor) : 1);
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief get the camera sensor is debug on?
 *
 * @param[in] sen: the sensor driver struct
 *
 * @return 0:No, 1:Yes
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_i2c_is_debug(struct sensor_device_s *sen, uint32_t addr)
{
	struct sensor_param_s *pa = &sen->param;

	if (pa->i2c_debug <= 1)
		return pa->i2c_debug;
	return (pa->i2c_debug == (int32_t)addr) ? 1 : 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor i2c read: from sensor hw
 *
 * @param[in] sen: the sensor driver struct
 * @param[in] reg_addr: the i2c reg addr
 * @param[in] bit_width: the bit width of addr
 * @param[out] buf: the data buffer to read store
 * @param[in] count: the data byte count to read
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t camera_i2c_read(struct sensor_device_s *sen, uint32_t reg_addr,
		uint32_t bit_width, char *buf, uint32_t count)
{
	struct sensor_miscdev_s *mdev;
	struct os_dev* dev;
	int32_t bus,fd;
	uint32_t sensor_addr;
	char *sensor_name;
	uint8_t send_addr[4];
	i2c_sendrecv_t  hdr;
	iov_t	siov[2], riov[2];
	int32_t ret = 0;

	if (count == 0u)
		return 0;
	if (sen == NULL)
		return -ENODEV;
	if (buf == NULL)
		return -EINVAL;

	mdev = &sen->mdev;
	dev = &sen->osdev;
	bus = mdev->bus_num;
	fd = dev->client->adapter;
	sensor_addr = dev->board_info.addr;
	sensor_name = dev->board_info.type;

	if (camera_i2c_isdummy(sen)) {
		if (camera_i2c_is_debug(sen, reg_addr))
			sen_info(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: ignore\n",
				sensor_name, bus, sensor_addr, reg_addr, count);
		return 0;
	}

	if (count > CAMERA_I2C_BYTE_MAX)
		count = CAMERA_I2C_BYTE_MAX;

	if (bit_width != 8U && bit_width != 16U && bit_width != 32U) {
		sen_err(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: bit_width %d error\n",
			sensor_name, bus, sensor_addr, reg_addr, count, bit_width);
		return -EINVAL;
	}
	switch (bit_width) {
	case 8:
		send_addr[0] = (uint8_t)reg_addr;
	break;
	case 16:
		send_addr[0] = (uint8_t)((reg_addr >> 8) & 0xffu);
		send_addr[1] = (uint8_t)(reg_addr & 0xffu);
	break;
	case 32:
		send_addr[0] = (uint8_t)((reg_addr >> 24) & 0xffu);
		send_addr[1] = (uint8_t)((reg_addr >> 16) & 0xffu);
		send_addr[2] = (uint8_t)((reg_addr >> 8) & 0xffu);
		send_addr[3] = (uint8_t)(reg_addr & 0xffu);
	break;
	default:
		// do nothing
	}

	osal_mutex_lock(&mdev->bus_mutex);
	hdr.slave.addr  = sensor_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = bit_width/8U;
	hdr.recv_len    = count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, (uint64_t)hdr.send_len);
	
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, count);

	if (camera_i2c_is_debug(sen, reg_addr))
		sen_info(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s\n",
			sensor_name, bus, sensor_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (char)0, (count > 2u) ? " ..." : "");

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = devctlv(fd, DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL); 
	if (ret != 0) {
		sen_err(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s error %d\n",
			sensor_name, bus, sensor_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (char)0, (count > 2u) ? " ..." : "", ret);
	}
	osal_mutex_unlock(&mdev->bus_mutex);
	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor i2c write: to sensor hw
 *
 * @param[in] sen: the sensor driver struct
 * @param[in] reg_addr: the i2c reg addr
 * @param[in] bit_width: the bit width of addr
 * @param[in] buf: the data buffer to write
 * @param[in] count: the data byte count to write

 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t camera_i2c_write(struct sensor_device_s *sen, uint32_t reg_addr, uint32_t bit_width,
		uint8_t *buf, uint32_t count)
{

	struct sensor_miscdev_s *mdev;
	struct os_dev* dev;
	int32_t bus,fd;
	uint32_t sensor_addr;
	uint8_t send_addr[4];
	char *sensor_name;
	i2c_send_t  hdr;
	iov_t   siov[3];
	int32_t ret = 0;

	if (sen == NULL)
		return -ENODEV;

	mdev = &sen->mdev;
	dev = &sen->osdev;
	bus = mdev->bus_num;
	fd = dev->client->adapter;
	sensor_addr = dev->board_info.addr;
	sensor_name = dev->board_info.type;

	if (camera_i2c_isdummy(sen)) {
		if (camera_i2c_is_debug(sen, reg_addr))
			sen_info(dev, "%s i2c%d@0x%02x W 0x%04x[%d]: 0x%02x 0x%02x%s ignore\n",
				sensor_name, bus, sensor_addr, reg_addr, count,
				buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "");
		return 0;
	}

	if (count > CAMERA_I2C_BYTE_MAX)
		count = CAMERA_I2C_BYTE_MAX;

	if (bit_width != 8U && bit_width != 16U && bit_width != 32U) {
		sen_err(dev, "%s i2c%d@0x%02x W 0x%04x[%d]: 0x%02x 0x%02x%s bit_width %d error\n",
			sensor_name, bus, sensor_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "", bit_width);
		return -EINVAL;
	}
	switch (bit_width) {
	case 8:
		send_addr[0] = (uint8_t)reg_addr;
	break;
	case 16:
		send_addr[0] = (uint8_t)((reg_addr >> 8) & 0xffu);
		send_addr[1] = (uint8_t)(reg_addr & 0xffu);
	break;
	case 32:
		send_addr[0] = (uint8_t)((reg_addr >> 24) & 0xffu);
		send_addr[1] = (uint8_t)((reg_addr >> 16) & 0xffu);
		send_addr[2] = (uint8_t)((reg_addr >> 8) & 0xffu);
		send_addr[3] = (uint8_t)(reg_addr & 0xffu);
	break;
	default:
		// do nothing
	}
	osal_mutex_lock(&mdev->bus_mutex);
	hdr.slave.addr  = sensor_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len         = bit_width/8U + count;
	hdr.stop        = 1;

	uint32_t hdr_len = bit_width / 8U;
	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, (uint64_t)hdr_len);
	SETIOV(&siov[2], buf, count);

	if (camera_i2c_is_debug(sen, reg_addr))
		sen_info(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s\n",
			sensor_name, bus, sensor_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "");

	ret = devctlv(fd, DCMD_I2C_SEND, 3, 0, siov, NULL, NULL);
	if (ret != 0) {
		sen_err(dev, "%s i2c%d@0x%02x R 0x%04x[%d]: 0x%02x 0x%02x%s error %d\n",
			sensor_name, bus, sensor_addr, reg_addr, count,
			buf[0], (count > 1u) ? buf[1] : (uint8_t)0, (count > 2u) ? " ..." : "", ret);
	}
	osal_mutex_unlock(&mdev->bus_mutex);
	return ret;
}
