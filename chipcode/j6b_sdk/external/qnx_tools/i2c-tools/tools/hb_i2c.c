/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2016 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include "hobot-j6i2c-buslock.h"

//#include "hb_i2c.h"
//#include "inc/cam_common.h"

//#include "i2c.h"
//#include "i2c-dev.h"
#include <hw/i2c.h>
#define CAM_FD_NUMBER 10
#define RET_ERROR 1 
#define RET_OK    0

static int cam_fd[CAM_FD_NUMBER] = {0};
static int i2clock_fd[CAM_FD_NUMBER] = {0};
static int cam_bus_cnt[CAM_FD_NUMBER];
pthread_mutex_t mutex[CAM_FD_NUMBER];

#define i2c_devctl_tran 1

#ifdef i2c_devctl_tran

#define pr_err  printf
#define pr_info  printf
int hb_i2c_init(int bus)
{
	int ret = RET_OK;
	char str[20] = {0};

	if(bus < 0 || bus >= CAM_FD_NUMBER) {
		pr_err("Invalid bus num %d", bus);
		return -RET_ERROR;
	}
	if(cam_fd[bus] <= 0) {
		snprintf(str, sizeof(str), "/dev/i2c%d", bus);
		cam_fd[bus]= open(str, O_RDWR);
		if(cam_fd[bus] < 0) {
			pr_err("open i2c%d fail\n", bus);
			return -RET_ERROR;
		}
		if (pthread_mutex_init(&mutex[bus],  NULL) != 0 ) {
	        pr_err("Init metux error.");
			close(cam_fd[bus]);
			cam_fd[bus] = -1;
			return -RET_ERROR;
	    }
	}
	snprintf(str, sizeof(str), "/dev/i2c%d_lock", bus);
	if(access(str, F_OK) == 0) {
		if(i2clock_fd[bus] <= 0) {
			i2clock_fd[bus]= open(str, O_RDWR);
			if(i2clock_fd[bus] < 0) {
				pr_err("open i2c%d_lock fail\n", bus);
				return -RET_ERROR;
			}
		}
	}else {
		printf("cannot find %s\n",str);
	}
	cam_bus_cnt[bus]++;
	//pr_info("bus %d cam_bus_cnt[bus] %d cam_fd[bus] %d\n",
	//	bus, cam_bus_cnt[bus], cam_fd[bus]);
	return ret;
}

int hb_i2c_deinit(int bus)
{
	int ret = RET_OK;

	if(bus < 0 || bus >= CAM_FD_NUMBER) {
		pr_err("Invalid bus num %d", bus);
		return -RET_ERROR;
	}
	cam_bus_cnt[bus]--;
	if(cam_bus_cnt[bus] == 0 && cam_fd[bus] > 0) {
		close(cam_fd[bus]);
		cam_fd[bus] = -1;
		pthread_mutex_destroy(&mutex[bus]);
		if(i2clock_fd[bus] > 0) {
			close(i2clock_fd[bus]);
			i2clock_fd[bus] = -1;
		}
	}

	//pr_info("bus %d cam_bus_cnt[bus] %d cam_fd[bus] %d\n",
	//	bus, cam_bus_cnt[bus], cam_fd[bus]);
	return ret;
}
int hb_i2cbus_lock(int bus)
{

	struct i2c_client_info info;
	iov_t siov;
	info.pid = getpid();
	info.tid = gettid();
	int ret;
	SETIOV(&siov, &info, sizeof(struct i2c_client_info));
	devctlv(i2clock_fd[bus], I2C_BUSLOCK_LOCK, 1, 0, &siov, NULL, &ret);
	return ret;
}

int hb_i2cbus_unlock(int bus)
{
	struct i2c_client_info info;
	iov_t siov;
	int ret;
	info.pid = getpid();
	info.tid = gettid();
	SETIOV(&siov, &info, sizeof(struct i2c_client_info));
	devctlv(i2clock_fd[bus], I2C_BUSLOCK_UNLOCK, 1, 0, &siov, NULL, &ret);
	return ret;
	//return devctl(i2clock_fd[bus], I2C_BUSLOCK_UNLOCK, &info,sizeof(struct i2c_client_info), NULL);
}

