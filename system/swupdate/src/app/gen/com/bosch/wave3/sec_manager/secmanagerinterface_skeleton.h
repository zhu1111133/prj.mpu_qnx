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
     using ExecuterClassInjectKey = ara::com::SkeletonMethod<OutputInjectKey,uint8_t,vector_uint8_t>;
     using ExecuterClassGetKeyInjectResult = ara::com::SkeletonMethod<OutputGetKeyInjectResult,uint8_t,uint8_t>;
     using ExecuterClassGetALLKeyInjectResult = ara::com::SkeletonMethod<OutputGetALLKeyInjectResult,vector_uint8_t>;
     using ExecuterClassGetSeed = ara::com::SkeletonMethod<OutputGetSeed,uint32_t>;
     using ExecuterClassSecAccVerify = ara::com::SkeletonMethod<OutputSecAccVerify,secaccverifyrequest>;
     using ExecuterClassGetHash = ara::com::SkeletonMethod<OutputGetHash,gethashrequest>;
     using ExecuterClassRsaVerify = ara::com::SkeletonMethod<OutputRsaVerify,rsaverifyrequest>;
     using ExecuterClassGetLifecycle = ara::com::SkeletonMethod<OutputGetLifecycle>;
     using ExecuterClassGetSignatureKeyType = ara::com::SkeletonMethod<OutputGetSignatureKeyType>;
     using ExecuterClassSetLifecycle = ara::com::SkeletonMethod<OutputSetLifecycle,vector_uint8_t>;
     using ExecuterClassGetRBChallenge = ara::com::SkeletonMethod<OutputGetRBChallenge>;
     using ExecuterClassVerifyRBResponse = ara::com::SkeletonMethod<OutputVerifyRBResponse,vector_uint8_t>;
     using ExecuterClassSetSecureFlag = ara::com::SkeletonMethod<OutputSetSecureFlag,uint8_t>;
     using ExecuterClassGetSecureFlag = ara::com::SkeletonMethod<OutputGetSecureFlag>;
} // namespace methods




class SecManagerInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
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
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    SecManagerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~SecManagerInterfaceSkeleton();
            
    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService();
 

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputInjectKey> InjectKey(const uint8_t input0, const vector_uint8_t input1) = 0;
      virtual ara::core::Future<OutputGetKeyInjectResult> GetKeyInjectResult(const uint8_t input0, const uint8_t input1) = 0;
      virtual ara::core::Future<OutputGetALLKeyInjectResult> GetALLKeyInjectResult(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetSeed> GetSeed(const uint32_t input0) = 0;
      virtual ara::core::Future<OutputSecAccVerify> SecAccVerify(const secaccverifyrequest input0) = 0;
      virtual ara::core::Future<OutputGetHash> GetHash(const gethashrequest input0) = 0;
      virtual ara::core::Future<OutputRsaVerify> RsaVerify(const rsaverifyrequest input0) = 0;
      virtual ara::core::Future<OutputGetLifecycle> GetLifecycle(void) = 0;
      virtual ara::core::Future<OutputGetSignatureKeyType> GetSignatureKeyType(void) = 0;
      virtual ara::core::Future<OutputSetLifecycle> SetLifecycle(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetRBChallenge> GetRBChallenge(void) = 0;
      virtual ara::core::Future<OutputVerifyRBResponse> VerifyRBResponse(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputSetSecureFlag> SetSecureFlag(const uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetSecureFlag> GetSecureFlag(void) = 0;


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
};

} // namespace skeleton
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
