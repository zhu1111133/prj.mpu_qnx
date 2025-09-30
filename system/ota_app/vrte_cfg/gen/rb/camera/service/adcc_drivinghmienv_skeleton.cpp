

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
 * \\file   adcc_drivinghmienv_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ADCC_DrivingHmiEnv
 *
 */
#include "rb/camera/service/adcc_drivinghmienv_skeleton.h"
#include "rb/camera/service/adcc_drivinghmienv_mapping.h"
#include "rb/camera/service/adcc_drivinghmienv_serializer.h"
#include "rb/camera/service/adcc_drivinghmienv_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetADCC_DrivingHmiEnvProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ADCC_DrivingHmiEnv_ProvidedImplicitServiceInstances
    {
        &(GetADCC_DrivingHmiEnvServiceIntfCfg()),
        0U
    };
    return ADCC_DrivingHmiEnv_ProvidedImplicitServiceInstances;
}




ADCC_DrivingHmiEnvSkeleton::ADCC_DrivingHmiEnvSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

ADCC_DrivingHmiEnvSkeleton::ADCC_DrivingHmiEnvSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

ADCC_DrivingHmiEnvSkeleton::ADCC_DrivingHmiEnvSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ADCC_DrivingHmiEnvSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetADCC_DrivingHmiEnvProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ADCC_DrivingHmiEnv Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = adcc_drivinghmienv_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtfDynamicObjectList, 
                "EventNtfDynamicObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_DynamicObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfDynamicObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList));
        factory.createObject(this->EventNtfStaticObjectList, 
                "EventNtfStaticObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_StaticObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfStaticObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfStaticObjectList));
        factory.createObject(this->EventNtfLaneLineList, 
                "EventNtfLaneLineList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_LaneLineData>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfLaneLineList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfLaneLineList));
        factory.createObject(this->EventNtfEgoFusionPose, 
                "EventNtfEgoFusionPose", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_EgoFusionPose>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfEgoFusionPose>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivinghmienv_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtfDynamicObjectList, 
                "EventNtfDynamicObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_DynamicObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfDynamicObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList));
        factory.createObject(this->EventNtfStaticObjectList, 
                "EventNtfStaticObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_StaticObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfStaticObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfStaticObjectList));
        factory.createObject(this->EventNtfLaneLineList, 
                "EventNtfLaneLineList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_LaneLineData>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfLaneLineList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfLaneLineList));
        factory.createObject(this->EventNtfEgoFusionPose, 
                "EventNtfEgoFusionPose", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_EgoFusionPose>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfEgoFusionPose>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivinghmienv_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtfDynamicObjectList, 
                "EventNtfDynamicObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_DynamicObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfDynamicObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList));
        factory.createObject(this->EventNtfStaticObjectList, 
                "EventNtfStaticObjectList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_StaticObjects>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfStaticObjectList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfStaticObjectList));
        factory.createObject(this->EventNtfLaneLineList, 
                "EventNtfLaneLineList", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_LaneLineData>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfLaneLineList>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfLaneLineList));
        factory.createObject(this->EventNtfEgoFusionPose, 
                "EventNtfEgoFusionPose", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_EgoFusionPose>>(std::make_unique<adcc_drivinghmienv_SD::Serializer_EventNtfEgoFusionPose>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->EventNtfDynamicObjectList);
    BaseClass::initComponent(this->EventNtfStaticObjectList);
    BaseClass::initComponent(this->EventNtfLaneLineList);
    BaseClass::initComponent(this->EventNtfEgoFusionPose);
}

ADCC_DrivingHmiEnvSkeleton::~ADCC_DrivingHmiEnvSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtfDynamicObjectList);
    BaseClass::deinitComponent(this->EventNtfStaticObjectList);
    BaseClass::deinitComponent(this->EventNtfLaneLineList);
    BaseClass::deinitComponent(this->EventNtfEgoFusionPose);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ADCC_DrivingHmiEnvSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfDynamicObjectList)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfStaticObjectList)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfLaneLineList)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfEgoFusionPose)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void ADCC_DrivingHmiEnvSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtfDynamicObjectList);
    BaseClass::stopOfferComponent(this->EventNtfStaticObjectList);
    BaseClass::stopOfferComponent(this->EventNtfLaneLineList);
    BaseClass::stopOfferComponent(this->EventNtfEgoFusionPose);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
