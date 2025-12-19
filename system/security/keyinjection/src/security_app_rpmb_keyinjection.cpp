#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>

extern "C" {
#include "hb_st_key_manager.h"
}
namespace security_app {
    
    int KeyInjectHandle::InjectKeyIntoRPMB(int* key_payload, int key_size) {
        int64_t hb_res = HBST_OK;
        hb_key_meta_data *key_meta_data = NULL;

        if (key_payload == nullptr) {
        // LOG error that pointer is null pointer.
        }
        std::string key_file_name = STORAGE_PREFIX;
        hb_res = hb_st_key_init(NULL, NULL);
        if (hb_res != HBST_OK) {
            // return error code
        }

        key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) +
                                                key_size);

        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + key_size);
        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b00001; 
        key_meta_data->key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
        key_meta_data->keysize = 8 * key_size; // in bits
        key_meta_data->keydata_len = key_size;
        key_meta_data->digest_len = 0;
        key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
        memcpy(key_meta_data->payload, (unsigned char *)key_payload, key_size);
        hb_res = hb_st_key_store(key_file_name.c_str(), key_meta_data);
        if (hb_res != HBST_OK) {
            // return error code
        }
        return hb_res;
    }
} // namespace security_app 