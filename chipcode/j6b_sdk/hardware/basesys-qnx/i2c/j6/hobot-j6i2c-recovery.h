/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_J6I2C_RECOVERY_H_
#define HOBOT_J6I2C_RECOVERY_H_
typedef struct _hobot_j6i2c_t hobot_j6i2c_t;

struct i2c_bus_recovery_info {
	int (*recover_bus)(hobot_j6i2c_t *dev);

	int (*get_scl)(hobot_j6i2c_t *dev);
	void (*set_scl)(hobot_j6i2c_t *dev, int val);
	int (*get_sda)(hobot_j6i2c_t *dev);
	void (*set_sda)(hobot_j6i2c_t *dev, int val);
	int (*get_bus_free)(hobot_j6i2c_t *dev);

	void (*prepare_recovery)(hobot_j6i2c_t *dev);
	void (*unprepare_recovery)(hobot_j6i2c_t *dev);

	/* gpio recovery */
	uint32_t scl_gpio;
	uint32_t sda_gpio;
};


/* Generic recovery routines */
int i2c_init_recovery(hobot_j6i2c_t *dev);

#endif	/* HOBOT_J6I2C_RECOVERY_H_ */
