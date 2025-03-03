/// @copyright : 2023 ETAS GmbH. All rights reserved.

#ifndef DOMAIN2_ERROR_DOMAIN_HPP
#define DOMAIN2_ERROR_DOMAIN_HPP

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
namespace domain2
{
// Error condition enumeration
enum class Domain2Errc : ara::core::ErrorDomain::CodeType
{
    error1Domain2 = 1,
    error2Domain2 = 2,
    error3Domain2 = 3
};

// Exception base class for this error domain
class Domain2Exception : public ara::core::Exception
{
public:
    explicit Domain2Exception(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class Domain2ErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 24;

public:
    // Type aliases
    using Errc      = Domain2Errc;
    using Exception = Domain2Exception;

    // Default constructor
    constexpr Domain2ErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "Domain2";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::error1Domain2:
            returnMessage = "First error";
            break;
        case Errc::error2Domain2:
            returnMessage = "Second error";
            break;
        case Errc::error3Domain2:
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

// Global single instance of Domain2ErrorDomain
namespace internal
{
constexpr Domain2ErrorDomain g_Domain2ErrorDomain;
}

// Get reference to global Domain2ErrorDomain
constexpr ara::core::ErrorDomain const& GetDomain2ErrorDomain() noexcept
{
    return internal::g_Domain2ErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(Domain2Errc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetDomain2ErrorDomain(), data);
}

} // namespace domain2
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
#endif
