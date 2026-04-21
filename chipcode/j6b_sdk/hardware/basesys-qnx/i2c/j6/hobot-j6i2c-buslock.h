#ifndef HOBOT_J6I2C_BUSLOCK_H
#define HOBOT_J6I2C_BUSLOCK_H

#define BUSLOCK_NAME  "i2c%d_lock"

struct i2clock_cdev;
#define I2C_BUSLOCK_MAGIC			'L'
#define I2C_BUSLOCK_LOCK		_IOW(I2C_BUSLOCK_MAGIC, 0x11, struct i2c_client_info)
#define I2C_BUSLOCK_UNLOCK		_IOW(I2C_BUSLOCK_MAGIC, 0x12, struct i2c_client_info)
#define I2C_BUSLOCK_GET			_IOWR(I2C_BUSLOCK_MAGIC, 0x13, struct i2c_client_info)

struct i2clock_cdev {
	char name[15]; 
	hobot_j6i2c_t *dev;
	struct qnx_cdev lock_cdev;
	int client_pid;
	int client_tid;
};

struct i2c_client_info {
	int pid;
	int tid;
};

int32_t hobot_j6i2c_create_buslock(hobot_j6i2c_t *dev);
int32_t hobot_j6i2c_check_buslock(hobot_j6i2c_t *dev, struct i2c_client_info *client_info);
#endif
