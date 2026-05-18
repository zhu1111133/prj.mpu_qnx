#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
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
#ifdef __cplusplus
}
#endif

// Look Up Table for key id, key type and key size
namespace {
const std::map<uint8_t, std::tuple<uint32_t, uint16_t, uint16_t>> KeyList = {
    {0x01, std::make_tuple(TEE_TYPE_AES, 32, 256)}, // OTA Encryption key
    {0x02, std::make_tuple(TEE_TYPE_ECDSA_PUBLIC_KEY, 182, 256)}, // OTA signature verification key
    {0x03, std::make_tuple(TEE_TYPE_RSA_PUBLIC_KEY, 460, 2048)},
    {0x04, std::make_tuple(TEE_TYPE_STDATA, 2020, 2048)} // root cert
};
} // namespace

namespace security_app {

// Global variables for key id, key length, and last RPMB response
namespace {
    uint8_t keyid = 0;
    uint16_t key_len = 0;
    uint8_t g_respRPMB = static_cast<uint8_t>(KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_PENDING);
}

// Map result from key store API to internal return value
KeyInjectHandle::E_rpmb_keyinject_ret_value KeyInjectHandle::InjectKeyResult(int64_t f_key_result) // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
{
    using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;
    RetVal result {RetVal::E_RPMB_ERR_GENERIC};
    switch(f_key_result)
    {
        case HBST_STORE_ERR_GENERIC:  {
             result = RetVal::E_RPMB_ERR_GENERIC;
             break;
        }
        case HBST_STORE_ERR_PARAM:     {
            result = RetVal::E_RPMB_PARAM_ERROR;
            break;
        }
        case HBST_STORE_ERR_KEYPATH:   {
            result = RetVal::E_RPMB_KEYPATH_ERROR;
            break;
        }
        case HBST_STORE_ERR_MALLOC:    {
            result = RetVal::E_RPMB_ERR_MALLOC;
            break;
        }
        case HBST_STORE_ERR_FILEOPEN:  {
            result = RetVal::E_RPMB_ERR_FILEOPEN;
            break;
        }
        case HBST_STORE_ERR_DELFILE:   {
            result = RetVal::E_RPMB_ERR_DELFILE;
            break;
        }
        case HBST_STORE_ERR_FILEWR:    {
            result = RetVal::E_RPMB_ERR_FILEWR;
            break;
        }
        case HBST_STORE_ERR_FILERD:    {
            result = RetVal::E_RPMB_ERR_FILERD;
            break;
        }
        case HBST_STORE_ERR_FILENULL:  {
            result = RetVal::E_RPMB_ERR_FILENULL;
            break;
        }
        case HBST_STORE_ERR_OLDFILE:   {
            result = RetVal::E_RPMB_ERR_OLDFILE;
            break;
        }
        case HBST_STORE_ERR_BADFILE:   {
            result = RetVal::E_RPMB_ERR_BADFILE;
            break;
        }
        case HBST_STORE_ERR_VERIFY:    {
            result = RetVal::E_RPMB_ERR_VERIFY;
            break;
        }
        case HBST_STORE_ERR_ENCRYPT:   {
            result = RetVal::E_RPMB_ERR_ENCRYPT;
            break;
        }
        case HBST_STORE_ERR_CIPHER:
        {
            result = RetVal::E_RPMB_ERR_CIPHER;
            break;
        }
        case HBST_STORE_ERR_HASH:      {
            result = RetVal::E_RPMB_ERR_HASH;
            break;
        }
        case HBST_OK:                  {
            result = RetVal::E_RESP_OK;
            break;
        }
        default:                       {
            result = RetVal::E_RESP_NOT_OK;
            break;
        }
    }
    return result;
}
/// @brief  Send a response frame to the MCU via the TX channel.
/// @param  data  Pointer to the response payload.
/// @param  len   Length of the response payload in bytes.
/// @return 0 on success, -1 on failure.
void KeyInjectHandle::ipc_send_keyinject(const uint8_t* data, uint32_t len, ipcfhal_chan_t* channel) // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
{
    uint8_t retry = 5;
    while ((hb_ipcfhal_send(data, len, channel) != len) && (retry > 0)) // PRQA S 3000 #hb_ipcfhal_send returns number of bytes sent, which should match len on success. Retry if not successful.
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        retry--;
    }
    if (retry == 0)
    {
        std::cout << "[ERROR] ipc_send_keyinject failed after retries!\n";
    }
}

