#include "key_inject_handle.hpp"
#include <zlib.h>
#ifdef __cplusplus
extern "C" {
#endif

#ifdef SUPPORT_CHIP_J6E
#include "hb_st_key_manager.h"
#ifndef VIRTUAL_EFUSE_OPERATION
#include "hb_efuse.h"
#endif
#endif

#ifdef __cplusplus
}
#endif
namespace SecManager {
#ifdef VIRTUAL_EFUSE_OPERATION
uint32_t lock_bank = 0;
#endif
std::map<uint8_t, std::tuple<uint32_t, uint16_t>> KeyTypeMap = {
    {0x01, std::make_tuple(TEE_TYPE_AES, 16)}, // OEM SECURE ACCESS 2701
    {0x02, std::make_tuple(TEE_TYPE_AES, 16)}, // OEM SECURE ACCESS 2702
    {0x04, std::make_tuple(TEE_TYPE_RSA_PUBLIC_KEY, 384)}, // BOSCH SECURE FLASH
    {0x05, std::make_tuple(TEE_TYPE_RSA_PUBLIC_KEY, 384)}}; // OEM SECURE FLASH

// keyid-->target location, ken length(bytes), first bank, end bank
std::map<uint8_t, std::tuple<uint8_t, uint16_t, uint32_t, uint32_t>>
    EfuseKeyInfoMap = {
        {0x03, std::make_tuple(0x01, 16, 65, 68)},  // JTAG locking password
        {0x06, std::make_tuple(0x01, 16, 73, 76)}}; // KTK

std::set<uint8_t> KeyStoreKeySet = {0x01, 0x02}; // 2701key, 2702key

// keylist-->key_id, location
std::map<uint8_t, std::tuple<uint8_t, uint8_t>> keylistmap = {
    {0x01, std::make_tuple(0x01, 0x02)}, // 2701Key on keystore area
    {0x02, std::make_tuple(0x01, 0x03)}, // 2701Key on rpmb area
    {0x03, std::make_tuple(0x02, 0x02)}, // 2711Key on keystore area
    {0x04, std::make_tuple(0x02, 0x03)}, // 2711Key on rpmb area
    {0x05, std::make_tuple(0x03, 0x01)}, // JTAG locking password on efuse area
    {0x06, std::make_tuple(0x04, 0x03)}, // Bosch Sec fla pub key on rpmb area
    {0x07, std::make_tuple(0x05, 0x03)}, // OEM Sec fla pub key on rpmb area
    {0x08, std::make_tuple(0x06, 0x01)}, // KTK on efuse area
};

KeyInjectHandle::KeyInjectHandle()
// : (ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "Init KeyInjectHandle.";
}
#ifdef VIRTUAL_EFUSE_OPERATION
uint32_t KeyInjectHandle::hb_efuse_write(const uint32_t bank,
                                         const uint32_t value) {
    SECM_LOG_D() << "use virtual api to do efuse write test.";
    return 0;
}
uint32_t KeyInjectHandle::hb_efuse_lock(const uint32_t bank) {
    SECM_LOG_D() << "use virtual api to do efuse lock test.";
    lock_bank = 1;
    return 0;
}
uint32_t KeyInjectHandle::hb_efuse_get_lock_status(const uint32_t bank,
                                                   uint32_t *islocked) {
    SECM_LOG_D() << "use virtual api to do efuse lock test.";
    *islocked = lock_bank;
    return 0;
}
#endif
std::tuple<uint8_t, uint8_t> KeyInjectHandle::GetKeyidFromKeyList(
    uint8_t keylist_number) {
    auto it = keylistmap.find(keylist_number);
    if (it != keylistmap.end()) {
        return it->second;
    } else {
        SECM_LOG_E() << "Key list number: ("
                     << ara::log::HexFormat(keylist_number) << ") is invalid.";
        return std::make_tuple(0, 0);
    }
}
std::tuple<uint8_t, uint16_t, uint32_t, uint32_t> KeyInjectHandle::
    GetEfuseKeyInfo(uint8_t key_id) {
    auto it = EfuseKeyInfoMap.find(key_id);
    if (it != EfuseKeyInfoMap.end()) {
        return it->second;
    } else {
        SECM_LOG_E() << "Key id: (" << ara::log::HexFormat(key_id)
                     << ") is not a efuse key.";
        return std::make_tuple(0, 0, 0, 0);
    }
}

