

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  secmanagerinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SecManagerInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_crypresult.h"
#include "impl_type_hashalgorithm.h"
#include "impl_type_keyid.h"
#include "impl_type_keyopcode.h"
#include "impl_type_lifecyclestate.h"
#include "impl_type_op_status.h"
#include "impl_type_rsaalrorithm.h"
#include "impl_type_secaccverifyrequest.h"
#include "impl_type_signaturekeytype.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "impl_type_getkeystate.h"
#include "impl_type_getseedresult.h"
#include "impl_type_keyinjectionresult.h"
#include "impl_type_oemsaresponse.h"
#include "impl_type_pubkey_sum.h"
#include "impl_type_rsaverifyrequest.h"
#include "impl_type_secureflagresult.h"
#include "impl_type_vector_keyinjectionreturncode_t.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {

/**
 * Definition of output structures for methods.
 */
/** Output structure for InjectKey. **/
using OutputInjectKey = struct OutputInjectKey {
	  KeyInjectionResult inject_result{};
	};
/** Output structure for GetKeyInjectResult. **/
using OutputGetKeyInjectResult = struct OutputGetKeyInjectResult {
	  KeyInjectionResult inject_result{};
	};
/** Output structure for GetALLKeyInjectResult. **/
using OutputGetALLKeyInjectResult = struct OutputGetALLKeyInjectResult {
	  vector_KeyInjectionReturnCode_t keystatus{};
	};
/** Output structure for GetSeed. **/
using OutputGetSeed = struct OutputGetSeed {
	  getseedresult seed_result{};
	};
/** Output structure for SecAccVerify. **/
using OutputSecAccVerify = struct OutputSecAccVerify {
	  crypresult sec_acc_ver_result{};
	};
/** Output structure for GetHash. **/
using OutputGetHash = struct OutputGetHash {
	  gethashresult hash_result{};
	};
/** Output structure for RsaVerify. **/
using OutputRsaVerify = struct OutputRsaVerify {
	  crypresult rsa_ver_result{};
	};
/** Output structure for GetLifecycle. **/
using OutputGetLifecycle = struct OutputGetLifecycle {
	  LifecycleState current_lifecycle_state{};
	};
/** Output structure for GetSignatureKeyType. **/
using OutputGetSignatureKeyType = struct OutputGetSignatureKeyType {
	  SignatureKeyType current_signature_key_type{};
	};
/** Output structure for SetLifecycle. **/
using OutputSetLifecycle = struct OutputSetLifecycle {
	  crypresult set_lifecycle_result{};
	};
/** Output structure for GetRBChallenge. **/
using OutputGetRBChallenge = struct OutputGetRBChallenge {
	  getseedresult challenge_result{};
	};
/** Output structure for VerifyRBResponse. **/
using OutputVerifyRBResponse = struct OutputVerifyRBResponse {
	  crypresult result{};
	};
/** Output structure for SetSecureFlag. **/
using OutputSetSecureFlag = struct OutputSetSecureFlag {
	  crypresult result{};
	};
/** Output structure for GetSecureFlag. **/
using OutputGetSecureFlag = struct OutputGetSecureFlag {
	  SecureFlagResult result{};
	};
/** Output structure for InjectOEMKey. **/
using OutputInjectOEMKey = struct OutputInjectOEMKey {
	  op_status result{};
	};
/** Output structure for InjectSWK1K2. **/
using OutputInjectSWK1K2 = struct OutputInjectSWK1K2 {
	  op_status result{};
	};
/** Output structure for VerifyBFSignature. **/
using OutputVerifyBFSignature = struct OutputVerifyBFSignature {
	  op_status result{};
	};
/** Output structure for GenerateHash. **/
using OutputGenerateHash = struct OutputGenerateHash {
	  gethashresult result{};
	};
/** Output structure for GetPublicKeyCheckSum. **/
using OutputGetPublicKeyCheckSum = struct OutputGetPublicKeyCheckSum {
	  pubkey_sum result{};
	};
/** Output structure for GetKeyStatus. **/
using OutputGetKeyStatus = struct OutputGetKeyStatus {
	  getkeystate result{};
	};
/** Output structure for ResetRPAKey. **/
using OutputResetRPAKey = struct OutputResetRPAKey {
	  op_status result{};
	};
/** Output structure for VerifyOEMResponse. **/
using OutputVerifyOEMResponse = struct OutputVerifyOEMResponse {
	  op_status result{};
	};
/** Output structure for GetTC377Lifecycle. **/
using OutputGetTC377Lifecycle = struct OutputGetTC377Lifecycle {
	  LifecycleState current_lifecycle_state{};
	};
/** Output structure for SetJtagPflashPassword. **/
using OutputSetJtagPflashPassword = struct OutputSetJtagPflashPassword {
	  uint8_t result{};
	};
/** Output structure for GetJtagPflashProtectionStatus. **/
using OutputGetJtagPflashProtectionStatus = struct OutputGetJtagPflashProtectionStatus {
	  uint8_t result{};
	};
/** Output structure for GetHSMStatus. **/
using OutputGetHSMStatus = struct OutputGetHSMStatus {
	  uint8_t result{};
	};

class SecManagerInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.sec_manager.SecManagerInterface")};
        return identifier;
    }
};

} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
