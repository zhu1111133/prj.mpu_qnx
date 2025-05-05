/************************************************************************
 * FILE         : secure_access_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of secure access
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

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_SECURE_ACCESS_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_SECURE_ACCESS_HANDLE

#include "SecMLog.h"
#include "life_cycle_handle.hpp"
#include "crypto_handle.hpp"
#include "impl_type_crypresult.h"
#include "key_inject_handle.hpp"
#include "sec_einc_client.hpp"
#include "persist_handle.hpp"
#include "securestorage_handle.hpp"

#include <cstdint>
#include <iomanip>
#include <vector>
#include <mutex>

#ifdef __cplusplus
extern "C" {
#endif
#ifdef SUPPORT_CHIP_J6E
extern int hb_get_hwrng(void *buf, size_t len);
#endif
#ifdef __cplusplus
}
#endif

#define SECURE_ACCESS_LEVEL_2701 1
#define SECURE_ACCESS_2701_KEY_ID 0x01
#define SECURE_ACCESS_LEVEL_2711 6
#define SECURE_ACCESS_2711_KEY_ID 0x02
#define CMAC_LEN 16  // byte

namespace SecManager {

struct LevelKeyidMap {
    uint32_t level;
    uint8_t key_id;
};
#ifndef __QNX__
extern ENGINE *sec_engine;
#endif
extern struct LevelKeyidMap kLevelKeyIdMap[];

class SecureAccessHandle {
 private:
    static std::vector<uint8_t> seed_;
    static bool mcu_ready_;
    std::mutex mtx_;

 public:
    SecureAccessHandle();
    ~SecureAccessHandle() = default;

    /**
     * @brief: Get seed for oem secure access
     * @param[in] seed_length: seed length
     * @return seed in vector<uint8_t>
     */
    std::vector<uint8_t> GetSeed(uint32_t seed_length);

    /**
     * @brief: Verify token for oem secure access
     * @param[in] level: secure access level
     * @param[in] token: token in vector<uint8_t>
     * @return verification result: 0:success, 1: failure.
     */
    crypresult VerifyOEMToken(uint32_t level, std::vector<uint8_t> token);

    /**
     * @brief: Get challenge for RB secure access based on CBDP
     * @return RB CBDP challenge in vector<uint8_t>
     */
    std::vector<uint8_t> GetCBDPChallenge();

    /**
     * @brief: Verify response for RB secure access based on CBDP
     * @param[in] token: token in vector<uint8_t>
     * @return verification result: 0:success, 1: failure.
     */
    crypresult VerifyCBDPResponse(std::vector<uint8_t> response);
};
}  // namespace SecManager
#endif  // SECURITY_MANAGER_SECMANGERSERVICE_SECURE_ACCESS_HANDLE
