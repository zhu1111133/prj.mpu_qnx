#ifndef HOBOT_J6I2C_BUSLOCK_H
#define HOBOT_J6I2C_BUSLOCK_H

#define BUSLOCK_NAME  "i2c%d_lock"

#define I2C_BUSLOCK_MAGIC			'L'
#define I2C_BUSLOCK_LOCK		_IOW(I2C_BUSLOCK_MAGIC, 0x11, struct i2c_client_info)
#define I2C_BUSLOCK_UNLOCK		_IOW(I2C_BUSLOCK_MAGIC, 0x12, struct i2c_client_info)
#define I2C_BUSLOCK_GET			_IOWR(I2C_BUSLOCK_MAGIC, 0x13, struct i2c_client_info)

struct i2c_client_info {
	int pid;
	int tid;
};

#endif
