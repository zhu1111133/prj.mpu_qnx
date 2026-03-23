//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#ifdef __QNX__
#include <hw/i2c.h>
#else
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#endif
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#include <hbn_idu_vnode.h>
#include "vpf_log.h"
#include "ide_i2c.h"

#define I2C_MSG_BUF_LEN 12
#ifdef __QNX__
#define I2C_SMBUS_BLOCK_MAX	32
#endif
static int32_t ide_fd[IDE_FD_NUMBER] = IDE_FD_INIT_VAL;
static pthread_mutex_t mutex[IDE_FD_NUMBER];

int32_t ide_i2c_init(int32_t bus)
{
	int32_t ret = HB_DISP_SUCCESS;
	char str[12] = {0};

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("init i2c%d\n", bus);
	return HB_DISP_SUCCESS;
#endif
	if(ide_fd[bus] <= 0) {
#ifdef __QNX__
		(void)snprintf(str, sizeof(str), "/dev/i2c%d", bus);
#else
		(void)snprintf(str, sizeof(str), "/dev/i2c-%d", bus);
#endif
		ide_fd[bus]= open(str, O_RDWR);
		if(ide_fd[bus] < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("open i2c-%d fail\n", bus);
			return -HB_DISP_FAILED;
		}
		if (pthread_mutex_init(&mutex[bus],  NULL) != 0 ) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Init metux error.");
			return -HB_DISP_FAILED;
		}
	}

	return ret;
}

int32_t ide_i2c_deinit(int32_t bus)
{
	int32_t ret = HB_DISP_SUCCESS;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("deinit i2c%d\n", bus);
	return HB_DISP_SUCCESS;
#endif
	if(ide_fd[bus] > 0) {
		close(ide_fd[bus]);
		ide_fd[bus] = -1;
		pthread_mutex_destroy(&mutex[bus]);
	}

	return ret;
}

