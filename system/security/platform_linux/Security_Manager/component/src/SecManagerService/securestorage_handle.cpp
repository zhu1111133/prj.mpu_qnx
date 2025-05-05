#include "securestorage_handle.hpp"

namespace SecManager {

int64_t GetInjectionStatusFromRPMB(uint8_t key_id) {
    int64_t res = 0;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data meta_data;
    std::string file_name = STORAGE_PREFIX + std::to_string(key_id);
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
} // namespace SecManager
