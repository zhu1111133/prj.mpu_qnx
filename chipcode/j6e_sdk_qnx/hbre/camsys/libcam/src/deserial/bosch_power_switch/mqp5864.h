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
#ifndef __MQP5864_H__
#define __MQP5864_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define POC_FT_CONTROL_REG  0x00
#define POC_CH_CONTROL_REG  0x01
//input voltage ADC reg
#define POC_ADC1_VALUE_REG  0x08
#define POC_ADC2_VALUE_REG  0x09
#define POC_ADC3_VALUE_REG  0x0A
#define POC_ADC4_VALUE_REG  0x0B
//valtage ADC REG
#define POC_ADC5_VALUE_REG  0x0C
#define POC_ADC6_VALUE_REG  0x0D
#define POC_ADC7_VALUE_REG  0x0E
#define POC_ADC8_VALUE_REG  0x0F
//Current ADC REG
#define POC_ADC9_VALUE_REG  0x10
#define POC_ADC10_VALUE_REG 0x11
#define POC_ADC11_VALUE_REG 0x12
#define POC_ADC12_VALUE_REG 0x13
//OUT POC STATE REG
#define POC_GLOBAL_STATE_REG_1  0x05
#define POC_CH_STATE_REG_1  0x06
#define POC_CH_STATE_REG_2  0x07

#ifdef __cplusplus
}
#endif

#endif /* __MQP5864_H__ */