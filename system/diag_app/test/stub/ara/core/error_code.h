#ifndef ARA_CORE_ERROR_CODE_H_
#define ARA_CORE_ERROR_CODE_H_

#include "error_domain.h" // Include the stub we just defined
#include <cstdint>

namespace ara {
namespace core {

// Forward declaration of the function to create an ErrorCode
template <typename EnumT>
constexpr ErrorCode MakeErrorCode(EnumT e, ErrorDomain::SupportDataType data) noexcept;

class ErrorCode {
public:
    template <typename EnumT>
    constexpr ErrorCode(EnumT e) noexcept
        : mValue(static_cast<ErrorDomain::CodeType>(e))
    {}

    // Add other constructors if needed by your code

private:
    ErrorDomain::CodeType mValue;
    // Other member variables would go here in a full implementation
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_ERROR_CODE_H_