#ifndef MAX96717_BOSCH_DIAG_H
#define MAX96717_BOSCH_DIAG_H

#include <stdint.h>
#include "MAX96717F_CustmData.h"

/** Maximum number of supported errors */
#define MAX96717F_MAX_ERROR_NUM       24U
/** Maximum number of supported link errors */
#define MAX96717F_MAX_SM_NUM          40U

static uint32_t max96717_diag_setting[] = {
	0x001Cu, 0x08u,    // Enable MAX_RT_OEN
	0x001Eu, 0xFFu,    // Enable MIPI_ERR、ADC BIST、Efuse CRC
	0x1D12u, 0xF1u,    // Enable MEM_ERR2, MEM_ERR1, REG_CRC、I2C_CRC、I2C_MESSAGE_CNT
	0x1D14u, 0xFFu,    // Clear ECC 2-bit/1-bit error
	0x001Au, 0x8Du,    // Enable Decode/Idle error、DPLL unlock
	0x0018u, 0xA7u,    // Set DEC_ERR_THR 128 
	0x0383u, 0x00u,    // Default Pixel mode
	0x0021u, 0x5Fu,    // Disable Receive remote errb
	0x050Fu, 0x02u,    // Enable temperature sensor error
};

static uint32_t max96717_status_reg_clear[] = {
    0x033B, //SM16
    0x033C, //
    0x033D, //
    0x033E, //
    0x0343, //
    0x0344, //
    0x0112, //SM17
    0x0022, //SM33
    0x0024,
};

int32_t serial_get_error_info(sensor_info_t *const sensorInfo,
                                   void *const serializerErrorInfo);

int32_t max96717_InitPhase_error_detect(sensor_info_t *sensor_info);

int32_t max96717_diag_init(sensor_info_t *sensor_info);

int32_t max96717_clear_error_status(sensor_info_t *sensor_info);

int32_t bosch_serial_read_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
								uint16_t reg_addr);

int32_t bosch_serial_write_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
									uint32_t reg_addr, uint8_t data);

int32_t bosch_serial_write_arry_with_crc(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
										uint32_t psize, uint32_t *pdata);

int32_t serial_i2c_crc_enbale(sensor_info_t *sensor_info);
#endif /* end of MAX96717_BOSCH_DIAG_H */