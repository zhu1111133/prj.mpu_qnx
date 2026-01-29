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

constexpr uint16_t KEY_PAYLOAD_SIZE = {181}; // considering maximum key size is ecdsa256 public key
// Look Up Table for key id, key type and key size
std::map<uint8_t, std::tuple<uint32_t, uint16_t, uint16_t>> KeyList = 
{
    {0x01, std::make_tuple(TEE_TYPE_AES, 16, 128)}, // OTA Encryption key
    {0x02, std::make_tuple(TEE_TYPE_ECDSA_PUBLIC_KEY, 178, 256)}, // OTA signature verification key
};
uint8_t g_InjectedKeyPayload[KEY_PAYLOAD_SIZE] __attribute__((aligned(16))) {0u};


namespace security_app {
KeyInjectHandle::E_rpmb_keyinject_ret_value KeyInjectHandle::InjectKeyResult(int64_t f_key_result)
{
    KeyInjectHandle::E_rpmb_keyinject_ret_value retValue;
    switch(f_key_result)
    {
        case HBST_STORE_ERR_GENERIC:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_GENERIC;
        break;

        case HBST_STORE_ERR_PARAM:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_PARAM_ERROR;
        break;

        case HBST_STORE_ERR_KEYPATH:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_KEYPATH_ERROR;
        break;

        case HBST_STORE_ERR_MALLOC:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_MALLOC;
        break;

        case HBST_STORE_ERR_FILEOPEN:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_FILEOPEN;
        break;

        case HBST_STORE_ERR_DELFILE:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_DELFILE;
        break;

        case HBST_STORE_ERR_FILEWR:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_FILEWR;
        break;

        case HBST_STORE_ERR_FILERD:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_KEYPATH_ERROR;
        break;

        case HBST_STORE_ERR_FILENULL:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_FILERD;
        break;

        case HBST_STORE_ERR_OLDFILE:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_OLDFILE;
        break;

        case HBST_STORE_ERR_BADFILE:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_BADFILE;
        break;


        case HBST_STORE_ERR_VERIFY:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_VERIFY;
        break;


        case HBST_STORE_ERR_ENCRYPT:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_ENCRYPT;
        break;

        // case HBST_STORE_ERR_FILELCK:
        // retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_FILELCK;
        // break;

        // case HBST_STORE_ERR_FILEUNLCK:
        // retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_FILEUNLCK;
        // break;

        case HBST_STORE_ERR_CIPHER:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_CIPHER;
        break;

        case HBST_STORE_ERR_HASH:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RPMB_ERR_HASH;
        break;

        case HBST_OK:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_OK;
        break;

        default:
        retValue = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_NOT_OK;

    }
    return retValue;

}

    int KeyInjectHandle::InitKeyInjection(uint8_t* f_key_payload) {
        std::cout<<"Entering InitKeyInjection"<<std::endl;
        KeyInjectHandle::E_rpmb_keyinject_ret_value retVal;
        uint8_t l_InjectedPayload[KEY_PAYLOAD_SIZE]  {0u};
        memcpy(&l_InjectedPayload[0], f_key_payload , KEY_PAYLOAD_SIZE);
        int64_t hb_res = HBST_OK;
        std::cout<<"copied keypayload"<<std::endl;
        // extract key id, key type and key size from key_payload
        keyid = l_InjectedPayload[0];
        key_len = ((static_cast<uint16_t>(l_InjectedPayload[1])) << 8 | (static_cast<uint16_t>(l_InjectedPayload[2])));
        // check if keyid is one of the key ids in key list
        if (KeyList.find(keyid) == KeyList.end()) {
            std::cout<<"keyid not ok"<<std::endl;
            retVal = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_KEYID_INVALID;
        }
        // check if key size matched the expected size in key list corresponding to key id
        else if (key_len != std::get<1>(KeyList[keyid])) {
            std::cout<<"key_len not ok"<<std::endl;
             retVal = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_KEY_TYPE_INVALID;
        }
        // Initialize key injection process
       else
       {
        hb_res = hb_st_key_init(NULL, NULL);
        if (hb_res != HBST_OK) {
            std::cout<<"hb_st_key_init not ok"<<std::endl;
            retVal = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR;
            // return E_GENERAL_ERROR
        }
        else{
            memcpy(&g_InjectedKeyPayload[0], &l_InjectedPayload[3] , key_len);
            retVal = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_OK;
        }
      } 
        // change state variable to E_KEY_INJECT_INTO_RPMB
        return static_cast<int> (retVal);
    }
    
