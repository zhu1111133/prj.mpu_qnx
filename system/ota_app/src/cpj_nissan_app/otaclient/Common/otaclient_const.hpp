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

/// @file         src/lib/app/otaclient_const.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENT_CONST_HPP
#define OTACLIENT_CONST_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
static constexpr UInt16 DID_INVALID_DID = 0x0000;
static constexpr UInt16 DID_BOOT_SOFTWARE_IDENTIFIER = 0xF180;
static constexpr UInt16 DID_SPARE_PART_NUMBER = 0xF187;
static constexpr UInt16 DID_ECU_SOFTWARE_VERION_NUMBER = 0xF189;
static constexpr UInt16 DID_ECU_HARDWARE_VERSION_NUMBER = 0xF089;
static constexpr UInt16 DID_LOGISTIC_SOFTWARE_PART_NUMBER = 0xF013;
static constexpr UInt16 DID_SUPPLIER_IDENTIFIER = 0xF18A;
static constexpr UInt16 DID_SERIAL_NUMBER = 0xF18C;
static constexpr UInt16 DID_VIN_DATA_IDENTIFIER = 0xF190;
static constexpr UInt16 DID_HASH_VALUE = 0xF162;

// ReadDataByIdentifier
static constexpr UInt16 DID_SOFTWARE_FINGERPRINT = 0xF184;
static constexpr UInt16 DID_CURRENT_RUNNING_PATITION_INFO = 0xF0F0;
static constexpr UInt16 DID_NUMBER_OF_PROGRAM_ATTEMPTS = 0xF0F1;
static constexpr UInt16 DID_INSTALLATION_PROGRESS = 0xF0F2;
static constexpr UInt16 DID_NUMBER_OF_PROGRAM_SUCCESS = 0xF0F3;
static constexpr UInt16 DID_SW_VERSION = 0x198D;

static constexpr UInt16 DID_F0A0_FOTA_STATUS = 0xF0A0;
static constexpr UInt16 DID_F0A1_RESUME_FLAG_AND_ADDRESS = 0xF0A1;
static constexpr UInt16 DID_F0A2_FLASH_MEMORY_BANK_NUMBER = 0xF0A2;

// Read&WriteDataByIdentifier
static constexpr UInt16 DID_DIGEST_FD01 = 0xFD01;

// File paths
static constexpr Char SW_VERSION_FILE_PATH[] = "/opt/version";

// DID size

static constexpr UInt8 DID_F0A0_SIZE = 1;
static constexpr UInt8 DID_F0A1_SIZE = 18;
static constexpr UInt8 DID_F0A2_SIZE = 1;
static constexpr UInt16 DID_FD01_SIZE = 32;

// Value tables
constexpr UInt8 DID_F0A2_BANK_A = 0x01;
constexpr UInt8 DID_F0A2_BANK_B = 0x02;
constexpr UInt64 F0A1_TECU_BIN_VAL = 0x544543552E62696EULL; // ASCII "TECU.bin" as big-endian UInt64


}  // namespace otaclient

// to prevent changes in common utils/app/commonconst.hpp, we put the common used const in otaclient_const.hpp
namespace ota_const
{
    const String VEHICLE_STATE = "VehState";
}  // namespace ota_const
}  // namespace bsw
}  // namespace bosch

#endif
