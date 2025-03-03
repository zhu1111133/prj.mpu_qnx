/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef INC_CONFIG_H
#define INC_CONFIG_H

#include <string>
#include <map>
#include <vector>
#include <mutex>
#include <chrono>

#include "ara/com/types.h"
#include "ara/log/logger.h"

// #include "inc_channel.h"

namespace platform {
namespace inc {

const uint8_t CHAN_ID_INVALID      = 0x00;
const uint8_t CHAN_ID_SYSTEM_STATE = 0x01;
const uint8_t CHAN_ID_VEHICLE_DATA = 0x02;
const uint8_t CHAN_ID_VEHICLE_SET  = 0x03;
const uint8_t CHAN_ID_MCU_LOG      = 0x04;
const uint8_t CHAN_ID_DIAGNOSTIC   = 0x05;
const uint8_t CHAN_ID_FM           = 0x06;   //diag fault management
const uint8_t CHAN_ID_SW_UPDATE    = 0x07;
const uint8_t CHAN_ID_SAFETY       = 0x08;
const uint8_t CHAN_ID_LIFE_CYCLE   = 0x09;
const uint8_t CHAN_ID_THERMAL      = 0x0a;
const uint8_t CHAN_ID_SYSTEM_INFO  = 0x0b;
const uint8_t CHAN_ID_CAMERA_CTRL  = 0x0c;
const uint8_t CHAN_ID_TIMING_SYNC  = 0x0d;
const uint8_t CHAN_ID_FCT          = 0x22;
const uint8_t CHAN_ID_MAP_LOC      = 0x23;
const uint8_t CHAN_ID_PARKING_SIT  = 0x24;
const uint8_t CHAN_ID_PLANNING     = 0x25;
const uint8_t CHAN_ID_SHADOW       = 0x26;
const uint8_t CHAN_ID_LIPER        = 0x27;
const uint8_t CHAN_ID_RADAR        = 0x28;
const uint8_t CHAN_ID_AVM          = 0x29;
const uint8_t CHAN_ID_DADDY        = 0x2A;
const uint8_t CHAN_ID_CAN          = 0x2B;
const uint8_t CHAN_ID_PDC          = 0x30;
const uint8_t CHAN_ID_LOOPBACK_TEST= 0x51;
const uint8_t CHAN_ID_INC_INTERNAL = 0x52;
const uint8_t TOTAL_CHANNEL_NUM    = (CHAN_ID_INC_INTERNAL - CHAN_ID_INVALID);


const uint8_t TARGET_NODE_INVALID    = 0;
const uint8_t TARGET_NODE_MASTER_SOC = 1;
const uint8_t TARGET_NODE_MASTER_MCU = 2;
const uint8_t TARGET_NODE_TC377      = 3;
const uint8_t TARGET_NODE_NUM        = (TARGET_NODE_MASTER_MCU - TARGET_NODE_INVALID);

const char* const UDP_LOOP_BACK_IP = "127.0.0.1";
const uint16_t UDP_LOOP_BACK_PORT = 50007;

const int32_t CH_ON = 1;
const int32_t CH_OFF = 0;

const uint8_t CH_DIRECTION_BOTH = 0;
const uint8_t CH_DIRECTION_OUT = 1;
const uint8_t CH_DIRECTION_IN = 2;

const uint8_t CH_PRIORITY_0 = 0;
const uint8_t CH_PRIORITY_1 = 1;
const uint8_t CH_PRIORITY_2 = 2;

const int32_t E2E_ON  = 1;
const int32_t E2E_OFF = 0;

const char* const INC_DEFAULT_VER = "10";
const std::string INC_VER_V00 = "00";
const std::string INC_VER_V10 = "10";

const uint16_t INVALID_PORT_NUM   = 0x0000;

const int32_t MAX_CH_RESTORE_COUNT = 5;

typedef struct
{
    std::string ch_name;
    uint8_t     ch_id;
    std::string svc_identifier;
    bool        ch_on;
} BasicChannelSetT;

typedef struct 
{
    std::string node_name;
    uint8_t     node_id;
    std::string ip;
    uint16_t    port1; /* UDP port */
    uint16_t    port2;
} BasicNodeSetT;

typedef struct
{
    std::string       ch_name;
    std::string       service_identifier;
    uint8_t           ch_id;
    uint8_t           ch_priority; //not used
    uint8_t           ch_direction;
    uint8_t           support_e2e;
    bool              ch_onoff;
    int32_t               ch_status; //totoal
    int32_t               ch_status_master_mcu;
    int32_t               ch_restore_cnt_master_mcu;
    int32_t               ch_status_slave_mcu;
    int32_t               ch_restore_cnt_slave_mcu;
} ChannelConfigT;

typedef struct
{
    std::string       node_name;
    std::string       node_ip;
    uint16_t          udp_aasync_srv_port;
    uint16_t          udp_sssync_srv_port;
} NodeConfigT;


}
}
#endif