int hb_i2c_set_speed(int bus, uint32_t speed)
{
	iov_t			siov[1];
	_Uint32t		hdr;

	hdr = speed;
    SETIOV(&siov[0], &hdr, sizeof(hdr));

	return devctlv(cam_fd[bus], DCMD_I2C_SET_BUS_SPEED, 1, 0, siov, NULL, NULL);
}

int hb_i2c_read_reg8_data8(int bus, unsigned char i2c_addr, unsigned short reg_addr)
{
	int lock_val, ret;
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;
	unsigned char   val;
	unsigned char   reg_addr_char;
	reg_addr_char   = reg_addr & 0xFF;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = sizeof(reg_addr_char);
	hdr.recv_len    = sizeof(val);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));

	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &val, 1);

	ret = devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL);
	if (ret == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return val;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -ret;
    }
}

int hb_i2c_write_reg8_data8(int bus, unsigned char i2c_addr,
		unsigned short reg_addr, unsigned char value)
{
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char   reg_addr_char;
	reg_addr_char   = reg_addr & 0xFF;
	unsigned char   data[2];

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + sizeof(value);
	hdr.stop        = 1;

	data[0] = reg_addr_char;
	data[1] = value;
	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &data, 2);
	//SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	//SETIOV(&siov[2], &value, 1);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 2, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_read_reg16_data8(int bus, unsigned char i2c_addr, unsigned short reg_addr)
{
	int lock_val;
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;
	unsigned char   val;
	unsigned char reg_addr_char[2];

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
		pr_err("mutex lock error val %d \n", lock_val);
		return -RET_ERROR;
	}
	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = reg_addr & 0xFF;
	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = sizeof(reg_addr_char);
	hdr.recv_len    = sizeof(val);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &val, 1);

	if (devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return val;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_write_reg16_data8(int bus, unsigned char i2c_addr,
		unsigned short reg_addr, unsigned char value)
{
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char reg_addr_char[2];
	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = reg_addr & 0xFF;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + sizeof(value);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&siov[2], &value, 1);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 3, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_read_reg16_data16(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int value, lock_val;
	unsigned char val[2];
	unsigned char reg_addr_char[2];
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = reg_addr & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = sizeof(reg_addr_char);
	hdr.recv_len    = sizeof(val);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &val, 2);

	if (devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		value = (val[0] << 8) | val[1];
		pthread_mutex_unlock(&mutex[bus]);
		return value;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_write_reg16_data16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char reg_addr_char[2];
	unsigned char wr_data[2];

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}

	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = reg_addr & 0xFF;
	wr_data[0] = (value >> 8) & 0xFF;
	wr_data[1] = value & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + sizeof(value);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&siov[2], &wr_data, 2);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 3, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_read_reg8_data16(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{

	int value, lock_val;
	unsigned char val[2];
	unsigned char reg_addr_char;
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	reg_addr_char = (reg_addr) & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = sizeof(reg_addr_char);
	hdr.recv_len    = sizeof(val);
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &val, 2);

	if (devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		value = (val[0] << 8) | val[1];
		pthread_mutex_unlock(&mutex[bus]);
		return value;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_write_reg8_data16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
			//pr_err("error !!not support i2c operation bus =%d \n", bus);

			//return -1;
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char reg_addr_char;
	unsigned char wr_data[2];
	unsigned char send_data[3];

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}

	reg_addr_char = (reg_addr) & 0xFF;
	wr_data[0] = (value >> 8) & 0xFF;
	wr_data[1] = value & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + sizeof(value);
	hdr.stop        = 1;
	send_data[0] = reg_addr_char;
	send_data[1] = wr_data[0];
	send_data[2] = wr_data[1];

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_data, sizeof(send_data));
	//SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	//SETIOV(&siov[2], &wr_data, 2);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 2, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_send(int bus, uint8_t i2c_addr, char *buf, int count)
{
    i2c_send_t  hdr;
	int lock_val;
    iov_t   siov[2];
    int ret = 0;
    hdr.slave.addr  = i2c_addr;
    hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
    hdr.len         = count;
    hdr.stop        = 1;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
    SETIOV(&siov[0], &hdr, sizeof(hdr));
    SETIOV(&siov[1], buf, count);
    ret = devctlv(cam_fd[bus], DCMD_I2C_SEND, 2, 0, siov, NULL, NULL);
	if (ret == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
    return ret;
}

int hb_i2c_write_block(int bus, uint8_t i2c_addr,
	uint16_t reg_addr, uint32_t value, uint8_t cnt)
{
			pr_err("error !!not support i2c operation bus =%d \n", bus);

			return -1;
}

int hb_i2c_read_block_reg16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int lock_val;
	unsigned char reg_addr_char[2];
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = (reg_addr) & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, count);

	if (devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}

}

