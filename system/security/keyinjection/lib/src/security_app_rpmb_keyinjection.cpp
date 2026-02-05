#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>
#include <cstring>
#include <map>
#include <tuple>

#ifdef __cplusplus
extern "C" {
#endif
#include <hb_st_key_manager.h>
#ifdef __cplusplus
}
#endif

// Maximum key payload size (for ECDSA256 public key)
constexpr uint16_t KEY_PAYLOAD_SIZE = 181;

// Look Up Table for key id, key type and key size
const std::map<uint8_t, std::tuple<uint32_t, uint16_t, uint16_t>> KeyList = {
    {0x01, std::make_tuple(TEE_TYPE_AES, 16, 128)}, // OTA Encryption key
    {0x02, std::make_tuple(TEE_TYPE_ECDSA_PUBLIC_KEY, 178, 256)}, // OTA signature verification key
};

namespace security_app {

// Global variables for key id, key length, and last RPMB response
uint8_t keyid = 0;
uint16_t key_len = 0;
KeyInjectHandle::E_rpmb_keyinject_ret_value g_respRPMB = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_NOT_OK;

// Map result from key store API to internal return value
KeyInjectHandle::E_rpmb_keyinject_ret_value KeyInjectHandle::InjectKeyResult(int64_t f_key_result)
{
    using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;
    switch(f_key_result)
    {
        case HBST_STORE_ERR_GENERIC:   return RetVal::E_RPMB_ERR_GENERIC;
        case HBST_STORE_ERR_PARAM:     return RetVal::E_RPMB_PARAM_ERROR;
        case HBST_STORE_ERR_KEYPATH:   return RetVal::E_RPMB_KEYPATH_ERROR;
        case HBST_STORE_ERR_MALLOC:    return RetVal::E_RPMB_ERR_MALLOC;
        case HBST_STORE_ERR_FILEOPEN:  return RetVal::E_RPMB_ERR_FILEOPEN;
        case HBST_STORE_ERR_DELFILE:   return RetVal::E_RPMB_ERR_DELFILE;
        case HBST_STORE_ERR_FILEWR:    return RetVal::E_RPMB_ERR_FILEWR;
        case HBST_STORE_ERR_FILERD:    return RetVal::E_RPMB_KEYPATH_ERROR;
        case HBST_STORE_ERR_FILENULL:  return RetVal::E_RPMB_ERR_FILERD;
        case HBST_STORE_ERR_OLDFILE:   return RetVal::E_RPMB_ERR_OLDFILE;
        case HBST_STORE_ERR_BADFILE:   return RetVal::E_RPMB_ERR_BADFILE;
        case HBST_STORE_ERR_VERIFY:    return RetVal::E_RPMB_ERR_VERIFY;
        case HBST_STORE_ERR_ENCRYPT:   return RetVal::E_RPMB_ERR_ENCRYPT;
        case HBST_STORE_ERR_CIPHER:    return RetVal::E_RPMB_ERR_CIPHER;
        case HBST_STORE_ERR_HASH:      return RetVal::E_RPMB_ERR_HASH;
        case HBST_OK:                  return RetVal::E_RESP_OK;
        default:                       return RetVal::E_RESP_NOT_OK;
    }
}

// Initialize key injection process, validate payload and key parameters
int KeyInjectHandle::InitKeyInjection(uint8_t* f_key_payload) {
    std::cout << "Entering InitKeyInjection" << std::endl;
    if (!f_key_payload) return static_cast<int>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);

    // Extract key id and key length from payload
    keyid = f_key_payload[0];
    key_len = (static_cast<uint16_t>(f_key_payload[1]) << 8) | static_cast<uint16_t>(f_key_payload[2]);

    // Validate key id
    if (KeyList.find(keyid) == KeyList.end()) {
        std::cout << "keyid not ok" << std::endl;
        return static_cast<int>(E_rpmb_keyinject_ret_value::E_KEYID_INVALID);
    }
    // Validate key length
    if (key_len != std::get<1>(KeyList.at(keyid))) {
        std::cout << "key_len not ok" << std::endl;
        return static_cast<int>(E_rpmb_keyinject_ret_value::E_KEY_TYPE_INVALID);
    }

    // Initialize key store
    int64_t hb_res = hb_st_key_init(NULL, NULL);
    if (hb_res != HBST_OK) {
        std::cout << "hb_st_key_init not ok" << std::endl;
        return static_cast<int>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }

    // No need to copy the payload to a global buffer, just pass pointer offset
    return static_cast<int>(E_rpmb_keyinject_ret_value::E_RESP_OK);
}

// Inject key into RPMB secure storage
int KeyInjectHandle::InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size) {
    std::cout << "Entering InjectKeyIntoRPMB" << std::endl;
    // Compose key file name using key id
    std::string key_file_name = STORAGE_PREFIX + std::to_string(keyid);
    KeyInjectHandle::E_rpmb_keyinject_ret_value retVal = E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR;

    if (!f_key_payload) {
        return static_cast<int>(retVal);
    }

    // Allocate buffer for key metadata and payload
    hb_key_meta_data *key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) + f_key_size);
    if (!key_meta_data) {
        return static_cast<int>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
    }
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + f_key_size);
    // Fill key metadata fields
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_workspace = 0; // HSM
    key_meta_data->keydata_len = f_key_size;
    key_meta_data->data_type = 0;
    key_meta_data->key_type = std::get<0>(KeyList.at(keyid));
    key_meta_data->keysize = std::get<2>(KeyList.at(keyid));
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
    key_meta_data->key_st_type = (TEE_TYPE_AES == key_meta_data->key_type) ? 0b00001 : 0b00000;
    // Copy key payload
    memcpy(key_meta_data->payload, f_key_payload, f_key_size);

    // Store key in secure storage
    int64_t hb_res = hb_st_key_store(key_file_name.c_str(), key_meta_data);
    retVal = InjectKeyResult(hb_res);
    g_respRPMB = retVal;
    free(key_meta_data);

    // Deinitialize key store
    hb_st_key_deinit();

    // Only import key if store succeeded
    if (retVal == E_rpmb_keyinject_ret_value::E_RESP_OK) {
        hb_st_key_init(NULL, NULL);
        int64_t key_id_new = hb_st_key_import(key_file_name.c_str(), nullptr);
        std::cout << "key_id_new is " << key_id_new << std::endl;
        hb_st_key_deinit();
    }

    std::cout << " InjectKeyIntoRPMB retVal is " << static_cast<int>(retVal) << std::endl;
    return static_cast<int>(retVal);
}

// Main entry for key injection subfunction 01
int KeyInjectHandle::security_app_subfunc01(uint8_t* f_key_payload)
{
    // Initialize key injection
    int retVal = InitKeyInjection(f_key_payload);
    if (retVal != 0) {
        std::cout << "InitKeyInjection failed with return value " << retVal << std::endl;
        return retVal;
    }

    // Pass pointer to payload directly, skipping metadata (3 bytes)
    retVal = InjectKeyIntoRPMB(f_key_payload + 3, key_len);
    return retVal;
}

// Return last RPMB response for subfunction 03
int KeyInjectHandle::security_app_subfunc03()
{
    int retVal = static_cast<int>(g_respRPMB);
    std::cout << "retVal is " << retVal << std::endl;
    return retVal;
}

} // namespace security_app
