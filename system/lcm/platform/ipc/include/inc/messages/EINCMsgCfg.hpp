
#ifndef EINC_MSG_ID_HPP_INCLUDED
#define EINC_MSG_ID_HPP_INCLUDED

#include <string>

namespace stm
{
namespace ipc
{

enum class EDomain: uint8_t
{
    MASTER_MCU = 0x02,
    SLAVE_MCU  = 0x04,
};

/* EMsgID = EMsgType + subid
            bit7-bit6  bit5-bit4-bit3-bit2-bit1-bit0
  00 ->  general message                 message id
  01 ->  soc request message to mcu      message id
  10 ->  mcu response message to soc     message id
*/
constexpr const uint8_t GENERAL_MESSAGE  = 0x0;
constexpr const uint8_t REQUEST_MESSAGE  = 0x1;
constexpr const uint8_t RESPONSE_MESSAGE  = 0x2;

enum class EMsgID : uint8_t
{
    GEL_MCU_HEART_BEAT      = (GENERAL_MESSAGE  << 6) | 0X00uL, //0x00
    GEL_DIAG_ACTIVE         = (GENERAL_MESSAGE  << 6) | 0x07uL, //0x07
    GEL_MCU_POWER_CNT       = (GENERAL_MESSAGE  << 6) | 0x08uL, //0x08
    // GEL_VOLTAGE_STATE       = (GENERAL_MESSAGE  << 6) | 0x09uL, //0x09

    GEL_MSOC_2_SSOC_FORWARD = (GENERAL_MESSAGE  << 6) | 0x16uL, //0x16 send to forwarder
    GEL_FORWARD_2_SSOC      = (GENERAL_MESSAGE  << 6) | 0x27uL, //0x27 forward to ssoc
    GEL_SSOC_2_MSOC_FORWARD = (GENERAL_MESSAGE  << 6) | 0x17uL, //0x17 send to forwarder
    GEL_FORWARD_2_MSOC      = (GENERAL_MESSAGE  << 6) | 0x26uL, //0x26 forward to msoc
    GEL_SOC_HEART_BEAT      = (GENERAL_MESSAGE  << 6) | 0x3FuL, //0x3F

    GEL_HOT_SWITCHED_SYS_MODE = (GENERAL_MESSAGE  << 6) | 0x28uL, //0x28 = 40 MCU sent
    // PIS_STS_MSG             = 0x1C,   // magic number
    // SYS_STS_MSG             = 0x1B,   // magic number

    REQ_SHUTDOWN_P1         = (REQUEST_MESSAGE  << 6) | 0x00uL, //0x40 = 64 MCU Request
    REQ_START_SYNC          = (REQUEST_MESSAGE  << 6) | 0x01uL, //0x41 = 65

    // REQ_MODE_SET            = (REQUEST_MESSAGE  << 6) | 0x02uL, //0x42 = 66
    // REQ_RESET               = (REQUEST_MESSAGE  << 6) | 0x03uL, //0x43 = 67
    // REQ_TO_SWUPDATE         = (REQUEST_MESSAGE  << 6) | 0x04uL, //0x44 = 68

    REQ_RCM                 = (REQUEST_MESSAGE  << 6) | 0x05uL, //0x45 = 69
    REQ_SHUTDOWN_P2         = (REQUEST_MESSAGE  << 6) | 0x06uL, //0x46 = 70 MCU Request
    REQ_SHUTDOWN_P1_DONE    = (REQUEST_MESSAGE  << 6) | 0x07uL, //0x47 = 71
    REQ_SHUTDOWN_P2_DONE    = (REQUEST_MESSAGE  << 6) | 0x08uL, //0x48 = 72

    // REQ_MODE_GET            = (REQUEST_MESSAGE  << 6) | 0x09uL, //0x49 = 73
    REQ_MODE_SET            = (REQUEST_MESSAGE  << 6) | 0x0BuL, //0x4B = 75
    REQ_RESET               = (REQUEST_MESSAGE  << 6) | 0x0CuL, //0x4C = 76
    REQ_MODE_GET            = (REQUEST_MESSAGE  << 6) | 0x0DuL, //0x4D = 77

    RSP_SHUTDOWN_P1         = (RESPONSE_MESSAGE << 6) | 0x00uL, //0x80 = 128 SOC Response
    RSP_START_SYNC          = (RESPONSE_MESSAGE << 6) | 0x01uL, //0x81 = 129

    // RSP_MODE_SET            = (RESPONSE_MESSAGE << 6) | 0x02uL, //0x82 = 130
    // RSP_RESET               = (RESPONSE_MESSAGE << 6) | 0x03uL, //0x83 = 131
    // RSP_TO_SWUPDATE         = (RESPONSE_MESSAGE << 6) | 0x04uL, //0x84 = 132
    // RSP_RCM                 = (RESPONSE_MESSAGE << 6) | 0x05uL, //0x85 = 133

    RSP_SHUTDOWN_P2         = (RESPONSE_MESSAGE << 6) | 0x06uL, //0x86 = 134 SOC Response
    RSP_SHUTDOWN_P1_DONE    = (RESPONSE_MESSAGE << 6) | 0x07uL, //0x87 = 135
    RSP_SHUTDOWN_P2_DONE    = (RESPONSE_MESSAGE << 6) | 0x08uL, //0x88 = 136

    // RSP_MODE_GET            = (RESPONSE_MESSAGE << 6) | 0x09uL, //0x89 = 137

    RSP_MODE_SET            = (RESPONSE_MESSAGE << 6) | 0x0BuL, //0x8B = 139
    RSP_RESET               = (RESPONSE_MESSAGE << 6) | 0x0CuL, //0x8C = 140
    RSP_MODE_GET            = (RESPONSE_MESSAGE << 6) | 0x0DuL, //0x8D = 141
};


// INFO: if msg is forwarding, don't forget to serialize the sub id
// Sample code:
// void ExtraSerialize(IFdbMsgBuilder &builder) override
// {
//     auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);
//     raw_builder.serializer()
//         << static_cast<uint8_t>(MessageId::XX)
//         ...
// }
#ifdef ECU_EP_MASTER
    static constexpr EMsgID g_forward_2_mmcu_sub_id{EMsgID::GEL_MSOC_2_SSOC_FORWARD};
    static constexpr EMsgID g_forward_2_soc_sub_id{EMsgID::GEL_FORWARD_2_MSOC};
#else
    static constexpr EMsgID g_forward_2_mmcu_sub_id{EMsgID::GEL_SSOC_2_MSOC_FORWARD};
    static constexpr EMsgID g_forward_2_soc_sub_id{EMsgID::GEL_FORWARD_2_SSOC};
#endif

}  // namespace inc
}  // namespace stm

#endif