#ifdef __linux__
int32_t ide_i2c_read_reg16_data16(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = HB_DISP_SUCCESS, value = 0;
	unsigned char wr_data[2];
	unsigned char rdata[2] = {0};
	int32_t val = 0;
	uint16_t value_u16;

	wr_data[0] = (unsigned char)((reg_addr >> 8U) & 0x00ffU);
	wr_data[1] = (unsigned char)(reg_addr & 0x00ffU);

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read16 i2c%d 0x%02x 0x%04x\n", bus, i2c_addr, reg_addr);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if (val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)write(ide_fd[bus], wr_data, (size_t)sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 2 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write reg16_data16 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)read(ide_fd[bus], &rdata, (size_t)sizeof(rdata));
	if(ret != (int32_t)sizeof(rdata)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("read reg16_data16 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	value_u16 = ((uint16_t)rdata[0] << 8U) + (uint16_t)rdata[1];
	value = (int32_t)value_u16;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("success with value 0x%04x \n", value);
	pthread_mutex_unlock(&mutex[bus]);

	return value;
}

int32_t ide_i2c_read_reg16_data8(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = HB_DISP_SUCCESS, value = 0;
	unsigned char wr_data[2];
	unsigned char rdata = 0;
	int32_t val = 0;

	wr_data[0] = (unsigned char)((reg_addr >> 8U) & 0x00ffU);
	wr_data[1] = (unsigned char)(reg_addr & 0x00ffU);

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read8 i2c%d 0x%02x 0x%04x", bus, i2c_addr, reg_addr);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)write(ide_fd[bus], wr_data, sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 2 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write reg16_data8 bus%d addr %x reg %x unsuccessful\n", bus, i2c_addr, reg_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)read(ide_fd[bus], &rdata, sizeof(rdata));
	if(ret != (int32_t)sizeof(rdata)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("read reg16_data8 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	value = (int32_t)rdata;
	pthread_mutex_unlock(&mutex[bus]);

	return value;
}

int32_t ide_i2c_read_reg8_data8(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = HB_DISP_SUCCESS, value = 0;
	unsigned char wr_data;
	unsigned char rdata = 0;
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read8 i2c%d 0x%02x 0x%02x\n", bus, i2c_addr, reg_addr);
	return 0;
#endif
	wr_data = (unsigned char)reg_addr;
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)write(ide_fd[bus], &wr_data, sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 1 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write reg8_data8 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)read(ide_fd[bus], &rdata, sizeof(rdata));
	if(ret != (int32_t)sizeof(rdata)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("read reg8_data8 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	value = (int32_t)rdata;
	pthread_mutex_unlock(&mutex[bus]);

	return value;
}

int32_t ide_i2c_read_reg8_data16(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = HB_DISP_SUCCESS, value = 0;
	unsigned char wr_data;
	unsigned char rdata[2] = {0};
	int32_t val = 0;
	uint16_t value_u16;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read16 i2c%d 0x%02x 0x%02x\n", bus, i2c_addr, reg_addr);
	return 0;
#endif
	wr_data = (unsigned char)reg_addr;
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)write(ide_fd[bus], &wr_data, sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 1 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write reg8_data16 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	ret = (int32_t)read(ide_fd[bus], &rdata, sizeof(rdata));
	if(ret != (int32_t)sizeof(rdata)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("read reg8_data16 unsuccessful\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	value_u16 = ((uint16_t)rdata[0] << 8U) + (uint16_t)rdata[1];
	value = (int32_t)value_u16;
	pthread_mutex_unlock(&mutex[bus]);

	return value;
}

int32_t ide_i2c_write_reg16_data16(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret = HB_DISP_SUCCESS;
	unsigned char wr_data[4];
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write i2c%d 0x%02x 0x%04x:0x%04x\n", bus, i2c_addr, reg_addr, value);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	wr_data[0] = (unsigned char)((reg_addr >> 8U) & 0x00ffU);
	wr_data[1] = (unsigned char)(reg_addr & 0x00ffU);
	wr_data[2]= (unsigned char)((value >> 8U) & 0x00ffU);
	wr_data[3]= (unsigned char)((value) & 0x00ffU);

	// log_dbg(BRD, "0x%x ide reg(0x%04x) with value 0x%02x\n", i2c_addr , reg_addr, wr_data[2]);
	ret = (int32_t)write(ide_fd[bus], wr_data, sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 4 byte success
		 //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		 vpf_warn("write_reg16_data16 slave %x addr %x reg %x:%x unsuccessful\n", bus, i2c_addr, reg_addr, value);
		 pthread_mutex_unlock(&mutex[bus]);
		 return -HB_DISP_FAILED;
	}
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_write_reg16_data8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret = HB_DISP_SUCCESS;
	unsigned char wr_data[3];
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write i2c%d 0x%02x 0x%04x:0x%02x\n", bus, i2c_addr, reg_addr, value);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		printf("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	wr_data[0] = (unsigned char)((reg_addr >> 8U) & 0x00ffU);
	wr_data[1] = (unsigned char)(reg_addr & 0x00ffU);
	wr_data[2] = (unsigned char)(value);

	// log_dbg(BRD, "ide reg(0x%04x) with value 0x%02x ", reg_addr, wr_data[2]);
	ret = (int32_t)write(ide_fd[bus], wr_data, sizeof(wr_data));
	if(ret != 3) {	//check write 3 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write_reg16_data8 slave %x addr %x %x:%x unsuccessful\n", bus, i2c_addr, reg_addr, value);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_write_reg8_data16(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret = HB_DISP_SUCCESS;
	unsigned char wr_data[3];
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write i2c%d 0x%02x 0x%02x:0x%04x\n", bus, i2c_addr, reg_addr, value);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	wr_data[0] = (unsigned char)reg_addr;
	wr_data[1]= (unsigned char)((value >> 8U) & 0x00ffU);
	wr_data[2]= (unsigned char)((value) & 0x00ffU);

	ret = (int32_t)write(ide_fd[bus], wr_data, sizeof(wr_data));
	if(ret != 3) {	//check write 3 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write_reg8_data16 slave %x addr %x reg %x:%x unsuccessful\n", bus, i2c_addr, reg_addr, value);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_write_reg8_data8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret = HB_DISP_SUCCESS;
	unsigned char wr_data[2];
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write i2c%d 0x%02x 0x%02x:0x%02x\n", bus, i2c_addr, reg_addr, value);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}

	ret = ioctl(ide_fd[bus], I2C_SLAVE_FORCE, i2c_addr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unable open ide with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	wr_data[0] = (unsigned char)reg_addr;
	wr_data[1] = (unsigned char)value;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_dbg("bus %d i2c_addr 0x%x reg_addr 0x%x value 0x%x\n", bus, i2c_addr, reg_addr, value);
	ret = (int32_t)write(ide_fd[bus], wr_data, sizeof(wr_data));
	if(ret != (int32_t)sizeof(wr_data)) {	//check write 2 byte success
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_warn("write_reg8_data8 slave %x addr %x %x:%x unsuccessful\n", bus, i2c_addr, reg_addr, value);
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_read_block_reg16(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int32_t ret = HB_DISP_SUCCESS;
	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[I2C_MSG_BUF_LEN] = {0};
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read%d i2c%d 0x%02x 0x%04x\n", count, bus, i2c_addr, reg_addr);
	return 0;
#endif
	// //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	// //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	// vpf_log("read_block_reg16 reg_addr 0x%x	count %d\n", reg_addr, count);
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)((reg_addr >> 8U) & 0xffU);
	data.msgs[0].buf[1] = (uint8_t)(reg_addr & 0xffU);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = (uint16_t)i2c_addr;
	data.msgs[1].flags = 1U;
	data.msgs[1].buf = (unsigned char *)buf;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = ioctl(ide_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s failed\n", __func__);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_read_block_reg8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int32_t ret = HB_DISP_SUCCESS;
	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[I2C_MSG_BUF_LEN] = {0};
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("read%d i2c%d 0x%02x 0x%02x\n", count, bus, i2c_addr, reg_addr);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2;

	data.msgs[0].len = 2U;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0U;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)(reg_addr & 0xffU);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = (uint16_t)i2c_addr;
	data.msgs[1].flags = 1U;
	data.msgs[1].buf = (unsigned char *)buf;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = ioctl(ide_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_err("%s failed\n", __func__);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}
int32_t ide_i2c_write_block_reg16(int32_t bus, uint8_t i2c_addr,
	uint16_t reg_addr, char *buf, uint32_t count)
{
	int32_t ret = HB_DISP_SUCCESS;
	struct i2c_rdwr_ioctl_data data;
	uint8_t *sendbuf = NULL;
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write%d i2c%d 0x%02x 0x%04x\n", count, bus, i2c_addr, reg_addr);
	return 0;
#endif
	// //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	// //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	// vpf_log("write_block_reg16 reg_addr 0x%x  count %d\n", reg_addr, count);
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	sendbuf = malloc((size_t)count + 2U);
	if(sendbuf == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("malloc error\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	data.msgs = (struct i2c_msg *)calloc(1, sizeof(struct i2c_msg));
	data.nmsgs = 1;

	data.msgs[0].len = (uint16_t)(2U + count);
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0U;
	data.msgs[0].buf = sendbuf;
	sendbuf[0] = (uint8_t)(reg_addr >> 8) & 0xffU;
	sendbuf[1] = (uint8_t)reg_addr & 0xffU;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy(sendbuf+2, (uint8_t*)buf, count);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = ioctl(ide_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s failed\n", __func__);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(data.msgs);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(sendbuf);
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}

int32_t ide_i2c_write_block_reg8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int32_t ret = HB_DISP_SUCCESS;
	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[I2C_MSG_BUF_LEN] = {0};
	int32_t val = 0;

	if (bus < 0 || bus >= IDE_FD_NUMBER) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Invalid bus number%d\n", bus);
		return -HB_DISP_FAILED;
	}

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log("write%d i2c%d 0x%02x 0x%02x\n", count, bus, i2c_addr, reg_addr);
	return 0;
#endif
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("mutex lock error val %d \n", val);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2U;

	data.msgs[0].len = 2U;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0U;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)(reg_addr & 0xffU);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = (uint16_t)i2c_addr;
	data.msgs[1].flags = 0U;
	data.msgs[1].buf = (unsigned char *)buf;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = ioctl(ide_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s failed\n", __func__);
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return HB_DISP_SUCCESS;
}
#else
static int32_t ide_i2c_devctlv(int32_t bus, int dcmd, int sparts, int rparts,
                                const iov_t *sv, const iov_t *rv)
{
	int32_t ret = 0;


	if(bus >= IDE_FD_NUMBER)
		return -HB_DISP_FAILED;

	if (ide_fd[bus] <= 0) {
		vpf_err("i2c%d ioctl but not open\n", bus);
		return -HB_DISP_FAILED;
	}
	ret = devctlv(ide_fd[bus], dcmd, sparts, rparts, sv, rv, NULL); /* PRQA S ALL */

	return ret;
}

int32_t ide_i2c_read_reg16_data16(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 2);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ide_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		vpf_warn("ioctl r16d16 read %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	value = (int32_t)((readbuf[0] << 8) | readbuf[1]); /* PRQA S ALL */

	return value;
}

int32_t ide_i2c_read_reg16_data8(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = 1;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 1);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ide_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		vpf_warn("ioctl r16d8 read %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0]; /* PRQA S ALL */

	return value;
}

int32_t ide_i2c_read_reg8_data8(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = 0;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = 1;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 1);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ide_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
        vpf_warn("ioctl r8d8 read %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0]; /* PRQA S ALL */

	return value;
}

int32_t ide_i2c_read_reg8_data16(int32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 2);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ide_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
        vpf_warn("ioctl r8d16 read %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	value = (int32_t)((readbuf[0] << 8) | readbuf[1]); /* PRQA S ALL */

	return value;
}

int32_t ide_i2c_write_reg16_data16(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr[2] = {0};
	uint8_t send_data[2] = {0};

	send_addr[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	send_addr[1] = (uint8_t)(reg_addr & 0xffu);
	send_data[0] = (uint8_t)((value >> 8u) & 0xffu);
	send_data[1] = (uint8_t)(value & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 4;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 2);
	SETIOV(&siov[2], &send_data, 2);

	ret = ide_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	if (ret != 0) {
        vpf_warn("ioctl r16d16 write %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}

	return 0;
}

int32_t ide_i2c_write_reg16_data8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr[2] = {0};

	send_addr[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	send_addr[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 3;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 2);
	SETIOV(&siov[2], &value, 1);

	ret = ide_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	if (ret != 0) {
        vpf_warn("ioctl r16d8 write %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}

	return 0;
}

int32_t ide_i2c_write_reg8_data16(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr = 0;
	uint8_t send_data[2] = {0};

	send_addr = (uint8_t)((reg_addr) & 0xffu);
	send_data[0] = (uint8_t)((value >> 8) & 0xffu);
	send_data[1] = (uint8_t)(value & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 3;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 1);
	SETIOV(&siov[2], &send_data, 2);

	ret = ide_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	if (ret != 0) {
        vpf_warn("ioctl r8d16 write %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}

	return 0;
}

int32_t ide_i2c_write_reg8_data8(int32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr, 1);
	SETIOV(&siov[2], &value, 1);

	ret = ide_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	if (ret != 0) {
        vpf_warn("ioctl r8d8 write %d@0x%02x 0x%x fail %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}

	return 0;
}

#endif
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ide_reg_i2c_read_retry(int32_t bus, uint8_t i2c_addr, int32_t reg_width, uint16_t reg_addr)
{
	int32_t ret = HB_DISP_SUCCESS;
	int32_t k, al = 16, dl;

	k = IDE_I2C_RETRY_MAX;
	do {
		if (reg_width == (int32_t)I2C_REG16_VAL16) {
			al = 16;
			dl = 16;
			ret = ide_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)I2C_REG16_VAL8) {
			al = 16;
			dl = 8;
			ret = ide_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)I2C_REG8_VAL8) {
			al = 8;
			dl = 8;
			ret = ide_i2c_read_reg8_data8(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)I2C_REG8_VAL16) {
			al = 8;
			dl = 16;
			ret = ide_i2c_read_reg8_data16(bus, i2c_addr, reg_addr);
		} else {
			vpf_err("reg R%d %d@0x%02x: reg_width %d invalid\n", al, bus, i2c_addr, reg_width);
			return -HB_DISP_FAILED;
		}
		if (ret >= 0) {
			vpf_dbg("reg R%d %d@0x%02x: 0x%0*x = 0x%0*x\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, ret);
			break;
		} else {
			vpf_warn("reg R%d %d@0x%02x: 0x%0*x retry %d\n",
				al, bus, i2c_addr, al / 4, reg_addr, IDE_I2C_RETRY_MAX + 1 - k);
		}
		if (k > 0)
			usleep(IDE_I2C_RETRY_SLEEP_MS * 1000);
	} while (k--);

	if (ret < 0)
		vpf_err("reg R%d %d@0x%02x: 0x%0*x failed\n",
			al, bus, i2c_addr, al / 4, reg_addr);
	return ret;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ide_reg_i2c_write_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
			uint16_t reg_addr, uint16_t value)
{
	int32_t ret = HB_DISP_SUCCESS;
	int32_t k, al, dl;

	k = IDE_I2C_RETRY_MAX;
	do {
		if (reg_width == (int32_t)I2C_REG16_VAL16) {
			al = 16;
			dl = 16;
			ret = ide_i2c_write_reg16_data16((int32_t)bus, i2c_addr, reg_addr, value);
		} else if (reg_width == (int32_t)I2C_REG16_VAL8) {
			al = 16;
			dl = 8;
			ret = ide_i2c_write_reg16_data8((int32_t)bus, i2c_addr, reg_addr, (uint8_t)value);
		} else if (reg_width == (int32_t)I2C_REG8_VAL8) {
			al = 8;
			dl = 8;
			ret = ide_i2c_write_reg8_data8((int32_t)bus, i2c_addr, reg_addr, (uint8_t)value);
		} else if (reg_width == (int32_t)I2C_REG8_VAL16) {
			al = 8;
			dl = 16;
			ret = ide_i2c_write_reg8_data16((int32_t)bus, i2c_addr, reg_addr, (uint8_t)value);
		} else {
			vpf_err("reg W %d@0x%02x: reg_width %d invalid\n", bus, i2c_addr, reg_width);
			return -HB_DISP_FAILED;
		}
		if (ret == HB_DISP_SUCCESS) {
			vpf_dbg("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value);
			break;
		} else {
			vpf_warn("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x retry %d\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value,
				IDE_I2C_RETRY_MAX + 1 - k);
		}

		if (k > 0)
			usleep(IDE_I2C_RETRY_SLEEP_MS * 1000);
	} while (k--);

	if (ret < 0)
		vpf_err("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x failed\n",
			al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value);
	return ret;
}