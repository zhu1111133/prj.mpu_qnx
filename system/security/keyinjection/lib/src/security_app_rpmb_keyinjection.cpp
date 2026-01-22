#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif
#include <hb_st_key_manager.h>
#ifdef __cplusplus
}
#endif

constexpr uint16_t KEY_PAYLOAD_SIZE = {520u};
// Look Up Table for key id, key type and key size
std::map<uint8_t, std::tuple<uint32_t, uint16_t>> KeyList = 
{
    {0x01, std::make_tuple(TEE_TYPE_AES, 16)}, // OTA Encryption key
    {0x02, std::make_tuple(TEE_TYPE_ECDSA_PUBLIC_KEY, 64)}, // OTA signature verification key
};
uint16_t key_len = 0;
uint8_t keyid = 0;
uint8_t l_InjectedPayload[KEY_PAYLOAD_SIZE]  {0u};

namespace security_app {

    uint8_t KeyInjectHandle::InitKeyInjection(uint8_t* f_key_payload) {
        memcpy(f_key_payload, &l_InjectedPayload[0], KEY_PAYLOAD_SIZE);
        // extract key id, key type and key size from key_payload
        keyid = l_InjectedPayload[0];
        // check if keyid is one of the key ids in key list
        if (KeyList.find(keyid) == KeyList.end()) {
            // return E_KEYID_INVALID error code
        }
        key_len = ((static_cast<uint16_t>(l_InjectedPayload[1])) << 8 | (static_cast<uint16_t>(l_InjectedPayload[2])));

        // check if key size matched the expected size in key list corresponding to key id
        if (key_len != std::get<1>(KeyList[keyid])) {
            // return E_KEYSIZE_MISMATCH error code
        }
        // Initialize key injection process
        int64_t hb_res = HBST_OK;
        hb_res = hb_st_key_init(NULL, NULL);
        if (hb_res != HBST_OK) {
            // return E_GENERAL_ERROR
        }
        // change state variable to E_KEY_INJECT_INTO_RPMB
        return hb_res;
    }
    
    uint8_t KeyInjectHandle::InjectKeyIntoRPMB(uint8_t* f_key_payload, uint8_t f_key_size) {
        std::string key_file_name = STORAGE_PREFIX+std::to_string(keyid);
        int64_t hb_res = HBST_OK;
        hb_key_meta_data *key_meta_data = NULL;

        if (f_key_payload == nullptr) {
        // LOG error that pointer is null pointer.
        }

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                key_len);

        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + key_len);
        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b00001;
        // extract key type from key list corresponding to key id
        key_meta_data->key_type = std::get<0>(KeyList[keyid]);
        key_meta_data->keysize = 8 * key_len; // in bits
        key_meta_data->keydata_len = key_len;
        key_meta_data->digest_len = 0;
        key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
        memcpy(key_meta_data->payload, (unsigned char *)f_key_payload, f_key_size);
        hb_res = hb_st_key_store(key_file_name.c_str(), key_meta_data);
        if (hb_res != HBST_OK) {
            // return error code
        }
        return hb_res;
    }
} // namespace security_app

// int main(void)
// {
//     uint8_t payload[5] = {0,1,2,3,4};
//     uint8_t x=0;
//     security_app::KeyInjectHandle KeyInjectHandle_o; 
//     x = KeyInjectHandle_o.InitKeyInjection(&payload[0]);
//     x = KeyInjectHandle_o.InjectKeyIntoRPMB(&payload[0], 5);

// }