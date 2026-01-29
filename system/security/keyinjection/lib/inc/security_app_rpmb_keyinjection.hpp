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

namespace security_app {


//--KEY_IDX--||--KEY_LEN--||----KEY_VALUE
//--1 byte --||---2 byte--||--<key len>byte

#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"

class KeyInjectHandle {

 public:

    enum class E_rpmb_keyinject_ret_value : int
    {
        E_RESP_OK = 0x00,
        E_KEYID_INVALID = 0x01,
        E_KEY_TYPE_INVALID = 0x02,
        E_RESP_GENERAL_ERROR = 0x03,
        E_RPMB_ERR_GENERIC = 0x04,
        E_RPMB_PARAM_ERROR = 0x05,
        E_RPMB_KEYPATH_ERROR = 0X06,
        E_RPMB_ERR_MALLOC = 0x07,
        E_RPMB_ERR_FILEOPEN = 0x08,
        E_RPMB_ERR_DELFILE = 0x09,
        E_RPMB_ERR_FILEWR = 0x0A,
        E_RPMB_ERR_FILERD = 0x0B,
        E_RPMB_ERR_FILENULL = 0x0C,
        E_RPMB_ERR_OLDFILE = 0x0D,
        E_RPMB_ERR_BADFILE = 0x0E,
        E_RPMB_ERR_VERIFY = 0x0F,
        E_RPMB_ERR_ENCRYPT = 0x10,
        E_RPMB_ERR_FILELCK = 0x11,
        E_RPMB_ERR_FILEUNLCK = 0x12,
        E_RPMB_ERR_CIPHER = 0x13,
        E_RPMB_ERR_HASH = 0x14,
        E_RESP_PENDING = 0x15,
        E_RESP_NOT_OK = 0x16
    };

    E_rpmb_keyinject_ret_value g_respRPMB = E_rpmb_keyinject_ret_value::E_RESP_PENDING;
    uint16_t key_len = 0;
    uint8_t keyid = 0;
    E_rpmb_keyinject_ret_value InjectKeyResult(int64_t f_key_result);
    int InitKeyInjection(uint8_t* f_key_payload);
    int InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size);
    int security_app_subfunc01(uint8_t* f_key_payload);
    int security_app_subfunc03();
    };
} // namespace security_app
#endif // __SECURITY_APP_RPMB_KEYINJECTION_HPP__