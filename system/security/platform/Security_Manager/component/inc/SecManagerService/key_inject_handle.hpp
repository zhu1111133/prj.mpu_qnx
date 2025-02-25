/************************************************************************
 * FILE         : key_inject_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of key injection
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_KEY_INJECT_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_KEY_INJECT_HANDLE

/* Include ara-libs */
#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "impl_type_keyinjectionresult.h"
#include "SecMLog.h"
#include "sec_einc_client.hpp"
#include "life_cycle_handle.hpp"

#include <cstdint>
#include <sstream>
#include <iomanip>
#include <memory>
#include <map>
#include <vector>
#include <tuple>
#include <cstring>
#include <cstddef>
#include <set>

#ifdef SUPPORT_CHIP_J6E

#endif
namespace SecManager {

// clang-format off
/*--KEY_IDX--||--KEY_STORAGE_LOCATION--||--KEY_LEN--||----KEY_VALUE----||----CRC---//
 *--1 byte --||----------1 btye--------||---2 byte--||--<key len>byte--||--4 byte--//
*/
// clang-format on

#define MIN_PAYLOAD_SIZE 8
#define KEY_ID_IDX 0
#define KEY_ID_SIZE 1
#define STORAGE_LOCATION_SIZE 1
#define KEY_LEN_SIZE 2
#define CRC_SIZE 4
#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"

enum StorageLocation { EFUSE = 1, KEYSTORE, RPMB };
typedef struct {
    uint8_t key_id;
    uint8_t key_storage_location;
    uint16_t key_len;
    std::vector<uint8_t> key_data;
    uint32_t payload_crc;
} PayloadStruct;

extern std::map<uint8_t, std::tuple<uint32_t, uint16_t>> KeyTypeMap;

extern std::map<uint8_t, std::tuple<uint8_t, uint16_t, uint32_t, uint32_t>>
    EfuseKeyInfoMap;

extern std::set<uint8_t> KeyStoreKeySet;

extern std::map<uint8_t, std::tuple<uint8_t, uint8_t>> keylistmap;

class KeyInjectHandle {
 private:
    std::unique_ptr<PayloadStruct> payload_ptr_ = nullptr;

#ifdef VIRTUAL_EFUSE_OPERATION
    uint32_t hb_efuse_write(const uint32_t bank, const uint32_t value);
    uint32_t hb_efuse_lock(const uint32_t bank);
    uint32_t hb_efuse_get_lock_status(const uint32_t bank, uint32_t *islocked);
#endif
    /**
     * @brief Get key id and target location from keylist_number
     * @param[in] keylist_number keylist number.
     * @return key id and target location
     * index on success and 0x00 on failure.
     */
    std::tuple<uint8_t, uint8_t> GetKeyidFromKeyList(uint8_t keylist_number);
    /**
     * @brief Get target location and key length from key_id
     * @param[in] key_id key index.
     * @return target location ,key length, first bank index and end bank
     * index on success and 0x00 on failure.
     */
    std::tuple<uint8_t, uint16_t, uint32_t, uint32_t> GetEfuseKeyInfo(
        uint8_t key_id);
    /**
     * @brief Get the key type from key_id, it also will check the key_length.
     * @param[in] key_id key index.
     * @return <key_id, key_len> on success and <0x00, 0x00> on failure.
     */
    std::tuple<uint32_t, uint16_t> GetKeyTypeAndSize(uint8_t key_id);

    /**
     * @brief Parse inject key paload into internal structure.
     * @param[in] key_id key index.
     * @param[in] payload pay load of key injection.
     * KEY_IDX--KEY_STORAGE_LOCATION--KEY_LEN--KEY_VALUE--CRC
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode ParseInputPayload(uint8_t key_id,
                                             std::vector<uint8_t> payload);

    /**
     * @brief Internal interface of inject key into efuse.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode InjectKeyIntoEfuse();

    /**
     * @brief Internal interface of inject key into keystore.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode InjectKeyIntoKeystore();

    /**
     * @brief Internal interface of get injection status of key in efuse.
     * @param[in] key_id key index.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode GetInjectionStatusFromEfuse(uint8_t key_id);

    /**
     * @brief Internal interface of get injection status of key in keystore.
     * @param[in] key_id key index.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode GetInjectionStatusFromKeystore(uint8_t key_id);

    /**
     * @brief Internal interface of get injection status of key in rpmb.
     * @param[in] key_id key index.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode GetInjectionStatusFromRPMB(uint8_t key_id);

 public:
    KeyInjectHandle();
    ~KeyInjectHandle() = default;

    /**
     * @brief Interface of key injection.
     * @param[in] key_id key index.
     * @param[in] payload pay load of key injection.
     * KEY_IDX--KEY_STORAGE_LOCATION--KEY_LEN--KEY_VALUE--CRC
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode InjectKey(uint8_t key_id,
                                     std::vector<uint8_t> payload);

    /**
     * @brief Interface of get key injection status.
     * @param[in] key_id key index.
     * @param[in] key_storage_location: efuse, keystore, rpmb
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode GetInjectionStatus(uint8_t key_id,
                                              uint8_t key_storage_location);

    /**
     * @brief Interface of get all key injection status.
     * @param[in] key_list key list vector.
     * @return key injection status vector.
     */
    std::vector<KeyInjectionReturnCode> GetAllKeyInjectionStatus(
        std::vector<uint8_t> key_list);

    /**
     * @brief Internal interface of inject key into rpmb.
     * @return 0x00 on success and error value on failure.
     */
    KeyInjectionReturnCode InjectKeyIntoRPMB();
};
} // namespace SecManager
#endif // __SECURITY_MANAGER_SECMANGERSERVICE_KEY_INJECT_HANDLE__
