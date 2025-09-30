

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
 * \\file  secmanagerinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SecManagerInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/sec_manager/secmanagerinterface_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sec_manager 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassInjectKey = ara::com::SkeletonMethod<OutputInjectKey, uint8_t, vector_uint8_t>;
using ExecuterClassGetKeyInjectResult = ara::com::SkeletonMethod<OutputGetKeyInjectResult, uint8_t, uint8_t>;
using ExecuterClassGetALLKeyInjectResult = ara::com::SkeletonMethod<OutputGetALLKeyInjectResult, vector_uint8_t>;
using ExecuterClassGetSeed = ara::com::SkeletonMethod<OutputGetSeed, uint32_t>;
using ExecuterClassSecAccVerify = ara::com::SkeletonMethod<OutputSecAccVerify, secaccverifyrequest>;
using ExecuterClassGetHash = ara::com::SkeletonMethod<OutputGetHash, gethashrequest>;
using ExecuterClassRsaVerify = ara::com::SkeletonMethod<OutputRsaVerify, rsaverifyrequest>;
using ExecuterClassGetLifecycle = ara::com::SkeletonMethod<OutputGetLifecycle>;
using ExecuterClassGetSignatureKeyType = ara::com::SkeletonMethod<OutputGetSignatureKeyType>;
using ExecuterClassSetLifecycle = ara::com::SkeletonMethod<OutputSetLifecycle, vector_uint8_t>;
using ExecuterClassGetRBChallenge = ara::com::SkeletonMethod<OutputGetRBChallenge>;
using ExecuterClassVerifyRBResponse = ara::com::SkeletonMethod<OutputVerifyRBResponse, vector_uint8_t>;
using ExecuterClassSetSecureFlag = ara::com::SkeletonMethod<OutputSetSecureFlag, uint8_t>;
using ExecuterClassGetSecureFlag = ara::com::SkeletonMethod<OutputGetSecureFlag>;
using ExecuterClassInjectOEMKey = ara::com::SkeletonMethod<OutputInjectOEMKey, KeyID, vector_uint8_t>;
using ExecuterClassInjectSWK1K2 = ara::com::SkeletonMethod<OutputInjectSWK1K2, vector_uint8_t, vector_uint8_t>;
using ExecuterClassVerifyBFSignature = ara::com::SkeletonMethod<OutputVerifyBFSignature, vector_uint8_t, vector_uint8_t, rsaalrorithm>;
using ExecuterClassGenerateHash = ara::com::SkeletonMethod<OutputGenerateHash, vector_uint8_t, hashalgorithm>;
using ExecuterClassGetPublicKeyCheckSum = ara::com::SkeletonMethod<OutputGetPublicKeyCheckSum>;
using ExecuterClassGetKeyStatus = ara::com::SkeletonMethod<OutputGetKeyStatus, KeyID>;
using ExecuterClassResetRPAKey = ara::com::SkeletonMethod<OutputResetRPAKey, vector_uint8_t>;
using ExecuterClassVerifyOEMResponse = ara::com::SkeletonMethod<OutputVerifyOEMResponse, OemSAResponse>;
using ExecuterClassGetTC377Lifecycle = ara::com::SkeletonMethod<OutputGetTC377Lifecycle>;
using ExecuterClassSetJtagPflashPassword = ara::com::SkeletonMethod<OutputSetJtagPflashPassword, vector_uint8_t, vector_uint8_t, KeyOpCode>;
using ExecuterClassGetJtagPflashProtectionStatus = ara::com::SkeletonMethod<OutputGetJtagPflashProtectionStatus>;
using ExecuterClassGetHSMStatus = ara::com::SkeletonMethod<OutputGetHSMStatus>;
} // namespace methods



class SecManagerInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<26> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<26>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using InjectKeyOutput = OutputInjectKey;
    using GetKeyInjectResultOutput = OutputGetKeyInjectResult;
    using GetALLKeyInjectResultOutput = OutputGetALLKeyInjectResult;
    using GetSeedOutput = OutputGetSeed;
    using SecAccVerifyOutput = OutputSecAccVerify;
    using GetHashOutput = OutputGetHash;
    using RsaVerifyOutput = OutputRsaVerify;
    using GetLifecycleOutput = OutputGetLifecycle;
    using GetSignatureKeyTypeOutput = OutputGetSignatureKeyType;
    using SetLifecycleOutput = OutputSetLifecycle;
    using GetRBChallengeOutput = OutputGetRBChallenge;
    using VerifyRBResponseOutput = OutputVerifyRBResponse;
    using SetSecureFlagOutput = OutputSetSecureFlag;
    using GetSecureFlagOutput = OutputGetSecureFlag;
    using InjectOEMKeyOutput = OutputInjectOEMKey;
    using InjectSWK1K2Output = OutputInjectSWK1K2;
    using VerifyBFSignatureOutput = OutputVerifyBFSignature;
    using GenerateHashOutput = OutputGenerateHash;
    using GetPublicKeyCheckSumOutput = OutputGetPublicKeyCheckSum;
    using GetKeyStatusOutput = OutputGetKeyStatus;
    using ResetRPAKeyOutput = OutputResetRPAKey;
    using VerifyOEMResponseOutput = OutputVerifyOEMResponse;
    using GetTC377LifecycleOutput = OutputGetTC377Lifecycle;
    using SetJtagPflashPasswordOutput = OutputSetJtagPflashPassword;
    using GetJtagPflashProtectionStatusOutput = OutputGetJtagPflashProtectionStatus;
    using GetHSMStatusOutput = OutputGetHSMStatus;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifier
     *
     * @param instanceID Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00130]}
     */
    SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceSpecifier
     *
     * @param instanceSpec Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00152]}
     */
    SecManagerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifierContainer
     *
     * @param instanceIDs The container holds a list of InstanceIdentifier. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00153]}
     */
    SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~SecManagerInterfaceSkeleton() override;
            
    /**
     * @brief Offer the service instance.
     *
     * Offers a service to the applications. Method is idempotent - could be called repeatedly.
     *
     * @return A ComErrc::kFieldValueIsNotValid error is returned if the offered service contains a Field, and the field value is not valid.
     * Additionally, the service shall not be offered.
     *
     * @ID{[SWS_CM_00101]}
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Stops offering a service to the applications. Method is idempotent - could be called repeatedly.
      *
      * @ID{[SWS_CM_00111]}
      */
    void StopOfferService();
 

    /**
     * @brief Method functions.
     *
     * A pure virtual method shall be defined inside the specific ServiceSkeleton class for each provided method of the service.
     * The name of this method and its parameters are derived from the signature of the provided service method.
     * The service method input parameters shall become input parameters of the respective method defined inside the ServiceSkeleton class.
     * An Output type combining the possible output parameters shall be provided inside the ServiceSkeleton class.
     *
     * @return The method shall return an ara::core::Future object wrapping the output parameters as result.
     * 
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputInjectKey> InjectKey(const uint8_t key_id,  const vector_uint8_t key_payload) = 0;
      virtual ara::core::Future<OutputGetKeyInjectResult> GetKeyInjectResult(const uint8_t key_id,  const uint8_t storage_location) = 0;
      virtual ara::core::Future<OutputGetALLKeyInjectResult> GetALLKeyInjectResult(const vector_uint8_t keylist) = 0;
      virtual ara::core::Future<OutputGetSeed> GetSeed(const uint32_t seed_len) = 0;
      virtual ara::core::Future<OutputSecAccVerify> SecAccVerify(const secaccverifyrequest sec_acc_req) = 0;
      virtual ara::core::Future<OutputGetHash> GetHash(const gethashrequest hash_req) = 0;
      virtual ara::core::Future<OutputRsaVerify> RsaVerify(const rsaverifyrequest rsa_ver_req) = 0;
      virtual ara::core::Future<OutputGetLifecycle> GetLifecycle() = 0;
      virtual ara::core::Future<OutputGetSignatureKeyType> GetSignatureKeyType() = 0;
      virtual ara::core::Future<OutputSetLifecycle> SetLifecycle(const vector_uint8_t set_lifecycle_req) = 0;
      virtual ara::core::Future<OutputGetRBChallenge> GetRBChallenge() = 0;
      virtual ara::core::Future<OutputVerifyRBResponse> VerifyRBResponse(const vector_uint8_t rb_response) = 0;
      virtual ara::core::Future<OutputSetSecureFlag> SetSecureFlag(const uint8_t flag) = 0;
      virtual ara::core::Future<OutputGetSecureFlag> GetSecureFlag() = 0;
      virtual ara::core::Future<OutputInjectOEMKey> InjectOEMKey(const KeyID key_id,  const vector_uint8_t key_data) = 0;
      virtual ara::core::Future<OutputInjectSWK1K2> InjectSWK1K2(const vector_uint8_t swk1,  const vector_uint8_t swk2) = 0;
      virtual ara::core::Future<OutputVerifyBFSignature> VerifyBFSignature(const vector_uint8_t signature,  const vector_uint8_t hash,  const rsaalrorithm algo) = 0;
      virtual ara::core::Future<OutputGenerateHash> GenerateHash(const vector_uint8_t data,  const hashalgorithm algo) = 0;
      virtual ara::core::Future<OutputGetPublicKeyCheckSum> GetPublicKeyCheckSum() = 0;
      virtual ara::core::Future<OutputGetKeyStatus> GetKeyStatus(const KeyID key_id) = 0;
      virtual ara::core::Future<OutputResetRPAKey> ResetRPAKey(const vector_uint8_t rpa_key) = 0;
      virtual ara::core::Future<OutputVerifyOEMResponse> VerifyOEMResponse(const OemSAResponse oem_response) = 0;
      virtual ara::core::Future<OutputGetTC377Lifecycle> GetTC377Lifecycle() = 0;
      virtual ara::core::Future<OutputSetJtagPflashPassword> SetJtagPflashPassword(const vector_uint8_t jtag_pwd,  const vector_uint8_t pflash_pwd,  const KeyOpCode op_code) = 0;
      virtual ara::core::Future<OutputGetJtagPflashProtectionStatus> GetJtagPflashProtectionStatus() = 0;
      virtual ara::core::Future<OutputGetHSMStatus> GetHSMStatus() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassInjectKey executerInstanceInjectKey{};
    methods::ExecuterClassGetKeyInjectResult executerInstanceGetKeyInjectResult{};
    methods::ExecuterClassGetALLKeyInjectResult executerInstanceGetALLKeyInjectResult{};
    methods::ExecuterClassGetSeed executerInstanceGetSeed{};
    methods::ExecuterClassSecAccVerify executerInstanceSecAccVerify{};
    methods::ExecuterClassGetHash executerInstanceGetHash{};
    methods::ExecuterClassRsaVerify executerInstanceRsaVerify{};
    methods::ExecuterClassGetLifecycle executerInstanceGetLifecycle{};
    methods::ExecuterClassGetSignatureKeyType executerInstanceGetSignatureKeyType{};
    methods::ExecuterClassSetLifecycle executerInstanceSetLifecycle{};
    methods::ExecuterClassGetRBChallenge executerInstanceGetRBChallenge{};
    methods::ExecuterClassVerifyRBResponse executerInstanceVerifyRBResponse{};
    methods::ExecuterClassSetSecureFlag executerInstanceSetSecureFlag{};
    methods::ExecuterClassGetSecureFlag executerInstanceGetSecureFlag{};
    methods::ExecuterClassInjectOEMKey executerInstanceInjectOEMKey{};
    methods::ExecuterClassInjectSWK1K2 executerInstanceInjectSWK1K2{};
    methods::ExecuterClassVerifyBFSignature executerInstanceVerifyBFSignature{};
    methods::ExecuterClassGenerateHash executerInstanceGenerateHash{};
    methods::ExecuterClassGetPublicKeyCheckSum executerInstanceGetPublicKeyCheckSum{};
    methods::ExecuterClassGetKeyStatus executerInstanceGetKeyStatus{};
    methods::ExecuterClassResetRPAKey executerInstanceResetRPAKey{};
    methods::ExecuterClassVerifyOEMResponse executerInstanceVerifyOEMResponse{};
    methods::ExecuterClassGetTC377Lifecycle executerInstanceGetTC377Lifecycle{};
    methods::ExecuterClassSetJtagPflashPassword executerInstanceSetJtagPflashPassword{};
    methods::ExecuterClassGetJtagPflashProtectionStatus executerInstanceGetJtagPflashProtectionStatus{};
    methods::ExecuterClassGetHSMStatus executerInstanceGetHSMStatus{};
};

} // namespace skeleton
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
