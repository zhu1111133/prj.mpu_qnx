#ifndef ARA_CORE_ERROR_CODE_H_
#define ARA_CORE_ERROR_CODE_H_

#include "error_domain.h" // This dependency is correct
#include <cstdint>

namespace ara {
namespace core {

// Define the class FIRST
class ErrorCode {
public:
    template <typename EnumT>
    constexpr ErrorCode(EnumT e) noexcept
        : mValue(static_cast<ErrorDomain::CodeType>(e))
    {}

private:
    ErrorDomain::CodeType mValue;
};

// NOW, declare the function that uses the class
template <typename EnumT>
constexpr ErrorCode MakeErrorCode(EnumT e, ErrorDomain::SupportDataType data) noexcept;

} // namespace core
} // namespace ara

#endif // ARA_CORE_ERROR_CODE_H_