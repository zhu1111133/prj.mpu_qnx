#ifndef ARA_CORE_ERROR_CODE_H_
#define ARA_CORE_ERROR_CODE_H_

#include "error_domain.h" 
#include <cstdint>

namespace ara {
namespace core {

// Define the class FIRST
class ErrorCode {
public:
    ErrorCode() noexcept : mValue(0) {}

    template <typename EnumT>
    constexpr ErrorCode(EnumT e) noexcept
        : mValue(static_cast<ErrorDomain::CodeType>(e))
    {}

    constexpr ErrorDomain::CodeType SupportData() const noexcept
    {
        return mValue;
    }

    const char* Message() const noexcept
    {
        return "stub";
    }

private:
    ErrorDomain::CodeType mValue;
};

// NOW, declare the function that uses the class
template <typename EnumT>
constexpr ErrorCode MakeErrorCode(EnumT e, ErrorDomain::SupportDataType data) noexcept;

} // namespace core
} // namespace ara

#endif // ARA_CORE_ERROR_CODE_H_