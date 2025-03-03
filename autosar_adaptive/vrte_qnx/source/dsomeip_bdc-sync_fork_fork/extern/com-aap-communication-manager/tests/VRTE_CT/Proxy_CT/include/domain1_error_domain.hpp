/// @copyright : 2023 ETAS GmbH. All rights reserved.

#ifndef DOMAIN1_ERROR_DOMAIN_HPP
#define DOMAIN1_ERROR_DOMAIN_HPP

#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace proxy
{
namespace domain1
{
// Error condition enumeration
enum class Domain1Errc : ara::core::ErrorDomain::CodeType
{
    error1Domain1 = 1,
    error2Domain1 = 2,
    error3Domain1 = 3
};

// Exception base class for this error domain
class Domain1Exception : public ara::core::Exception
{
public:
    explicit Domain1Exception(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class Domain1ErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 42;

public:
    // Type aliases
    using Errc      = Domain1Errc;
    using Exception = Domain1Exception;

    // Default constructor
    constexpr Domain1ErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "Domain1";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::error1Domain1:
            returnMessage = "First error";
            break;
        case Errc::error2Domain1:
            returnMessage = "Second error";
            break;
        case Errc::error3Domain1:
            returnMessage = "Third error";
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

// Global single instance of Domain1ErrorDomain
namespace internal
{
constexpr Domain1ErrorDomain g_Domain1ErrorDomain;
}

// Get reference to global Domain1ErrorDomain
constexpr ara::core::ErrorDomain const& GetDomain1ErrorDomain() noexcept
{
    return internal::g_Domain1ErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(Domain1Errc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetDomain1ErrorDomain(), data);
}

} // namespace domain1
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
#endif
