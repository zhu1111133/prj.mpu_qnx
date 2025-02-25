#include "secure_access_handle.hpp"

#ifdef __cplusplus
extern "C" {
#endif
#ifdef SUPPORT_CHIP_J6E
#include "hb_crypto.h"
#endif
#ifdef __cplusplus
}
#endif

namespace SecManager {

std::vector<uint8_t> SecureAccessHandle::seed_;
bool SecureAccessHandle::mcu_ready_ = false;

ENGINE *sec_engine = nullptr;

struct LevelKeyidMap kLevelKeyIdMap[] = {
    {SECURE_ACCESS_LEVEL_2701, SECURE_ACCESS_2701_KEY_ID},
    {SECURE_ACCESS_LEVEL_2711, SECURE_ACCESS_2711_KEY_ID}};

SecureAccessHandle::SecureAccessHandle(/* args */)
// : sec_logger_(ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "Init SecureAccessHandle.";
}

std::vector<uint8_t> SecureAccessHandle::GetSeed(uint32_t seed_length) {
    std::lock_guard<std::mutex> guard(mtx_);

    int hb_res = -1;
    std::unique_ptr<uint8_t[]> buffer_ptr = std::make_unique<uint8_t[]>(
        seed_length);

    // get seed from mcu by EINC interface
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_CUSTOMER_SA_SEED_REQUEST)};
    hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_CUSTOMER_SA_SEED_REQUEST),
        req_data, resp_data);

    if (hb_res == 0 && resp_data.size() == seed_length + 1 &&
        resp_data.at(0) == 0) {
        seed_.assign(resp_data.begin() + 1, resp_data.end());
        mcu_ready_ = true;
        SECM_LOG_I() << "Success get seed from MCU.";
        return seed_;
    }

    mcu_ready_ = false;
    SECM_LOG_I() << "Reterive seed from HR.";
    hb_res = hb_get_hwrng(buffer_ptr.get(), seed_length);
    if (hb_res != 0) {
        SECM_LOG_E() << "Get HW RNG Failed, res:(" << hb_res << ")";
        seed_.clear();
    } else {
        seed_.reserve(seed_length);
        seed_.assign(buffer_ptr.get(), buffer_ptr.get() + seed_length);
        seed_.resize(seed_length);
        SECM_LOG_I() << "Get HW RNG SUCCESS";
    }
    return seed_;
}

