#include "hb_st_key_manager.h"
#include "hb_mock.h"

int64_t hb_st_key_init(const char *main_prefix, const char *backup_prefix) {
    return HorizonMock::getInstance()->hb_st_key_init(main_prefix,
                                                      backup_prefix);
}

int64_t hb_st_key_search(key_serial_t ringid, const char *type,
                         const char *description, key_serial_t destringid) {
    return HorizonMock::getInstance()->hb_st_key_search(
        ringid, type, description, destringid);
}

int64_t hb_st_key_deinit() { return 0; }

int64_t hb_st_keydesc_import(const char *key_name, hb_key_meta_data *key_data,
                             const char *description) {
    return HorizonMock::getInstance()->hb_st_keydesc_import(key_name, key_data,
                                                            description);
}

int64_t hb_st_key_store(const char *key_name, hb_key_meta_data *key_data) {
    return HorizonMock::getInstance()->hb_st_key_store(key_name, key_data);
}

int64_t hb_st_key_info_read(const char *key_name, hb_key_meta_data *key_data) {
    return HorizonMock::getInstance()->hb_st_key_info_read(key_name, key_data);
}