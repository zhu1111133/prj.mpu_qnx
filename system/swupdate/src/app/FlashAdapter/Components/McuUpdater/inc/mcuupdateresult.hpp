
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

/// @file src/app/FlashAdapter/Components/McuUpdater/inc/mcuupdateresult.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef MCU_UPDATER_MCU_UPDATE_RESULT_HPP__
#define MCU_UPDATER_MCU_UPDATE_RESULT_HPP__

#include <iostream>
#include <iterator>
#include <vector>

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using McuUpdateFlag = enum class MMcuUpdateFlagDef : UInt16 {
    MCU_UDPATE_SUCCESSED_FLAG = 0x0100,
    MCU_UPDATE_TIMEOUT_FLAG = 0x0200,
    MCU_UDPATE_FAILED_FLAG = 0x0400,
};

using McuUpdateSteps = enum class McuUpdateStepsDef : UInt8 {
    MCU_UPDATE_SESSION_CONTROL = 0x01uL,
    MCU_UPDATE_SECURITY_ACCESS_2711 = 0x02uL,
    MCU_UPDATE_SECURITY_ACCESS_2712 = 0x03uL,
    MCU_UPDATE_WRITE_FINGERPRINT = 0x04uL,
    MCU_UPDATE_GET_PKG_FILE = 0x05uL,
    MCU_UPDATE_ERASE_MEMORY = 0x06uL,
    MCU_UPDATE_REQUEST_DOWNLOAD = 0x07uL,
    MCU_UPDATE_TRANSFER_DATA = 0x08uL,
    MCU_UPDATE_REQUEST_EXIT = 0x09uL,
    MCU_UPDATE_SIGN_VERIFY = 0x0AuL,
    MCU_UPDATE_PROGRAM_DEPEND_CHECK = 0x0BuL,
    MCU_UPDATE_ALL_END = 0x0CuL,
    MCU_UPDATE_UNKOW_RESULT = 0x0DuL,
};

using McuUpdateStatus = enum class McuUpdateStatusDef : UInt16 {
    MCU_UPDATE_SESSION_CONTROL_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SESSION_CONTROL),
    MCU_UPDATE_SESSION_CONTROL_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SESSION_CONTROL),
    MCU_UPDATE_SECURITY_ACCESS_2711_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SECURITY_ACCESS_2711),
    MCU_UPDATE_SECURITY_ACCESS_2711_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SECURITY_ACCESS_2711),
    MCU_UPDATE_SECURITY_ACCESS_2712_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SECURITY_ACCESS_2712),
    MCU_UPDATE_SECURITY_ACCESS_2712_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SECURITY_ACCESS_2712),
    MCU_UPDATE_WRITE_FINGERPRINT_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_WRITE_FINGERPRINT),
    MCU_UPDATE_WRITE_FINGERPRINT_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_WRITE_FINGERPRINT),
    MCU_UPDATE_GET_PKG_FILE_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_GET_PKG_FILE),
    MCU_UPDATE_ERASE_MEMORY_FAILED_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_ERASE_MEMORY),
    MCU_UPDATE_ERASE_MEMORY_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_ERASE_MEMORY),
    MCU_UPDATE_REQUEST_DOWNLOAD_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_REQUEST_DOWNLOAD),
    MCU_UPDATE_REQUEST_DOWNLOAD_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_REQUEST_DOWNLOAD),
    MCU_UPDATE_TRANSFER_DATA_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_TRANSFER_DATA),
    MCU_UPDATE_TRANSFER_DATA_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_TRANSFER_DATA),
    MCU_UPDATE_REQUEST_EXIT_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_REQUEST_EXIT),
    MCU_UPDATE_REQUEST_EXIT_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_REQUEST_EXIT),
    MCU_UPDATE_SIGN_VERIFY_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SIGN_VERIFY),
    MCU_UPDATE_SIGN_VERIFY_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_SIGN_VERIFY),
    MCU_UPDATE_PROGRAM_DEPEND_CHECK_TIMEOUT =
        static_cast<UInt16>(McuUpdateFlag::MCU_UPDATE_TIMEOUT_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_PROGRAM_DEPEND_CHECK),
    MCU_UPDATE_PROGRAM_DEPEND_CHECK_FAILED =
        static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_FAILED_FLAG) |
        static_cast<UInt8>(McuUpdateSteps::MCU_UPDATE_PROGRAM_DEPEND_CHECK),
    MCU_UPDATE_SUCCESSED = static_cast<UInt16>(McuUpdateFlag::MCU_UDPATE_SUCCESSED_FLAG) |
                           static_cast<UInt8>(McuUpdateStepsDef::MCU_UPDATE_ALL_END),
};

using McuUpdateResult = enum class McuUpdateResultDef : UInt8 {
    MCU_UPDATE_RESULT_SUCCESSED = 0x00UL,
    MCU_UPDATE_RESULT_RETRY = 0x01UL,
    MCU_UPDATE_RESULT_FAILED = 0x02UL,
    MCU_UPDATE_RESULT_UNKOWN = 0x03UL,
};

using McuUpdateType = enum class McuUpdateTypeDef : UInt8 {
    MCU_UPDATE_NORMAL = 0x00UL,
    MCU_UPDATE_REVERT = 0x01UL,
    MCU_UPDATE_UNKOWN = 0x02UL,
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_MCU_UPDATE_RESULT_HPP__
