//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/err/ucm_error_codes.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__UCM_ERROR_CODES_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__UCM_ERROR_CODES_H_

#include "ucm/lib/err/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

enum class UCMCode : value_type
{
    kSuccess,          ///< Success
    kFailure,          ///< Failure
    kPending,          ///< Operation pending execution
    kTimeout,          ///< Timeout
    kService,          ///< Service unavailable
    kMissing,          ///< A required component was not found
    kWorking,          ///< An operation is already underway
    kOverflow,         ///< Overflow during arithmetic operation
    kMismatch,         ///< Mismatch between the request and response
    kInternal,         ///< Internal error
    kExternal,         ///< External error
    kDuplicate,        ///< A unique component is already created/registered
    kInvalidState,     ///< Invalid State
    kNoSlotSpace,      ///< No available slots left
    kNoBuffSpace,      ///< No space in the designated buffer
    kNoFileSpace,      ///< No space in the designated file/filesystem
    kInconsistent,     ///< Inconsistent data in file or memory
    kBadArgument,      ///< Bad arguments passed to a function
    kNotInitialized,   ///< Not initialized
    kInvalidChecksum,  ///< Checksum validation failed
};

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__UCM_ERROR_CODES_H_
