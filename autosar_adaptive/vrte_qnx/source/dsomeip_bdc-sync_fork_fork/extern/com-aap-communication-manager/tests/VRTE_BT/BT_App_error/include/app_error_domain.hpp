/// @copyright : 2023 ETAS GmbH. All rights reserved.

#ifndef APP_ERROR_DOMAIN_HPP
#define APP_ERROR_DOMAIN_HPP

#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace com
{
namespace testing
{
namespace bt
{
namespace app_error
{
// Error condition enumeration
enum class AppErrc : ara::core::ErrorDomain::CodeType
{
    kErrorBad   = 101,
    kErrorWorse = 102
};

// Exception base class for this error domain
class AppException : public ara::core::Exception
{
public:
    explicit AppException(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class AppErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 42;

public:
    // Type aliases
    using Errc      = AppErrc;
    using Exception = AppException;

    // Default constructor
    constexpr AppErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "App";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::kErrorBad:
            returnMessage = "This error is bad";
            break;
        case Errc::kErrorWorse:
            returnMessage = "This error is worse";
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

// Global single instance of AppErrorDomain
namespace internal
{
constexpr AppErrorDomain g_AppErrorDomain;
}

// Get reference to global AppErrorDomain
constexpr ara::core::ErrorDomain const& GetAppErrorDomain() noexcept
{
    return internal::g_AppErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(AppErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetAppErrorDomain(), data);
}

} // namespace app_error
} // namespace bt
} // namespace testing
} // namespace com
#endif
