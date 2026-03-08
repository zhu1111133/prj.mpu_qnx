#ifndef ARA_CORE_ERROR_DOMAIN_H_
#define ARA_CORE_ERROR_DOMAIN_H_

#include <cstdint>

namespace ara {
namespace core {

class ErrorDomain {
public:
    using IdType = std::uint64_t;
    using CodeType = std::int32_t;
    using SupportDataType = std::int32_t;

    constexpr explicit ErrorDomain(IdType id) noexcept : mId(id) {}
    virtual ~ErrorDomain() = default;
    virtual const char* Name() const noexcept = 0;
    virtual const char* Message(CodeType errorCode) const noexcept = 0;

private:
    IdType mId;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_ERROR_DOMAIN_H_