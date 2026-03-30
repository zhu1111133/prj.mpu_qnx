#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>
#include <cstring>
#include <map>
#include <tuple>
#include <thread>

#ifdef __cplusplus
extern "C" {
#endif
#include <hb_st_key_manager.h>
//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#ifdef __cplusplus
}
#endif

// Look Up Table for key id, key type and key size
const std::map<uint8_t, std::tuple<uint32_t, uint16_t, uint16_t>> KeyList = {
    {0x01, std::make_tuple(TEE_TYPE_AES, 32, 256)}, // OTA Encryption key
    {0x02, std::make_tuple(TEE_TYPE_ECDSA_PUBLIC_KEY, 178, 256)}, // OTA signature verification key
};

namespace security_app {

// Global variables for key id, key length, and last RPMB response
uint8_t keyid = 0;
uint16_t key_len = 0;
uint8_t g_respRPMB = 0xFF;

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
/// @brief  Send a response frame to the MCU via the TX channel.
/// @param  data  Pointer to the response payload.
/// @param  len   Length of the response payload in bytes.
/// @return 0 on success, -1 on failure.
void KeyInjectHandle::ipc_send_keyinject(const uint8_t* data, int len, ipcfhal_chan_t* channel)
{
    int retry = 5;
    while ((hb_ipcfhal_send(data, len, channel) != len) && (retry-- > 0))
    {
        printf("Data is %d!\n", data[0]);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    if (retry == 0)
    {
        printf("[ERROR] ipc_send_keyinject failed after retries!\n");
        return;
    }
    return;
}

// Initialize key injection process, validate payload and key parameters
uint8_t KeyInjectHandle::InitKeyInjection(uint8_t* f_key_payload) {
    std::cout << "Entering InitKeyInjection" << std::endl;
    if (!f_key_payload) return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);

    // Extract key id and key length from payload
    keyid = f_key_payload[0];
    key_len = (static_cast<uint16_t>(f_key_payload[1]) << 8) | static_cast<uint16_t>(f_key_payload[2]);

    // Validate key id
    if (KeyList.find(keyid) == KeyList.end()) {
        std::cout << "keyid not ok" << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_KEYID_INVALID);
    }
    // Validate key length
    if (key_len != std::get<1>(KeyList.at(keyid))) {
        std::cout << "key_len not ok" << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_KEY_TYPE_INVALID);
    }

    // Initialize key store
    int64_t hb_res = hb_st_key_init(NULL, NULL);
    if (hb_res != HBST_OK) {
        std::cout << "hb_st_key_init not ok" << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }
    return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_OK);
}

