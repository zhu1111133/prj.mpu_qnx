#ifndef SECURITY_APP_RPMB_KEYINJECTION_HPP_
#define SECURITY_APP_RPMB_KEYINJECTION_HPP_

#include <cstdint>
#include <string>
#ifdef __cplusplus
extern "C" {
#endif
//ipc header files 
#include "hb_ipcf_hal.h"
#ifdef __cplusplus
}
#endif

namespace security_app {

// Prefix for secure storage file paths
#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"

// Class to handle RPMB key injection operations
class KeyInjectHandle {
 public:
    // Return values for RPMB key injection operations
    enum class E_rpmb_keyinject_ret_value : uint8_t
    {
        E_RESP_OK = 0x00,             // Operation successful
        E_KEYID_INVALID = 0x01,       // Invalid key ID
        E_KEY_TYPE_INVALID = 0x02,    // Invalid key type
        E_RESP_GENERAL_ERROR = 0x03,  // General error
        E_RPMB_ERR_GENERIC = 0x04,    // Generic RPMB error
        E_RPMB_PARAM_ERROR = 0x05,    // Parameter error
        E_RPMB_KEYPATH_ERROR = 0X06,  // Key path error
        E_RPMB_ERR_MALLOC = 0x07,     // Memory allocation error
        E_RPMB_ERR_FILEOPEN = 0x08,   // File open error
        E_RPMB_ERR_DELFILE = 0x09,    // File delete error
        E_RPMB_ERR_FILEWR = 0x0A,     // File write error
        E_RPMB_ERR_FILERD = 0x0B,     // File read error
        E_RPMB_ERR_FILENULL = 0x0C,   // Null file error
        E_RPMB_ERR_OLDFILE = 0x0D,    // Old file error
        E_RPMB_ERR_BADFILE = 0x0E,    // Bad file error
        E_RPMB_ERR_VERIFY = 0x0F,     // Verification error
        E_RPMB_ERR_ENCRYPT = 0x10,    // Encryption error
        E_RPMB_ERR_FILELCK = 0x11,    // File lock error
        E_RPMB_ERR_FILEUNLCK = 0x12,  // File unlock error
        E_RPMB_ERR_CIPHER = 0x13,     // Cipher error
        E_RPMB_ERR_HASH = 0x14,       // Hash error
        E_RESP_PENDING = 0x15,        // Operation pending
        E_RESP_NOT_OK = 0x16,        // Operation not successful
        E_RESP_AES_ENCRYPT_ERR = 0x17   // AES key encryption with KEK error
    };

    const uint8_t E_CONST_VALUE_ZERO {0x00}; // Constant for zero value
    uint8_t g_respRPMB; // Last response code
    uint16_t key_len;                      // Length of the key
    uint8_t keyid;                         // Key identifier

    // Set the result of key injection based on the result code
    E_rpmb_keyinject_ret_value InjectKeyResult(int64_t f_key_result);

    // Initialize key injection with the provided key payload
    uint8_t InitKeyInjection(uint8_t* f_key_payload);

    // Inject the key into RPMB with the given payload and size
    uint8_t InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size);

    // Inject the cert into RPMB with the given payload and size
    uint8_t InjectRootCertIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size, const std::string& key_file_name);

    // Subfunction 01 for key injection 
    uint8_t security_app_subfunc01(uint8_t* f_key_payload);

    // Main injection function that performs the key injection operation
    void security_app_injection(uint8_t* f_key_payload);

    // Subfunction 03 for key injection 
    uint8_t security_app_subfunc03() const;

    void ipc_send_keyinject(const uint8_t* data, uint32_t len, ipcfhal_chan_t* channel);
};

} // namespace security_app
#endif // SECURITY_APP_RPMB_KEYINJECTION_HPP_
