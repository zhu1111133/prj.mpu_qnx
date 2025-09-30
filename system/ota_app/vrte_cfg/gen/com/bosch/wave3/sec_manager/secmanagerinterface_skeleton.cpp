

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
 * \\file   secmanagerinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for SecManagerInterface
 *
 */
#include "com/bosch/wave3/sec_manager/secmanagerinterface_skeleton.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_mapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_serializer.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sec_manager 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetSecManagerInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance SecManagerInterface_ProvidedImplicitServiceInstances
    {
        &(GetSecManagerInterfaceServiceIntfCfg()),
        0U
    };
    return SecManagerInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for InjectKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_InjectKey(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetKeyInjectResult
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetKeyInjectResult(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetALLKeyInjectResult
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetALLKeyInjectResult(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetSeed
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSeed(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SecAccVerify
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SecAccVerify(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetHash
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetHash(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for RsaVerify
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RsaVerify(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetLifecycle
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetLifecycle(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetSignatureKeyType
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSignatureKeyType(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SetLifecycle
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetLifecycle(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetRBChallenge
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetRBChallenge(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for VerifyRBResponse
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_VerifyRBResponse(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SetSecureFlag
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetSecureFlag(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetSecureFlag
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSecureFlag(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for InjectOEMKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_InjectOEMKey(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for InjectSWK1K2
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_InjectSWK1K2(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for VerifyBFSignature
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_VerifyBFSignature(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GenerateHash
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GenerateHash(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetPublicKeyCheckSum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPublicKeyCheckSum(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetKeyStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetKeyStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for ResetRPAKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ResetRPAKey(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for VerifyOEMResponse
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_VerifyOEMResponse(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetTC377Lifecycle
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetTC377Lifecycle(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SetJtagPflashPassword
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetJtagPflashPassword(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetJtagPflashProtectionStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetJtagPflashProtectionStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for GetHSMStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetHSMStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}


SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void SecManagerInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetSecManagerInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for SecManagerInterface Skeleton not configured."}
            .c_str()
        );
    }

    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    auto result{::com::sd::Runtime::GetInstance().registerSkeleton(providedInstance_)};
    if (!result.HasValue())
    {
      auto error{result.Error()};
      Logger::GetInstance().LogError() << "Error during Skeleton registration: " << error.Message();
      // keyword-check-suppress
      error.ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(providedInstance_.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_payload>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_id>(settings), std::move(adc1p_InjectKey)));
        factory.createObject(this->executerInstanceInjectKey,
            "InjectKey",
            methodQueue_,
            std::move(adc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectKey));
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_storage_location>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>> adc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_key_id>(settings), std::move(adc1p_GetKeyInjectResult)));
        factory.createObject(this->executerInstanceGetKeyInjectResult,
            "GetKeyInjectResult",
            methodQueue_,
            std::move(adc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetALLKeyInjectResult_keylist>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetALLKeyInjectResult,
            "GetALLKeyInjectResult",
            methodQueue_,
            std::move(adc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetALLKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_GetSeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetSeed_seed_len>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSeed,
            "GetSeed",
            methodQueue_,
            std::move(adc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSeed));
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>> adc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_SecAccVerify_sec_acc_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSecAccVerify,
            "SecAccVerify",
            methodQueue_,
            std::move(adc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SecAccVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SecAccVerify));
        // (de-)serializers and carriers for SecManagerInterface GetHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>> adc1p_GetHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetHash_hash_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetHash,
            "GetHash",
            methodQueue_,
            std::move(adc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHash));
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>> adc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_RsaVerify_rsa_ver_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRsaVerify,
            "RsaVerify",
            methodQueue_,
            std::move(adc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_RsaVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RsaVerify));
        factory.createObject(this->executerInstanceGetLifecycle,
            "GetLifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLifecycle));
        factory.createObject(this->executerInstanceGetSignatureKeyType,
            "GetSignatureKeyType",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSignatureKeyType>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSignatureKeyType));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetLifecycle_set_lifecycle_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetLifecycle,
            "SetLifecycle",
            methodQueue_,
            std::move(adc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLifecycle));
        factory.createObject(this->executerInstanceGetRBChallenge,
            "GetRBChallenge",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetRBChallenge>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetRBChallenge));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyRBResponse_rb_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyRBResponse,
            "VerifyRBResponse",
            methodQueue_,
            std::move(adc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyRBResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyRBResponse));
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetSecureFlag_flag>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSecureFlag,
            "SetSecureFlag",
            methodQueue_,
            std::move(adc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSecureFlag));
        factory.createObject(this->executerInstanceGetSecureFlag,
            "GetSecureFlag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSecureFlag));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>> adc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_id>(settings), std::move(adc1p_InjectOEMKey)));
        factory.createObject(this->executerInstanceInjectOEMKey,
            "InjectOEMKey",
            methodQueue_,
            std::move(adc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectOEMKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectOEMKey));
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk2>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk1>(settings), std::move(adc1p_InjectSWK1K2)));
        factory.createObject(this->executerInstanceInjectSWK1K2,
            "InjectSWK1K2",
            methodQueue_,
            std::move(adc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectSWK1K2>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectSWK1K2));
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>> adc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>> adc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_hash>(settings), std::move(adc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> adc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_signature>(settings), std::move(adc2p_VerifyBFSignature)));
        factory.createObject(this->executerInstanceVerifyBFSignature,
            "VerifyBFSignature",
            methodQueue_,
            std::move(adc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyBFSignature>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyBFSignature));
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>> adc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>> adc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_data>(settings), std::move(adc1p_GenerateHash)));
        factory.createObject(this->executerInstanceGenerateHash,
            "GenerateHash",
            methodQueue_,
            std::move(adc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GenerateHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GenerateHash));
        factory.createObject(this->executerInstanceGetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPublicKeyCheckSum));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>> adc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyStatus_key_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetKeyStatus,
            "GetKeyStatus",
            methodQueue_,
            std::move(adc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyStatus));
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_ResetRPAKey_rpa_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceResetRPAKey,
            "ResetRPAKey",
            methodQueue_,
            std::move(adc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_ResetRPAKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ResetRPAKey));
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>> adc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyOEMResponse_oem_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyOEMResponse,
            "VerifyOEMResponse",
            methodQueue_,
            std::move(adc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyOEMResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyOEMResponse));
        factory.createObject(this->executerInstanceGetTC377Lifecycle,
            "GetTC377Lifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetTC377Lifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetTC377Lifecycle));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>> adc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_op_code>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>> adc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(adc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> adc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(adc2p_SetJtagPflashPassword)));
        factory.createObject(this->executerInstanceSetJtagPflashPassword,
            "SetJtagPflashPassword",
            methodQueue_,
            std::move(adc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetJtagPflashPassword>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetJtagPflashPassword));
        factory.createObject(this->executerInstanceGetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetJtagPflashProtectionStatus));
        factory.createObject(this->executerInstanceGetHSMStatus,
            "GetHSMStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHSMStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHSMStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_payload>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_id>(settings), std::move(adc1p_InjectKey)));
        factory.createObject(this->executerInstanceInjectKey,
            "InjectKey",
            methodQueue_,
            std::move(adc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectKey));
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_storage_location>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>> adc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_key_id>(settings), std::move(adc1p_GetKeyInjectResult)));
        factory.createObject(this->executerInstanceGetKeyInjectResult,
            "GetKeyInjectResult",
            methodQueue_,
            std::move(adc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetALLKeyInjectResult_keylist>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetALLKeyInjectResult,
            "GetALLKeyInjectResult",
            methodQueue_,
            std::move(adc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetALLKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_GetSeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetSeed_seed_len>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSeed,
            "GetSeed",
            methodQueue_,
            std::move(adc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSeed));
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>> adc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_SecAccVerify_sec_acc_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSecAccVerify,
            "SecAccVerify",
            methodQueue_,
            std::move(adc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SecAccVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SecAccVerify));
        // (de-)serializers and carriers for SecManagerInterface GetHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>> adc1p_GetHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetHash_hash_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetHash,
            "GetHash",
            methodQueue_,
            std::move(adc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHash));
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>> adc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_RsaVerify_rsa_ver_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRsaVerify,
            "RsaVerify",
            methodQueue_,
            std::move(adc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_RsaVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RsaVerify));
        factory.createObject(this->executerInstanceGetLifecycle,
            "GetLifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLifecycle));
        factory.createObject(this->executerInstanceGetSignatureKeyType,
            "GetSignatureKeyType",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSignatureKeyType>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSignatureKeyType));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetLifecycle_set_lifecycle_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetLifecycle,
            "SetLifecycle",
            methodQueue_,
            std::move(adc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLifecycle));
        factory.createObject(this->executerInstanceGetRBChallenge,
            "GetRBChallenge",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetRBChallenge>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetRBChallenge));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyRBResponse_rb_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyRBResponse,
            "VerifyRBResponse",
            methodQueue_,
            std::move(adc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyRBResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyRBResponse));
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetSecureFlag_flag>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSecureFlag,
            "SetSecureFlag",
            methodQueue_,
            std::move(adc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSecureFlag));
        factory.createObject(this->executerInstanceGetSecureFlag,
            "GetSecureFlag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSecureFlag));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>> adc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_id>(settings), std::move(adc1p_InjectOEMKey)));
        factory.createObject(this->executerInstanceInjectOEMKey,
            "InjectOEMKey",
            methodQueue_,
            std::move(adc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectOEMKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectOEMKey));
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk2>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk1>(settings), std::move(adc1p_InjectSWK1K2)));
        factory.createObject(this->executerInstanceInjectSWK1K2,
            "InjectSWK1K2",
            methodQueue_,
            std::move(adc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectSWK1K2>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectSWK1K2));
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>> adc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>> adc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_hash>(settings), std::move(adc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> adc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_signature>(settings), std::move(adc2p_VerifyBFSignature)));
        factory.createObject(this->executerInstanceVerifyBFSignature,
            "VerifyBFSignature",
            methodQueue_,
            std::move(adc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyBFSignature>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyBFSignature));
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>> adc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>> adc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_data>(settings), std::move(adc1p_GenerateHash)));
        factory.createObject(this->executerInstanceGenerateHash,
            "GenerateHash",
            methodQueue_,
            std::move(adc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GenerateHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GenerateHash));
        factory.createObject(this->executerInstanceGetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPublicKeyCheckSum));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>> adc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyStatus_key_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetKeyStatus,
            "GetKeyStatus",
            methodQueue_,
            std::move(adc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyStatus));
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_ResetRPAKey_rpa_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceResetRPAKey,
            "ResetRPAKey",
            methodQueue_,
            std::move(adc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_ResetRPAKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ResetRPAKey));
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>> adc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyOEMResponse_oem_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyOEMResponse,
            "VerifyOEMResponse",
            methodQueue_,
            std::move(adc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyOEMResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyOEMResponse));
        factory.createObject(this->executerInstanceGetTC377Lifecycle,
            "GetTC377Lifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetTC377Lifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetTC377Lifecycle));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>> adc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_op_code>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>> adc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(adc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> adc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(adc2p_SetJtagPflashPassword)));
        factory.createObject(this->executerInstanceSetJtagPflashPassword,
            "SetJtagPflashPassword",
            methodQueue_,
            std::move(adc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetJtagPflashPassword>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetJtagPflashPassword));
        factory.createObject(this->executerInstanceGetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetJtagPflashProtectionStatus));
        factory.createObject(this->executerInstanceGetHSMStatus,
            "GetHSMStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHSMStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHSMStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_payload>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_id>(settings), std::move(adc1p_InjectKey)));
        factory.createObject(this->executerInstanceInjectKey,
            "InjectKey",
            methodQueue_,
            std::move(adc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectKey));
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_storage_location>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>> adc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_key_id>(settings), std::move(adc1p_GetKeyInjectResult)));
        factory.createObject(this->executerInstanceGetKeyInjectResult,
            "GetKeyInjectResult",
            methodQueue_,
            std::move(adc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetALLKeyInjectResult_keylist>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetALLKeyInjectResult,
            "GetALLKeyInjectResult",
            methodQueue_,
            std::move(adc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetALLKeyInjectResult));
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_GetSeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetSeed_seed_len>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSeed,
            "GetSeed",
            methodQueue_,
            std::move(adc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSeed));
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>> adc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_SecAccVerify_sec_acc_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSecAccVerify,
            "SecAccVerify",
            methodQueue_,
            std::move(adc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SecAccVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SecAccVerify));
        // (de-)serializers and carriers for SecManagerInterface GetHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>> adc1p_GetHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetHash_hash_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetHash,
            "GetHash",
            methodQueue_,
            std::move(adc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHash));
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>> adc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Deserializer_RsaVerify_rsa_ver_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRsaVerify,
            "RsaVerify",
            methodQueue_,
            std::move(adc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_RsaVerify>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RsaVerify));
        factory.createObject(this->executerInstanceGetLifecycle,
            "GetLifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLifecycle));
        factory.createObject(this->executerInstanceGetSignatureKeyType,
            "GetSignatureKeyType",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSignatureKeyType>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSignatureKeyType));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetLifecycle_set_lifecycle_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetLifecycle,
            "SetLifecycle",
            methodQueue_,
            std::move(adc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetLifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLifecycle));
        factory.createObject(this->executerInstanceGetRBChallenge,
            "GetRBChallenge",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetRBChallenge>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetRBChallenge));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyRBResponse_rb_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyRBResponse,
            "VerifyRBResponse",
            methodQueue_,
            std::move(adc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyRBResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyRBResponse));
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetSecureFlag_flag>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSecureFlag,
            "SetSecureFlag",
            methodQueue_,
            std::move(adc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSecureFlag));
        factory.createObject(this->executerInstanceGetSecureFlag,
            "GetSecureFlag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSecureFlag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSecureFlag));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>> adc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectOEMKey_key_id>(settings), std::move(adc1p_InjectOEMKey)));
        factory.createObject(this->executerInstanceInjectOEMKey,
            "InjectOEMKey",
            methodQueue_,
            std::move(adc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectOEMKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectOEMKey));
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk2>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_InjectSWK1K2_swk1>(settings), std::move(adc1p_InjectSWK1K2)));
        factory.createObject(this->executerInstanceInjectSWK1K2,
            "InjectSWK1K2",
            methodQueue_,
            std::move(adc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectSWK1K2>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_InjectSWK1K2));
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>> adc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>> adc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_hash>(settings), std::move(adc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> adc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyBFSignature_signature>(settings), std::move(adc2p_VerifyBFSignature)));
        factory.createObject(this->executerInstanceVerifyBFSignature,
            "VerifyBFSignature",
            methodQueue_,
            std::move(adc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyBFSignature>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyBFSignature));
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>> adc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_algo>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>> adc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Deserializer_GenerateHash_data>(settings), std::move(adc1p_GenerateHash)));
        factory.createObject(this->executerInstanceGenerateHash,
            "GenerateHash",
            methodQueue_,
            std::move(adc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GenerateHash>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GenerateHash));
        factory.createObject(this->executerInstanceGetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPublicKeyCheckSum));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>> adc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyStatus_key_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetKeyStatus,
            "GetKeyStatus",
            methodQueue_,
            std::move(adc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetKeyStatus));
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Deserializer_ResetRPAKey_rpa_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceResetRPAKey,
            "ResetRPAKey",
            methodQueue_,
            std::move(adc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_ResetRPAKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ResetRPAKey));
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>> adc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyOEMResponse_oem_response>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVerifyOEMResponse,
            "VerifyOEMResponse",
            methodQueue_,
            std::move(adc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyOEMResponse>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VerifyOEMResponse));
        factory.createObject(this->executerInstanceGetTC377Lifecycle,
            "GetTC377Lifecycle",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetTC377Lifecycle>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetTC377Lifecycle));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>> adc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_op_code>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>> adc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(adc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> adc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Deserializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(adc2p_SetJtagPflashPassword)));
        factory.createObject(this->executerInstanceSetJtagPflashPassword,
            "SetJtagPflashPassword",
            methodQueue_,
            std::move(adc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetJtagPflashPassword>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetJtagPflashPassword));
        factory.createObject(this->executerInstanceGetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetJtagPflashProtectionStatus));
        factory.createObject(this->executerInstanceGetHSMStatus,
            "GetHSMStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHSMStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHSMStatus));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceInjectKey.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::InjectKey, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetKeyInjectResult.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetKeyInjectResult, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetALLKeyInjectResult.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetALLKeyInjectResult, this, std::placeholders::_1));
    executerInstanceGetSeed.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSeed, this, std::placeholders::_1));
    executerInstanceSecAccVerify.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SecAccVerify, this, std::placeholders::_1));
    executerInstanceGetHash.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetHash, this, std::placeholders::_1));
    executerInstanceRsaVerify.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::RsaVerify, this, std::placeholders::_1));
    executerInstanceGetLifecycle.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetLifecycle, this));
    executerInstanceGetSignatureKeyType.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSignatureKeyType, this));
    executerInstanceSetLifecycle.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SetLifecycle, this, std::placeholders::_1));
    executerInstanceGetRBChallenge.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetRBChallenge, this));
    executerInstanceVerifyRBResponse.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::VerifyRBResponse, this, std::placeholders::_1));
    executerInstanceSetSecureFlag.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SetSecureFlag, this, std::placeholders::_1));
    executerInstanceGetSecureFlag.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSecureFlag, this));
    executerInstanceInjectOEMKey.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::InjectOEMKey, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceInjectSWK1K2.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::InjectSWK1K2, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceVerifyBFSignature.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::VerifyBFSignature, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceGenerateHash.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GenerateHash, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetPublicKeyCheckSum.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetPublicKeyCheckSum, this));
    executerInstanceGetKeyStatus.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetKeyStatus, this, std::placeholders::_1));
    executerInstanceResetRPAKey.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::ResetRPAKey, this, std::placeholders::_1));
    executerInstanceVerifyOEMResponse.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::VerifyOEMResponse, this, std::placeholders::_1));
    executerInstanceGetTC377Lifecycle.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetTC377Lifecycle, this));
    executerInstanceSetJtagPflashPassword.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SetJtagPflashPassword, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceGetJtagPflashProtectionStatus.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetJtagPflashProtectionStatus, this));
    executerInstanceGetHSMStatus.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetHSMStatus, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceInjectKey);
    BaseClass::initComponent(this->executerInstanceGetKeyInjectResult);
    BaseClass::initComponent(this->executerInstanceGetALLKeyInjectResult);
    BaseClass::initComponent(this->executerInstanceGetSeed);
    BaseClass::initComponent(this->executerInstanceSecAccVerify);
    BaseClass::initComponent(this->executerInstanceGetHash);
    BaseClass::initComponent(this->executerInstanceRsaVerify);
    BaseClass::initComponent(this->executerInstanceGetLifecycle);
    BaseClass::initComponent(this->executerInstanceGetSignatureKeyType);
    BaseClass::initComponent(this->executerInstanceSetLifecycle);
    BaseClass::initComponent(this->executerInstanceGetRBChallenge);
    BaseClass::initComponent(this->executerInstanceVerifyRBResponse);
    BaseClass::initComponent(this->executerInstanceSetSecureFlag);
    BaseClass::initComponent(this->executerInstanceGetSecureFlag);
    BaseClass::initComponent(this->executerInstanceInjectOEMKey);
    BaseClass::initComponent(this->executerInstanceInjectSWK1K2);
    BaseClass::initComponent(this->executerInstanceVerifyBFSignature);
    BaseClass::initComponent(this->executerInstanceGenerateHash);
    BaseClass::initComponent(this->executerInstanceGetPublicKeyCheckSum);
    BaseClass::initComponent(this->executerInstanceGetKeyStatus);
    BaseClass::initComponent(this->executerInstanceResetRPAKey);
    BaseClass::initComponent(this->executerInstanceVerifyOEMResponse);
    BaseClass::initComponent(this->executerInstanceGetTC377Lifecycle);
    BaseClass::initComponent(this->executerInstanceSetJtagPflashPassword);
    BaseClass::initComponent(this->executerInstanceGetJtagPflashProtectionStatus);
    BaseClass::initComponent(this->executerInstanceGetHSMStatus);
}

