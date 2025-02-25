
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/FlashAdapter/McuUpdater/inc/doipmessagedefine.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef MCU_UPDATER_DOIP_MESSAGE_DEFINE_HPP__
#define MCU_UPDATER_DOIP_MESSAGE_DEFINE_HPP__

#include <iostream>
#include <iterator>
#include <vector>

#include "typesdefine.hpp"

#define GET_BYTE0(x) (static_cast<UInt8>(((x) >> 0) & 0x000000ff))
#define GET_BYTE1(x) (static_cast<UInt8>(((x) >> 8) & 0x000000ff))
#define GET_BYTE2(x) (static_cast<UInt8>(((x) >> 16) & 0x000000ff))
#define GET_BYTE3(x) (static_cast<UInt8>(((x) >> 24) & 0x000000ff))

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
// doip version
constexpr UInt8 DOIP_PROTOCOL_VERSION_V2 = 0x02;
constexpr UInt8 DOIP_PROTOCOL_VERSION_V3 = 0x03;

// doip routing activation timeout
constexpr UInt32 DOIP_ROUTING_ACTIVATION_TIMEOUT = 2000;

// master mcu logical address
constexpr UInt16 MASTER_MCU_DOIP_LOGICAL_ADDRESS = 0x0021;

// slave mcu logical address
constexpr UInt16 SLAVE_MCU_DOIP_LOGICAL_ADDRESS = 0x0022;

// test(soc) logical address
constexpr UInt16 SOC_DOIP_LOGICAL_ADDRESS = 0x0e80;

// master mcu ip address
constexpr Char MASTER_MCU_IP_ADDRESS[] = "10.43.0.147";

// slave mcu ip address
constexpr Char SLAVE_MCU_IP_ADDRESS[] = "10.43.0.148";

// master soc ip address
constexpr Char SOC_IP_ADDRESS[] = "10.43.0.28";

// doip tcp port number
constexpr UInt16 DOIP_TCP_PORT_DATA = 13400;

// doip diagnostic message reponse message length
constexpr UInt8 DOIP_DIAG_MESSAGE_RESPONSE_PACKAGE_LEN = 13;

// mcu response diagnostic message payload length
constexpr UInt8 DOIP_DIAG_MESSAGE_PAYLOAD_LEN = 32;

// 2ef184 sn strings length
constexpr UInt8 FINGERPRINT_DATA_SN_STRINGS_LEN = 16;

// 2712 security access sec key length
constexpr UInt8 SECURITY_ACCESS_2712_SECKEY_LEN = 16;

// mcu memory address for 3101ff01
/* PRQA S 3604 EOF #RB_DEVIATION_PJ-W3_qacpp_3604 */
constexpr UInt32 MCU_UPDATE_MEMORY_ADDRESS = 0x800f0000;

// mcu memory size for 3101ff01
constexpr UInt32 MCU_UPDATE_MEMORY_SIZE = 0x00c60000;

// mcu udpate transfer data(36cmd) max len per package
constexpr UInt32 MCU_UPDATE_TRANSFER_DATA_MAX_LEN = 0x3FE0;

// P2 client timer reload value 60 ms
constexpr UInt32 P2_CLIENT_TIMEOUT = 600;

// P2 client timer reload value 5050 ms, need to be change to 5050
constexpr UInt32 P2_CLIENT_NEGATIVE_TIMEOUT = 6000;

// uds protocol transfer data retry count
constexpr UInt8 UDS_TRANSFER_DATA_RETRY_COUNT = 5;

// uds negative response id
constexpr UInt8 UDS_NEGATIVE_RESP_ID = 0x7F;

// uds negative reponse enhanced response time id
constexpr UInt8 UDS_NEGATIVE_RESP_ENHANCED_RESP_TIME = 0x78;

// uds negative reponse enhanced response time message len
constexpr UInt8 UDS_NEGATIVE_RESP_ENHANCED_RESP_TIME_LEN = 3;

// expect uds response data len
constexpr UInt8 UDS_REPONSE_EXPECT_DATA_LEN = 64;

// diag message header length
constexpr UInt8 DOIP_DIAG_MSG_HEADER_LEN = 12;

// for pre upgrade, the max retry count
constexpr UInt8 MCU_UPDATE_PRE_PROCES_MAX_RETRY_COUNTER = 9;