std::tuple<uint32_t, uint16_t> KeyInjectHandle::GetKeyTypeAndSize(
    uint8_t key_id) {
    auto it = KeyTypeMap.find(key_id);
    if (it != KeyTypeMap.end()) {
        return it->second;
    } else {
        SECM_LOG_E() << "Key id: (" << ara::log::HexFormat(key_id)
                     << ") are not supported.";
        return std::make_tuple(0, 0);
    }
}

KeyInjectionReturnCode KeyInjectHandle::ParseInputPayload(
    uint8_t key_id, std::vector<uint8_t> payload) {
    (void)key_id;
    std::size_t payload_size = payload.size();
    if (payload_size <= MIN_PAYLOAD_SIZE) {
        return KeyInjectionReturnCode::INVALID_PAYLOAD_FORMAT;
    }

    SECM_LOG_D() << "pay load size: (" << payload_size << ")";

    // CRC Check
    ulong calculated_crc = crc32(0L, Z_NULL, 0);
    uint8_t *crc_ptr = payload.data() + payload_size - CRC_SIZE;
    uint32_t crc = ((uint32_t)crc_ptr[3] << 24) | ((uint32_t)crc_ptr[2] << 16) |
                   ((uint32_t)crc_ptr[1] << 8) | ((uint32_t)crc_ptr[0]);
    calculated_crc = crc32(
        calculated_crc, payload.data(),
        (uint32_t)(payload_size - sizeof(((PayloadStruct *)0)->payload_crc)));
    if ((uint32_t)calculated_crc != crc) {
        return KeyInjectionReturnCode::CRC_CHECK_FAILED;
    }

    payload_ptr_ = std::make_unique<PayloadStruct>();
    payload_ptr_->key_id = payload.at(KEY_ID_IDX);
    payload_ptr_->key_storage_location = payload.at(KEY_ID_IDX + KEY_ID_SIZE);
    payload_ptr_->key_len = (uint16_t)payload.at(KEY_ID_IDX + KEY_ID_SIZE +
                                                 STORAGE_LOCATION_SIZE) |
                            (uint16_t)payload.at(KEY_ID_IDX + KEY_ID_SIZE +
                                                 STORAGE_LOCATION_SIZE + 1)
                                << 8;

    SECM_LOG_D() << "Key id: (" << ara::log::HexFormat(payload_ptr_->key_id)
                 << ") storage_location: ("
                 << ara::log::HexFormat(payload_ptr_->key_storage_location)
                 << ") key_len: (" << payload_ptr_->key_len << ")";
    if (payload.data() + KEY_ID_SIZE + STORAGE_LOCATION_SIZE + KEY_LEN_SIZE +
            payload_ptr_->key_len !=
        crc_ptr) {
        return KeyInjectionReturnCode::INVALID_PAYLOAD_FORMAT;
    }

    uint8_t *key_ptr = payload.data() + KEY_ID_SIZE + STORAGE_LOCATION_SIZE +
                       KEY_LEN_SIZE;
    payload_ptr_->key_data.reserve(payload_ptr_->key_len);
    payload_ptr_->key_data.assign(key_ptr, key_ptr + payload_ptr_->key_len);
    payload_ptr_->payload_crc = crc;
    return KeyInjectionReturnCode::SUCCESS;
}

