//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef APP_EXT_ERROR_DOMAIN_HPP
#define APP_EXT_ERROR_DOMAIN_HPP

#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace com
{
namespace testing
{
namespace bt
{
namespace app_error2
{
// Error condition enumeration
enum class AppExtErrc : ara::core::ErrorDomain::CodeType
{
    kErrorExtBad   = 201,
    kErrorExtWorse = 202
};

// Exception base class for this error domain
class AppExtException : public ara::core::Exception
{
public:
    explicit AppExtException(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class AppExtErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 205;

public:
    // Type aliases
    using Errc      = AppExtErrc;
    using Exception = AppExtException;

    // Default constructor
    constexpr AppExtErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "AppExt";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::kErrorExtBad:
            returnMessage = "This is a bad error from the error extensions";
            break;
        case Errc::kErrorExtWorse:
            returnMessage = "This is a worse error from the error extensions";
            break;
        default:
            returnMessage = "Unknown error";
            break;
        }
        return returnMessage;
    }

    // Throw exception based on the error code if exceptions are supported
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

// Global single instance of AppExtErrorDomain
namespace internal
{
constexpr AppExtErrorDomain g_AppExtErrorDomain;
}

// Get reference to global AppExtErrorDomain
constexpr ara::core::ErrorDomain const& GetAppExtErrorDomain() noexcept
{
    return internal::g_AppExtErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(AppExtErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetAppExtErrorDomain(), data);
}

} // namespace app_error2
} // namespace bt
} // namespace testing
} // namespace com

#endif
