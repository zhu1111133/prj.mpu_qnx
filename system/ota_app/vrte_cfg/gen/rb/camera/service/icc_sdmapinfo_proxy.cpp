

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
 * \\file   icc_sdmapinfo_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for ICC_SDmapInfo
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/icc_sdmapinfo_proxy.h"
#include "rb/camera/service/icc_sdmapinfo_serializer.h"
#include "rb/camera/service/icc_sdmapinfo_mapping.h"
#include "rb/camera/service/icc_sdmapinfo_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetICC_SDmapInfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance ICC_SDmapInfo_RequiredImplicitServiceInstances
    {
        &(GetICC_SDmapInfoServiceIntfCfg()),
        0U
    };
    return ICC_SDmapInfo_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
ICC_SDmapInfoProxy::ICC_SDmapInfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_SDmapInfoRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtfSDmapInfo,
          "EventNtfSDmapInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo));
      factory.createObject(this->EventNotifyNOA_SDMapPosInfo,
          "EventNotifyNOA_SDMapPosInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapPosInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
      factory.createObject(this->EventNotifyNOA_SDMapStubInfo,
          "EventNotifyNOA_SDMapStubInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapStubInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
      factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo,
          "EventNotifyNOA_SDMapSegmentInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapSegmentInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
      factory.createObject(this->EventNotifyNOA_SDMapShortInfo,
          "EventNotifyNOA_SDMapShortInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapShortInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
      factory.createObject(this->EventNotifyNOA_SDMapLongInfo,
          "EventNotifyNOA_SDMapLongInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapLongInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
      factory.createObject(this->EventNotifyNOA_SDMapMetaInfo,
          "EventNotifyNOA_SDMapMetaInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapMetaInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
      factory.createObject(this->EventNtfSDmapInfo_international,
          "EventNtfSDmapInfo_international",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo_international>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
      factory.createObject(this->EventNtfSDmapLaneInfo,
          "EventNtfSDmapLaneInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapLaneInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtfSDmapInfo,
          "EventNtfSDmapInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo));
      factory.createObject(this->EventNotifyNOA_SDMapPosInfo,
          "EventNotifyNOA_SDMapPosInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapPosInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
      factory.createObject(this->EventNotifyNOA_SDMapStubInfo,
          "EventNotifyNOA_SDMapStubInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapStubInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
      factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo,
          "EventNotifyNOA_SDMapSegmentInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapSegmentInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
      factory.createObject(this->EventNotifyNOA_SDMapShortInfo,
          "EventNotifyNOA_SDMapShortInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapShortInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
      factory.createObject(this->EventNotifyNOA_SDMapLongInfo,
          "EventNotifyNOA_SDMapLongInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapLongInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
      factory.createObject(this->EventNotifyNOA_SDMapMetaInfo,
          "EventNotifyNOA_SDMapMetaInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapMetaInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
      factory.createObject(this->EventNtfSDmapInfo_international,
          "EventNtfSDmapInfo_international",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo_international>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
      factory.createObject(this->EventNtfSDmapLaneInfo,
          "EventNtfSDmapLaneInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapLaneInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtfSDmapInfo,
          "EventNtfSDmapInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo));
      factory.createObject(this->EventNotifyNOA_SDMapPosInfo,
          "EventNotifyNOA_SDMapPosInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapPosInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
      factory.createObject(this->EventNotifyNOA_SDMapStubInfo,
          "EventNotifyNOA_SDMapStubInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapStubInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
      factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo,
          "EventNotifyNOA_SDMapSegmentInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapSegmentInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
      factory.createObject(this->EventNotifyNOA_SDMapShortInfo,
          "EventNotifyNOA_SDMapShortInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapShortInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
      factory.createObject(this->EventNotifyNOA_SDMapLongInfo,
          "EventNotifyNOA_SDMapLongInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapLongInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
      factory.createObject(this->EventNotifyNOA_SDMapMetaInfo,
          "EventNotifyNOA_SDMapMetaInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNotifyNOA_SDMapMetaInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
      factory.createObject(this->EventNtfSDmapInfo_international,
          "EventNtfSDmapInfo_international",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapInfo_international>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
      factory.createObject(this->EventNtfSDmapLaneInfo,
          "EventNtfSDmapLaneInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Deserializer_EventNtfSDmapLaneInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNtfSDmapInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapPosInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapStubInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapSegmentInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapShortInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapLongInfo);
    BaseClass::initComponent(this->EventNotifyNOA_SDMapMetaInfo);
    BaseClass::initComponent(this->EventNtfSDmapInfo_international);
    BaseClass::initComponent(this->EventNtfSDmapLaneInfo);
}

ICC_SDmapInfoProxy::~ICC_SDmapInfoProxy()
{
    BaseClass::deinitComponent(this->EventNtfSDmapInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapPosInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapStubInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapSegmentInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapShortInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapLongInfo);
    BaseClass::deinitComponent(this->EventNotifyNOA_SDMapMetaInfo);
    BaseClass::deinitComponent(this->EventNtfSDmapInfo_international);
    BaseClass::deinitComponent(this->EventNtfSDmapLaneInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<ICC_SDmapInfoProxy::HandleType>>
ICC_SDmapInfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_SDmapInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<ICC_SDmapInfoProxy::HandleType>>
ICC_SDmapInfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.ICC_SDmapInfo");
}

ara::core::Result<ara::com::FindServiceHandle> ICC_SDmapInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ICC_SDmapInfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetICC_SDmapInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> ICC_SDmapInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ICC_SDmapInfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.ICC_SDmapInfo");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
