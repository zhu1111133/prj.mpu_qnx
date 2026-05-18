#ifndef DIAG_APP_SECURE_ACCESS_STUB_H_
#define DIAG_APP_SECURE_ACCESS_STUB_H_

#include "ara/core/instance_specifier.h"

namespace ara {
namespace diag {
namespace swc1 {

class SecurityAccessAppl {
public:
    explicit SecurityAccessAppl(const ara::core::String&) {}
    bool Offer() const { return true; }
};

} // namespace swc1
} // namespace diag
} // namespace ara

#endif // DIAG_APP_SECURE_ACCESS_STUB_H_