int hb_i2c_read_block_reg8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int lock_val;
	unsigned char reg_addr_char;
	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}
	reg_addr_char = (reg_addr) & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, count);

	if (devctlv(cam_fd[bus], DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_write_block_reg16(int bus, uint8_t i2c_addr,
	uint16_t reg_addr, char *buf, uint32_t count)
{
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char reg_addr_char[2];

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}

	reg_addr_char[0] = (reg_addr >> 8) & 0xFF;
	reg_addr_char[1] = reg_addr & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&siov[2], buf, count);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 3, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

int hb_i2c_write_block_reg8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int lock_val;
	iov_t           siov[3];
	i2c_send_t      hdr;
	unsigned char reg_addr_char;

	lock_val = pthread_mutex_lock(&mutex[bus]);
	if (lock_val != 0) {
	   pr_err("mutex lock error val %d \n", lock_val);
	   return -RET_ERROR;
	}

	reg_addr_char = (reg_addr) & 0xFF;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = I2C_ADDRFMT_7BIT;
	hdr.len         = sizeof(reg_addr_char) + count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
	SETIOV(&siov[2], buf, count);

	if(devctlv(cam_fd[bus], DCMD_I2C_SEND, 3, 0, siov, NULL, NULL) == EOK) {
		pthread_mutex_unlock(&mutex[bus]);
		return RET_OK;
	} else {
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
}

#else

/**
 * @brief hb_i2c_init : init i2c
 *
 * @param [in] bus : I2C bus number
 *
 * @return ret
 */
int hb_i2c_init(int bus)
{
	int ret = RET_OK;
	char str[12] = {0};

	if(bus < 0 || bus >= CAM_FD_NUMBER) {
		pr_err("Invalid bus num %d", bus);
		return -RET_ERROR;
	}
	if(cam_fd[bus] <= 0) {
		snprintf(str, sizeof(str), "/dev/i2c-%d", bus);
		cam_fd[bus]= open(str, O_RDWR);
		if(cam_fd[bus] < 0) {
			pr_err("open i2c-%d fail\n", bus);
			return -RET_ERROR;
		}
		if (pthread_mutex_init(&mutex[bus],  NULL) != 0 ) {
	        pr_err("Init metux error.");
			close(cam_fd[bus]);
			cam_fd[bus] = -1;
			return -RET_ERROR;
	    }
	}
	cam_bus_cnt[bus]++;
	pr_info("bus %d cam_bus_cnt[bus] %d cam_fd[bus] %d\n",
		bus, cam_bus_cnt[bus], cam_fd[bus]);
	return ret;
}
/**
 * @brief hb_i2c_deinit : init i2c
 *
 * @param [in] bus : I2C bus number
 *
 * @return ret
 */
int hb_i2c_deinit(int bus)
{
	int ret = RET_OK;

	if(bus < 0 || bus >= CAM_FD_NUMBER) {
		pr_err("Invalid bus num %d", bus);
		return -RET_ERROR;
	}
	cam_bus_cnt[bus]--;
	if(cam_bus_cnt[bus] == 0 && cam_fd[bus] > 0) {
		close(cam_fd[bus]);
		cam_fd[bus] = -1;
		pthread_mutex_destroy(&mutex[bus]);
	}

	pr_info("bus %d cam_bus_cnt[bus] %d cam_fd[bus] %d\n",
		bus, cam_bus_cnt[bus], cam_fd[bus]);
	return ret;
}

int hb_i2c_read_reg16_data16(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int ret = RET_OK, value = 0;
	unsigned char wr_data[2];
	unsigned char rdata[2] = {0};
	int val = 0;

	wr_data[0] = (reg_addr >> 8) & 0x00ff;
	wr_data[1] = reg_addr & 0x00ff;

	val = pthread_mutex_lock(&mutex[bus]);
    if (val != 0) {
	   pr_err("mutex lock error val %d \n", val);
	   return -RET_ERROR;
  	}
	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = write(cam_fd[bus], wr_data, 2);
	if(ret != 2) {
		pr_err("write reg16_data16 fail\n");
	    pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = read(cam_fd[bus], &rdata, 2);
	if(ret != 2) {
		pr_err("read reg16_data16 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	value = (rdata[0] << 8) | rdata[1];
	pr_info("success with value 0x%04x \n", value);
	pthread_mutex_unlock(&mutex[bus]);
	return value;
}

int hb_i2c_read_reg16_data8(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int ret = RET_OK, value = 0;
	unsigned char wr_data[2];
	unsigned char rdata = 0;
	int val = 0;

	wr_data[0] = (reg_addr >> 8) & 0x00ff;
	wr_data[1] = reg_addr & 0x00ff;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	   	return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = write(cam_fd[bus], wr_data, 2);
	if(ret != 2) {
		pr_err("write reg16_data8 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = read(cam_fd[bus], &rdata, 1);
	if(ret != 1) {
		pr_err("read reg16_data8 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	value = rdata;
	pthread_mutex_unlock(&mutex[bus]);
	return value;
}

int hb_i2c_read_reg8_data8(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int ret = RET_OK, value = 0;
	unsigned char wr_data;
	unsigned char rdata = 0;
	int val = 0;

	wr_data = reg_addr;
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = write(cam_fd[bus], &wr_data, 1);
	if(ret != 1) {
		pr_err("write reg8_data8 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = read(cam_fd[bus], &rdata, 1);
	if(ret != 1) {
		pr_err("read reg8_data8 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	value = rdata;
	pthread_mutex_unlock(&mutex[bus]);
	return value;
}

int hb_i2c_read_reg8_data16(int bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int ret = RET_OK, value = 0;
	unsigned char wr_data;
	unsigned char rdata[2] = {0};
	int val = 0;

	wr_data = reg_addr;
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = write(cam_fd[bus], &wr_data, 1);
	if(ret != 1) {
		pr_err("write reg8_data16 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	ret = read(cam_fd[bus], &rdata, 2);
	if(ret != 2) {
		pr_err("read reg8_data16 fail\n");
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	value = (rdata[0] << 8) | rdata[1];
	pthread_mutex_unlock(&mutex[bus]);
	return value;
}

int hb_i2c_write_reg16_data16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int ret = RET_OK;
	unsigned char wr_data[4];
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	wr_data[0] = (reg_addr >> 8) & 0x00ff;
	wr_data[1] = reg_addr & 0x00ff;
	wr_data[2]=(value>>8) & 0x00ff;
	wr_data[3]=(value) & 0x00ff;

	// pr_debug("0x%x camera reg(0x%04x) with value 0x%02x\n", i2c_addr , reg_addr, wr_data[2]);
	ret = write(cam_fd[bus], wr_data, 4);
	if(ret != 4) {
		 // pr_err("write_reg16_data16 fail\n");
		 pthread_mutex_unlock(&mutex[bus]);
		 return -RET_ERROR;
	}
	pthread_mutex_unlock(&mutex[bus]);
	return RET_OK;
}

int hb_i2c_write_reg16_data8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int ret = RET_OK;
	unsigned char wr_data[3];
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		printf("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	wr_data[0] = (reg_addr >> 8) & 0x00ff;
	wr_data[1] = reg_addr & 0x00ff;
	wr_data[2] = value;

	// pr_debug("camera reg(0x%04x) with value 0x%02x ", reg_addr, wr_data[2]);
	ret = write(cam_fd[bus], wr_data, 3);
	if(ret != 3) {
		 // pr_err("write_reg16_data8 fail\n");
		 pthread_mutex_unlock(&mutex[bus]);
		 return -RET_ERROR;
	}
	pthread_mutex_unlock(&mutex[bus]);
	return RET_OK;
}

int hb_i2c_write_reg8_data16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int ret = RET_OK;
	unsigned char wr_data[3];
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	wr_data[0] = reg_addr;
	wr_data[1]=(value>>8) & 0x00ff;
	wr_data[2]=(value) & 0x00ff;

	ret = write(cam_fd[bus], wr_data, 3);
	if(ret != 3) {
	   // pr_err("write_reg8_data16 fail\n");
		 pthread_mutex_unlock(&mutex[bus]);
		 return -RET_ERROR;
	}
	pthread_mutex_unlock(&mutex[bus]);
	return RET_OK;
}

int hb_i2c_write_reg8_data8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int ret = RET_OK;
	unsigned char wr_data[2];
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}

	ret = ioctl(cam_fd[bus], I2C_SLAVE_FORCE, i2c_addr);

	if (ret < 0) {
		pr_err("unable open camera with addr 0x%02x ioctl I2C_SLAVE_FORCE error\n", i2c_addr);
		pthread_mutex_unlock(&mutex[bus]);
		return -RET_ERROR;
	}
	wr_data[0] = reg_addr;
	wr_data[1] = value;

	// pr_debug("bus %d i2c_addr 0x%x reg_addr 0x%x value 0x%x\n", bus,
	// i2c_addr, reg_addr, value);
	ret = write(cam_fd[bus], wr_data, 2);
	if(ret != 2) {
	    // pr_err("write_reg8_data8 fail ret %d 0x%x 0x%x\n", ret, reg_addr, value);
		 pthread_mutex_unlock(&mutex[bus]);
		 return -RET_ERROR;
	}
	pthread_mutex_unlock(&mutex[bus]);
	return RET_OK;
}

int hb_i2c_write_block(int bus, uint8_t i2c_addr,
	uint16_t reg_addr, uint32_t value, uint8_t cnt)
{
	int ret = RET_OK;


	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[12] = {0};
	unsigned char *ptr;
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}
	if (cnt > 4)
		cnt = 4;

	data.msgs = (struct i2c_msg *)calloc(4, sizeof(struct i2c_msg));

	data.nmsgs = cnt;

	ptr = sendbuf;
	data.msgs[0].len = 3;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = ptr;
	data.msgs[0].buf[0] = (reg_addr >> 8) & 0xff;
	data.msgs[0].buf[1] = reg_addr & 0xff;
	data.msgs[0].buf[2] = value & 0xff;
	/*
	printf("msg0: buf[0] %x, buf[1] %x, buf[2] %x\n",
	data.msgs[0].buf[0], data.msgs[0].buf[1], data.msgs[0].buf[2]);
	*/

	ptr = sendbuf + 3;
	data.msgs[1].len = 3;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 0;
	data.msgs[1].buf = ptr;
	data.msgs[1].buf[0] = ((reg_addr+1) >> 8) & 0xff;
	data.msgs[1].buf[1] = (reg_addr+1) & 0xff;
	data.msgs[1].buf[2] = (value >> 8) & 0xff;

	ptr = sendbuf + 6;
	data.msgs[2].len = 3;
	data.msgs[2].addr = i2c_addr;
	data.msgs[2].flags = 0;
	data.msgs[2].buf = ptr;
	data.msgs[2].buf[0] = ((reg_addr+2) >> 8) & 0xff;
	data.msgs[2].buf[1] = (reg_addr+2) & 0xff;
	data.msgs[2].buf[2] = (value >> 16) & 0xff;

	ptr = sendbuf + 9;
	data.msgs[3].len = 3;
	data.msgs[3].addr = i2c_addr;
	data.msgs[3].flags = 0;
	data.msgs[3].buf = ptr;
	data.msgs[3].buf[0] = ((reg_addr+3) >> 8) & 0xff;
	data.msgs[3].buf[1] = (reg_addr+3) & 0xff;
	data.msgs[3].buf[2] = (value >> 24) & 0xff;

	ret = ioctl(cam_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		pr_err("%s failed\n", __func__);
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return RET_OK;
}

int hb_i2c_read_block_reg16(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
    int ret = RET_OK;

	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[12] = {0};
	int val = 0;

	// pr_info("read_block_reg16 reg_addr 0x%x  count %d\n", reg_addr, count);
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (reg_addr >> 8) & 0xff;
	data.msgs[0].buf[1] = reg_addr & 0xff;

	data.msgs[1].len = count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = buf;

	ret = ioctl(cam_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		pr_err("%s failed\n", __func__);
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return RET_OK;
}

int hb_i2c_read_block_reg8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
    int ret = RET_OK;

	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[12] = {0};
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = reg_addr & 0xff;

	data.msgs[1].len = count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = buf;

	ret = ioctl(cam_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		pr_err("%s failed\n", __func__);
	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return RET_OK;
}
int hb_i2c_write_block_reg16(int bus, uint8_t i2c_addr,
	uint16_t reg_addr, char *buf, uint32_t count)
{
	int ret = RET_OK;

	struct i2c_rdwr_ioctl_data data;
	char *sendbuf = NULL;
	int val = 0;

	// pr_info("write_block_reg16 reg_addr 0x%x  count %d\n", reg_addr, count);
	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}
	sendbuf = malloc(count + 2);
	if(sendbuf == NULL) {
		pr_err("malloc error\n");
	    return -RET_ERROR;
	}
	data.msgs = (struct i2c_msg *)calloc(1, sizeof(struct i2c_msg));
	data.nmsgs = 1;

	data.msgs[0].len = 2 + count;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	sendbuf[0] = (reg_addr >> 8) & 0xff;
	sendbuf[1] = reg_addr & 0xff;
	memcpy(sendbuf+2, buf, count);

	ret = ioctl(cam_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		pr_err("%s failed\n", __func__);
	free(data.msgs);
	free(sendbuf);
	pthread_mutex_unlock(&mutex[bus]);

	return RET_OK;
}

int hb_i2c_write_block_reg8(int bus, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count)
{
	int ret = RET_OK;

	struct i2c_rdwr_ioctl_data data;
	unsigned char sendbuf[12] = {0};
	int val = 0;

	val = pthread_mutex_lock(&mutex[bus]);
	if(val != 0) {
		pr_err("mutex lock error val %d \n", val);
	    return -RET_ERROR;
	}
	data.msgs = (struct i2c_msg *)calloc(2, sizeof(struct i2c_msg));
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = reg_addr & 0xff;

	data.msgs[1].len = count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 0;
	data.msgs[1].buf = buf;

	ret = ioctl(cam_fd[bus], I2C_RDWR, (unsigned long)&data);
	if (ret < 0)
		pr_err("%s failed\n", __func__);

	free(data.msgs);
	pthread_mutex_unlock(&mutex[bus]);

	return RET_OK;
}

#endif
