#include "securestorage_handle.hpp"

namespace SecManager {

int64_t GetInjectionStatusFromRPMB(uint8_t key_id) {
    int64_t res = 0;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data meta_data;
    const std::string file_name = STORAGE_PREFIX + std::to_string(key_id);
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_init failed\n";
        return -1;
    }
    memset(&meta_data, 0, sizeof(meta_data));
    meta_data.store_mode = SECURE_STORAGE_PRIVATE_RPMB;
    hb_res = hb_st_key_info_read(file_name.c_str(), &meta_data);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_info_read failed, res:(" << hb_res << ")";
        res = -2;
        goto cleanup;
    }
    SECM_LOG_I() << "Store file name:" << file_name;
    SECM_LOG_I() << "Key id: (" << ara::log::HexFormat(key_id) << ") key size:("
                 << meta_data.keysize << ") key type:("
                 << ara::log::HexFormat(meta_data.key_type) << ") st type:("
                 << ara::log::HexFormat(meta_data.key_st_type) << ")";
    SECM_LOG_I() << "keydata_len:(" << meta_data.keydata_len << ") digest_len:("
                 << meta_data.digest_len << ") store_mode:("
                 << ara::log::HexFormat(meta_data.store_mode) << ")";
    res = 0;
cleanup:
    hb_st_key_deinit();
    return res;
}

int64_t KeyInjectionIntoRPMB(uint8_t key_id, unsigned char *key_data,
                             uint16_t key_len, uint32_t key_type,
                             uint32_t key_size) {
    int64_t hb_res = HBST_OK;
    hb_key_meta_data *key_meta_data = nullptr;
    int64_t res = 0;

    const std::string file_name = STORAGE_PREFIX + std::to_string(key_id);

    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_init failed, res: (" << hb_res << ")";
        return -1;  // KeyInjectionReturnCode::GNENRAL_ERROR;
    }

    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) +
                                               key_len);
#ifndef GOOGLE_TEST
    if (key_meta_data == nullptr) {
        SECM_LOG_E() << "Memory allocation failed\n";
        res = -2;  // KeyInjectionReturnCode::MEMORY_ALLOC_FAILED;
        goto cleanup;
    }
#endif
    SECM_LOG_D() << "Key type: (" << ara::log::HexFormat(key_type)
                 << ") key size: (" << 8 * key_size << ") key data_len: ("
                 << key_len << ")";

    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + key_len);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type = key_type;
    key_meta_data->keysize = 8 * key_size;
    key_meta_data->keydata_len = (uint32_t)key_len;
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
    memcpy(&(key_meta_data->payload[0]), key_data, key_len);

#ifdef SEC_DEBUG_LOG
    for (int i = 0; i < (key_len) / 16; i++) {
        SECM_LOG_D() << "Key data: "
                     << ara::log::HexFormat(key_meta_data->payload[16 * i])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 1])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 2])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 3])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 4])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 5])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 6])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 7])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 8])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 9])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 10])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 11])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 12])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 13])
                     << ara::log::HexFormat(key_meta_data->payload[16 * i + 14])
                     << ara::log::HexFormat(
                            key_meta_data->payload[16 * i + 15]);
    }
    for (int i = (key_len - (key_len) % 16); i < key_len; i++) {
        SECM_LOG_D() << "Key data: "
                     << ara::log::HexFormat(key_meta_data->payload[i]);
    }
#endif

    hb_res = hb_st_key_store(file_name.c_str(), key_meta_data);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "Key storage failed, res: (" << hb_res << ")";
        res = -3;  // KeyInjectionReturnCode::KEY_STORE_RPMB_FAILED;
        goto cleanup;
    }

    res = 0;  // KeyInjectionReturnCode::SUCCESS;
cleanup:
#ifndef GOOGLE_TEST
    if (key_meta_data != nullptr)
#endif
    {
        free(key_meta_data);
    }
    hb_st_key_deinit();
    return res;
}

int64_t LoadKeyIntoKMS(uint8_t key_id) {
    int64_t kms_key_id = -1;
    int64_t hb_res = -1;
    const std::string key_search_decription = SEARCH_PREFIX +
                                              std::to_string(key_id);
    const std::string key_storage_name = STORAGE_PREFIX +
                                         std::to_string(key_id);

    SECM_LOG_D() << "key storage name: " << key_storage_name
                 << " search description: " << key_search_decription;

    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_init failed, res: (" << hb_res << ")";
        return -1;
    }

    kms_key_id = hb_st_key_search(-4, "secure-key",
                                  key_search_decription.c_str(), 0);
    if (kms_key_id < 0) {
        SECM_LOG_I() << "Key not exist in KMS, need to import.";
        kms_key_id = hb_st_keydesc_import(key_storage_name.c_str(), nullptr,
                                          key_search_decription.c_str());
        if (kms_key_id < 0) {
            SECM_LOG_E() << "Import key into KMS failed, ret:(" << kms_key_id
                         << ")";
        }
    }

    hb_st_key_deinit();
    return kms_key_id;
}

}  // namespace SecManager
