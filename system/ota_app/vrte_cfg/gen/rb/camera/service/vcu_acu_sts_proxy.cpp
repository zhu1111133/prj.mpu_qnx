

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
 * \\file   vcu_acu_sts_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VCU_ACU_Sts
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/vcu_acu_sts_proxy.h"
#include "rb/camera/service/vcu_acu_sts_serializer.h"
#include "rb/camera/service/vcu_acu_sts_mapping.h"
#include "rb/camera/service/vcu_acu_sts_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetVCU_ACU_StsRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance VCU_ACU_Sts_RequiredImplicitServiceInstances
    {
        &(GetVCU_ACU_StsServiceIntfCfg()),
        0U
    };
    return VCU_ACU_Sts_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
VCU_ACU_StsProxy::VCU_ACU_StsProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVCU_ACU_StsRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifyLateralAcceleration,
          "EventNotifyLateralAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLateralAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
      factory.createObject(this->EventNotifyLongitudinalAcceleration,
          "EventNotifyLongitudinalAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLongitudinalAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
      factory.createObject(this->EventNotifyYawRate,
          "EventNotifyYawRate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyYawRate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyYawRate));
      factory.createObject(this->EventNotifyCrashOutputSts,
          "EventNotifyCrashOutputSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyCrashOutputSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifyLateralAcceleration,
          "EventNotifyLateralAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLateralAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
      factory.createObject(this->EventNotifyLongitudinalAcceleration,
          "EventNotifyLongitudinalAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLongitudinalAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
      factory.createObject(this->EventNotifyYawRate,
          "EventNotifyYawRate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyYawRate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyYawRate));
      factory.createObject(this->EventNotifyCrashOutputSts,
          "EventNotifyCrashOutputSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyCrashOutputSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vcu_acu_sts_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifyLateralAcceleration,
          "EventNotifyLateralAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULateralAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLateralAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULateralAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLateralAcceleration));
      factory.createObject(this->EventNotifyLongitudinalAcceleration,
          "EventNotifyLongitudinalAcceleration",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACULongitudinalAcceleration>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyLongitudinalAcceleration>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration));
      factory.createObject(this->EventNotifyYawRate,
          "EventNotifyYawRate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUYawRate>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyYawRate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUYawRate>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyYawRate));
      factory.createObject(this->EventNotifyCrashOutputSts,
          "EventNotifyCrashOutputSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ACUCrashOutputSts>>(std::make_unique<vcu_acu_sts_SD::Deserializer_EventNotifyCrashOutputSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUCrashOutputSts>>(::com::InstanceId)>(getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyCrashOutputSts));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNotifyLateralAcceleration);
    BaseClass::initComponent(this->EventNotifyLongitudinalAcceleration);
    BaseClass::initComponent(this->EventNotifyYawRate);
    BaseClass::initComponent(this->EventNotifyCrashOutputSts);
}

VCU_ACU_StsProxy::~VCU_ACU_StsProxy()
{
    BaseClass::deinitComponent(this->EventNotifyLateralAcceleration);
    BaseClass::deinitComponent(this->EventNotifyLongitudinalAcceleration);
    BaseClass::deinitComponent(this->EventNotifyYawRate);
    BaseClass::deinitComponent(this->EventNotifyCrashOutputSts);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<VCU_ACU_StsProxy::HandleType>>
VCU_ACU_StsProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVCU_ACU_StsRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<VCU_ACU_StsProxy::HandleType>>
VCU_ACU_StsProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.VCU_ACU_Sts");
}

ara::core::Result<ara::com::FindServiceHandle> VCU_ACU_StsProxy::StartFindService(
    ara::com::FindServiceHandler<VCU_ACU_StsProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVCU_ACU_StsRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> VCU_ACU_StsProxy::StartFindService(
    ara::com::FindServiceHandler<VCU_ACU_StsProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.VCU_ACU_Sts");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
