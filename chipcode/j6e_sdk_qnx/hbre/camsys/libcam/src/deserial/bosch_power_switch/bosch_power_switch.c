/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)     "[bosch_power_swicth]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include <math.h>


#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "bosch_power_switch.h"
#include "hb_vin.h"
#include "mqp5864.h"

static power_switch_ops *poc_ops = &mpq5864_ops;

static int32_t link_power_on(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;

    if(poc_ops == NULL && poc_ops->link_power_on == NULL)
    {
        vin_err("not support link power on\n");
        return -1;
    }
    poc_ops->link_power_on(deserial_if, bus, i2c_addr, link_mask);
    vin_info("link_power_on deserial_info: %u %u, mask:0x%x\n", deserial_if->index, i2c_addr, link_mask);

    return ret;
}


static int32_t link_power_off(deserial_info_t *const deserial_if, uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;

    if(poc_ops == NULL && poc_ops->link_power_off == NULL)
    {
        vin_err("not support link power off\n");
        return -1;
    }
    poc_ops->link_power_off(deserial_if, bus, i2c_addr, link_mask);
    vin_info("link_power_off deserial_info: %u %u, mask:0x%x\n", deserial_if->index, i2c_addr, link_mask);

    return ret;
}

static int read_channel_poc_state(deserial_info_t *const deserial_if, PSChannelState *const state, uint32_t bus,
                                uint8_t i2c_addr)
{
    int ret = 0;

    if(poc_ops == NULL && poc_ops->read_channel_poc_state == NULL)
    {
        vin_err("not support get poc voltage\n");
        return -1;
    }
    poc_ops->read_channel_poc_state(deserial_if, state, bus, i2c_addr);
    return ret;
}

static int32_t read_channel_poc_voltage(deserial_info_t *const deserial_if, ChannelVoltageCurrentValue *const value,
                                    uint32_t bus, uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;

    if(poc_ops == NULL && poc_ops->read_channel_poc_voltage == NULL)
    {
        vin_err("not support get poc voltage\n");
        return -1;
    }
    poc_ops->read_channel_poc_voltage(deserial_if, value, bus, i2c_addr, link_mask);
    return ret;
}

static int32_t read_link_poc_current(deserial_info_t *const deserial_if, float *const current, uint32_t bus,
                            uint8_t i2c_addr, uint8_t link_mask)
{
    int ret = 0;

    if(poc_ops == NULL && poc_ops->read_link_poc_current == NULL)
    {
        vin_err("not support get poc current\n");
        ret = -1;
    }
    poc_ops->read_link_poc_current(deserial_if, current, bus, i2c_addr, link_mask);
    return ret;
}

static int32_t read_poc_register(deserial_info_t *const desInfo,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int ret = 0;
    uint32_t poc_addr;
    uint32_t bus = desInfo->bus_num;

    if (desInfo->poc_addr != INVALID_POC_ADDR) {
        poc_addr = desInfo->poc_addr ? desInfo->poc_addr : POC_ADDR_DEFT;
    } else{
        vin_err("no action required for poc\n");
        return -1;
    }

    if(poc_ops == NULL && poc_ops->read_poc_register == NULL)
    {
        vin_err("not support read poc register\n");
        return -1;
    }
    poc_ops->read_poc_register(desInfo, bus, poc_addr, registerAddr, dataLength, dataBuffer);
    return ret;
}

static int32_t write_poc_register(deserial_info_t *const desInfo,
                            uint16_t const registerAddr,
                            uint16_t const dataLength,
                            uint8_t *const dataBuffer)
{
    int ret = 0;
    uint32_t poc_addr;
    uint32_t bus = desInfo->bus_num;

    if (desInfo->poc_addr != INVALID_POC_ADDR) {
        poc_addr = desInfo->poc_addr ? desInfo->poc_addr : POC_ADDR_DEFT;
    } else{
        vin_err("no action required for poc\n");
        return -1;
    }

    if(poc_ops == NULL && poc_ops->write_poc_register == NULL)
    {
        vin_err("not support write poc register\n");
        return -1;
    }
    poc_ops->write_poc_register(desInfo, bus, poc_addr, registerAddr, dataLength, dataBuffer);
    return ret;
}

int32_t bosch_do_poc_command(deserial_info_t *const des_if, int32_t const link, uint8_t const cmd_type, void *const data)
{
    int32_t ret = RET_OK;
    uint32_t poc_addr, poc_map;
    uint8_t poc_mask;
    uint32_t bus = des_if->bus_num;

    if (des_if->poc_addr != INVALID_POC_ADDR) {
        poc_addr = des_if->poc_addr ? des_if->poc_addr : POC_ADDR_DEFT;
        poc_map = des_if->poc_map ? des_if->poc_map : POC_MAP_DEFT;
        poc_mask = POC_MASK(poc_map, link);
    } else{
        vin_err("no action required for poc\n");
        return -1;
    }

    switch (cmd_type) {
        case CMD_GET_VOLTAGE_CURRENT:
        {
            if(data == NULL) {
                return -1;
            }
            ChannelVoltageCurrentValue *p = (ChannelVoltageCurrentValue*)data;
            ret = read_channel_poc_voltage(des_if, p, bus, poc_addr, poc_mask);
            ret |= read_link_poc_current(des_if, &(p->outch_values.link_current), bus, poc_addr, poc_mask);
            break;
        }
        case CMD_GET_CHANNEL_STATE:
        {
            if(data == NULL) {
                return -1;
            }
            PSChannelState *P = (PSChannelState *)data;
            ret = read_channel_poc_state(des_if, P, bus, poc_addr);
            break;
        }
        case CMD_GET_POC_REGISTER:
        {
            if(data == NULL) {
                return -1;
            }
            PocAccessControl *P = (PocAccessControl *)data;
            ret = read_poc_register(des_if, P->registerAddr, P->dataLength, P->dataBuffer);
            break;
        }
        case CMD_SET_POC_REGISTER:
        {
            if(data == NULL) {
                return -1;
            }
            PocAccessControl *P = (PocAccessControl *)data;
            ret = write_poc_register(des_if, P->registerAddr, P->dataLength, P->dataBuffer);
            break;
        }
        case CMD_SET_CAMERA_POC_ON:
        {
            ret = link_power_on(des_if, bus, poc_addr, poc_mask);
            break;
        }
        case CMD_SET_CAMERA_POC_OFF:
        {
            ret = link_power_off(des_if, bus, poc_addr, poc_mask);
            break;
        }
        default:
            vin_info("Invalid POC Command\n");
            break;
    }

    return 0;
}
