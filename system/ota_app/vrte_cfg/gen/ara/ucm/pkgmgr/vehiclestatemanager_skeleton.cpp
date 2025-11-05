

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
 * \\file   vehiclestatemanager_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehicleStateManager
 *
 */
#include "ara/ucm/pkgmgr/vehiclestatemanager_skeleton.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_mapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_serializer.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetVehicleStateManagerProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance VehicleStateManager_ProvidedImplicitServiceInstances
    {
        &(GetVehicleStateManagerServiceIntfCfg()),
        0U
    };
    return VehicleStateManager_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for SafetyState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SafetyState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for VehicleCheck
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_VehicleCheck(ara::core::ErrorCode code){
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


VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void VehicleStateManagerSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetVehicleStateManagerProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for VehicleStateManager Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::ipcSettings;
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
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_SafetyState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyState_SafetyState>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSafetyState,
            "SafetyState",
            methodQueue_,
            std::move(adc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_SafetyState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SafetyState));
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Deserializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVehicleCheck,
            "VehicleCheck",
            methodQueue_,
            std::move(adc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_VehicleCheck>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VehicleCheck));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        //::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};

        auto& providedInstance = *(ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{providedInstance};

        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_SafetyState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyState_SafetyState>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSafetyState,
            "SafetyState",
            methodQueue_,
            std::move(adc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_SafetyState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SafetyState));
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Deserializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVehicleCheck,
            "VehicleCheck",
            methodQueue_,
            std::move(adc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_VehicleCheck>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VehicleCheck));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(providedInstance_));

        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_SafetyState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyState_SafetyState>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSafetyState,
            "SafetyState",
            methodQueue_,
            std::move(adc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_SafetyState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SafetyState));
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Deserializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceVehicleCheck,
            "VehicleCheck",
            methodQueue_,
            std::move(adc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_VehicleCheck>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_VehicleCheck));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceSafetyState.RegisterProcessingFunction(std::bind(&VehicleStateManagerSkeleton::SafetyState, this, std::placeholders::_1));
    executerInstanceVehicleCheck.RegisterProcessingFunction(std::bind(&VehicleStateManagerSkeleton::VehicleCheck, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceSafetyState);
    BaseClass::initComponent(this->executerInstanceVehicleCheck);
    BaseClass::initComponent(this->SafetyConditions);
}

VehicleStateManagerSkeleton::~VehicleStateManagerSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceSafetyState);
    BaseClass::deinitComponent(this->executerInstanceVehicleCheck);
    BaseClass::deinitComponent(this->SafetyConditions);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> VehicleStateManagerSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSafetyState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceVehicleCheck)};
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

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void VehicleStateManagerSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceSafetyState);
    BaseClass::stopOfferComponent(this->executerInstanceVehicleCheck);
    BaseClass::stopOfferComponent(this->SafetyConditions);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
