#ifndef __SECURITY_APP_RPMB_KEYINJECTION_HPP__
#define __SECURITY_APP_RPMB_KEYINJECTION_HPP__

#include <cstdint>
#include <sstream>
#include <iomanip>
#include <memory>
#include <map>
#include <vector>
#include <tuple>
#include <cstring>

#ifdef SUPPORT_CHIP_J6E

#endif
namespace security_app {


//--KEY_IDX--||--KEY_LEN--||----KEY_VALUE
//--1 byte --||---2 byte--||--<key len>byte

#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"

class KeyInjectHandle {

 public:
    KeyInjectHandle();
    ~KeyInjectHandle() = default;

    /// @brief Internal interface of inject key into rpmb.
    /// @return 0x00 on success and error value on failure.

    uint8_t InitKeyInjection(uint8* f_key_payload)
    uint8_t InjectKeyIntoRPMB(uint8_t* key_payload, uint8_t key_size)
    };
} // namespace security_app 
#endif // __SECURITY_APP_RPMB_KEYINJECTION_HPP__