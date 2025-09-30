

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
 * \\file   ehmi_parkingui_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for eHMI_ParkingUI
 *
 */
#include "rb/camera/service/ehmi_parkingui_skeleton.h"
#include "rb/camera/service/ehmi_parkingui_mapping.h"
#include "rb/camera/service/ehmi_parkingui_serializer.h"
#include "rb/camera/service/ehmi_parkingui_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEHMI_ParkingUIProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance eHMI_ParkingUI_ProvidedImplicitServiceInstances
    {
        &(GetEHMI_ParkingUIServiceIntfCfg()),
        0U
    };
    return eHMI_ParkingUI_ProvidedImplicitServiceInstances;
}




EHMI_ParkingUISkeleton::EHMI_ParkingUISkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EHMI_ParkingUISkeleton::EHMI_ParkingUISkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EHMI_ParkingUISkeleton::EHMI_ParkingUISkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void EHMI_ParkingUISkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEHMI_ParkingUIProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for EHMI_ParkingUI Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingFuncModReq, 
                "EventNtfParkingFuncModReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfParkingFuncModReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
        factory.createObject(this->EventNtfApaRpaFcnOperating, 
                "EventNtfApaRpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfApaRpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
        factory.createObject(this->EventNtfHpaFcnOperating, 
                "EventNtfHpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfHpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
        factory.createObject(this->EventNtfVpaFcnOperating, 
                "EventNtfVpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfVpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
        factory.createObject(this->EventNtfMraFcnOperating, 
                "EventNtfMraFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfMraFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
        factory.createObject(this->EventNtfSVSStatus, 
                "EventNtfSVSStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfSVSStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingFuncModReq, 
                "EventNtfParkingFuncModReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfParkingFuncModReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
        factory.createObject(this->EventNtfApaRpaFcnOperating, 
                "EventNtfApaRpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfApaRpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
        factory.createObject(this->EventNtfHpaFcnOperating, 
                "EventNtfHpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfHpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
        factory.createObject(this->EventNtfVpaFcnOperating, 
                "EventNtfVpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfVpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
        factory.createObject(this->EventNtfMraFcnOperating, 
                "EventNtfMraFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfMraFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
        factory.createObject(this->EventNtfSVSStatus, 
                "EventNtfSVSStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfSVSStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingFuncModReq, 
                "EventNtfParkingFuncModReq", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfParkingFuncModReq>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
        factory.createObject(this->EventNtfApaRpaFcnOperating, 
                "EventNtfApaRpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfApaRpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
        factory.createObject(this->EventNtfHpaFcnOperating, 
                "EventNtfHpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfHpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
        factory.createObject(this->EventNtfVpaFcnOperating, 
                "EventNtfVpaFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfVpaFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
        factory.createObject(this->EventNtfMraFcnOperating, 
                "EventNtfMraFcnOperating", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfMraFcnOperating>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
        factory.createObject(this->EventNtfSVSStatus, 
                "EventNtfSVSStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Serializer_EventNtfSVSStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventSerializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->EventNtfParkingFuncModReq);
    BaseClass::initComponent(this->EventNtfApaRpaFcnOperating);
    BaseClass::initComponent(this->EventNtfHpaFcnOperating);
    BaseClass::initComponent(this->EventNtfVpaFcnOperating);
    BaseClass::initComponent(this->EventNtfMraFcnOperating);
    BaseClass::initComponent(this->EventNtfSVSStatus);
}

EHMI_ParkingUISkeleton::~EHMI_ParkingUISkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtfParkingFuncModReq);
    BaseClass::deinitComponent(this->EventNtfApaRpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfHpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfVpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfMraFcnOperating);
    BaseClass::deinitComponent(this->EventNtfSVSStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> EHMI_ParkingUISkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfParkingFuncModReq)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfApaRpaFcnOperating)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHpaFcnOperating)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfVpaFcnOperating)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfMraFcnOperating)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfSVSStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void EHMI_ParkingUISkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtfParkingFuncModReq);
    BaseClass::stopOfferComponent(this->EventNtfApaRpaFcnOperating);
    BaseClass::stopOfferComponent(this->EventNtfHpaFcnOperating);
    BaseClass::stopOfferComponent(this->EventNtfVpaFcnOperating);
    BaseClass::stopOfferComponent(this->EventNtfMraFcnOperating);
    BaseClass::stopOfferComponent(this->EventNtfSVSStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
