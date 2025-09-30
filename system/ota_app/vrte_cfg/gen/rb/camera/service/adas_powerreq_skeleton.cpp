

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
 * \\file   adas_powerreq_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ADAS_PowerReq
 *
 */
#include "rb/camera/service/adas_powerreq_skeleton.h"
#include "rb/camera/service/adas_powerreq_mapping.h"
#include "rb/camera/service/adas_powerreq_serializer.h"
#include "rb/camera/service/adas_powerreq_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetADAS_PowerReqProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ADAS_PowerReq_ProvidedImplicitServiceInstances
    {
        &(GetADAS_PowerReqServiceIntfCfg()),
        0U
    };
    return ADAS_PowerReq_ProvidedImplicitServiceInstances;
}




ADAS_PowerReqSkeleton::ADAS_PowerReqSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

ADAS_PowerReqSkeleton::ADAS_PowerReqSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

ADAS_PowerReqSkeleton::ADAS_PowerReqSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ADAS_PowerReqSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetADAS_PowerReqProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ADAS_PowerReq Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = adas_powerreq_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyADASRpaPowerOFFReq, 
                "EventNotifyADASRpaPowerOFFReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADASRpaPowerOFFReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADASRpaPowerOFFReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq));
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adas_powerreq_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNotifyADAS_TurnLightReq, 
                "EventNotifyADAS_TurnLightReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_TurnLightReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_TurnLightReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_TurnLightReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_TurnLightReq));
        factory.createObject(this->EventNotifyADAS_HighBeamReq, 
                "EventNotifyADAS_HighBeamReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_HighBeamReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_HighBeamReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_HighBeamReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_HighBeamReq));
        factory.createObject(this->EventNotifyADAS_RearViewReq, 
                "EventNotifyADAS_RearViewReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_RearViewReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_RearViewReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_RearViewReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_RearViewReq));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adas_powerreq_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyADASRpaPowerOFFReq, 
                "EventNotifyADASRpaPowerOFFReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADASRpaPowerOFFReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADASRpaPowerOFFReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq));
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adas_powerreq_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNotifyADAS_TurnLightReq, 
                "EventNotifyADAS_TurnLightReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_TurnLightReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_TurnLightReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_TurnLightReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_TurnLightReq));
        factory.createObject(this->EventNotifyADAS_HighBeamReq, 
                "EventNotifyADAS_HighBeamReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_HighBeamReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_HighBeamReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_HighBeamReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_HighBeamReq));
        factory.createObject(this->EventNotifyADAS_RearViewReq, 
                "EventNotifyADAS_RearViewReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_RearViewReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_RearViewReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_RearViewReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_RearViewReq));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adas_powerreq_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyADASRpaPowerOFFReq, 
                "EventNotifyADASRpaPowerOFFReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADASRpaPowerOFFReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADASRpaPowerOFFReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq));
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adas_powerreq_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNotifyADAS_TurnLightReq, 
                "EventNotifyADAS_TurnLightReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_TurnLightReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_TurnLightReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_TurnLightReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_TurnLightReq));
        factory.createObject(this->EventNotifyADAS_HighBeamReq, 
                "EventNotifyADAS_HighBeamReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_HighBeamReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_HighBeamReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_HighBeamReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_HighBeamReq));
        factory.createObject(this->EventNotifyADAS_RearViewReq, 
                "EventNotifyADAS_RearViewReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_RearViewReq>>(std::make_unique<adas_powerreq_SD::Serializer_EventNotifyADAS_RearViewReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_RearViewReq>>(::com::InstanceId)>(getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_RearViewReq));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->EventNotifyADASRpaPowerOFFReq);
    BaseClass::initComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::initComponent(this->EventNotifyADAS_TurnLightReq);
    BaseClass::initComponent(this->EventNotifyADAS_HighBeamReq);
    BaseClass::initComponent(this->EventNotifyADAS_RearViewReq);
}

ADAS_PowerReqSkeleton::~ADAS_PowerReqSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyADASRpaPowerOFFReq);
    BaseClass::deinitComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::deinitComponent(this->EventNotifyADAS_TurnLightReq);
    BaseClass::deinitComponent(this->EventNotifyADAS_HighBeamReq);
    BaseClass::deinitComponent(this->EventNotifyADAS_RearViewReq);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ADAS_PowerReqSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyADASRpaPowerOFFReq)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfParkingGenaralInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyADAS_TurnLightReq)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyADAS_HighBeamReq)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyADAS_RearViewReq)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void ADAS_PowerReqSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyADASRpaPowerOFFReq);
    BaseClass::stopOfferComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::stopOfferComponent(this->EventNotifyADAS_TurnLightReq);
    BaseClass::stopOfferComponent(this->EventNotifyADAS_HighBeamReq);
    BaseClass::stopOfferComponent(this->EventNotifyADAS_RearViewReq);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
