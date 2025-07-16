/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)     "[mpq5864]:" fmt

#include <string.h>
#include "./hb_cam_utility.h"
#include "./hb_i2c.h"
#include "camera_mod_deserial.h"
#include "camera_mod_deserial_data.h"
#include "bosch_power_switch.h"
#include "hb_cam_utility.h"
#include "mqp5864.h"

static int32_t mpq5864_link_power_on(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;
    uint8_t val;

    ret = hb_vin_i2c_lock(bus);
    if (ret < 0)
        return -1;

    val = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_CH_CONTROL_REG);
    if(val < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_CONTROL_REG);
        hb_vin_i2c_unlock(bus);
        return -1;
    }
    val = val | link_mask;
    ret = hb_vin_i2c_write_reg8_data8(bus, i2c_addr, POC_CH_CONTROL_REG, (uint8_t)val);
    if(ret < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_CONTROL_REG);
    }
    hb_vin_i2c_unlock(bus);
    return ret;
}


static int32_t mpq5864_link_power_off(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{

    int ret = 0;
    uint8_t val;

    ret = hb_vin_i2c_lock(bus);
    if (ret < 0)
        return -1;

    val = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_CH_CONTROL_REG);
    if(val < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_CONTROL_REG);
        hb_vin_i2c_unlock(bus);
        return -1;
    }
    val &= (~link_mask);
    ret = hb_vin_i2c_write_reg8_data8(bus, i2c_addr, POC_CH_CONTROL_REG, (uint8_t)val);
    if(ret < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_CONTROL_REG);
    }
    hb_vin_i2c_unlock(bus);
    return ret;
}