int64_t SecureAccessHandle::LoadKeyIntoKMS(uint8_t key_id) {
    int64_t kms_key_id = -1;
    int64_t hb_res = -1;
    std::string key_search_decription = SEARCH_PREFIX + std::to_string(key_id);
    std::string key_storage_name = STORAGE_PREFIX + std::to_string(key_id);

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

crypresult SecureAccessHandle::VerifyOEMToken(uint32_t level,
                                              std::vector<uint8_t> token) {
    std::lock_guard<std::mutex> guard(mtx_);
    int hb_res = -1;
    int64_t kms_key_id = -1;
    uint8_t cmac[CMAC_LEN] = {0x00};
    size_t cmac_len = CMAC_LEN;
    crypresult res = crypresult::FAILURE;
    bool keyid_exists = false;

    LifecycleState life_cycle_status =
        LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    uint8_t secure_flag = 0;

    {
        LifeCycleHandle life_cycle_handle;
        life_cycle_status = life_cycle_handle.GetLifeCycle();
        PersistHandle persist_handle;
        if (persist_handle.GetSecureFlag(secure_flag)) {
            SECM_LOG_I() << "Current secure flag is (" << secure_flag << ")";
        }
    }

    if (secure_flag != 1 &&
        (life_cycle_status == LifecycleState::RB_LIFECYCLE_STATE_INIT ||
         life_cycle_status == LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION ||
         life_cycle_status == LifecycleState::RB_LIFECYCLE_STATE_CUSTOM)) {
        SECM_LOG_I() << "Current Life Cycle:("
                     << ara::log::HexFormat((uint8_t)life_cycle_status)
                     << ") Secure Access verification will bypass";
        res = crypresult::SUCCESS;
        goto cleanup_seed;
    }

    if (seed_.size() == 0 || token.size() == 0) {
        SECM_LOG_E() << "Not generated seed or token is empty.";
        res = crypresult::FAILURE;
        goto cleanup_seed;
    }

    if (mcu_ready_) {
        // Verify token from mcu by EINC interface
        std::vector<uint8_t> resp_data;
        std::vector<uint8_t> req_data;
        req_data.reserve(token.size() + 2);
        req_data.push_back(secure_flag);
        req_data.push_back((uint8_t)level);
        req_data.insert(req_data.end(), token.begin(), token.end());

        hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
            DESTINATION_TO_MASTERMCU,
            static_cast<uint8_t>(
                SecManager::SecServiceIncOperatorTypeId::
                    SECSERVICE_INC_CUSTOMER_SA_KEY_VERIFY_REQUEST),
            req_data, resp_data);

        if (hb_res == 0 && resp_data.at(0) == 0) {
            SECM_LOG_I() << "CMAC match the token value from MCU";
            res = crypresult::SUCCESS;
            goto cleanup_seed;
        }
    }

    SECM_LOG_I() << "Start to verify the oem token by HR";
    // load key into kms
    for (size_t idx = 0;
         idx < sizeof(kLevelKeyIdMap) / sizeof(kLevelKeyIdMap[0]); idx++) {
        if (kLevelKeyIdMap[idx].level == level) {
            kms_key_id = LoadKeyIntoKMS(kLevelKeyIdMap[idx].key_id);
            if (kms_key_id < 0) {
                SECM_LOG_E() << "failed to load key into kms";
                res = crypresult::FAILURE;
                goto cleanup_seed;
            }
            keyid_exists = true;
            break;
        }
    }

    if (!keyid_exists) {
        SECM_LOG_E() << "Not supported secure access level";
        res = crypresult::FAILURE;
        goto cleanup_seed;
    }

    hb_res = DynamicLoadHSMEngine(&sec_engine);
    if (hb_res != 0) {
        SECM_LOG_E() << "faile to load dynamic hsm engine, res: (" << hb_res
                     << ")";
        res = crypresult::FAILURE;
        goto cleanup;
    }
    hb_res = GenerateCMAC(sec_engine, (key_serial_t)kms_key_id, seed_.data(),
                          seed_.size(), cmac, &cmac_len);
    if (hb_res == 0) {
        SECM_LOG_D() << "Success to generate CMAC";
        if (memcmp(cmac, token.data(), CMAC_LEN) == 0) {
            SECM_LOG_I() << "CMAC match the token value";
            res = crypresult::SUCCESS;
        } else {
            SECM_LOG_E() << "CMAC not match the token value";
        }
    } else {
        SECM_LOG_E() << "faile to generate cmac, res: (" << hb_res << ")";
    }

cleanup:
    if (sec_engine != nullptr) {
        DynamicFreeHSMEngine(sec_engine);
        sec_engine = nullptr;
    }
    EVP_cleanup();
    ERR_free_strings();
cleanup_seed:
    seed_.clear();
    mcu_ready_ = false;
    return res;
}

std::vector<uint8_t> SecureAccessHandle::GetCBDPChallenge() {
    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_RB_SA_SEED_REQUEST)};

    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_RB_SA_SEED_REQUEST),
        req_data, resp_data);

    SECM_LOG_D() << "Get CBDP challenge data size: (" << resp_data.size()
                 << ") res: " << res;

    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Get CBDP challenge from MCU successfully .";
        std::vector<uint8_t> challenge(resp_data.begin() + 1, resp_data.end());
        return challenge;
    } else {
        SECM_LOG_E() << "Get CBDP challenge from MCU failed .";
        return std::vector<uint8_t>();
    }
}

crypresult SecureAccessHandle::VerifyCBDPResponse(
    std::vector<uint8_t> response) {

    uint32_t res = -1;
    std::vector<uint8_t> resp_data;

    if (!response.size()) {
        return crypresult::FAILURE;
    }

    uint8_t secure_flag = 0;
    {
        PersistHandle persist_handle;
        if (persist_handle.GetSecureFlag(secure_flag)) {
            SECM_LOG_I() << "Current secure flag is (" << secure_flag << ")";
        }
    }

    std::vector<uint8_t> temp_response;
    temp_response.reserve(response.size() + 1);
    temp_response.push_back(secure_flag);
    temp_response.insert(temp_response.end(), response.begin(), response.end());
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_RB_SA_KEY_VERIFY_REQUEST),
        temp_response, resp_data);

    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Verify CBDP response from MCU successfully .";
        return crypresult::SUCCESS;
    } else {
        SECM_LOG_E() << "Verify CBDP response from MCU failed .";
        return crypresult::FAILURE;
    }
}

} // namespace SecManager