// Initialize key injection process, validate payload and key parameters
uint8_t KeyInjectHandle::InitKeyInjection(uint8_t* f_key_payload) {
    std::cout << "Entering InitKeyInjection" << std::endl;
    if (!f_key_payload) 
    {
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }

    // Extract key id and key length from payload
    keyid = f_key_payload[0];
    key_len = (static_cast<uint16_t>(f_key_payload[1]) << 8) | static_cast<uint16_t>(f_key_payload[2]); // PRQA S 3010, 3003 # narrowing and bitwise operation is required for extracting length of uint16_t from payload bytes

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
    const int64_t hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        std::cout << "hb_st_key_init not ok" << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }
    return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_OK);
}

/**
 * @brief Store root certificate and its encryption key into RPMB.
 *
 * @param f_key_payload  Pointer to the certificate data buffer.
 * @param f_key_size     Size of the certificate data in bytes.
 * @param key_file_name  Target RPMB path for the certificate file.
 *
 * @return uint8_t  E_rpmb_keyinject_ret_value encoded as uint8_t.
 */
uint8_t KeyInjectHandle::InjectRootCertIntoRPMB(
    uint8_t*           f_key_payload,
    uint16_t           f_key_size,
    const std::string& key_file_name)
{
    std::cout << "Starting Inject root certificate" << std::endl;
    if (!f_key_payload || f_key_size == 0) {
        std::cout << "Invalid arguments" << std::endl;
        return static_cast<uint8_t>(
            E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }
    int64_t ret = HBST_STORE_ERR_GENERIC;
    int64_t key_ser = -1;

    key_ser = hb_st_key_add("secure-key", "encryptKeyForCert", "new 128 keytype=0xA0000010", strlen("new 128 keytype=0xA0000010"), -4);
    if (key_ser < 0) {
        std::cout << "hb_st_key_add failed: " << key_ser << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_AES_ENCRYPT_ERR);
    }
    
    hb_key_meta_data* cert_meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + f_key_size));
    if (!cert_meta) {
        std::cout << "malloc failed (cert_meta)" << std::endl;
        hb_st_key_invalidate(key_ser);
        hb_st_key_deinit();
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
    }
    memset(cert_meta, 0, sizeof(hb_key_meta_data) + f_key_size);

    cert_meta->keydata_len = f_key_size;
    cert_meta->keyid       = key_ser;
    cert_meta->digest_len  = 32;
    cert_meta->hash        = 1;
    cert_meta->cipher      = 1;
    cert_meta->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
    memcpy(cert_meta->payload, f_key_payload, f_key_size);

    ret = hb_st_file_store(key_file_name.c_str(), cert_meta, NULL);
    free(cert_meta);
    cert_meta = nullptr;

    if (ret < 0) {
        std::cout << "hb_st_file_store failed!" << std::endl;
        hb_st_key_invalidate(key_ser);
        hb_st_key_deinit();
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }

    //store key
    char *payload_buf = static_cast<char*>(malloc(1024));
	if (payload_buf == NULL) {
		std::cout << "malloc fail (payload_buf)" << std::endl;
		std::cout << "WARN: cert blob is in RPMB but encrypt key NOT stored, "
		          << "must re-run InjectRootCertIntoRPMB before reboot, "
		          << "otherwise next boot cert_verify will fail to decrypt"
		          << std::endl;
        hb_st_key_invalidate(key_ser);
        hb_st_key_deinit();
		return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
	}
	int64_t payload_len = hb_st_skey_read(key_ser, payload_buf, 1024);
    if (payload_len <= 0) {
        std::cout << "hb_st_skey_read failed: " << payload_len << std::endl;
        std::cout << "WARN: cert blob is in RPMB but encrypt key NOT stored, "
                  << "must re-run InjectRootCertIntoRPMB before reboot, "
                  << "otherwise next boot cert_verify will fail to decrypt"
                  << std::endl;
        free(payload_buf);
        hb_st_key_invalidate(key_ser);
        hb_st_key_deinit();
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }

	hb_key_meta_data* key_meta = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) + payload_len);
	if (!key_meta) {
        std::cout << "malloc space failed (key_meta)" << std::endl;
        std::cout << "WARN: cert blob is in RPMB but encrypt key NOT stored, "
                  << "must re-run InjectRootCertIntoRPMB before reboot, "
                  << "otherwise next boot cert_verify will fail to decrypt"
                  << std::endl;
		free(payload_buf);
        hb_st_key_invalidate(key_ser);
        hb_st_key_deinit();
		return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
	}
	memset(key_meta, 0, sizeof(hb_key_meta_data) + payload_len);

	key_meta->version     = 0xbadbeef;
	key_meta->key_src     = 0;
	key_meta->export_type = 0;
	key_meta->key_st_type = 0b00001;
	key_meta->key_type    = TEE_TYPE_AES;
	key_meta->keysize     = 128;
	key_meta->keydata_len = (uint32_t)payload_len;
	key_meta->digest_len  = 0;
	key_meta->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
	memcpy(key_meta->payload, (unsigned char *)payload_buf, payload_len);
    
    free(payload_buf);  
    payload_buf = nullptr;
	
    ret = hb_st_key_store("/storage/secure/encryptKeyForCert", key_meta);
	free(key_meta);
    key_meta = nullptr;

    // clean up
    hb_st_key_invalidate(key_ser);
    hb_st_key_deinit();
    
    if (ret != HBST_OK) {
        std::cout << "hb_st_key_store failed: " << ret << std::endl;
        std::cout << "WARN: cert blob is in RPMB but encrypt key NOT stored, "
                  << "must re-run InjectRootCertIntoRPMB before reboot, "
                  << "otherwise next boot cert_verify will fail to decrypt"
                  << std::endl;
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR);
    }

    E_rpmb_keyinject_ret_value  retVal = InjectKeyResult(ret);
    std::cout << " InjectRootCertIntoRPMB  retVal is " << static_cast<int>(retVal) << std::endl;
    return static_cast<uint8_t>(retVal);
}

