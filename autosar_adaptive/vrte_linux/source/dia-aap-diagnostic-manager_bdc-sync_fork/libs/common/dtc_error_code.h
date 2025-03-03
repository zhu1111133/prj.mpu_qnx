//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef ARA_DIAG_COMMON_INCLUDE_COMMON_DTC_ERROR_CODE_H_
#define ARA_DIAG_COMMON_INCLUDE_COMMON_DTC_ERROR_CODE_H_

#include <cstdint>

namespace ara {
namespace diag {

/// @brief Enumerator with error codes that can be returned from DEM when clearing a dtc.
/// This enum is needed in addition to the UDS return code and the ClearFailedReasonType return code
/// which are used for the 0x14 ClearDTC UDS request and the ClearDTC DEM service respectively.
/// The reason is that both existing enums cover different cases not fully supported by one or the other.
/// Therefore, this enum is introduced to map all conditions to the two existing enums.
enum class ClearDtcErrorCode : uint8_t {
    kSuccessful = 0x00,
    kFailed = 0x03,
    kBusy = 0x05,
    kMemoryError = 0x06,
    kWrongDtc = 0x08,
    kWrongDtcOrigin = 0x09,
    kClearNotAllowed = 0x0A
};

enum class InitMonitorReasonType : uint8_t {
    kPassed 				= 0x00, 
    kFailed 				= 0x01
};

}  // namespace diag
}  // namespace ara

#endif  // ARA_DIAG_COMMON_INCLUDE_COMMON_DTC_ERROR_CODE_H_
