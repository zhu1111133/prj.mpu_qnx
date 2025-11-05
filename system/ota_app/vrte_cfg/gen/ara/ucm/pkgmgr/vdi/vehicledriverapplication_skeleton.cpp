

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
 * \\file   vehicledriverapplication_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehicleDriverApplication
 *
 */
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_skeleton.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_mapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_serializer.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace vdi 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetVehicleDriverApplicationProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance VehicleDriverApplication_ProvidedImplicitServiceInstances
    {
        &(GetVehicleDriverApplicationServiceIntfCfg()),
        0U
    };
    return VehicleDriverApplication_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for CancelCampaign
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_CancelCampaign(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for AllowCampaign
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_AllowCampaign(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DriverApproval
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DriverApproval(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetCampaignHistory
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetCampaignHistory(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwClusterDescription
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwClusterDescription(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwPackageDescription
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwPackageDescription(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwProcessProgress
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwProcessProgress(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwTransferProgress
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwTransferProgress(ara::core::ErrorCode code){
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


VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void VehicleDriverApplicationSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetVehicleDriverApplicationProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for VehicleDriverApplication Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        
        //auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        
        auto& providedInstance = *(ara::core::get<const ::com::config::implicit::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_SafetyStates>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>> adc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_Approval>(settings), std::move(adc1p_DriverApproval)));
        factory.createObject(this->executerInstanceDriverApproval,
            "DriverApproval",
            methodQueue_,
            std::move(adc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_DriverApproval>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DriverApproval));
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackageDescription,
            "GetSwPackageDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwPackageDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackageDescription));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwTransferProgress,
            "GetSwTransferProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwTransferProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwTransferProgress));
          factory.createObject(this->ApprovalRequired,
              "ApprovalRequired",
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->CampaignState,
              "CampaignState",
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        
        //auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(providedInstance_));

        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_SafetyStates>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>> adc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_Approval>(settings), std::move(adc1p_DriverApproval)));
        factory.createObject(this->executerInstanceDriverApproval,
            "DriverApproval",
            methodQueue_,
            std::move(adc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_DriverApproval>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DriverApproval));
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackageDescription,
            "GetSwPackageDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwPackageDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackageDescription));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwTransferProgress,
            "GetSwTransferProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwTransferProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwTransferProgress));
          factory.createObject(this->ApprovalRequired,
              "ApprovalRequired",
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->CampaignState,
              "CampaignState",
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(providedInstance_));

        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_SafetyStates>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>> adc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_Approval>(settings), std::move(adc1p_DriverApproval)));
        factory.createObject(this->executerInstanceDriverApproval,
            "DriverApproval",
            methodQueue_,
            std::move(adc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_DriverApproval>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DriverApproval));
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackageDescription,
            "GetSwPackageDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwPackageDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackageDescription));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwTransferProgress,
            "GetSwTransferProgress",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwTransferProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwTransferProgress));
          factory.createObject(this->ApprovalRequired,
              "ApprovalRequired",
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->CampaignState,
              "CampaignState",
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceCancelCampaign.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::CancelCampaign, this, std::placeholders::_1));
    executerInstanceAllowCampaign.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::AllowCampaign, this));
    executerInstanceDriverApproval.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::DriverApproval, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetCampaignHistory.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetCampaignHistory, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetSwClusterDescription.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwClusterDescription, this));
    executerInstanceGetSwPackageDescription.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwPackageDescription, this));
    executerInstanceGetSwProcessProgress.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwProcessProgress, this));
    executerInstanceGetSwTransferProgress.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwTransferProgress, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceCancelCampaign);
    BaseClass::initComponent(this->executerInstanceAllowCampaign);
    BaseClass::initComponent(this->executerInstanceDriverApproval);
    BaseClass::initComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::initComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::initComponent(this->executerInstanceGetSwPackageDescription);
    BaseClass::initComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::initComponent(this->executerInstanceGetSwTransferProgress);
    BaseClass::initComponent(this->ApprovalRequired);
    BaseClass::initComponent(this->CampaignState);
    BaseClass::initComponent(this->SafetyConditions);
    BaseClass::initComponent(this->SafetyState);
}

VehicleDriverApplicationSkeleton::~VehicleDriverApplicationSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceCancelCampaign);
    BaseClass::deinitComponent(this->executerInstanceAllowCampaign);
    BaseClass::deinitComponent(this->executerInstanceDriverApproval);
    BaseClass::deinitComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::deinitComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::deinitComponent(this->executerInstanceGetSwPackageDescription);
    BaseClass::deinitComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::deinitComponent(this->executerInstanceGetSwTransferProgress);
    BaseClass::deinitComponent(this->ApprovalRequired);
    BaseClass::deinitComponent(this->CampaignState);
    BaseClass::deinitComponent(this->SafetyConditions);
    BaseClass::deinitComponent(this->SafetyState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> VehicleDriverApplicationSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceCancelCampaign)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceAllowCampaign)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDriverApproval)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetCampaignHistory)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwClusterDescription)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwPackageDescription)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwProcessProgress)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwTransferProgress)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->ApprovalRequired)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->CampaignState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SafetyConditions)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SafetyState)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void VehicleDriverApplicationSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceCancelCampaign);
    BaseClass::stopOfferComponent(this->executerInstanceAllowCampaign);
    BaseClass::stopOfferComponent(this->executerInstanceDriverApproval);
    BaseClass::stopOfferComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwPackageDescription);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwTransferProgress);
    BaseClass::stopOfferComponent(this->ApprovalRequired);
    BaseClass::stopOfferComponent(this->CampaignState);
    BaseClass::stopOfferComponent(this->SafetyConditions);
    BaseClass::stopOfferComponent(this->SafetyState);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
