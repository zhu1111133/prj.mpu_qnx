#ifndef MAX96724_BOSCH_DIAG_H
#define MAX96724_BOSCH_DIAG_H

#include "MAX96724_CustomData.h"


//SM1、SM3、SM6
int get_rt_error(deserial_info_t *const max96724_info,
                        ErrorStatusDeserializer *const deserializerErrorInfo);
//SM2
int get_video_line_crc_error(deserial_info_t *const max96724_info,
                        ErrorStatusDeserializer *const deserializerErrorInfo);
//Serializer SM11
int get_video_seq_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM5
int get_decode_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM7
int get_ov_uv_voltage_flag(deserial_info_t *const max96724_info,
                        ErrorStatusDeserializer *const deserializerErrorInfo);
//SM8
int get_line_fault(deserial_info_t *const max96724_info,
                        ErrorStatusDeserializer *const deserializerErrorInfo);
//SM9
int get_idle_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM11
int get_dpll_lock_state(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM12、SM14
int get_lm_cmd_overflow_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);

int32_t get_init_phase_error(deserial_info_t *const max96724_info,
					InitPhaseFailureTypeMAX96724 *const InitPhaseFailureType);
//SM18
int get_unlock_state(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM22
int get_sram_line_crc_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);

int get_errb_state(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//SM6 SN21
int get_i2c_comms_error(deserial_info_t *const max96724_info,
                         ErrorStatusDeserializer *const deserializerErrorInfo);
//other
int get_remote_error(deserial_info_t *const max96724_info,
                         uint8_t *const isRemoteError);

int get_link_error_mask(deserial_info_t *const max96724_info,
                         uint8_t *const linkErrorMask);

int clear_errb_state(deserial_info_t *const max96724_info);

int32_t bosch_deserial_read_register(uint32_t bus, uint8_t i2c_addr,
                                    uint16_t reg_addr);

int32_t bosch_deserial_write_register(uint32_t bus, uint8_t i2c_addr,
                            uint32_t reg_addr, uint8_t data);

int32_t bosch_deserial_write_readback(uint32_t bus, uint8_t i2c_addr,
                            uint32_t reg_addr, uint8_t data, uint8_t mask);

#endif /* end of MAX96724_BOSCH_DIAG_H */
