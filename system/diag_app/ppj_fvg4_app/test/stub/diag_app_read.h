#ifndef DIAG_APP_READ_STUB_H_
#define DIAG_APP_READ_STUB_H_

#include "ara/core/instance_specifier.h"

namespace diagapp {

class MyReadWrite {
public:
    explicit MyReadWrite(const ara::core::StringView&) {}
    bool Offer() const { return true; }
};

class Read_OTA_Mode {
public:
    explicit Read_OTA_Mode(const ara::core::StringView&) {}
    bool Offer() const { return true; }
};

class Read_Active_Session {
public:
    explicit Read_Active_Session(const ara::core::StringView&) {}
    bool Offer() const { return true; }
};

} // namespace diagapp

#endif // DIAG_APP_READ_STUB_H_