SecManagerInterfaceSkeleton::~SecManagerInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceInjectKey);
    BaseClass::deinitComponent(this->executerInstanceGetKeyInjectResult);
    BaseClass::deinitComponent(this->executerInstanceGetALLKeyInjectResult);
    BaseClass::deinitComponent(this->executerInstanceGetSeed);
    BaseClass::deinitComponent(this->executerInstanceSecAccVerify);
    BaseClass::deinitComponent(this->executerInstanceGetHash);
    BaseClass::deinitComponent(this->executerInstanceRsaVerify);
    BaseClass::deinitComponent(this->executerInstanceGetLifecycle);
    BaseClass::deinitComponent(this->executerInstanceGetSignatureKeyType);
    BaseClass::deinitComponent(this->executerInstanceSetLifecycle);
    BaseClass::deinitComponent(this->executerInstanceGetRBChallenge);
    BaseClass::deinitComponent(this->executerInstanceVerifyRBResponse);
    BaseClass::deinitComponent(this->executerInstanceSetSecureFlag);
    BaseClass::deinitComponent(this->executerInstanceGetSecureFlag);
    BaseClass::deinitComponent(this->executerInstanceInjectOEMKey);
    BaseClass::deinitComponent(this->executerInstanceInjectSWK1K2);
    BaseClass::deinitComponent(this->executerInstanceVerifyBFSignature);
    BaseClass::deinitComponent(this->executerInstanceGenerateHash);
    BaseClass::deinitComponent(this->executerInstanceGetPublicKeyCheckSum);
    BaseClass::deinitComponent(this->executerInstanceGetKeyStatus);
    BaseClass::deinitComponent(this->executerInstanceResetRPAKey);
    BaseClass::deinitComponent(this->executerInstanceVerifyOEMResponse);
    BaseClass::deinitComponent(this->executerInstanceGetTC377Lifecycle);
    BaseClass::deinitComponent(this->executerInstanceSetJtagPflashPassword);
    BaseClass::deinitComponent(this->executerInstanceGetJtagPflashProtectionStatus);
    BaseClass::deinitComponent(this->executerInstanceGetHSMStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> SecManagerInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceInjectKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetKeyInjectResult)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetALLKeyInjectResult)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSeed)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSecAccVerify)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetHash)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRsaVerify)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetLifecycle)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSignatureKeyType)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetLifecycle)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetRBChallenge)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceVerifyRBResponse)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetSecureFlag)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSecureFlag)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceInjectOEMKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceInjectSWK1K2)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceVerifyBFSignature)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGenerateHash)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPublicKeyCheckSum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetKeyStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceResetRPAKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceVerifyOEMResponse)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetTC377Lifecycle)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetJtagPflashPassword)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetJtagPflashProtectionStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetHSMStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void SecManagerInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceInjectKey);
    BaseClass::stopOfferComponent(this->executerInstanceGetKeyInjectResult);
    BaseClass::stopOfferComponent(this->executerInstanceGetALLKeyInjectResult);
    BaseClass::stopOfferComponent(this->executerInstanceGetSeed);
    BaseClass::stopOfferComponent(this->executerInstanceSecAccVerify);
    BaseClass::stopOfferComponent(this->executerInstanceGetHash);
    BaseClass::stopOfferComponent(this->executerInstanceRsaVerify);
    BaseClass::stopOfferComponent(this->executerInstanceGetLifecycle);
    BaseClass::stopOfferComponent(this->executerInstanceGetSignatureKeyType);
    BaseClass::stopOfferComponent(this->executerInstanceSetLifecycle);
    BaseClass::stopOfferComponent(this->executerInstanceGetRBChallenge);
    BaseClass::stopOfferComponent(this->executerInstanceVerifyRBResponse);
    BaseClass::stopOfferComponent(this->executerInstanceSetSecureFlag);
    BaseClass::stopOfferComponent(this->executerInstanceGetSecureFlag);
    BaseClass::stopOfferComponent(this->executerInstanceInjectOEMKey);
    BaseClass::stopOfferComponent(this->executerInstanceInjectSWK1K2);
    BaseClass::stopOfferComponent(this->executerInstanceVerifyBFSignature);
    BaseClass::stopOfferComponent(this->executerInstanceGenerateHash);
    BaseClass::stopOfferComponent(this->executerInstanceGetPublicKeyCheckSum);
    BaseClass::stopOfferComponent(this->executerInstanceGetKeyStatus);
    BaseClass::stopOfferComponent(this->executerInstanceResetRPAKey);
    BaseClass::stopOfferComponent(this->executerInstanceVerifyOEMResponse);
    BaseClass::stopOfferComponent(this->executerInstanceGetTC377Lifecycle);
    BaseClass::stopOfferComponent(this->executerInstanceSetJtagPflashPassword);
    BaseClass::stopOfferComponent(this->executerInstanceGetJtagPflashProtectionStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGetHSMStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