KeyInjectionReturnCode KeyInjectHandle::InjectKeyIntoEfuse() {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;
    LifecycleState life_cycle_status =
        LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    {
        LifeCycleHandle life_cycle_handle;
        life_cycle_status = life_cycle_handle.GetLifeCycle();
    }
    if (life_cycle_status == LifecycleState::RB_LIFECYCLE_STATE_INIT) {
        SECM_LOG_E() << "Current Life Cycle:("
                     << ara::log::HexFormat((uint8_t)life_cycle_status)
                     << ") inject efuse key is not allowed.";
        return res;
    }
    auto [target_location, key_length, first_bank_inex,
          end_bank_indx] = GetEfuseKeyInfo(payload_ptr_->key_id);
    SECM_LOG_I() << "key id is" << payload_ptr_->key_id << ", key_length"
                 << key_length << ", first_bank_inex" << first_bank_inex
                 << ", end_bank_indx" << end_bank_indx;
    if (target_location != StorageLocation::EFUSE) {
        SECM_LOG_E() << "target key( " << payload_ptr_->key_id
                     << " ) is not designed to injected into efuse area.";
        res = KeyInjectionReturnCode::INVALID_STORAGE_LOCATION;
        SECM_LOG_E() << "Key injection failed.";
        return res;
    }
    if (key_length != payload_ptr_->key_len) {
        SECM_LOG_E() << "Key Length wrong, target key(" << payload_ptr_->key_id
                     << ") size should be" << key_length << "bytes, not"
                     << payload_ptr_->key_len << "bytes.";
        res = KeyInjectionReturnCode::EFUSE_INJECTION_FAIL;
        SECM_LOG_E() << "Key injection failed.";
        return res;
    }
    uint32_t bank_lock_status = 0;
    uint32_t return_value = hb_efuse_get_lock_status(first_bank_inex,
                                                     &bank_lock_status);
    if (return_value != 0) {
        SECM_LOG_E() << "Get bank lock status failed, return_value is"
                     << return_value;
        res = KeyInjectionReturnCode::EFUSE_INJECTION_FAIL;
        SECM_LOG_E() << "Key injection failed.";
        return res;
    }
    SECM_LOG_I() << "efuse bank (" << first_bank_inex
                 << ") lock status is: " << bank_lock_status;
    if (bank_lock_status == 1) {
        SECM_LOG_E() << "efuse bank (" << first_bank_inex
                     << ") is locked, cannot be write again.";
        res = KeyInjectionReturnCode::EFUSE_INJECTION_FAIL;
        SECM_LOG_E() << "key (" << payload_ptr_->key_id
                     << ") injected failed, efuse bank has been locked.";
        return res;
    }
#ifdef SEC_DEBUG_LOG
    for (int i = 0; i < (payload_ptr_->key_len) / 16; i++) {
        SECM_LOG_D() << "Key data: "
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 1])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 2])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 3])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 4])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 5])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 6])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 7])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 8])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 9])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 10])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 11])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 12])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 13])
                     << ara::log::HexFormat(payload_ptr_->key_data[16 * i + 14])
                     << ara::log::HexFormat(
                            payload_ptr_->key_data[16 * i + 15]);
    }
    for (int i = (payload_ptr_->key_len - (payload_ptr_->key_len) % 16);
         i < payload_ptr_->key_len; i++) {
        SECM_LOG_D() << "Key data: "
                     << ara::log::HexFormat(payload_ptr_->key_data[i]);
    }
#endif
    uint32_t key_value_array_size = key_length / 4;
    std::vector<uint32_t> key_value_array(key_value_array_size, 0);
    for (uint32_t i = 0; i < key_length; ++i) {
        key_value_array[i / 4] |=
            static_cast<uint32_t>(payload_ptr_->key_data[i]) << ((i % 4) * 8);
    }
#ifdef SEC_DEBUG_LOG
    for (int i = 0; i < key_value_array_size / 4; i++) {
        SECM_LOG_D() << "key_value: "
                     << ara::log::HexFormat(key_value_array[4 * i])
                     << ara::log::HexFormat(key_value_array[4 * i + 1])
                     << ara::log::HexFormat(key_value_array[4 * i + 2])
                     << ara::log::HexFormat(key_value_array[4 * i + 3]);
    }
