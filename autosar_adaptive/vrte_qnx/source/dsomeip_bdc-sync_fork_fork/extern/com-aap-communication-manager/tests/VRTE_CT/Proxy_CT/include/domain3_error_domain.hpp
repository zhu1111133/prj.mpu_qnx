/// @copyright : 2023 ETAS GmbH. All rights reserved.

#ifndef DOMAIN3_ERROR_DOMAIN_HPP
#define DOMAIN3_ERROR_DOMAIN_HPP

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
namespace domain3
{
// Error condition enumeration
enum class Domain3Errc : ara::core::ErrorDomain::CodeType
{
    error1Domain3 = 1,
    error2Domain3 = 2,
    error3Domain3 = 3
};

// Exception base class for this error domain
class Domain3Exception : public ara::core::Exception
{
public:
    explicit Domain3Exception(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class Domain3ErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 111;

public:
    // Type aliases
    using Errc      = Domain3Errc;
    using Exception = Domain3Exception;

    // Default constructor
    constexpr Domain3ErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "Domain3";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::error1Domain3:
            returnMessage = "First error";
            break;
        case Errc::error2Domain3:
            returnMessage = "Second error";
            break;
        case Errc::error3Domain3:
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

// Global single instance of Domain3ErrorDomain
namespace internal
{
constexpr Domain3ErrorDomain g_Domain3ErrorDomain;
}

// Get reference to global Domain3ErrorDomain
constexpr ara::core::ErrorDomain const& GetDomain3ErrorDomain() noexcept
{
    return internal::g_Domain3ErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(Domain3Errc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetDomain3ErrorDomain(), data);
}

} // namespace domain3
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
#endif
