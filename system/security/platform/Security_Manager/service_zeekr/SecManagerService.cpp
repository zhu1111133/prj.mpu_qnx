/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "SecManagerService.hpp"

#include <random>
#include <memory>

// using namespace com::bosch::wave3::sec_manager;
namespace rb {
namespace vrte {

/**
 * constructor
 *
 * @param f_instance - Service Instance ID
 */
ComSecManagerService::ComSecManagerService(
    const ara::com::InstanceIdentifier &f_instance)
    : IComponentSwc(),
      com::bosch::wave3::sec_manager::skeleton::SecManagerInterfaceSkeleton(
          f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread) {}

int32_t ComSecManagerService::Init() {
    SECM_LOG_I() << "ComSecManagerService::Init()";
    static_cast<void>(this->OfferService());
    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComSecManagerService::Run() {
    SECM_LOG_I() << "[ComSecManagerService] Run(): Method called";
    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComSecManagerService::Shutdown() {
    SECM_LOG_I() << "[ComSecManagerService] Shutdown(): Method called";

    this->StopOfferService();

    return 0;
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetHash>
    ComSecManagerService::GetHash(const gethashrequest hash_req) {
    SECM_LOG_I() << "GetHash: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetHash> promise;
    com::bosch::wave3::sec_manager::OutputGetHash res;
    gethashresult ret;
    const std::unique_ptr<SecManager::CalDgstClient> cal_dgst_client =
        std::make_unique<SecManager::CalDgstClient>();
    ret = cal_dgst_client->GetHash(hash_req.hash_alg, hash_req.file_path);
    std::stringstream hash_datavaule;
    hash_datavaule << std::hex;
    for (const auto &element : ret.hash_str) {
        hash_datavaule << std::setw(2) << std::setfill('0')
                       << static_cast<uint16_t>(element);
    }
#ifndef GOOGLE_TEST
    if (!hash_datavaule.str()
             .empty()) { /* PRQA S 2976 #RB_DEVIATION_PJ-W3_qacpp_2976 */
        SECM_LOG_I() << "hash is :0x" << hash_datavaule.str();
    }
#endif
    res.hash_result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputRsaVerify>
    ComSecManagerService::RsaVerify(const rsaverifyrequest rsa_ver_req) {
    SECM_LOG_I() << "RsaVerify: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputRsaVerify> promise;
    com::bosch::wave3::sec_manager::OutputRsaVerify res;
    crypresult ret = crypresult::FAILURE;
    std::stringstream hash_datavaule;
    std::stringstream sig_datavaule;
    hash_datavaule << std::hex;
    sig_datavaule << std::hex;
    for (const auto &element : rsa_ver_req.hash_str) {
        hash_datavaule << std::setw(2) << std::setfill('0')
                       << static_cast<uint16_t>(element);
    }
    for (const auto &element : rsa_ver_req.sig_str) {
        sig_datavaule << std::setw(2) << std::setfill('0')
                      << static_cast<uint16_t>(element);
    }
#ifndef GOOGLE_TEST
    if (!hash_datavaule.str()
             .empty()) { /* PRQA S 2976 #RB_DEVIATION_PJ-W3_qacpp_2976 */
        SECM_LOG_I() << "hash is :0x" << hash_datavaule.str();
    }
    if (!sig_datavaule.str()
             .empty()) { /* PRQA S 2976 #RB_DEVIATION_PJ-W3_qacpp_2976 */
        const std::string data = sig_datavaule.str();
        SECM_LOG_I() << "sig is:";
        for (size_t i = 0; i < data.length(); i += 150) {
            SECM_LOG_I() << data.substr(i, 150);
        }
    }
#endif
    const std::unique_ptr<SecManager::RsaSignatureVerifyHandle>
        rsa_signature_verify_handle =
            std::make_unique<SecManager::RsaSignatureVerifyHandle>();
    ret = rsa_signature_verify_handle->RsaVerify(
        rsa_ver_req.key_id, rsa_ver_req.sig_alg, rsa_ver_req.hash_str,
        rsa_ver_req.sig_str);
    res.rsa_ver_result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetLifecycle>
    ComSecManagerService::GetLifecycle(void) {
    SECM_LOG_I() << "GetLifecycle: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetLifecycle>
        promise;
    com::bosch::wave3::sec_manager::OutputGetLifecycle res;
    const std::unique_ptr<SecManager::LifeCycleHandle> life_cycle_handle =
        std::make_unique<SecManager::LifeCycleHandle>();
    res.current_lifecycle_state = life_cycle_handle->GetLifeCycle();
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSignatureKeyType>
    ComSecManagerService::GetSignatureKeyType(void) {
    SECM_LOG_I() << "GetSignatureKeyType: Method begin";
    ara::core::Promise<
        com::bosch::wave3::sec_manager::OutputGetSignatureKeyType>
        promise;
    com::bosch::wave3::sec_manager::OutputGetSignatureKeyType res;
    const std::unique_ptr<SecManager::SigKeyTypeHandle>
        get_sig_key_type_handle =
            std::make_unique<SecManager::SigKeyTypeHandle>();
    res.current_signature_key_type = get_sig_key_type_handle->GetSigKeyType();
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectKey>
    ComSecManagerService::InjectKey(const uint8_t key_id,
                                    const vector_uint8_t key_payload) {
    SECM_LOG_I() << "InjectKey: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputInjectKey> promise;
    com::bosch::wave3::sec_manager::OutputInjectKey res;

    const std::unique_ptr<SecManager::KeyInjectHandle> key_inject_handle =
        std::make_unique<SecManager::KeyInjectHandle>();
    res.inject_result.inject_status = key_inject_handle->InjectKey(key_id,
                                                                   key_payload);
    res.inject_result.key_id = key_id;

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetKeyInjectResult>
    ComSecManagerService::GetKeyInjectResult(const uint8_t key_id,
                                             const uint8_t storage_location) {
    SECM_LOG_I() << "GetKeyInjectResult: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetKeyInjectResult>
        promise;
    com::bosch::wave3::sec_manager::OutputGetKeyInjectResult res;

    const std::unique_ptr<SecManager::KeyInjectHandle> key_inject_handle =
        std::make_unique<SecManager::KeyInjectHandle>();
    res.inject_result.inject_status = key_inject_handle->GetInjectionStatus(
        key_id, storage_location);
    res.inject_result.key_id = key_id;

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetALLKeyInjectResult>
    ComSecManagerService::GetALLKeyInjectResult(const vector_uint8_t keylist) {
    SECM_LOG_I() << "GetALLKeyInjectResult: Method begin";
    ara::core::Promise<
        com::bosch::wave3::sec_manager::OutputGetALLKeyInjectResult>
        promise;
    com::bosch::wave3::sec_manager::OutputGetALLKeyInjectResult ret;
    const std::unique_ptr<SecManager::KeyInjectHandle> key_inject_handle =
        std::make_unique<SecManager::KeyInjectHandle>();
    ret.keystatus = key_inject_handle->GetAllKeyInjectionStatus(keylist);
    promise.set_value(ret);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSeed>
    ComSecManagerService::GetSeed(const uint32_t seed_len) {
    SECM_LOG_I() << "GetSeed: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetSeed> promise;
    com::bosch::wave3::sec_manager::OutputGetSeed res;

    const std::unique_ptr<SecManager::SecureAccessHandle> secure_access_handle =
        std::make_unique<SecManager::SecureAccessHandle>();
    res.seed_result.seed_str = secure_access_handle->GetSeed(seed_len);

    SECM_LOG_I() << "key size: " << res.seed_result.seed_str.size();
    if (res.seed_result.seed_str.size() == seed_len) {
        res.seed_result.result = crypresult::SUCCESS;
    } else {
        res.seed_result.result = crypresult::FAILURE;
    }

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputSecAccVerify>
    ComSecManagerService::SecAccVerify(const secaccverifyrequest sec_acc_req) {
    SECM_LOG_I() << "SecAccVerify: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputSecAccVerify>
        promise;
    com::bosch::wave3::sec_manager::OutputSecAccVerify res;
    const std::unique_ptr<SecManager::SecureAccessHandle> secure_access_handle =
        std::make_unique<SecManager::SecureAccessHandle>();
    res.sec_acc_ver_result = secure_access_handle->VerifyOEMToken(
        sec_acc_req.sec_level, sec_acc_req.cmac_str);

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputSetLifecycle>
    ComSecManagerService::SetLifecycle(const vector_uint8_t life_cycle_req) {
    SECM_LOG_I() << "SetLifecycle: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputSetLifecycle>
        promise;
    com::bosch::wave3::sec_manager::OutputSetLifecycle res;

    const std::unique_ptr<SecManager::LifeCycleHandle> life_cycle_handle =
        std::make_unique<SecManager::LifeCycleHandle>();
    if (life_cycle_handle->SetLifeCycle(life_cycle_req)) {
        SECM_LOG_I() << "Set MCU Lifecycle Successful";
        if (life_cycle_handle->SetTC377LifeCycle(life_cycle_req)) {
            SECM_LOG_I() << "Set TC377 Lifecycle Successful";
            res.set_lifecycle_result = crypresult::SUCCESS;
        } else {
            SECM_LOG_E() << "Failed to Set TC377 Lifecycle";
            res.set_lifecycle_result = crypresult::FAILURE;
        }
    } else {
        SECM_LOG_E() << "Failed to Set MCU Lifecycle";
        res.set_lifecycle_result = crypresult::FAILURE;
    }
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetRBChallenge>
    ComSecManagerService::GetRBChallenge() {
    SECM_LOG_I() << "GetRBChallenge: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetRBChallenge>
        promise;
    com::bosch::wave3::sec_manager::OutputGetRBChallenge res;
    const std::unique_ptr<SecManager::SecureAccessHandle> secure_access_handle =
        std::make_unique<SecManager::SecureAccessHandle>();
    res.challenge_result.seed_str = secure_access_handle->GetCBDPChallenge();

    SECM_LOG_I() << "key size: " << res.challenge_result.seed_str.size();
#ifndef HOST_UT
    if (res.challenge_result.seed_str.size() > 0) {
        res.challenge_result.result = crypresult::SUCCESS;
    } else {
        res.challenge_result.result = crypresult::FAILURE;
    }
#endif

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyRBResponse>
    ComSecManagerService::VerifyRBResponse(const vector_uint8_t rb_response) {
    SECM_LOG_I() << "VerifyRBResponse: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputVerifyRBResponse>
        promise;
    com::bosch::wave3::sec_manager::OutputVerifyRBResponse res;
    const std::unique_ptr<SecManager::SecureAccessHandle> secure_access_handle =
        std::make_unique<SecManager::SecureAccessHandle>();
    res.result = secure_access_handle->VerifyCBDPResponse(rb_response);

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputSetSecureFlag>
    ComSecManagerService::SetSecureFlag(const uint8_t flag) {
    SECM_LOG_I() << "SetSecureFlag: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputSetSecureFlag>
        promise;

    com::bosch::wave3::sec_manager::OutputSetSecureFlag res;
    const std::unique_ptr<SecManager::PersistHandle> persist_handle =
        std::make_unique<SecManager::PersistHandle>();

    if (persist_handle->SetSecureFlag(flag)) {
        res.result = crypresult::SUCCESS;
    } else {
        res.result = crypresult::FAILURE;
    }

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSecureFlag>
    ComSecManagerService::GetSecureFlag(void) {
    SECM_LOG_I() << "GetSecureFlag: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetSecureFlag>
        promise;

    com::bosch::wave3::sec_manager::OutputGetSecureFlag res;
    const std::unique_ptr<SecManager::PersistHandle> persist_handle =
        std::make_unique<SecManager::PersistHandle>();

    uint8_t flag = 0;
    if (persist_handle->GetSecureFlag(flag)) {
        res.result.result = crypresult::SUCCESS;
        res.result.flag = flag;
    } else {
        res.result.result = crypresult::FAILURE;
        res.result.flag = 0;
    }

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectOEMKey>
    ComSecManagerService::InjectOEMKey(const KeyID key_id,
                                       const vector_uint8_t key_data) {
    SECM_LOG_I() << "InjectOEMKey: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputInjectOEMKey>
        promise;
    com::bosch::wave3::sec_manager::OutputInjectOEMKey res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

    if (key_id == KeyID::KEY_RPA) {
        res.result = op_status::SUCCESS;
        goto cleanup;
    }

    op_result = key_prov_handle->StoreSecData(
        static_cast<const uint8_t>(key_id), key_data);
    if (op_result == TEE_CLIENT::ErrorCode::Success) {
        res.result = op_status::SUCCESS;
    } else if (op_result == TEE_CLIENT::ErrorCode::RewriteForbid) {
        res.result = op_status::REWRITE_ERR;
    } else {
        res.result = op_status::GENERAL_ERR;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectSWK1K2>
    ComSecManagerService::InjectSWK1K2(const vector_uint8_t swk1,
                                       const vector_uint8_t swk2) {
    SECM_LOG_I() << "InjectSWK1K2: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputInjectSWK1K2>
        promise;

    com::bosch::wave3::sec_manager::OutputInjectSWK1K2 res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

    op_result = key_prov_handle->ProvionSWk1SWk2(swk1, swk2);
    if (op_result == TEE_CLIENT::ErrorCode::Success) {
        res.result = op_status::SUCCESS;
    } else if (op_result == TEE_CLIENT::ErrorCode::RewriteForbid) {
        res.result = op_status::REWRITE_ERR;
    } else {
        res.result = op_status::GENERAL_ERR;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyBFSignature>
    ComSecManagerService::VerifyBFSignature(const vector_uint8_t signature,
                                            const vector_uint8_t hash,
                                            const rsaalrorithm algo) {
    SECM_LOG_I() << "VerifyBFSignature: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputVerifyBFSignature>
        promise;

    com::bosch::wave3::sec_manager::OutputVerifyBFSignature res;
    res.result = op_status::SUCCESS;

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGenerateHash>
    ComSecManagerService::GenerateHash(const vector_uint8_t data,
                                       const hashalgorithm algo) {
    SECM_LOG_I() << "GenerateHash: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGenerateHash>
        promise;

    com::bosch::wave3::sec_manager::OutputGenerateHash res;
    res.result.result = crypresult::SUCCESS;
    res.result.hash_str = std::vector<uint8_t>();

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetPublicKeyCheckSum>
    ComSecManagerService::GetPublicKeyCheckSum() {
    SECM_LOG_I() << "GetPublicKeyCheckSum: Method begin";
    ara::core::Promise<
        com::bosch::wave3::sec_manager::OutputGetPublicKeyCheckSum>
        promise;

    com::bosch::wave3::sec_manager::OutputGetPublicKeyCheckSum res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;
    res.result.result = op_status::SUCCESS;
    res.result.pubkey_sum = std::vector<uint8_t>();

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

    op_result = key_prov_handle->RetrievePubKeyCheckSum(res.result.pubkey_sum);
    if (op_result == TEE_CLIENT::ErrorCode::Success) {
        res.result.result = op_status::SUCCESS;
    } else {
        res.result.result = op_status::GENERAL_ERR;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetKeyStatus>
    ComSecManagerService::GetKeyStatus(const KeyID key_id) {
    SECM_LOG_I() << "GetKeyStatus: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetKeyStatus>
        promise;

    com::bosch::wave3::sec_manager::OutputGetKeyStatus res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;
    res.result.result = op_status::SUCCESS;
    res.result.status = key_status::NotProvisioned;
    uint8_t key_status;

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (key_id == KeyID::KEY_RPA) {
        res.result.result = op_status::SUCCESS;
        res.result.status = key_status::Provisioned;
        goto cleanup;
    }

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

    op_result = key_prov_handle->GetKeyStatus(
        static_cast<const uint8_t>(key_id), &key_status);
    if (op_result == TEE_CLIENT::ErrorCode::Success) {
        res.result.result = op_status::SUCCESS;
        res.result.status = (key_status == KEY_PROVISIONED)
                                ? key_status::Provisioned
                                : key_status::NotProvisioned;
    } else {
        res.result.result = op_status::GENERAL_ERR;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputResetRPAKey>
    ComSecManagerService::ResetRPAKey(const vector_uint8_t rpa_key) {
    SECM_LOG_I() << "ResetRPAKey: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputResetRPAKey>
        promise;

    com::bosch::wave3::sec_manager::OutputResetRPAKey res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;
    res.result = op_status::SUCCESS;

    // const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
    //     std::make_unique<TEE_CLIENT::KeyProv>();

    // if (!key_prov_handle->IsServiceValid()) {
    //     SECM_LOG_E() << "Key Prov Service is not Valid";
    //     res.result = op_status::GENERAL_ERR;
    //     goto cleanup;
    // }

    // op_result = key_prov_handle->ResetRPAKey(rpa_key);
    // if (op_result == TEE_CLIENT::ErrorCode::Success) {
    //     res.result = op_status::SUCCESS;
    // } else if (op_result == TEE_CLIENT::ErrorCode::RewriteForbid) {
    //     res.result = op_status::REWRITE_ERR;
    // } else {
    //     res.result = op_status::GENERAL_ERR;
    // }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyOEMResponse>
    ComSecManagerService::VerifyOEMResponse(const OemSAResponse oem_response) {
    SECM_LOG_I() << "VerifyOEMResponse: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputVerifyOEMResponse>
        promise;

    (void)oem_response;
    com::bosch::wave3::sec_manager::OutputVerifyOEMResponse res;
    TEE_CLIENT::ErrorCode op_result = TEE_CLIENT::ErrorCode::GenericError;
    res.result = op_status::SUCCESS;

    const std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();

    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
        res.result = op_status::GENERAL_ERR;
        goto cleanup;
    }

cleanup:
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetTC377Lifecycle>
    ComSecManagerService::GetTC377Lifecycle() {
    SECM_LOG_I() << "GetTC377Lifecycle: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetTC377Lifecycle>
        promise;
    com::bosch::wave3::sec_manager::OutputGetTC377Lifecycle res;

    std::unique_ptr<SecManager::LifeCycleHandle> life_cycle_handle =
        std::make_unique<SecManager::LifeCycleHandle>();
    res.current_lifecycle_state = life_cycle_handle->GetLifeCycle();
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputSetJtagPflashPassword>
    ComSecManagerService::SetJtagPflashPassword(const vector_uint8_t jtag_pwd,
                                                const vector_uint8_t pflash_pwd,
                                                const KeyOpCode op_code) {
    SECM_LOG_I() << "SetJtagPflashPassword: Method begin";
    ara::core::Promise<
        com::bosch::wave3::sec_manager::OutputSetJtagPflashPassword>
        promise;
    com::bosch::wave3::sec_manager::OutputSetJtagPflashPassword res;

    std::unique_ptr<SecManager::TC377Handle> tc377_handle =
        std::make_unique<SecManager::TC377Handle>();

    res.result = tc377_handle->SetJtagPflashPasswordInternal(
        jtag_pwd, pflash_pwd, static_cast<uint8_t>(op_code));

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<
    com::bosch::wave3::sec_manager::OutputGetJtagPflashProtectionStatus>
    ComSecManagerService::GetJtagPflashProtectionStatus() {
    SECM_LOG_I() << "GetJtagPflashProtectionStatus: Method begin";
    ara::core::Promise<
        com::bosch::wave3::sec_manager::OutputGetJtagPflashProtectionStatus>
        promise;
    com::bosch::wave3::sec_manager::OutputGetJtagPflashProtectionStatus res;

    std::unique_ptr<SecManager::TC377Handle> tc377_handle =
        std::make_unique<SecManager::TC377Handle>();

    res.result = tc377_handle->GetJtagPflashProtectionStatus();

    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::sec_manager::OutputGetHSMStatus>
    ComSecManagerService::GetHSMStatus() {
    SECM_LOG_I() << "GetHSMStatus: Method begin";
    ara::core::Promise<com::bosch::wave3::sec_manager::OutputGetHSMStatus>
        promise;
    com::bosch::wave3::sec_manager::OutputGetHSMStatus res;

    std::unique_ptr<SecManager::TC377Handle> tc377_handle =
        std::make_unique<SecManager::TC377Handle>();

    res.result = tc377_handle->CheckHSMStatus();

    promise.set_value(res);
    return promise.get_future();
}

} /* namespace vrte */
} /* namespace rb */
