#ifndef OVX3CSTD_BOSCH_DIAG_H
#define OVX3CSTD_BOSCH_DIAG_H

#include <stdint.h>

#define FAULT_LATCH_0 0x4F08
#define FAULT_LATCH_1 0x4F07
#define FAULT_LATCH_2 0x4F06
#define FAULT_0 0x4F0B
#define FAULT_1 0x4F0A
#define FAULT_2 0x4F09
#define I2C_RETRY_MAX 3

#define EMB_UNIT_LEN     8 //Emb Data type disable, same as image
#define EMB_DATA_LEN     (EMBLINE_TOP_REGS_N * 8) //EMB valid data length excluding CRC
#define EMBLINE_TOP_REGS_N 108

int32_t sensor_get_error_info(sensor_info_t *const sensorInfo,
                                      void *const SensErrorInfo);

int32_t verify_and_parse_emb_error_info(sensor_info_t *const sensorInfo, char* raw_data,
                                     struct embed_data_info_s* embed_data);


int32_t sensor_sccb_with_crc_enable(sensor_info_t *sensor_info);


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

int32_t bosch_sensor_write_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *buf, uint32_t size);

int32_t bosch_sensor_read_block(uint32_t bus,  int32_t reg_width, uint8_t i2c_addr,
										uint32_t reg_addr, uint8_t *reg_val, uint32_t size);

#endif /* end of OVX8BSTD_BOSCH_DIAG_H */