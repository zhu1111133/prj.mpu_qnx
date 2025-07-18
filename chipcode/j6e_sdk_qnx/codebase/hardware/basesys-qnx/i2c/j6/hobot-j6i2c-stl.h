#ifndef I2C_DESIGNWARE_STL_H_
#define I2C_DESIGNWARE_STL_H_

#define I2C_READBACK_CHECK_TWICE 3
void hobot_j6i2c_report_irq_mismatch(hobot_j6i2c_t *dev);
void hobot_j6i2c_readback_check(hobot_j6i2c_t *dev, unsigned int reg, unsigned int value);
void hobot_j6i2c_stl_init(hobot_j6i2c_t *dev);
void hobot_j6i2c_stl_deinit(hobot_j6i2c_t *dev);

#endif
