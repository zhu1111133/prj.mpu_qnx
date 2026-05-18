#ifndef DIAG_APP_COMMUNICATIONCONTROL_STUB_H_
#define DIAG_APP_COMMUNICATIONCONTROL_STUB_H_

#include "ara/core/instance_specifier.h"

namespace diagapp {

class GenericCommunicationControlUdsServiceAppl {
public:
    explicit GenericCommunicationControlUdsServiceAppl(const ara::core::StringView&) {}
    bool Offer() const { return true; }
};

} // namespace diagapp

#endif // DIAG_APP_COMMUNICATIONCONTROL_STUB_H_
