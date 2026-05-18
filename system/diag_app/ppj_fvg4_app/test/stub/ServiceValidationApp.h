#ifndef SERVICE_VALIDATION_APP_STUB_H_
#define SERVICE_VALIDATION_APP_STUB_H_

#include "ara/core/instance_specifier.h"

namespace ara {
namespace diag {
namespace swc1 {

class ServiceValidationAppl {
public:
    explicit ServiceValidationAppl(const ara::core::StringView&) {}
    bool Offer() const { return true; }
};

} // namespace swc1
} // namespace diag
} // namespace ara

#endif // SERVICE_VALIDATION_APP_STUB_H_
