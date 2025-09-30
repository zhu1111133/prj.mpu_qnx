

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
 * \\file   ehmi_parkingui_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for eHMI_ParkingUI
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/ehmi_parkingui_proxy.h"
#include "rb/camera/service/ehmi_parkingui_serializer.h"
#include "rb/camera/service/ehmi_parkingui_mapping.h"
#include "rb/camera/service/ehmi_parkingui_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetEHMI_ParkingUIRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance eHMI_ParkingUI_RequiredImplicitServiceInstances
    {
        &(GetEHMI_ParkingUIServiceIntfCfg()),
        0U
    };
    return eHMI_ParkingUI_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
EHMI_ParkingUIProxy::EHMI_ParkingUIProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEHMI_ParkingUIRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtfParkingFuncModReq,
          "EventNtfParkingFuncModReq",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfParkingFuncModReq>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
      factory.createObject(this->EventNtfApaRpaFcnOperating,
          "EventNtfApaRpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfApaRpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
      factory.createObject(this->EventNtfHpaFcnOperating,
          "EventNtfHpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfHpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
      factory.createObject(this->EventNtfVpaFcnOperating,
          "EventNtfVpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfVpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
      factory.createObject(this->EventNtfMraFcnOperating,
          "EventNtfMraFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfMraFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
      factory.createObject(this->EventNtfSVSStatus,
          "EventNtfSVSStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfSVSStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtfParkingFuncModReq,
          "EventNtfParkingFuncModReq",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfParkingFuncModReq>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
      factory.createObject(this->EventNtfApaRpaFcnOperating,
          "EventNtfApaRpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfApaRpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
      factory.createObject(this->EventNtfHpaFcnOperating,
          "EventNtfHpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfHpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
      factory.createObject(this->EventNtfVpaFcnOperating,
          "EventNtfVpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfVpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
      factory.createObject(this->EventNtfMraFcnOperating,
          "EventNtfMraFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfMraFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
      factory.createObject(this->EventNtfSVSStatus,
          "EventNtfSVSStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfSVSStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = ehmi_parkingui_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtfParkingFuncModReq,
          "EventNtfParkingFuncModReq",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfParkingFuncModReq>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfParkingFuncModReq));
      factory.createObject(this->EventNtfApaRpaFcnOperating,
          "EventNtfApaRpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfApaRpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating));
      factory.createObject(this->EventNtfHpaFcnOperating,
          "EventNtfHpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_HpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfHpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfHpaFcnOperating));
      factory.createObject(this->EventNtfVpaFcnOperating,
          "EventNtfVpaFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_VpaFcnOperating>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfVpaFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfVpaFcnOperating));
      factory.createObject(this->EventNtfMraFcnOperating,
          "EventNtfMraFcnOperating",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_enum_MRAOperationId>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfMraFcnOperating>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfMraFcnOperating));
      factory.createObject(this->EventNtfSVSStatus,
          "EventNtfSVSStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_SVSSts>>(std::make_unique<ehmi_parkingui_SD::Deserializer_EventNtfSVSStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>>(::com::InstanceId)>(getS2SEventDeserializer_eHMI_ParkingUI_EventNtfSVSStatus));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNtfParkingFuncModReq);
    BaseClass::initComponent(this->EventNtfApaRpaFcnOperating);
    BaseClass::initComponent(this->EventNtfHpaFcnOperating);
    BaseClass::initComponent(this->EventNtfVpaFcnOperating);
    BaseClass::initComponent(this->EventNtfMraFcnOperating);
    BaseClass::initComponent(this->EventNtfSVSStatus);
}

EHMI_ParkingUIProxy::~EHMI_ParkingUIProxy()
{
    BaseClass::deinitComponent(this->EventNtfParkingFuncModReq);
    BaseClass::deinitComponent(this->EventNtfApaRpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfHpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfVpaFcnOperating);
    BaseClass::deinitComponent(this->EventNtfMraFcnOperating);
    BaseClass::deinitComponent(this->EventNtfSVSStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<EHMI_ParkingUIProxy::HandleType>>
EHMI_ParkingUIProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEHMI_ParkingUIRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<EHMI_ParkingUIProxy::HandleType>>
EHMI_ParkingUIProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.eHMI_ParkingUI");
}

ara::core::Result<ara::com::FindServiceHandle> EHMI_ParkingUIProxy::StartFindService(
    ara::com::FindServiceHandler<EHMI_ParkingUIProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEHMI_ParkingUIRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> EHMI_ParkingUIProxy::StartFindService(
    ara::com::FindServiceHandler<EHMI_ParkingUIProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.eHMI_ParkingUI");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
