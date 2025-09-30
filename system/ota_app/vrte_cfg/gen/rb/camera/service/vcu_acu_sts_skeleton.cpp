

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
 * \\file   vcu_acu_sts_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VCU_ACU_Sts
 *
 */
#include "rb/camera/service/vcu_acu_sts_skeleton.h"
#include "rb/camera/service/vcu_acu_sts_mapping.h"
#include "rb/camera/service/vcu_acu_sts_serializer.h"
#include "rb/camera/service/vcu_acu_sts_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetVCU_ACU_StsProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance VCU_ACU_Sts_ProvidedImplicitServiceInstances
    {
        &(GetVCU_ACU_StsServiceIntfCfg()),
        0U
    };
    return VCU_ACU_Sts_ProvidedImplicitServiceInstances;
}




VCU_ACU_StsSkeleton::VCU_ACU_StsSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VCU_ACU_StsSkeleton::VCU_ACU_StsSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VCU_ACU_StsSkeleton::VCU_ACU_StsSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void VCU_ACU_StsSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetVCU_ACU_StsProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for VCU_ACU_Sts Skeleton not configured."}
            .c_str()
        );
    }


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
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyLateralAcceleration, 
                "EventNotifyLateralAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLateralAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
        factory.createObject(this->EventNotifyLongitudinalAcceleration, 
                "EventNotifyLongitudinalAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLongitudinalAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
        factory.createObject(this->EventNotifyYawRate, 
                "EventNotifyYawRate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyYawRate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyYawRate));
        factory.createObject(this->EventNotifyCrashOutputSts, 
                "EventNotifyCrashOutputSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyCrashOutputSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyLateralAcceleration, 
                "EventNotifyLateralAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLateralAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
        factory.createObject(this->EventNotifyLongitudinalAcceleration, 
                "EventNotifyLongitudinalAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLongitudinalAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
        factory.createObject(this->EventNotifyYawRate, 
                "EventNotifyYawRate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyYawRate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyYawRate));
        factory.createObject(this->EventNotifyCrashOutputSts, 
                "EventNotifyCrashOutputSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyCrashOutputSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyLateralAcceleration, 
                "EventNotifyLateralAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLateralAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
        factory.createObject(this->EventNotifyLongitudinalAcceleration, 
                "EventNotifyLongitudinalAcceleration", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyLongitudinalAcceleration>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
        factory.createObject(this->EventNotifyYawRate, 
                "EventNotifyYawRate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyYawRate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyYawRate));
        factory.createObject(this->EventNotifyCrashOutputSts, 
                "EventNotifyCrashOutputSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Serializer_EventNotifyCrashOutputSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventSerializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->EventNotifyLateralAcceleration);
    BaseClass::initComponent(this->EventNotifyLongitudinalAcceleration);
    BaseClass::initComponent(this->EventNotifyYawRate);
    BaseClass::initComponent(this->EventNotifyCrashOutputSts);
}

VCU_ACU_StsSkeleton::~VCU_ACU_StsSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyLateralAcceleration);
    BaseClass::deinitComponent(this->EventNotifyLongitudinalAcceleration);
    BaseClass::deinitComponent(this->EventNotifyYawRate);
    BaseClass::deinitComponent(this->EventNotifyCrashOutputSts);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> VCU_ACU_StsSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyLateralAcceleration)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyLongitudinalAcceleration)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyYawRate)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyCrashOutputSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void VCU_ACU_StsSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyLateralAcceleration);
    BaseClass::stopOfferComponent(this->EventNotifyLongitudinalAcceleration);
    BaseClass::stopOfferComponent(this->EventNotifyYawRate);
    BaseClass::stopOfferComponent(this->EventNotifyCrashOutputSts);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