using UdsResponseType = enum class UdsResponseTypeDef : UInt8 {
    UDS_RESP_POSITIVE = 0x00uL,
    UDS_RESP_NEGATIVE = 0x01uL,
    UDS_RESP_TIMEOUT = 0x02uL,
    UDS_RESP_UNKOWN = 0x03uL,
};

using DoipDestMcuType = enum class DoipDestMcuTypeDef : UInt8 {
    DOIP_MASTER_MCU = 0x00uL,
    DOIP_SLAVE_MCU = 0x01uL,
};

// Eraseing Memory / 31 01 ff00 reponse value
using ErasingMemoryRes = enum class ErasingMemoryResDef : UInt8 {
    EM_SUCCESSED = 0x00uL,  // flash erasing successed
    EM_FAILED = 0x01uL,     // flash erasing failed
    EM_UNKOWN = 0x02uL,     // unkown value
};

// Security Signature Verification / 31 01 dd02 reponse value
using SecuritySignVerifyRes = enum class SecuritySignVerifyResDef : UInt8 {
    SSV_SUCCESSED = 0x00uL,          // security sign verify successed
    SSV_SUPPLIER_FAILED = 0x01uL,    // supplier sign verify failed
    SSV_OEM_FAILED = 0x02uL,         // oem sign verify failed
    SSV_KEYS_DO_NOT_EXIST = 0x03uL,  // keys do not exist
    SSV_UNKOWN = 0x04uL,             // unkown value
};

// Programming Dependency Check/ / 31 01 ff01 reponse value
using ProgramDependencyCheckRes =
    enum class ProgramDependencyCheckResDef : UInt8 {
        // check successed
        PDC_SUCCESSED = 0x00uL,

        // other failure cases
        PDC_OTHER_FAILURES = 0x01uL,

        // software and hardware are not compatible
        PDC_SF_HD_NOT_COMPATIBLE = 0x02uL,

        // software and configuration files are not compatible
        PDC_SF_CONFIG_NOT_COMPATIBLE = 0x03uL,

        // software and calibrated data are not compatible
        PDC_SF_CALI_NOT_COMPATIBLE = 0x04uL,

        // customized failure
        PDC_CUSTOM_FAILURES = 0x05uL,
    };

// doip diag message request data or header.
// pls reference to chery spec
// docs(Diagnostic_FBL_20220822_Input_ADCC_FBL_Diag_EEA5.0 ECU ...)
static const Vector<UInt8> kDiagSessionControlReqData{0x10, 0x02};
static const Vector<UInt8> kSecurityAccessReqData_2711{0x27, 0x11};
static const Vector<UInt8> kSecurityAccessReqData_2712{0x27, 0x12};
static const Vector<UInt8> kWriteFingerPrintReqData{0x2e, 0xf1, 0x84};
static const Vector<UInt8> kEraseMemoryReqData{0x31, 0x01, 0xff, 0x00, 0x44};
static const Vector<UInt8> kRequestDownloadReqData{0x34, 0x00, 0x44};
static const Vector<UInt8> kRequestTransferDataReqData{0x36};
static const Vector<UInt8> kRequestExitTransferReqData{0x37};
static const Vector<UInt8> kSecuritySignagureVerifyReqData{0x31, 0x01, 0xdd, 0x02};
static const Vector<UInt8> kProgramDependencyCheckReqData{0x31, 0x01, 0xff, 0x01};

// doip diag message ack data
static const Vector<UInt8> kDiagSessionControlAckData{0x50, 0x02};
static const Vector<UInt8> kSecurityAccessAckData_2711{0x67, 0x11};
static const Vector<UInt8> kSecurityAccessAckData_2712{0x67, 0x12};
static const Vector<UInt8> kWriteFingerPrintAckData{0x6e, 0xf1, 0x84};
static const Vector<UInt8> kEraseMemoryAckData{0x71, 0x01, 0xff, 0x00};
static const Vector<UInt8> kRequestDownloadAckData{0x74};
static const Vector<UInt8> kRequestTransferDataAckData{0x76};
static const Vector<UInt8> kRequestExitTransferAckData{0x77};
static const Vector<UInt8> kSecuritySignagureVerifyAckData{0x71, 0x01, 0xdd, 0x02};
static const Vector<UInt8> kProgramDependencyCheckAckData{0x71, 0x01, 0xff, 0x01};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_DOIP_MESSAGE_DEFINE_HPP__