// Inject key into RPMB secure storage
uint8_t KeyInjectHandle::InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size) {
    std::cout << "keypayload length is " << key_len << std::endl;
    std::cout << std::dec << std::endl;
    std::cout << "Entering InjectKeyIntoRPMB" << std::endl;
    int64_t hb_res = HBST_STORE_ERR_GENERIC;
    // Compose key file name using key id
    const std::string key_file_name = STORAGE_PREFIX + std::to_string(keyid);
    KeyInjectHandle::E_rpmb_keyinject_ret_value retVal = E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR;

    if (!f_key_payload || f_key_size == 0) {
        return static_cast<uint8_t>(retVal);
    }
    //Import the external plaintext key directly into TEE.
    // coco begin validated: malloc failure cannot be reliably triggered in UT.
    hb_key_meta_data* const key_meta_data = reinterpret_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + static_cast<std::size_t>(f_key_size))); // PRQA S 3120, 5225, 5259 # reinterpret_cast required for void* from malloc; dynamic memory allocation accepted in QNX
    if (!key_meta_data) {
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
    }
    // coco end
    static_cast<void>(memset(key_meta_data, 0, sizeof(hb_key_meta_data) + static_cast<std::size_t>(f_key_size))); //PRQA S 5017 # memset required to reinitialize the buffer to zero
    if ( keyid == 0x04 ){
        return InjectRootCertIntoRPMB(f_key_payload, f_key_size, key_file_name);
    }
    
    else {
        key_meta_data->version     = 0xbadbeef;
        key_meta_data->key_src     = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0; // plaintext key
        key_meta_data->key_type    = std::get<0>(KeyList.at(keyid));
        key_meta_data->keysize     = std::get<2>(KeyList.at(keyid));
        key_meta_data->keydata_len = f_key_size;
        key_meta_data->digest_len  = 0;
        static_cast<void>(memcpy(&(key_meta_data->payload[E_CONST_VALUE_ZERO]), f_key_payload, static_cast<std::size_t>(f_key_size))); // PRQA S 2849, 5017, 2869, 4884 # pointer is validated non-null above; memcpy required for raw memory copy. Payload size is dynamically assigned

    const int64_t key_ser = hb_st_key_import(nullptr, key_meta_data);
    free(key_meta_data); // PRQA S 5259, 5225 # dynamic memory allocation allowed in QNX. Freeing allocated memory
    if (key_ser < 0) {
        std::cout << "hb_st_key_import (plaintext) failed: " << key_ser << std::endl;
        static_cast<void>(hb_st_key_deinit());
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_AES_ENCRYPT_ERR);
    }

        // Step 2: Read the device-KEK-encrypted out of TEE via hb_st_skey_read.
    const uint16_t readbuf_len = 2048u; //encrypted key length
    uint8_t read_buf[readbuf_len] = {0};
    const int64_t enc_len = hb_st_skey_read(key_ser, reinterpret_cast<char*>(&read_buf[E_CONST_VALUE_ZERO]), sizeof(read_buf)); // PRQA S 3030 # reinterpret_cast required to convert uint8_t* to char* for C API interop
    std::cout<<"encrypted key len is " <<enc_len<<std::endl;

    if (enc_len < 0 ) {
        std::cout << "hb_st_skey_read failed: " << enc_len << std::endl;
        static_cast<void>(hb_st_key_deinit());
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RESP_AES_ENCRYPT_ERR);
    }

    // Step 3: Store the device-KEK-encrypted key to RPMB.
    // coco begin validated: malloc failure cannot be reliably triggered in UT
    hb_key_meta_data* const enc_meta_data = reinterpret_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + static_cast<std::size_t>(enc_len))); // PRQA S 3120, 5225, 5259 # reinterpret_cast required for void* from malloc; dynamic memory allocation accepted in QNX
    if (!enc_meta_data) {
        static_cast<void>(hb_st_key_invalidate(key_ser));
        static_cast<void>(hb_st_key_deinit());
        return static_cast<uint8_t>(E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC);
    }
    // coco end
    static_cast<void>(memset(enc_meta_data, 0, sizeof(hb_key_meta_data) + static_cast<std::size_t>(enc_len))); //PRQA S 5017 # memset required to reinitialize the buffer to zero
    enc_meta_data->version     = 0xbadbeef;
    enc_meta_data->key_src     = 0;
    enc_meta_data->export_type = 0;
    enc_meta_data->key_st_type = 0x01; // device-KEK-encrypted key
    enc_meta_data->key_type    = std::get<0>(KeyList.at(keyid));
    enc_meta_data->keysize     = std::get<2>(KeyList.at(keyid));
    enc_meta_data->keydata_len = static_cast<uint16_t>(enc_len);
    enc_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
    static_cast<void>(memcpy(&(enc_meta_data->payload[E_CONST_VALUE_ZERO]), &read_buf[E_CONST_VALUE_ZERO], static_cast<std::size_t>(enc_len))); // PRQA S 5017, 2849, 2869, 4884 # pointer is validated non-null above; memcpy required for raw memory copy. Payload size is dynamically assigned

    hb_res = hb_st_key_store(key_file_name.c_str(), enc_meta_data);
    free(enc_meta_data); // PRQA S 5259, 5225 # dynamic memory allocation allowed in QNX. Freeing allocated memory
    static_cast<void>(hb_st_key_deinit());
    retVal = InjectKeyResult(hb_res);
    std::cout << " InjectKeyIntoRPMB retVal is " << static_cast<uint8_t>(retVal) << std::endl;
    return static_cast<uint8_t>(retVal);
    }
}

// Main entry for key injection subfunction 01
uint8_t KeyInjectHandle::security_app_subfunc01(uint8_t* f_key_payload)
{
    // Initialize key injection
    const uint8_t retVal = InitKeyInjection(f_key_payload);
    if (retVal != 0x00) {
        std::cout << "InitKeyInjection failed with return value " << retVal << std::endl;
    }
    return retVal;
}

void KeyInjectHandle::security_app_injection(uint8_t* f_key_payload)
{
    // Pass pointer to payload directly, skipping metadata (3 bytes)
    g_respRPMB = InjectKeyIntoRPMB(&f_key_payload[3], key_len);
    if (g_respRPMB != 0x00) {
        std::cout << "InitKeyInjection failed with return value " << g_respRPMB << std::endl;
    }
    else{
        std::cout <<"Key injection completed"<< std::endl;
    }

}

// Return last RPMB response for subfunction 03
uint8_t KeyInjectHandle::security_app_subfunc03() const
{
    const uint8_t retVal = g_respRPMB;
    std::cout << "retVal is " << retVal << std::endl;
    return retVal;
}

} // namespace security_app
