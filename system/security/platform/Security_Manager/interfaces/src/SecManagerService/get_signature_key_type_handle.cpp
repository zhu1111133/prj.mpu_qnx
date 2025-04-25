
#include "get_signature_key_type_handle.hpp"

namespace SecManager {

SigKeyTypeHandle::SigKeyTypeHandle(/* args */) {
    SECM_LOG_I() << "Init SigKeyTypeHandle.";
}

SignatureKeyType SigKeyTypeHandle::GetSigKeyType(void) {
    SignatureKeyType current_signature_key_type =
        SignatureKeyType::SIGNATURE_KEY_NONE;
    uint64_t rsa_key_inject_status_bosch = 0;
    uint64_t rsa_key_inject_status_oem = 0;
    uint8_t secure_flag = 0;
    uint8_t bosch_key_status = 0;
    uint8_t oem_key_status = 0;
    PersistHandle persist_handle;
    if (persist_handle.GetSecureFlag(secure_flag)) {
        SECM_LOG_I() << "Current secure flag is (" << secure_flag << ")";
    }
    const std::unique_ptr<SecManager::LifeCycleHandle> life_cycle_handle =
        std::make_unique<SecManager::LifeCycleHandle>();
    const LifecycleState current_lifecycle_state =
        life_cycle_handle->GetLifeCycle();
    rsa_key_inject_status_bosch = GetInjectionStatusFromRPMB(
        BOSCH_SECURE_FLASH_PUBLIC_KEY_KEY_ID);
    if (rsa_key_inject_status_bosch == HBST_OK) {
        SECM_LOG_W() << "Bosch secure update public key found";
        bosch_key_status = 2;
    } else {
        SECM_LOG_W() << "Bosch secure update public key not found";
        bosch_key_status = 0;
    }
    rsa_key_inject_status_oem = GetInjectionStatusFromRPMB(
        OEM_SECURE_FLASH_PUBLIC_KEY_KEY_ID);
    if (rsa_key_inject_status_oem == HBST_OK) {
        SECM_LOG_I() << "OEM secure update public key found";
        oem_key_status = 1;
    } else {
        SECM_LOG_W() << "OEM secure update public key not found";
        oem_key_status = 0;
    }
    if (secure_flag != 1) {
        SECM_LOG_I() << "secure_flag is not set.";
        if (((current_lifecycle_state ==
              LifecycleState::RB_LIFECYCLE_STATE_INIT) ||
             (current_lifecycle_state ==
              LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION) ||
             (current_lifecycle_state ==
              LifecycleState::RB_LIFECYCLE_STATE_CUSTOM))) {
            SECM_LOG_I() << "in init/production/custom state, current "
                            "signature key should be both bosch key "
                            "and oem key.";
            if ((current_lifecycle_state ==
                 LifecycleState::RB_LIFECYCLE_STATE_INIT) ||
                (current_lifecycle_state ==
                 LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION)) {
                SECM_LOG_I() << "Non_provision status, Current "
                                "signature key type "
                                "is SIGNATURE_KEY_BOTH.";
                current_signature_key_type =
                    SignatureKeyType::SIGNATURE_KEY_BOTH;
            } else {
                current_signature_key_type = static_cast<SignatureKeyType>(
                    bosch_key_status | oem_key_status);
            }
        } else {
            SECM_LOG_I() << "series status, Current signature key type should "
                            "be SIGNATURE_KEY_CUSTOMER_OFFICIAL.";
            current_signature_key_type = static_cast<SignatureKeyType>(
                oem_key_status);
        }
    } else {
        SECM_LOG_I() << "secure_flag is set.";
        if ((current_lifecycle_state ==
             LifecycleState::RB_LIFECYCLE_STATE_INIT) ||
            (current_lifecycle_state ==
             LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION)) {
            SECM_LOG_I() << "Non_provision status, Current "
                            "signature key type "
                            "is SIGNATURE_KEY_CUSTOMER_OFFICIAL.";
            current_signature_key_type =
                SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL;
        } else {
            SECM_LOG_I()
                << "in SERIES/RETURN/INVALID state or security flag is "
                   "set, current "
                   "signature key should be OEM key.";
            current_signature_key_type = static_cast<SignatureKeyType>(
                oem_key_status);
        }
    }
    SECM_LOG_I() << "signature key type is"
                 << static_cast<uint8_t>(current_signature_key_type);
    return current_signature_key_type;
}
}  // namespace SecManager
