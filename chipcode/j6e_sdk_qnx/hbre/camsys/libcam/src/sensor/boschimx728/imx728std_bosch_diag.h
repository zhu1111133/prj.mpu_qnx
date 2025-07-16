#ifndef IMX728STD_BOSCH_DIAG_H
#define IMX728STD_BOSCH_DIAG_H

#include <stdint.h>

#define EMB_CRC_UNIT_LEN     2
#define EMB_DATA_LEN     1800//EMB valid data length excluding CRC
#define EMB_HEADER_LEN 16

#define MAX_I2C_BLOCK_SIZE 24
#define CRC_ARRY_LEN 25000

#define I2C_READ_CRC_RESULT 0x2CDC
#define I2C_READ_MSG_COUNTER 0x2CDE
#define I2C_WRITE_CRC_RESULT 0x2CE0
#define I2C_WRITE_MSG_COUNTER 0x2CE2

#define MAX_SENS_PER_BUS 11
#define MAX_BUS_NUM 3

#ifndef I2C_RETRY_MAX
#define I2C_RETRY_MAX 1
#endif

#ifndef IMX728_DELAY_FLAG
#define IMX728_DELAY_FLAG        (0x0000)
#endif

static uint32_t imx728_i2c_crc_enable[] = {
	0xffff, 0x01,
	0x8000, 0x02,
	0x8003, 0x00,//0: check I2C CRC by host, 1:check I2C CRC by Sensor
};

int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
                                      void *const SensErrorInfo);

int32_t verify_and_parse_emb_error_info(sensor_info_t *const sensorInfo, char* raw_data,
                                     struct embed_data_info_s* embed_data);

int32_t sensor_i2c_crc_verify_enable(sensor_info_t *sensor_info);


int32_t bosch_sensor_read(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr);

int32_t bosch_sensor_write(uint32_t bus, uint8_t i2c_addr,
									uint32_t reg_addr, uint8_t data);

int32_t bosch_sensor_read16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr);

int32_t bosch_sensor_write16(uint32_t bus, uint8_t i2c_addr,
								uint16_t reg_addr, uint32_t reg_val);

int32_t bosch_sensor_write_array(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t psize, uint32_t *pdata);

int32_t bosch_sensor_write_block(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
											uint32_t reg_addr, uint8_t *buf, uint32_t size);

int32_t bosch_sensor_read_block(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t reg_addr, uint8_t *buf, uint32_t size);

#endif /* end of OVX8BSTD_BOSCH_DIAG_H */