    int KeyInjectHandle::InjectKeyIntoRPMB(uint8_t* f_key_payload, uint16_t f_key_size) {
        std::cout<<"Entering InjectKeyIntoRPMB"<<std::endl;
        std::string key_file_name = STORAGE_PREFIX+std::to_string(keyid);
        int64_t hb_res = HBST_OK;
        hb_key_meta_data *key_meta_data = NULL;
        KeyInjectHandle::E_rpmb_keyinject_ret_value retVal;
        int64_t key_id_new = -1;

        if (f_key_payload == nullptr) {
        retVal = KeyInjectHandle::E_rpmb_keyinject_ret_value::E_RESP_GENERAL_ERROR;
        }

       else{
       // size_t payload_len = hb_st_skey_read(static_cast<key_serial_t>(keyid),(char *)f_key_payload, f_key_size);
       // std::cout<<"Payload length is "<<payload_len<<std::endl;
         key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                f_key_size);

        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + f_key_size);
        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_workspace = 0; // HSM
        key_meta_data->keydata_len = f_key_size;
        key_meta_data->data_type = 0;
        // extract key type from key list corresponding to key id
        key_meta_data->key_type = std::get<0>(KeyList[keyid]);
        std::cout<<"Key type is "<< key_meta_data->key_type<<std::endl;
        // extract key size from key list corresponding to key id
        key_meta_data->keysize = std::get<2>(KeyList[keyid]);
        std::cout<<"Key size is "<< key_meta_data->keysize<<std::endl;
        key_meta_data->digest_len = 0;
        key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
        if(TEE_TYPE_AES == key_meta_data->key_type)
        {
            key_meta_data->key_st_type = 0b00001;
            
        }
        else{
            key_meta_data->key_st_type = 0b00000;
        }
        std::cout<<"Key storage type is "<< key_meta_data->key_st_type<<std::endl;
        memcpy(key_meta_data->payload, (unsigned char *)f_key_payload, f_key_size);
        hb_res = hb_st_key_store(key_file_name.c_str(), key_meta_data);
        std::cout<<"hb_res result is "<< hb_res <<std::endl;
        retVal = InjectKeyResult(hb_res);
        g_respRPMB = retVal;
        free(key_meta_data);
        key_meta_data = nullptr;
        // Deinitialize key injection process
        hb_st_key_deinit();

        // stub code to test import
        if (0 == static_cast<int>(retVal))
        {
            hb_st_key_init(NULL, NULL);
            std::cout<<"Entering key import"<<std::endl;
            key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) + f_key_size);
            if (key_meta_data == nullptr) {
                hb_st_key_deinit();
                std::cout<<"Key metadata is a nullptr"<<std::endl;
            }
            // Import key and get key ID
            key_id_new = hb_st_key_import(key_file_name.c_str(), nullptr, nullptr);
            std::cout<<"key_id_new is "<<key_id_new<<std::endl;
       }
    }
    std::cout<<" InjectKeyIntoRPMB retVal is "<< static_cast<int>(retVal) <<std::endl;
    return static_cast<int> (retVal);
}

int KeyInjectHandle::security_app_subfunc01(uint8_t* f_key_payload)
{
    int retVal = 0;
    retVal = InitKeyInjection(f_key_payload);
    if(retVal != 0)
    {
        // send the exact retValue to MCU via IPC
        std::cout<<"InitKeyInjection failed with return value "<<retVal<<std::endl;
        
    }
    else{
        // send the exact retValue to MCU via IPC
       std::cout<<"InitKeyInjection succeeded"<<std::endl;
       retVal = InjectKeyIntoRPMB(&g_InjectedKeyPayload[0], key_len);

    }

    return retVal;
}

int KeyInjectHandle::security_app_subfunc03()
{
    int retVal = 0;
    retVal = static_cast<int> (g_respRPMB);
    std::cout<<"retVal is " << retVal <<std::endl;

   return retVal;
}

    
} // namespace security_app