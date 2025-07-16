//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      statemanagementerrors_error_domain.hpp
/// @brief     Application error defininitions
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef STATEMANAGEMENTERRORS_ERROR_DOMAIN_HPP_INCLUDED
#define STATEMANAGEMENTERRORS_ERROR_DOMAIN_HPP_INCLUDED

#include "ara/core/error_domain.h"
#include "ara/core/exception.h"
namespace ara 
{
namespace sm 
{

// Error condition enumeration
enum class StateManagementErrorsErrc : ara::core::ErrorDomain::CodeType
{
    kRejected                         = 5,
    kVerifyFailed                     = 6,
    kPrepareFailed                    = 7,
    kRollbackFailed                   = 8,
    kNotAllowedMultipleUpdateSessions = 9,
    kInvalidValue                     = 10,
    kTransitionNotAllowed             = 11,
    kRecoveryTransitionOngoing        = 12,
    kTransitionFailed                 = 13,
    kCanceled                         = 14,
    kUpdateInProgress                 = 15
};

// Exception base class for this error domain
class StateManagementErrorsException : public ara::core::Exception
{
public:
    explicit StateManagementErrorsException(ara::core::ErrorCode err) noexcept
        : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class StateManagementErrorsErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 1002;

public:
    // Type aliases
    using Errc      = StateManagementErrorsErrc;
    using Exception = StateManagementErrorsException;

    // Default constructor
    constexpr StateManagementErrorsErrorDomain() noexcept
        : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "StateManagementErrors";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const  code = static_cast<Errc>(errorCode);
        switch (code)
        {
        case Errc::kRejected:
            return "DemoApplicationError ErrorCode: Errc::kRejected";
        case Errc::kVerifyFailed:
            return "DemoApplicationError ErrorCode: Errc::kVerifyFailed";
        case Errc::kPrepareFailed:
            return "DemoApplicationError ErrorCode: Errc::kPrepareFailed";
        case Errc::kRollbackFailed:
            return "DemoApplicationError ErrorCode: Errc::kRollbackFailed";
        case Errc::kNotAllowedMultipleUpdateSessions:
            return "DemoApplicationError ErrorCode: Errc::kNotAllowedMultipleUpdateSessions";
        case Errc::kInvalidValue:
            return "DemoApplicationError ErrorCode: Errc::kInvalidValue";
        case Errc::kTransitionNotAllowed:
            return "DemoApplicationError ErrorCode: Errc::kTransitionNotAllowed";
        case Errc::kRecoveryTransitionOngoing:
            return "DemoApplicationError ErrorCode: Errc::kRecoveryTransitionOngoing";
        case Errc::kTransitionFailed:
            return "DemoApplicationError ErrorCode: Errc::kTransitionFailed";
        case Errc::kCanceled:
            return "DemoApplicationError ErrorCode: Errc::kCanceled";
        case Errc::kUpdateInProgress:
            return "DemoApplicationError ErrorCode: Errc::kUpdateInProgress";
        default:
            return "Unknown error";
        }
    }

    // Throw exception based on the error code if exceptions are supported
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

// Global single instance of StateManagementErrorsErrorDomain
namespace internal
{
constexpr StateManagementErrorsErrorDomain g_StateManagementErrorsErrorDomain;
}

// Get reference to global StateManagementErrorsErrorDomain
constexpr ara::core::ErrorDomain const& GetStateManagementErrorsErrorDomain() noexcept
{
    return internal::g_StateManagementErrorsErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(StateManagementErrorsErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetStateManagementErrorsErrorDomain(), data);
}

} // namespace sm
} // namespace ara

#endif  // end of STATEMANAGEMENTERRORS_ERROR_DOMAIN_HPP_INCLUDED
