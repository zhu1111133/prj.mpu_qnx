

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
 * \\file   icc_outservice_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for ICC_OutService
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/icc_outservice_proxy.h"
#include "rb/camera/service/icc_outservice_serializer.h"
#include "rb/camera/service/icc_outservice_mapping.h"
#include "rb/camera/service/icc_outservice_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetICC_OutServiceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance ICC_OutService_RequiredImplicitServiceInstances
    {
        &(GetICC_OutServiceServiceIntfCfg()),
        0U
    };
    return ICC_OutService_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
ICC_OutServiceProxy::ICC_OutServiceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_OutServiceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = icc_outservice_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifyspeedCalcn,
          "EventNotifyspeedCalcn",
          ara::com::UniquePtr<::com::serializer::IDeserializer<VehEgyMng_speedCalcn>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyspeedCalcn>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyspeedCalcn));
      factory.createObject(this->EventNotifyTotalodometerbackupEnable,
          "EventNotifyTotalodometerbackupEnable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TotalodometerbackupEnable>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyTotalodometerbackupEnable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyTotalodometerbackupEnable));
      factory.createObject(this->EventNotifyVINcode,
          "EventNotifyVINcode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICCVINCode>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyVINcode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICCVINCode>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyVINcode));
      factory.createObject(this->EventNotifyDriveInfo_ON,
          "EventNotifyDriveInfo_ON",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveInfo_ON>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyDriveInfo_ON>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveInfo_ON>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyDriveInfo_ON));
      factory.createObject(this->EventNotifySelfClearing,
          "EventNotifySelfClearing",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SelfClearing>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifySelfClearing>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SelfClearing>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifySelfClearing));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = icc_outservice_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifyspeedCalcn,
          "EventNotifyspeedCalcn",
          ara::com::UniquePtr<::com::serializer::IDeserializer<VehEgyMng_speedCalcn>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyspeedCalcn>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyspeedCalcn));
      factory.createObject(this->EventNotifyTotalodometerbackupEnable,
          "EventNotifyTotalodometerbackupEnable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TotalodometerbackupEnable>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyTotalodometerbackupEnable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyTotalodometerbackupEnable));
      factory.createObject(this->EventNotifyVINcode,
          "EventNotifyVINcode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICCVINCode>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyVINcode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICCVINCode>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyVINcode));
      factory.createObject(this->EventNotifyDriveInfo_ON,
          "EventNotifyDriveInfo_ON",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveInfo_ON>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyDriveInfo_ON>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveInfo_ON>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyDriveInfo_ON));
      factory.createObject(this->EventNotifySelfClearing,
          "EventNotifySelfClearing",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SelfClearing>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifySelfClearing>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SelfClearing>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifySelfClearing));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = icc_outservice_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifyspeedCalcn,
          "EventNotifyspeedCalcn",
          ara::com::UniquePtr<::com::serializer::IDeserializer<VehEgyMng_speedCalcn>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyspeedCalcn>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyspeedCalcn));
      factory.createObject(this->EventNotifyTotalodometerbackupEnable,
          "EventNotifyTotalodometerbackupEnable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TotalodometerbackupEnable>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyTotalodometerbackupEnable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyTotalodometerbackupEnable));
      factory.createObject(this->EventNotifyVINcode,
          "EventNotifyVINcode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICCVINCode>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyVINcode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICCVINCode>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyVINcode));
      factory.createObject(this->EventNotifyDriveInfo_ON,
          "EventNotifyDriveInfo_ON",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveInfo_ON>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifyDriveInfo_ON>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveInfo_ON>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifyDriveInfo_ON));
      factory.createObject(this->EventNotifySelfClearing,
          "EventNotifySelfClearing",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SelfClearing>>(std::make_unique<icc_outservice_SD::Deserializer_EventNotifySelfClearing>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SelfClearing>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_OutService_EventNotifySelfClearing));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNotifyspeedCalcn);
    BaseClass::initComponent(this->EventNotifyTotalodometerbackupEnable);
    BaseClass::initComponent(this->EventNotifyVINcode);
    BaseClass::initComponent(this->EventNotifyDriveInfo_ON);
    BaseClass::initComponent(this->EventNotifySelfClearing);
}

ICC_OutServiceProxy::~ICC_OutServiceProxy()
{
    BaseClass::deinitComponent(this->EventNotifyspeedCalcn);
    BaseClass::deinitComponent(this->EventNotifyTotalodometerbackupEnable);
    BaseClass::deinitComponent(this->EventNotifyVINcode);
    BaseClass::deinitComponent(this->EventNotifyDriveInfo_ON);
    BaseClass::deinitComponent(this->EventNotifySelfClearing);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<ICC_OutServiceProxy::HandleType>>
ICC_OutServiceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_OutServiceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<ICC_OutServiceProxy::HandleType>>
ICC_OutServiceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.ICC_OutService");
}

ara::core::Result<ara::com::FindServiceHandle> ICC_OutServiceProxy::StartFindService(
    ara::com::FindServiceHandler<ICC_OutServiceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_OutServiceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> ICC_OutServiceProxy::StartFindService(
    ara::com::FindServiceHandler<ICC_OutServiceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.ICC_OutService");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