static int32_t mpq5864_read_channel_poc_state(deserial_info_t *const deserial_if, PSChannelState *const state, uint32_t bus,
                                            uint8_t i2c_addr)
{
    int ret = 0;
    int32_t val[2];
    uint32_t poc_map;
    uint8_t link_mask;
    uint8_t ch_state;

    poc_map = deserial_if->poc_map ? deserial_if->poc_map : POC_MAP_DEFT;
    memset(state, 0, sizeof(PSChannelState));

    val[0] = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_CH_STATE_REG_1);
    if(val[0] < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_STATE_REG_1);
        return -1;
    }

    val[1] = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_CH_STATE_REG_2);
    if(val[1] < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_CH_STATE_REG_2);
        return -1;
    }

    for (int i = 0; i < 4; i++)
    {
        sensor_info_t *sen_if = (sensor_info_t *)deserial_if->sensor_info[i];
        if(sen_if != NULL) {
            link_mask = POC_MASK(poc_map, sen_if->deserial_port);
            ch_state = 0;
            if(0x01 == link_mask)//A1
            {
                ch_state |= (((val[0] & 0x80)?1:0) << 0);
                ch_state |= (((val[0] & 0x08)?1:0) << 1);
                ch_state |= (((val[1] & 0x80)?1:0) << 2);
                ch_state |= (((val[1] & 0x08)?1:0) << 3);
            } else if(0x02 == link_mask) { //A2
                ch_state |= (((val[0] & 0x40)?1:0) << 0);
                ch_state |= (((val[0] & 0x04)?1:0) << 1);
                ch_state |= (((val[1] & 0x40)?1:0) << 2);
                ch_state |= (((val[1] & 0x04)?1:0) << 3);
            } else if(0x04 == link_mask) { //B1
                ch_state |= (((val[0] & 0x20)?1:0) << 0);
                ch_state |= (((val[0] & 0x02)?1:0) << 1);
                ch_state |= (((val[1] & 0x20)?1:0) << 2);
                ch_state |= (((val[1] & 0x02)?1:0) << 3);
            } else if(0x08 == link_mask) { //B2
                ch_state |= (((val[0] & 0x10)?1:0) << 0);
                ch_state |= (((val[0] & 0x01)?1:0) << 1);
                ch_state |= (((val[1] & 0x10)?1:0) << 2);
                ch_state |= (((val[1] & 0x01)?1:0) << 3);
            }

            if(sen_if->deserial_port == 0) { //Link A
                state->outch_state[0] |= (((ch_state & 0x01)?1:0) << 0);
                state->outch_state[0] |= (((ch_state & 0x02)?1:0) << 4);
                state->outch_state[1] |= (((ch_state & 0x04)?1:0) << 0);
                state->outch_state[1] |= (((ch_state & 0x08)?1:0) << 4);
            }
            if(sen_if->deserial_port == 1) { //Link B
                state->outch_state[0] |= (((ch_state & 0x01)?1:0) << 1);
                state->outch_state[0] |= (((ch_state & 0x02)?1:0) << 5);
                state->outch_state[1] |= (((ch_state & 0x04)?1:0) << 1);
                state->outch_state[1] |= (((ch_state & 0x08)?1:0) << 5);
            }
            if(sen_if->deserial_port == 2) { //Link C
                state->outch_state[0] |= (((ch_state & 0x01)?1:0) << 2);
                state->outch_state[0] |= (((ch_state & 0x02)?1:0) << 6);
                state->outch_state[1] |= (((ch_state & 0x04)?1:0) << 2);
                state->outch_state[1] |= (((ch_state & 0x08)?1:0) << 6);
            }
            if(sen_if->deserial_port == 3) { //Link D
                state->outch_state[0] |= (((ch_state & 0x01)?1:0) << 3);
                state->outch_state[0] |= (((ch_state & 0x02)?1:0) << 7);
                state->outch_state[1] |= (((ch_state & 0x04)?1:0) << 3);
                state->outch_state[1] |= (((ch_state & 0x08)?1:0) << 7);
            }
        }
    }

    val[0] = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_GLOBAL_STATE_REG_1);
    if(val[0] < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_GLOBAL_STATE_REG_1);
        return -1;
    }

    state->inch_state |= (((val[0] & 0x80)?1:0) << 0); //VINA_OV
    state->inch_state |= (((val[0] & 0x40)?1:0) << 1); //VINA_UV
    state->inch_state |= (((val[0] & 0x20)?1:0) << 2); //VINB_OV
    state->inch_state |= (((val[0] & 0x10)?1:0) << 3); //VINB_UV
    state->inch_state |= (((val[0] & 0x08)?1:0) << 4); //VDD_OV
    state->inch_state |= 0 << 5; //VDD_UV

    if(state->inch_state || state->outch_state[0] || state->outch_state[1]) {
        vin_info("clear poc fault state, in_state 0x%x, out_state:0x%x 0x%x\n", state->inch_state,
                        state->outch_state[0], state->outch_state[1]);
        val[0] = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, (uint8_t)POC_FT_CONTROL_REG);
        if(val < 0)
        {
            vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_FT_CONTROL_REG);
            return -1;
        }
        val[0] |=  0x01;
        ret = hb_vin_i2c_write_reg8_data8(bus, i2c_addr, POC_FT_CONTROL_REG, (uint8_t)val[0]);
        if(ret < 0)
        {
            vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, POC_FT_CONTROL_REG);
        }
    }

    return ret;
}


static int32_t mpq5864_read_channel_poc_voltage(deserial_info_t *const deserial_if, ChannelVoltageCurrentValue *const value,
                                    uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;
    uint8_t adc_reg = 0;
    uint8_t adc_val = 0;

    //output channel
    if(0x01 == link_mask) {
        adc_reg = POC_ADC5_VALUE_REG;
    } else if(0x02 == link_mask) {
        adc_reg = POC_ADC6_VALUE_REG;
    } else if(0x04 == link_mask) {
        adc_reg = POC_ADC7_VALUE_REG;
    } else if(0x08 == link_mask) {
        adc_reg = POC_ADC8_VALUE_REG;
    }
    adc_val = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, adc_reg);
    if(adc_val < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, adc_reg);
        return -1;
    }
    value->outch_values.link_voltage = (float)adc_val * 0.075;//V

    //input channel
    for(int i = 0; i < 3; i++) {//VINA VINB VDD
        adc_val = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, i+POC_ADC1_VALUE_REG);
        if(adc_val < 0)
        {
            vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, i+POC_ADC1_VALUE_REG);
            return -1;
        }
        if(i == 0) //VINA
            value->inch_values.vina_voltage = (float)adc_val * 0.075;//V
        if(i == 1) //VINB
            value->inch_values.vinb_voltage = (float)adc_val * 0.075;//V
        if(i == 2) //VDD
            value->inch_values.vdd_voltage = (float)adc_val * 0.0208;//V
    }

    return ret;
}

