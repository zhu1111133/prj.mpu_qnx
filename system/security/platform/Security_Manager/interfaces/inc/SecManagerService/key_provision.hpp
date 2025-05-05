/************************************************************************
 * FILE         : key_provision.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of customer key provision
 * AUTHOR       : Hu Zhang <hu.zhang5@cn.bosch.com>
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#pragma once

#include "SecMLog.h"
#include "sec_einc_client.hpp"
#include "gp_client/gp_client.hpp"
#include "gp_client/common_define.hpp"
#include "gp_client/ca_error_code.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#include "hb_lifecycle.h"

#ifdef __cplusplus
}
#endif

#include <memory>
#include <vector>
#include <string>
#include <map>

namespace TEE_CLIENT {

#define MAX_KEY_SIZE 8192  // 8K

constexpr uint8_t KEY_191A = 0x11;
constexpr uint8_t KEY_0102 = 0x12;
constexpr uint8_t KEY_RPA = 0x13;
constexpr uint8_t KEY_PUBKEY = 0x14;
constexpr uint8_t KEY_SWK1K2_CERT = 0x15;
constexpr uint8_t KEY_SWK1K2_PK = 0x16;

#define KEY_191A_SIZE 5
#define KEY_0102_SIZE 5
#define KEY_PUBKEY_SIZE 292
#define KEY_PUBKEY_CHECKSUM_SIZE 32
#define KEY_SWK1K2_SIZE 0
#define KEY_PRA_SIZE 16

#define SET_RPA_KEY 0x01
#define RESET_RPA_KEY 0x00

#define CODE_NRC22 0x02

#define STORE_RPMB 0
#define STORE_SFS 1
#define DISABLE_REWRITE 0
#define ENABLE_REWRITE 1

#define KEY_NOT_PROVISIONED 0X00
#define KEY_PROVISIONED 0x01

extern std::map<uint8_t, uint32_t> CustomerKeyList;

class KeyProv : public TEE_CLIENT::GPClient {
 public:
    KeyProv();
    ~KeyProv();
    KeyProv(const KeyProv &) = delete;
    KeyProv &operator=(const KeyProv &) = delete;

    /**
     * @brief Function of Service Initialize.
     * @return True for success, others for failure
     */
    bool Initialize();

    /**
     * @brief Function of Get Service Available or not.
     * @return True for success, others for failure
     */
    bool IsServiceValid();

    /**
     * @brief Function of Reset RPA key.
     * @param [in] data key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode ResetRPAKey(const std::vector<uint8_t> &data);

    /**
     * @brief Function of Store RPA key.
     * @param [in] op_code Store key:0x01 reset key: 0x00
     * @param [in] data key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode StoreRPAKey(uint8_t op_code,
                                      const std::vector<uint8_t> &data);

    /**
     * @brief Function of Store Data.
     * @param [in] key_index key index
     * @param [in] data key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode StoreSecData(uint8_t key_index,
                                       const std::vector<uint8_t> &data);

    /**
     * @brief Function of Retrieve public Key Checksum.
     * @param [out] data key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode RetrievePubKeyCheckSum(
        std::vector<uint8_t> &data);  // NOLINT

    /**
     * @brief Function of Retrieve data, Debug only
     * @param [in] key_index key index
     * @param [out] data key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode RetrieveSecData(
        uint8_t key_index,
        std::vector<uint8_t> &data);  // NOLINT

    /**
     * @brief Function of Retrieve Key Status.
     * @param [in] key_index key index
     * @param [out] key_status 0x00: unprovisioned; 0x01 provisioned
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode GetKeyStatus(uint8_t key_index, uint8_t *key_status);

    /**
     * @brief Internal Interface of Store Data.
     * @param [in] params_in input parameters
     * @param [out] key output values
     * @param [in] key key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode StoreSecDataInternal(uint32_t params_in[4],
                                               uint32_t values_out[4],
                                               const std::vector<uint8_t> &key);

    /**
     * @brief Internal Interface of Retrieve Data.
     * @param [in] params_in input parameters
     * @param [out] key output values
     * @param [out] key key buffer
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode RetrieveSecDataInternal(
        const uint32_t command_id, uint32_t params_in[4],
        uint32_t values_out[4],
        std::vector<uint8_t> &key);  // NOLINT

    /**
     * @brief Function of Verify VBF Signature.
     * @param [in] sig signature
     * @param [in] digest digest
     * @param [in] algorithm use verify algorithm
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode VerifySignatureWithKey(
        const std::vector<uint8_t> &sig, const std::vector<uint8_t> &digest,
        uint8_t algorithm);

    /**
     * @brief Function of Provision Swk1, Swk2.
     * @param [in] swk1 swk1
     * @param [in] swk2 swk2
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode ProvionSWk1SWk2(const std::vector<uint8_t> &swk1,
                                          const std::vector<uint8_t> &swk2);

    /**
     * @brief Function of Parser PKCS12 Cert.
     * @param [in] swk1 swk1
     * @param [in] swk2 swk2
     * @param [out] private_key private_key
     * @param [out] certificate certificate
     * @return true for success, others for failure
     */
    bool ParserPkcs12Cert(const std::vector<uint8_t> &swk1,
                          const std::vector<uint8_t> &swk2,
                          std::vector<uint8_t> &private_key,
                          std::vector<uint8_t> &certificate);

    /**
     * @brief Internal Function of Retrieve RPA Key Status.
     * @param [out] key_status 0x00: unprovisioned; 0x01 provisioned
     * @return 0 for success, others for failure
     */
    TEE_CLIENT::ErrorCode GetRPAKeyStatusInternal(uint8_t *key_status);

 private:
    TEE_CLIENT::GPTEESession ta_session_ = {nullptr, nullptr, 0};
    bool service_ready_;
    bool rpmb_ready_;
};

}  // namespace TEE_CLIENT
