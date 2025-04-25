
#ifndef MESSAGE_INFO_HPP_INCLUDED
#define MESSAGE_INFO_HPP_INCLUDED

#include <vector>
#include <string>

#include "messages/EINCMsgCfg.hpp"
#include "msg_handler/MsgHandler_Enum.hpp"

namespace stm
{
namespace ipc
{

enum class MessageId : uint8_t
{
    SOC_HEART_BEAT,
    MCU_HEART_BEAT,
    DIAG_ACTIVE,
    MCU_POWER_CYCLE,

    RESET_REQ,
    RESET_RSP,

    SHUTDOWN_P1_REQ,
    SHUTDOWN_P1_RSP,
    SHUTDOWN_P2_REQ,
    SHUTDOWN_P2_RSP,
    SHUTDOWN_P1_DONE_REQ,
    SHUTDOWN_P1_DONE_RSP,
    GET_PROXY_MCU_MODE_REQ,
    GET_PROXY_MCU_MODE_RSP,
    SET_PROXY_MCU_MODE_REQ,
    SET_PROXY_MCU_MODE_RSP,
    SYSMODE_SET_REQ,
    SYSMODE_SET_RSP,
    SYSMODE_GET_REQ,
    SYSMODE_GET_RSP,
    HOT_SWITCHED_SYS_MODE,

    PEER_ECU_MODE_GET_REQ,
    PEER_ECU_MODE_GET_RSP,
    UPDATEING_PROVIDED_SOC_MODE_REQ,
    FOWARD_FROM_MMCU_MSG,

    START_UP_SYNC_MSG,
    START_UP_SYNC_RSP_MSG,

    RCM_REQ,
    REQ_TO_SWUPDATE_MSG,
    PLATFORM_START_SYNC
};

const std::vector<std::string> MESSAGE_ID_STRINGS
{
    "SOC_HEART_BEAT",
    "MCU_HEART_BEAT",
    "DIAG_ACTIVE",
    "MCU_POWER_CYCLE",

    "RESET_REQ",
    "RESET_RSP",

    "SHUTDOWN_P1_REQ",
    "SHUTDOWN_P1_RSP",
    "SHUTDOWN_P2_REQ",
    "SHUTDOWN_P2_RSP",
    "SHUTDOWN_P1_DONE_REQ",
    "SHUTDOWN_P1_DONE_RSP",
    "GET_PROXY_MCU_MODE_REQ",
    "GET_PROXY_MCU_MODE_RSP",
    "SET_PROXY_MCU_MODE_REQ",
    "SET_PROXY_MCU_MODE_RSP",
    "SYSMODE_SET_REQ",
    "SYSMODE_SET_RSP",
    "SYSMODE_GET_REQ",
    "SYSMODE_GET_RSP",
    "HOT_SWITCHED_SYS_MODE",

    "PEER_ECU_MODE_GET_REQ",
    "PEER_ECU_MODE_GET_RSP",
    "UPDATEING_PROVIDED_SOC_MODE_REQ",
    "FOWARD_FROM_MMCU_MSG",

    "START_UP_SYNC_MSG",
    "START_UP_SYNC_RSP_MSG",
    "REQ_TO_SWUPDATE_MSG",
    "PLATFORM_START_SYNC"
};

inline std::string toString(MessageId msg_id)
{
    const uint32_t index = static_cast<uint8_t>(msg_id);
    if (MESSAGE_ID_STRINGS.size() > index) {
        return MESSAGE_ID_STRINGS[index]; /*PRQA S 3534*/
    }
    return "UNKNOWN";
}

}  // namespace inc
}  // namespace stm

#endif
