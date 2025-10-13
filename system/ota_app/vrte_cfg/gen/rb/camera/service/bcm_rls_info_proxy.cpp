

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
 * \\file   bcm_rls_info_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for BCM_RLS_Info
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/bcm_rls_info_proxy.h"
#include "rb/camera/service/bcm_rls_info_serializer.h"
#include "rb/camera/service/bcm_rls_info_mapping.h"
#include "rb/camera/service/bcm_rls_info_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetBCM_RLS_InfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance BCM_RLS_Info_RequiredImplicitServiceInstances
    {
        &(GetBCM_RLS_InfoServiceIntfCfg()),
        0U
    };
    return BCM_RLS_Info_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
BCM_RLS_InfoProxy::BCM_RLS_InfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_RLS_InfoRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifyRLSInfo,
          "EventNotifyRLSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSInfo));
      factory.createObject(this->EventNotifyRLSSt,
          "EventNotifyRLSSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSSt));
      factory.createObject(this->EventNotifyRLSFltSt,
          "EventNotifyRLSFltSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSFltSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSFltSt));
      factory.createObject(this->EventNotifyRLSCtrlReqInfo,
          "EventNotifyRLSCtrlReqInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSCtrlReqInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifyRLSInfo,
          "EventNotifyRLSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSInfo));
      factory.createObject(this->EventNotifyRLSSt,
          "EventNotifyRLSSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSSt));
      factory.createObject(this->EventNotifyRLSFltSt,
          "EventNotifyRLSFltSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSFltSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSFltSt));
      factory.createObject(this->EventNotifyRLSCtrlReqInfo,
          "EventNotifyRLSCtrlReqInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSCtrlReqInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifyRLSInfo,
          "EventNotifyRLSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSInfo));
      factory.createObject(this->EventNotifyRLSSt,
          "EventNotifyRLSSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSSt));
      factory.createObject(this->EventNotifyRLSFltSt,
          "EventNotifyRLSFltSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSFltSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSFltSt));
      factory.createObject(this->EventNotifyRLSCtrlReqInfo,
          "EventNotifyRLSCtrlReqInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Deserializer_EventNotifyRLSCtrlReqInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNotifyRLSInfo);
    BaseClass::initComponent(this->EventNotifyRLSSt);
    BaseClass::initComponent(this->EventNotifyRLSFltSt);
    BaseClass::initComponent(this->EventNotifyRLSCtrlReqInfo);
}

BCM_RLS_InfoProxy::~BCM_RLS_InfoProxy()
{
    BaseClass::deinitComponent(this->EventNotifyRLSInfo);
    BaseClass::deinitComponent(this->EventNotifyRLSSt);
    BaseClass::deinitComponent(this->EventNotifyRLSFltSt);
    BaseClass::deinitComponent(this->EventNotifyRLSCtrlReqInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_RLS_InfoProxy::HandleType>>
BCM_RLS_InfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_RLS_InfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_RLS_InfoProxy::HandleType>>
BCM_RLS_InfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.BCM_RLS_Info");
}

ara::core::Result<ara::com::FindServiceHandle> BCM_RLS_InfoProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_RLS_InfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_RLS_InfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> BCM_RLS_InfoProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_RLS_InfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.BCM_RLS_Info");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