#endif
    uint32_t return_value_efuse_operation = 0;
    for (uint32_t i = 0; i < key_value_array_size; i++) {
        uint32_t operation_bank = first_bank_inex + i;
        SECM_LOG_I() << "Begin to efuse write for bank:" << operation_bank;
#ifdef SEC_DEBUG_LOG
        SECM_LOG_D() << "key value is:"
                     << ara::log::HexFormat(key_value_array[i]);
#endif
        return_value_efuse_operation = hb_efuse_write(operation_bank,
                                                      key_value_array[i]);
        if (return_value_efuse_operation != 0) {
            SECM_LOG_E() << "efuse write for bank (" << operation_bank
                         << ") failed. Return value "
                         << return_value_efuse_operation;
            res = KeyInjectionReturnCode::EFUSE_INJECTION_FAIL;
            return res;
        }
        SECM_LOG_I() << "efuse write for bank (" << operation_bank
                     << ") success. Try to lock bank (" << operation_bank
                     << ")";
        return_value_efuse_operation = hb_efuse_lock(operation_bank);
        if (return_value_efuse_operation != 0) {
            SECM_LOG_E() << "lock bank (" << operation_bank
                         << ") failed. Return value "
                         << return_value_efuse_operation;
            res = KeyInjectionReturnCode::EFUSE_INJECTION_FAIL;
            return res;
        }
        SECM_LOG_I() << "lock bank (" << operation_bank << ") success.";
    }
    SECM_LOG_I() << "key injection into fuse bank(" << first_bank_inex << "-"
                 << end_bank_indx << ")"
                 << " success.";
    res = KeyInjectionReturnCode::SUCCESS;
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::InjectKeyIntoKeystore() {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;
    int hb_res = -1;
    std::vector<uint8_t> req_data;
    std::vector<uint8_t> resp_data;
    uint8_t key_id = 0;
    uint16_t key_len = 0;
    uint8_t key_len_lower_byte = 0;
    uint8_t key_len_higher_byte = 0;
    key_id = payload_ptr_->key_id;
    key_len = payload_ptr_->key_len;
    key_len_lower_byte = static_cast<uint8_t>(key_len & 0xFF);
    key_len_higher_byte = static_cast<uint8_t>((key_len >> 8) & 0xFF);
    if (KeyStoreKeySet.find(key_id) == KeyStoreKeySet.end()) {
        SECM_LOG_E() << "Inject key(key_id:(" << key_id
                     << ") is not designed to be injected into keystore.";
        return res;
    }
    req_data.reserve(sizeof(key_id) + sizeof(key_len) + key_len + 1);
    req_data.push_back(key_id);
    req_data.push_back(key_len_higher_byte);
    req_data.push_back(key_len_lower_byte);
    req_data.insert(req_data.end(), payload_ptr_->key_data.begin(),
                    payload_ptr_->key_data.end());
    SECM_LOG_I() << "key_len size is: " << key_len;
    SECM_LOG_I() << "req_data size is: " << req_data.size();
    hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_KEY_STORE_KEY_INJECT_REQUEST),
        req_data, resp_data);
    if (hb_res == 0 && resp_data.size() >= 2) {
        uint8_t reveived_key_id = resp_data.at(0);
        uint8_t key_injection_result = resp_data.at(1);
        if (reveived_key_id == key_id) {
            if (key_injection_result == 0) {
                SECM_LOG_I() << "Inject key(key_id: " << key_id << ") success.";
                res = KeyInjectionReturnCode::SUCCESS;
            } else {
                SECM_LOG_E() << "Inject key(key_id: " << key_id
                             << ") failed, key injection result is"
                             << key_injection_result;
            }
        } else {
            SECM_LOG_E() << "Inject key(key_id:" << key_id
                         << ") failed. key id mismatch. Received key id is"
                         << reveived_key_id << "injection result is"
                         << key_injection_result;
        }
    } else {
        res = KeyInjectionReturnCode::EINC_ERROR;
        SECM_LOG_E() << "Inject key(key_id:" << key_id
                     << ") failed, einc error";
        SECM_LOG_E() << "EINC result is :" << hb_res
                     << "resp_data size is:" << resp_data.size();
    }
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::InjectKeyIntoRPMB() {
    int64_t hb_res = HBST_OK;
    hb_key_meta_data *key_meta_data = nullptr;
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;

    if (payload_ptr_ == nullptr) {
        SECM_LOG_E() << "Needs to parse the payload first\n";
        return KeyInjectionReturnCode::GNENRAL_ERROR;
    }

    std::string file_name = STORAGE_PREFIX +
                            std::to_string(payload_ptr_->key_id);
    auto [key_type, key_size] = GetKeyTypeAndSize(payload_ptr_->key_id);

    if (key_type == 0) {
        return KeyInjectionReturnCode::KEY_ID_NOT_SUPPORT;
    }

    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_init failed, res: (" << hb_res << ")";
        return KeyInjectionReturnCode::GNENRAL_ERROR;
    }

    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) +
                                               payload_ptr_->key_len);
