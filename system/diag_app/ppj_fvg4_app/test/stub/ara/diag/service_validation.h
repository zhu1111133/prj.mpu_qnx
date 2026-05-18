#ifndef ARA_DIAG_SERVICE_VALIDATION_H_
#define ARA_DIAG_SERVICE_VALIDATION_H_

#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/span.h"
#include "ara/diag/meta_info.h"

namespace ara {
namespace diag {

enum class ConfirmationStatusType : std::uint8_t {
    kNone = 0U
};

class ServiceValidation {
public:
    explicit ServiceValidation(const ara::core::StringView&) {}
    virtual ~ServiceValidation() = default;

    bool Offer() const
    {
        return true;
    }

    virtual ara::core::Future<void> Validate(ara::core::Span<const std::uint8_t> requestData,
                                             const ara::diag::MetaInfo& metaInfo) = 0;

    virtual ara::core::Future<void> Confirmation(ara::diag::ConfirmationStatusType status,
                                                 const ara::diag::MetaInfo& metaInfo) = 0;
};

} // namespace diag
} // namespace ara

#endif // ARA_DIAG_SERVICE_VALIDATION_H_