static int32_t mpq5864_read_link_poc_current(deserial_info_t *const deserial_if, float *const current, uint32_t bus,
                                        uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;
    uint8_t adc_reg = 0;
    uint8_t adc_val = 0;

    if(0x01 == link_mask) {
        adc_reg = POC_ADC9_VALUE_REG;
    } else if(0x02 == link_mask) {
        adc_reg = POC_ADC10_VALUE_REG;
    } else if(0x04 == link_mask) {
        adc_reg = POC_ADC11_VALUE_REG;
    } else if(0x08 == link_mask) {
        adc_reg = POC_ADC12_VALUE_REG;
    }

    adc_val = hb_vin_i2c_read_reg8_data8(bus, i2c_addr, adc_reg);
    if(adc_val < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, adc_reg);
        return -1;
    }

    *current = (float)adc_val * 0.005; //mA
    return ret;
}

static int32_t mpq5864_read_register(deserial_info_t *const desInfo,
                           uint32_t const bus,
                           uint32_t const i2c_addr,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    uint8_t status = 0;

    if((dataLength != 1) || (registerAddr > 0x15))
        return -1;

    status = camera_i2c_read_block_reg8(bus, i2c_addr, registerAddr, dataBuffer, dataLength);
    if(status < 0)
    {
        vin_err("read %d@0x%x reg 0x%x fail!!!\n", bus, i2c_addr, registerAddr);
        return -1;
    }

    return status;
}

static int32_t mpq5864_write_register(deserial_info_t *const desInfo,
                            uint32_t const bus,
                            uint32_t const i2c_addr,
                            uint16_t const registerAddr,
                            uint16_t const dataLength,
                            uint8_t *const dataBuffer)
{
    uint8_t status;
    deserial_pipe_info_t epipe_info;
    maxdes_ops_t *maxops;
    int32_t lock_timeout;

    (void)memset((void *)&epipe_info, 0, sizeof(epipe_info));
    maxops = DESERIAL_MAXOPS(desInfo);

    if (maxops->get_pipe_info)
    (void)maxops->get_pipe_info(desInfo, &epipe_info);
    lock_timeout = epipe_info.pipe_num * 200 - 100;


    if((dataLength != 1) || (registerAddr > 0x15))
        return -1;

    if((registerAddr <= POC_CH_CONTROL_REG) && (registerAddr + dataLength - 1 >= POC_CH_CONTROL_REG))
    {
        status = hb_vin_i2c_try_lock(bus, lock_timeout);
        if (status < 0)
            return -1;
    }
    status = camera_i2c_write_block_reg8(bus, i2c_addr, registerAddr, dataBuffer, dataLength);
    if(status < 0)
    {
        vin_err("write %d@0x%x reg 0x%x = 0x%x fail!!!\n", bus, i2c_addr, registerAddr, status);
        if((registerAddr <= POC_CH_CONTROL_REG) && (registerAddr + dataLength -1 >= POC_CH_CONTROL_REG))
        {
            hb_vin_i2c_unlock(bus);
        }
        return -1;
    }

    if((registerAddr <= POC_CH_CONTROL_REG) && (registerAddr + dataLength -1 >= POC_CH_CONTROL_REG))
    {
        hb_vin_i2c_unlock(bus);
    }
    return status;
}

power_switch_ops mpq5864_ops = {
    .link_power_on = mpq5864_link_power_on,
    .link_power_off = mpq5864_link_power_off,
    .read_channel_poc_state = mpq5864_read_channel_poc_state,
    .read_channel_poc_voltage = mpq5864_read_channel_poc_voltage,
    .read_link_poc_current = mpq5864_read_link_poc_current,
    .read_poc_register = mpq5864_read_register,
    .write_poc_register = mpq5864_write_register,
};
