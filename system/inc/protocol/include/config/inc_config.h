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

constexpr uint8_t CHAN_ID_INVALID      = 0x00;
constexpr uint8_t CHAN_ID_SYSTEM_STATE = 0x01;
constexpr uint8_t CHAN_ID_VEHICLE_DATA = 0x02;
constexpr uint8_t CHAN_ID_VEHICLE_SET  = 0x03;
constexpr uint8_t CHAN_ID_MCU_LOG      = 0x04;
constexpr uint8_t CHAN_ID_DIAGNOSTIC   = 0x05;
constexpr uint8_t CHAN_ID_FM           = 0x06;   //diag fault management
constexpr uint8_t CHAN_ID_SW_UPDATE    = 0x07;
constexpr uint8_t CHAN_ID_SAFETY       = 0x08;
constexpr uint8_t CHAN_ID_LIFE_CYCLE   = 0x09;
constexpr uint8_t CHAN_ID_THERMAL      = 0x0a;
constexpr uint8_t CHAN_ID_SYSTEM_INFO  = 0x0b;
constexpr uint8_t CHAN_ID_CAMERA_CTRL  = 0x0c;
constexpr uint8_t CHAN_ID_TIMING_SYNC  = 0x0d;
constexpr uint8_t CHAN_NAME_Doip_Route_Can = 0x0e;
constexpr uint8_t CHAN_ID_FCT          = 0x22;
constexpr uint8_t CHAN_ID_MAP_LOC      = 0x23;
constexpr uint8_t CHAN_ID_PARKING_SIT  = 0x24;
constexpr uint8_t CHAN_ID_PLANNING     = 0x25;
constexpr uint8_t CHAN_ID_SHADOW       = 0x26;
constexpr uint8_t CHAN_ID_LIPER        = 0x27;
constexpr uint8_t CHAN_ID_RADAR        = 0x28;
constexpr uint8_t CHAN_ID_AVM          = 0x29;
constexpr uint8_t CHAN_ID_DADDY        = 0x2A;
constexpr uint8_t CHAN_ID_CAN          = 0x2B;
constexpr uint8_t CHAN_ID_VFC          = 0x2C;
constexpr uint8_t CHAN_ID_PDC          = 0x30;
constexpr uint8_t CHAN_ID_LOOPBACK_TEST= 0x51;
constexpr uint8_t CHAN_ID_INC_INTERNAL = 0x52;
constexpr uint8_t TOTAL_CHANNEL_NUM    = (CHAN_ID_INC_INTERNAL - CHAN_ID_INVALID);


constexpr uint8_t TARGET_NODE_INVALID    = 0;
constexpr uint8_t TARGET_NODE_MASTER_SOC = 1;
constexpr uint8_t TARGET_NODE_MASTER_MCU = 2;
constexpr uint8_t TARGET_NODE_TC377      = 3;
constexpr uint8_t TARGET_NODE_NUM        = (TARGET_NODE_MASTER_MCU - TARGET_NODE_INVALID);

constexpr bool INC_DOWN  = true;
constexpr bool INC_UP    = false;
constexpr bool INC_SYNC  = true;
constexpr bool INC_ASYNC = false;

constexpr const char* UDP_LOOP_BACK_IP = "127.0.0.1";
constexpr uint16_t UDP_LOOP_BACK_PORT = 50007;

constexpr int32_t CH_ON = 1;
constexpr int32_t CH_OFF = 0;

constexpr uint8_t CH_DIRECTION_BOTH = 0;
constexpr uint8_t CH_DIRECTION_OUT = 1;
constexpr uint8_t CH_DIRECTION_IN = 2;

constexpr uint8_t CH_PRIORITY_0 = 0;
constexpr uint8_t CH_PRIORITY_1 = 1;
constexpr uint8_t CH_PRIORITY_2 = 2;

constexpr int32_t E2E_ON  = 1;
constexpr int32_t E2E_OFF = 0;

constexpr const  char* INC_DEFAULT_VER = "10";
const std::string INC_VER_V00 = "00";
const std::string INC_VER_V10 = "10";

constexpr uint16_t INVALID_PORT_NUM   = 0x0000;

constexpr int32_t MAX_CH_RESTORE_COUNT = 5;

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

}
}
#endif