#ifndef GOOGLE_TEST
    if (key_meta_data == nullptr) {
        SECM_LOG_E() << "Memory allocation failed\n";
        res = KeyInjectionReturnCode::MEMORY_ALLOC_FAILED;
        goto cleanup;
    }
#endif
    SECM_LOG_D() << "Key type: (" << ara::log::HexFormat(key_type)
                 << ") key size: (" << 8 * key_size << ") key data_len: ("
                 << payload_ptr_->key_len << ")";

    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + payload_ptr_->key_len);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000; /*设备kek加密，bit0 = 1*/
    key_meta_data->key_type = key_type;
    key_meta_data->keysize = 8 * key_size;
    key_meta_data->keydata_len = (uint32_t)payload_ptr_->key_len;
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = SECURE_STORAGE_PRIVATE_RPMB;
    memcpy(key_meta_data->payload,
           (unsigned char *)payload_ptr_->key_data.data(),
           (size_t)payload_ptr_->key_len);

#ifdef SEC_DEBUG_LOG
    for (int i = 0; i < (payload_ptr_->key_len) / 16; i++) {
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
    for (int i = (payload_ptr_->key_len - (payload_ptr_->key_len) % 16);
         i < payload_ptr_->key_len; i++) {
        SECM_LOG_D() << "Key data: "
                     << ara::log::HexFormat(key_meta_data->payload[i]);
    }
#endif

    hb_res = hb_st_key_store(file_name.c_str(), key_meta_data);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "Key storage failed, res: (" << hb_res << ")";
        res = KeyInjectionReturnCode::KEY_STORE_RPMB_FAILED;
        goto cleanup;
    }

    res = KeyInjectionReturnCode::SUCCESS;
cleanup:
#ifndef GOOGLE_TEST
    if (key_meta_data != nullptr)
