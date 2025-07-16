/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Bosch, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file power_switch.h
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */
#ifndef __POWER_SWITCH_H__
#define __POWER_SWITCH_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define INVALID_POC_ADDR        (0xFF)
#define POC_ADDR_DEFT           0x28
#define POC_MAP_DEFT            0x3210    // Link A~D POC chanel, Bit[0~3]:A, [4~7]:B, [8~11]:C, [12~15]:D
#define POC_MASK(m, i)          ((uint8_t)(1 << (((m) >> ((i) * 4)) & 0xf)))    // m:poc_map, i:Link_index

typedef enum {
    CMD_GET_VOLTAGE_CURRENT,    ///< Retrieves the voltage value of channel
    CMD_GET_CHANNEL_STATE,    ///< Retrieves the power swicth channel state
    CMD_GET_POC_REGISTER,     //Get poc register
    CMD_SET_POC_REGISTER,     //Set poc register
    CMD_SET_CAMERA_POC_ON,     //Set camera power on
    CMD_SET_CAMERA_POC_OFF,     //Set camera power off
} POCCommandType;

typedef struct{
    float link_voltage;///< Voltage at the link
    float link_current;///< Current at the link
}OutputChannelValue;

typedef struct{
    float vina_voltage;///< Voltage at VINA
    float vinb_voltage;///< Voltage at VINB
    float vdd_voltage;  ///< Voltage at VDD
}InputChannelValue;

typedef struct {
    OutputChannelValue outch_values;///< Output channel values
    InputChannelValue inch_values;///< Input channel values
}ChannelVoltageCurrentValue;

typedef struct {
    uint8_t outch_state[2];  ///< State of the output channel, outch_state[0]：bit[0:3]:SC state LinkA-LinkD, bit[4:7]:OT state for LinkA~LinkD. outch_state[1]:bit[0:3] OV state for LinkA~LinkD, bit[4:7] TW state for LinkA~LinkD
    uint8_t inch_state;  ///< State of the input channel，bit[0:4]: VINA_OV、VINA_UV、VINB_OV、VINB_UV、VDD_OV
}PSChannelState;

typedef struct {
    uint16_t registerAddr;
    uint16_t dataLength;
    uint8_t *dataBuffer;
}PocAccessControl;


typedef struct power_switch_ops {
    int32_t (*link_power_on)(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask);
    int32_t (*link_power_off)(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask);
    int32_t (*read_channel_poc_state)(deserial_info_t *const deserial_if, PSChannelState *const state, uint32_t bus,
                                                                uint8_t i2c_addr);
    int32_t (*read_channel_poc_voltage)(deserial_info_t *const deserial_if, ChannelVoltageCurrentValue *const voltage,
                                                    uint32_t bus, uint8_t i2c_addr, uint8_t link_mask);
    int32_t (*read_link_poc_current)(deserial_info_t *const deserial_if, float *const current, uint32_t bus,
                                                                uint8_t i2c_addr, uint8_t link_mask);
    int32_t (*write_poc_register)(deserial_info_t *const desInfo,
                                uint32_t const bus,
                                uint32_t const i2c_addr,
                                uint16_t const registerAddr,
                                uint16_t const dataLength,
                                uint8_t *const dataBuffer);
    int32_t (*read_poc_register)(deserial_info_t *const desInfo,
                            uint32_t const bus,
                            uint32_t const i2c_addr,
                            uint16_t const registerAddr,
                            uint16_t const dataLength,
                            uint8_t *const dataBuffer);
} power_switch_ops;

extern power_switch_ops mpq5864_ops;

int32_t poc_init(void);
int32_t bosch_do_poc_command(deserial_info_t *const des_if, int32_t const link, uint8_t const cmd_type, void *const data);

#ifdef __cplusplus
}
#endif

#endif /* __POWER_SWITCH_H__ */