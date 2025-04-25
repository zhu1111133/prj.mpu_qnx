#/************************************************************************
* FILE         : secmanagerinterface_skeleton.h
* SW-COMPONENT : MOCK
* DESCRIPTION  : mock security manager interface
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

#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SKELETON_H_INCLUDED

#include "ara/core/future.h"
#include "ara/core/vector.h"
#include "ara/core/promise.h"

#include "impl_type_crypresult.h"
#include "impl_type_lifecyclestate.h"
#include "impl_type_secaccverifyrequest.h"
#include "impl_type_signaturekeytype.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "impl_type_getseedresult.h"
#include "impl_type_keyinjectionresult.h"
#include "impl_type_rsaverifyrequest.h"
#include "impl_type_vector_keyinjectionreturncode_t.h"
#include "impl_type_secureflagresult.h"
#include "impl_type_op_status.h"
#include "impl_type_pubkey_sum.h"
#include "impl_type_getkeystate.h"
#include "impl_type_keyid.h"
#include "impl_type_oemsaresponse.h"
#include "impl_type_keyopcode.h"
#include "ara/com/mock_instanceidentifier.h"
using string = std::string;

namespace ara {
namespace com {
// using MethodCallProcessingMode = ara::com::MethodCallProcessingMode;
enum class MethodCallProcessingMode { kEvent, kEventSingleThread };
// enum class InstanceIdentifier {};
}  // namespace com
}  // namespace ara

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {

/** Output structure for InjectKey. **/
using OutputInjectKey = struct OutputInjectKey {
    KeyInjectionResult inject_result;
};
/** Output structure for GetKeyInjectResult. **/
using OutputGetKeyInjectResult = struct OutputGetKeyInjectResult {
    KeyInjectionResult inject_result;
};
/** Output structure for GetALLKeyInjectResult. **/
using OutputGetALLKeyInjectResult = struct OutputGetALLKeyInjectResult {
    vector_KeyInjectionReturnCode_t keystatus;
};
/** Output structure for GetSeed. **/
using OutputGetSeed = struct OutputGetSeed { getseedresult seed_result; };
/** Output structure for SecAccVerify. **/
using OutputSecAccVerify = struct OutputSecAccVerify {
    crypresult sec_acc_ver_result;
};
/** Output structure for GetHash. **/
using OutputGetHash = struct OutputGetHash { gethashresult hash_result; };
/** Output structure for RsaVerify. **/
using OutputRsaVerify = struct OutputRsaVerify { crypresult rsa_ver_result; };
/** Output structure for GetLifecycle. **/
using OutputGetLifecycle = struct OutputGetLifecycle {
    LifecycleState current_lifecycle_state;
};
/** Output structure for GetSignatureKeyType. **/
using OutputGetSignatureKeyType = struct OutputGetSignatureKeyType {
    SignatureKeyType current_signature_key_type;
};
/** Output structure for SetLifecycle. **/
using OutputSetLifecycle = struct OutputSetLifecycle {
    crypresult set_lifecycle_result;
};
/** Output structure for GetRBChallenge. **/
using OutputGetRBChallenge = struct OutputGetRBChallenge {
    getseedresult challenge_result;
};
/** Output structure for VerifyRBResponse. **/
using OutputVerifyRBResponse = struct OutputVerifyRBResponse {
    crypresult result;
};
/** Output structure for SetSecureFlag. **/
using OutputSetSecureFlag = struct OutputSetSecureFlag { crypresult result; };
/** Output structure for GetSecureFlag. **/
using OutputGetSecureFlag = struct OutputGetSecureFlag {
    SecureFlagResult result;
};
using OutputInjectOEMKey = struct OutputInjectOEMKey { op_status result; };
using OutputInjectSWK1K2 = struct OutputInjectSWK1K2 { op_status result; };
using OutputVerifyBFSignature = struct OutputVerifyBFSignature {
    op_status result;
};
using OutputGenerateHash = struct OutputGenerateHash { gethashresult result; };
using OutputGetPublicKeyCheckSum = struct OutputGetPublicKeyCheckSum {
    pubkey_sum result;
};
using OutputGetKeyStatus = struct OutputGetKeyStatus { getkeystate result; };
using OutputResetRPAKey = struct OutputResetRPAKey { op_status result; };
using OutputVerifyOEMResponse = struct OutputVerifyOEMResponse {
    op_status result;
};
using OutputGetTC377Lifecycle = struct OutputGetTC377Lifecycle {
    LifecycleState current_lifecycle_state;
};
using OutputSetJtagPflashPassword = struct OutputSetJtagPflashPassword {
    uint8_t result;
};
using OutputGetJtagPflashProtectionStatus =
    struct OutputGetJtagPflashProtectionStatus {
    uint8_t result;
};
using OutputGetHSMStatus = struct OutputGetHSMStatus { uint8_t result; };

namespace skeleton {

class SecManagerInterfaceSkeleton {
 public:
    SecManagerInterfaceSkeleton(
        const ara::com::InstanceIdentifier &instanceID,
        ara::com::MethodCallProcessingMode mode =
            ara::com::MethodCallProcessingMode::kEvent) {}
    virtual ara::core::Future<OutputInjectKey> InjectKey(
        const uint8_t input0, const vector_uint8_t input1) = 0;
    virtual ara::core::Future<OutputGetKeyInjectResult> GetKeyInjectResult(
        const uint8_t input0, const uint8_t input1) = 0;
    virtual ara::core::Future<OutputGetALLKeyInjectResult>
        GetALLKeyInjectResult(const vector_uint8_t input0) = 0;
    virtual ara::core::Future<OutputGetSeed> GetSeed(const uint32_t input0) = 0;
    virtual ara::core::Future<OutputSecAccVerify> SecAccVerify(
        const secaccverifyrequest input0) = 0;
    virtual ara::core::Future<OutputGetHash> GetHash(
        const gethashrequest input0) = 0;
    virtual ara::core::Future<OutputRsaVerify> RsaVerify(
        const rsaverifyrequest input0) = 0;
    virtual ara::core::Future<OutputGetLifecycle> GetLifecycle(void) = 0;
    virtual ara::core::Future<OutputGetSignatureKeyType> GetSignatureKeyType(
        void) = 0;
    virtual ara::core::Future<OutputSetLifecycle> SetLifecycle(
        const vector_uint8_t input0) = 0;
    virtual ara::core::Future<OutputGetRBChallenge> GetRBChallenge(void) = 0;
    virtual ara::core::Future<OutputVerifyRBResponse> VerifyRBResponse(
        const vector_uint8_t input0) = 0;
    virtual ara::core::Future<OutputSetSecureFlag> SetSecureFlag(
        const uint8_t input0) = 0;
    virtual ara::core::Future<OutputGetSecureFlag> GetSecureFlag(void) = 0;
    virtual ara::core::Future<OutputInjectOEMKey> InjectOEMKey(
        const KeyID key_id, const vector_uint8_t key_data) = 0;
    virtual ara::core::Future<OutputInjectSWK1K2> InjectSWK1K2(
        const vector_uint8_t swk1, const vector_uint8_t swk2) = 0;
    virtual ara::core::Future<OutputVerifyBFSignature> VerifyBFSignature(
        const vector_uint8_t signature, const vector_uint8_t hash,
        const rsaalrorithm algo) = 0;
    virtual ara::core::Future<OutputGenerateHash> GenerateHash(
        const vector_uint8_t data, const hashalgorithm algo) = 0;
    virtual ara::core::Future<OutputGetPublicKeyCheckSum>
        GetPublicKeyCheckSum() = 0;
    virtual ara::core::Future<OutputGetKeyStatus> GetKeyStatus(
        const KeyID key_id) = 0;
    virtual ara::core::Future<OutputResetRPAKey> ResetRPAKey(
        const vector_uint8_t rpa_key) = 0;
    virtual ara::core::Future<OutputVerifyOEMResponse> VerifyOEMResponse(
        const OemSAResponse oem_response) = 0;
    virtual ara::core::Future<OutputGetTC377Lifecycle> GetTC377Lifecycle() = 0;
    virtual ara::core::Future<OutputSetJtagPflashPassword>
        SetJtagPflashPassword(const vector_uint8_t jtag_pwd,
                              const vector_uint8_t pflash_pwd,
                              const KeyOpCode op_code) = 0;
    virtual ara::core::Future<OutputGetJtagPflashProtectionStatus>
        GetJtagPflashProtectionStatus() = 0;
    virtual ara::core::Future<OutputGetHSMStatus> GetHSMStatus() = 0;

    void OfferService() {}
    int StopOfferService(void) { return 0; }
};

}  // namespace skeleton
}  // namespace sec_manager
}  // namespace wave3
}  // namespace bosch
}  // namespace com
#endif