// Inject key into RPMB secure storage
uint8_t KeyInjectHandle::InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size) {
    std::cout << "keypayload length is " << key_len << std::endl;
    std::cout << "IPC key data inside inject (for injecting) (" << std::dec << key_len << " bytes):" << std::hex << std::endl;
    for (int i = 0; i < (int)key_len; i++) {
        std::cout << static_cast<int>(f_key_payload[i]);
    }
    std::cout << std::dec << std::endl;
    std::cout << "Entering InjectKeyIntoRPMB" << std::endl;
    int64_t hb_res = HBST_STORE_ERR_GENERIC;
    // Compose key file name using key id
    std::string key_file_name = STORAGE_PREFIX + std::to_string(keyid);
    KeyInjectHandle::E_rpmb_keyinject_ret_value retVal = E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR;

    if (!f_key_payload) {
        return static_cast<uint8_t>(retVal);
    }
    //Import the external plaintext key directly into TEE.
    hb_key_meta_data *key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) + f_key_size);
    if (!key_meta_data) {
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
    }
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + f_key_size);
    if( TEE_TYPE_AES == std::get<0>( KeyList.at(keyid)))
    {
        key_meta_data->version     = 0xbadbeef;
        key_meta_data->key_src     = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0; // plaintext key
        key_meta_data->key_type    = std::get<0>(KeyList.at(keyid));
        key_meta_data->keysize     = std::get<2>(KeyList.at(keyid));
        key_meta_data->keydata_len = f_key_size;
        key_meta_data->digest_len  = 0;
        memcpy(key_meta_data->payload, f_key_payload, f_key_size);

        int64_t key_ser = hb_st_key_import(NULL, key_meta_data);
        free(key_meta_data);
        if (key_ser < 0) {
            std::cout << "hb_st_key_import (plaintext) failed: " << key_ser << std::endl;
            hb_st_key_deinit();
            return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_AES_ENCRYPT_ERR);
        }

        // Step 2: Read the device-KEK-encrypted out of TEE via hb_st_skey_read.
        const uint8_t readbuf_len = 96u; //minimum length required for AES256 key
        char read_buf[readbuf_len];
        int64_t enc_len = hb_st_skey_read(key_ser, read_buf, sizeof(read_buf));
        std::cout<<"encrypted key len is " <<enc_len<<std::endl;

        if (enc_len < 0) {
            std::cout << "hb_st_skey_read failed: " << enc_len << std::endl;
            hb_st_key_deinit();
            return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_AES_ENCRYPT_ERR);
        }

        // Step 3: Store the device-KEK-encrypted key to RPMB.
        hb_key_meta_data *enc_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) + enc_len);
        if (!enc_meta_data) {
            hb_st_key_invalidate(key_ser);
            hb_st_key_deinit();
            return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
        }
        memset(enc_meta_data, 0, sizeof(hb_key_meta_data) + enc_len);
        enc_meta_data->version     = 0xbadbeef;
        enc_meta_data->key_src     = 0;
        enc_meta_data->export_type = 0;
        enc_meta_data->key_st_type = 0b1; // device-KEK-encrypted key
        enc_meta_data->key_type    = std::get<0>(KeyList.at(keyid));
        enc_meta_data->keysize     = std::get<2>(KeyList.at(keyid));
        enc_meta_data->keydata_len = static_cast<uint16_t>(enc_len);
        enc_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
        memcpy(enc_meta_data->payload, read_buf, enc_len);

        hb_res = hb_st_key_store(key_file_name.c_str(), enc_meta_data);
        free(enc_meta_data);
    }
    else{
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
        key_meta_data->key_st_type = 0b00000;
        // Copy key payload
        memcpy(key_meta_data->payload, f_key_payload, f_key_size);
        hb_res = hb_st_key_store(key_file_name.c_str(), key_meta_data);
        free(key_meta_data);

    }
    if(hb_res==0)
    {
        std::cout << "Key injection successful for keyid " << static_cast<int>(keyid) << std::endl;
        int64_t ret = hb_st_key_import(key_file_name.c_str(), NULL);
        if (ret < 0) {
            std::cout << "hb_st_key_import (verification) failed: " << ret << std::endl;
        } else {
            std::cout << "Key import verification successful for keyid " << ret << std::endl;
        }
    }

    hb_st_key_deinit();
    retVal = InjectKeyResult(hb_res);
    std::cout << " InjectKeyIntoRPMB retVal is " << static_cast<int>(retVal) << std::endl;
    return static_cast<uint8_t>(retVal);
}

// Main entry for key injection subfunction 01
uint8_t KeyInjectHandle::security_app_subfunc01(uint8_t* f_key_payload)
{
    // Initialize key injection
    uint8_t retVal = InitKeyInjection(f_key_payload);
    if (retVal != 0x00) {
        std::cout << "InitKeyInjection failed with return value " << retVal << std::endl;
    }
    return retVal;
}

void KeyInjectHandle::security_app_injection(uint8_t* f_key_payload)
{
    // Pass pointer to payload directly, skipping metadata (3 bytes)
    g_respRPMB = InjectKeyIntoRPMB(f_key_payload + 3, key_len);
    if (g_respRPMB != 0x00) {
        std::cout << "InitKeyInjection failed with return value " << g_respRPMB << std::endl;
    }
    else{
        std::cout <<"Key injection completed"<< std::endl;
    }

}

// Return last RPMB response for subfunction 03
uint8_t KeyInjectHandle::security_app_subfunc03()
{
    uint8_t retVal = g_respRPMB;
    std::cout << "retVal is " << retVal << std::endl;
    return retVal;
}

} // namespace security_app