#endif
        free(key_meta_data);
    hb_st_key_deinit();
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::InjectKey(
    uint8_t key_id, std::vector<uint8_t> payload) {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;

    res = ParseInputPayload(key_id, payload);
    if (res != KeyInjectionReturnCode::SUCCESS) {
        SECM_LOG_E() << "Parse payload failed\n";
        return res;
    }

    switch (payload_ptr_->key_storage_location) {
    case StorageLocation::EFUSE:
        res = InjectKeyIntoEfuse();
        break;
    case StorageLocation::KEYSTORE:
        res = InjectKeyIntoKeystore();
        break;
    case StorageLocation::RPMB:
        res = InjectKeyIntoRPMB();
        break;
    default:
        res = KeyInjectionReturnCode::GNENRAL_ERROR;
        break;
    }
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::GetInjectionStatusFromRPMB(
    uint8_t key_id) {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data meta_data;

    std::string file_name = STORAGE_PREFIX + std::to_string(key_id);

    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_init failed\n";
        return KeyInjectionReturnCode::GNENRAL_ERROR;
    }

    memset(&meta_data, 0, sizeof(meta_data));
    meta_data.store_mode = SECURE_STORAGE_PRIVATE_RPMB;
    hb_res = hb_st_key_info_read(file_name.c_str(), &meta_data);
    if (hb_res != HBST_OK) {
        SECM_LOG_E() << "hb_st_key_info_read failed, res:(" << hb_res << ")";
        res = KeyInjectionReturnCode::KEY_NOT_EXISTS;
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

    res = KeyInjectionReturnCode::SUCCESS;

cleanup:
    hb_st_key_deinit();
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::GetInjectionStatusFromEfuse(
    uint8_t key_id) {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;
    auto [target_location, key_length, first_bank_inex,
          end_bank_indx] = GetEfuseKeyInfo(key_id);
    SECM_LOG_I() << "key id is" << key_id << ", key_length" << key_length
                 << ", first_bank_inex" << first_bank_inex << ", end_bank_indx"
                 << end_bank_indx;
    if (target_location != StorageLocation::EFUSE) {
        SECM_LOG_E() << "target key( " << key_id
                     << " ) is not designed store in efuse area.";
        return res;
    }
    uint32_t bank_lock_status = 0;
    uint32_t return_value = 0;
    // uint32_t all_bank_lock_status = 0;
    for (uint32_t i = first_bank_inex; i < end_bank_indx + 1; i++) {
        return_value = hb_efuse_get_lock_status(i, &bank_lock_status);
        if (return_value != 0) {
            SECM_LOG_E() << "Got bank (" << i << ") status failed.";
            return res;
        }
        if (bank_lock_status == 0) {
            SECM_LOG_E()
                << "bank (" << i
                << ") is not locked, suppose the efuse key not exists.";
            res = KeyInjectionReturnCode::KEY_NOT_EXISTS;
            return res;
        }
        SECM_LOG_I() << "Get the status of bank (" << i << "), lock status is"
                     << bank_lock_status;
    }
    SECM_LOG_I() << "bank(" << first_bank_inex << "-" << end_bank_indx
                 << ") are all locked, suppose the efuse key exists.";
    res = KeyInjectionReturnCode::SUCCESS;
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::GetInjectionStatusFromKeystore(
    uint8_t key_id) {
    KeyInjectionReturnCode res = KeyInjectionReturnCode::GNENRAL_ERROR;
    int hb_res = -1;
    std::vector<uint8_t> req_data;
    std::vector<uint8_t> resp_data;
    if (KeyStoreKeySet.find(key_id) == KeyStoreKeySet.end()) {
        SECM_LOG_E() << "key_id:(" << key_id
                     << ") is not designed to be injected into keystore.";
        return res;
    }
    req_data.push_back(key_id);
    hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_GET_KEY_STORE_STATUS_REQUEST),
        req_data, resp_data);
    if (hb_res == 0 && resp_data.size() >= 2) {
        uint8_t reveived_key_id = resp_data.at(0);
        uint8_t key_status = resp_data.at(1);
        if (reveived_key_id == key_id) {
            if (key_status == 0) {
                SECM_LOG_I() << "key(key_id: " << key_id << ") founded.";
                res = KeyInjectionReturnCode::SUCCESS;
            } else {
                SECM_LOG_E() << "key(key_id: " << key_id
                             << ") not founded. key_status is" << key_status;
                res = KeyInjectionReturnCode::KEY_NOT_EXISTS;
            }
        } else {
            SECM_LOG_E() << "Found key(key_id: " << key_id
                         << ") failed. key id mismatch. Received key id is"
                         << reveived_key_id << " request key id is : " << key_id
                         << "key_status is" << key_status;
        }
    } else {
        res = KeyInjectionReturnCode::EINC_ERROR;
        SECM_LOG_E() << "Found key(key_id: " << key_id
                     << ") failed, einc error.";
        SECM_LOG_E() << "EINC result is :" << hb_res
                     << "resp_data size is:" << resp_data.size();
    }
    return res;
}

KeyInjectionReturnCode KeyInjectHandle::GetInjectionStatus(
    uint8_t key_id, uint8_t key_storage_location) {
    KeyInjectionReturnCode res =
        KeyInjectionReturnCode::INVALID_STORAGE_LOCATION;

    SECM_LOG_I() << "start GetInjectionStatus\n";
    switch (key_storage_location) {
    case StorageLocation::EFUSE:
        res = GetInjectionStatusFromEfuse(key_id);
        break;
    case StorageLocation::KEYSTORE:
        res = GetInjectionStatusFromKeystore(key_id);
        break;
    case StorageLocation::RPMB:
        res = GetInjectionStatusFromRPMB(key_id);
        break;
    default:
        break;
    }
    return res;
}
std::vector<KeyInjectionReturnCode> KeyInjectHandle::GetAllKeyInjectionStatus(
    std::vector<uint8_t> key_list) {
    std::vector<KeyInjectionReturnCode> key_status;
    if (key_list.empty()) {
        SECM_LOG_E() << "key_list is empty.";
        key_status.resize(1, KeyInjectionReturnCode::GNENRAL_ERROR);
        return key_status;
    }
    key_status.resize(key_list.size(), KeyInjectionReturnCode::GNENRAL_ERROR);
    // uint8_t key_id = 0;
    // uint8_t target_location = 0;
    for (uint8_t i = 0; i < key_list.size(); ++i) {
        auto [key_id, target_location] = GetKeyidFromKeyList(key_list[i]);
        if (key_id == 0) {
            key_status[i] = KeyInjectionReturnCode::GNENRAL_ERROR;
            continue;
        }
        key_status[i] = GetInjectionStatus(key_id, target_location);
    }
    return key_status;
}

} // namespace SecManager
