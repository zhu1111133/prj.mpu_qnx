//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ProcessStateClientErrc.hpp
/// @brief     Enum class used by the EXM-PHM API interface
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

// WARNING: This dummy header is to be removed from this repository after EXM package for these headers are available.

#ifndef _PROCESS_STATE_CLIENT_ERROR_CODES_HPP_INCLUDED
#define _PROCESS_STATE_CLIENT_ERROR_CODES_HPP_INCLUDED
#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"

namespace xaap
{
namespace exm
{
namespace psc
{

/// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100150}@tracestatus{draft}
/// @brief Defines an enumeration class for the Process State Client error codes.
enum class ProcessStateClientErrc : ara::core::ErrorDomain::CodeType
{
    kGeneralError = 1,        /**< Some unspecified error occurred */
    kCommunicationError = 2,  /**< Communication error occurred */
    kNoPosixProcess = 3,      /**< No more PosixProcess to read */
    kPosixProcessOverflow = 4 /**< No more memory space for writing new PosixProcesses */
};

/// Added following function by PHM for build workaround
constexpr ara::core::ErrorCode MakeErrorCode(ProcessStateClientErrc code,
                                             ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), ara::core::GetCoreErrorDomain(),
                                data);
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap

#endif
