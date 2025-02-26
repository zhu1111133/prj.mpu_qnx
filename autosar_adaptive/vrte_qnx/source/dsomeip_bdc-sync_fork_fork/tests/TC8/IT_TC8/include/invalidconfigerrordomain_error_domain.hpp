#ifndef INVALID_CONFIG_ERROR
#define INVALID_CONFIG_ERROR

#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

// Error condition enumeration
enum class InvalidConfigErrorDomainErrc : ara::core::ErrorDomain::CodeType
{
    InvalidConfigString = 105,
};

// Exception base class for this error domain
class InvalidConfigErrorDomainException : public ara::core::Exception
{
public:
    explicit InvalidConfigErrorDomainException(ara::core::ErrorCode err) noexcept : ara::core::Exception(err)
    {
    }
};

// ErrorDomain subclass
class InvalidConfigErrorDomainErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ara::core::ErrorDomain::IdType kId = 1000;

public:
    // Type aliases
    using Errc      = InvalidConfigErrorDomainErrc;
    using Exception = InvalidConfigErrorDomainException;

    // Default constructor
    constexpr InvalidConfigErrorDomainErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    // Get Shortname
    char const* Name() const noexcept override
    {
        return "InvalidConfigErrorDomain";
    }

    // Get Error message based on error condition
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code = static_cast<Errc>(errorCode);
        char const* returnMessage;
        switch (code)
        {
        case Errc::InvalidConfigString:
            returnMessage = "InvalidConfigString";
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

// Global single instance of InvalidConfigErrorDomainErrorDomain
namespace internal
{
constexpr InvalidConfigErrorDomainErrorDomain g_InvalidConfigErrorDomainErrorDomain;
}

// Get reference to global InvalidConfigErrorDomainErrorDomain
constexpr ara::core::ErrorDomain const& GetInvalidConfigErrorDomainErrorDomain() noexcept
{
    return internal::g_InvalidConfigErrorDomainErrorDomain;
}

// Global MakeErrorCode function overload. Not to be called directly. Used by ara::core::ErrorCode constructors
constexpr ara::core::ErrorCode MakeErrorCode(InvalidConfigErrorDomainErrc code,
                                             ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code),
                                GetInvalidConfigErrorDomainErrorDomain(),
                                data);
}
#endif
