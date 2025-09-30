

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
 * \\file   adcc_parkingfuncinfo_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for ADCC_ParkingFuncInfo
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/adcc_parkingfuncinfo_proxy.h"
#include "rb/camera/service/adcc_parkingfuncinfo_serializer.h"
#include "rb/camera/service/adcc_parkingfuncinfo_mapping.h"
#include "rb/camera/service/adcc_parkingfuncinfo_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetADCC_ParkingFuncInfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance ADCC_ParkingFuncInfo_RequiredImplicitServiceInstances
    {
        &(GetADCC_ParkingFuncInfoServiceIntfCfg()),
        0U
    };
    return ADCC_ParkingFuncInfo_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
ADCC_ParkingFuncInfoProxy::ADCC_ParkingFuncInfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_ParkingFuncInfoRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtfParkingGenaralInfo,
          "EventNtfParkingGenaralInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfParkingGenaralInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
      factory.createObject(this->EventNtfAPARPAInfo,
          "EventNtfAPARPAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAPARPAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
      factory.createObject(this->EventNtfAdvanceParkingInfo,
          "EventNtfAdvanceParkingInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAdvanceParkingInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
      factory.createObject(this->EventNtfHPAPathDetail,
          "EventNtfHPAPathDetail",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPAPathDetail>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
      factory.createObject(this->EventNtfHPATrainigPathInfo,
          "EventNtfHPATrainigPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPATrainigPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
      factory.createObject(this->EventNtfVPASelfBuildMapDate,
          "EventNtfVPASelfBuildMapDate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfVPASelfBuildMapDate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
      factory.createObject(this->EventNtfMRAInfo,
          "EventNtfMRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
      factory.createObject(this->EventNtfMEBInfo,
          "EventNtfMEBInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMEBInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
      factory.createObject(this->EventNtfMAAInfo,
          "EventNtfMAAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMAAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
      factory.createObject(this->EventNtfHPARepalyPathInfo,
          "EventNtfHPARepalyPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPARepalyPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtfParkingGenaralInfo,
          "EventNtfParkingGenaralInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfParkingGenaralInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
      factory.createObject(this->EventNtfAPARPAInfo,
          "EventNtfAPARPAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAPARPAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
      factory.createObject(this->EventNtfAdvanceParkingInfo,
          "EventNtfAdvanceParkingInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAdvanceParkingInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
      factory.createObject(this->EventNtfHPAPathDetail,
          "EventNtfHPAPathDetail",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPAPathDetail>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
      factory.createObject(this->EventNtfHPATrainigPathInfo,
          "EventNtfHPATrainigPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPATrainigPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
      factory.createObject(this->EventNtfVPASelfBuildMapDate,
          "EventNtfVPASelfBuildMapDate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfVPASelfBuildMapDate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
      factory.createObject(this->EventNtfMRAInfo,
          "EventNtfMRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
      factory.createObject(this->EventNtfMEBInfo,
          "EventNtfMEBInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMEBInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
      factory.createObject(this->EventNtfMAAInfo,
          "EventNtfMAAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMAAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
      factory.createObject(this->EventNtfHPARepalyPathInfo,
          "EventNtfHPARepalyPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPARepalyPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtfParkingGenaralInfo,
          "EventNtfParkingGenaralInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfParkingGenaralInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
      factory.createObject(this->EventNtfAPARPAInfo,
          "EventNtfAPARPAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAPARPAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
      factory.createObject(this->EventNtfAdvanceParkingInfo,
          "EventNtfAdvanceParkingInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfAdvanceParkingInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
      factory.createObject(this->EventNtfHPAPathDetail,
          "EventNtfHPAPathDetail",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPAPathDetail>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
      factory.createObject(this->EventNtfHPATrainigPathInfo,
          "EventNtfHPATrainigPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPATrainigPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
      factory.createObject(this->EventNtfVPASelfBuildMapDate,
          "EventNtfVPASelfBuildMapDate",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfVPASelfBuildMapDate>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
      factory.createObject(this->EventNtfMRAInfo,
          "EventNtfMRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
      factory.createObject(this->EventNtfMEBInfo,
          "EventNtfMEBInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMEBInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
      factory.createObject(this->EventNtfMAAInfo,
          "EventNtfMAAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfMAAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
      factory.createObject(this->EventNtfHPARepalyPathInfo,
          "EventNtfHPARepalyPathInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Deserializer_EventNtfHPARepalyPathInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::initComponent(this->EventNtfAPARPAInfo);
    BaseClass::initComponent(this->EventNtfAdvanceParkingInfo);
    BaseClass::initComponent(this->EventNtfHPAPathDetail);
    BaseClass::initComponent(this->EventNtfHPATrainigPathInfo);
    BaseClass::initComponent(this->EventNtfVPASelfBuildMapDate);
    BaseClass::initComponent(this->EventNtfMRAInfo);
    BaseClass::initComponent(this->EventNtfMEBInfo);
    BaseClass::initComponent(this->EventNtfMAAInfo);
    BaseClass::initComponent(this->EventNtfHPARepalyPathInfo);
}

ADCC_ParkingFuncInfoProxy::~ADCC_ParkingFuncInfoProxy()
{
    BaseClass::deinitComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::deinitComponent(this->EventNtfAPARPAInfo);
    BaseClass::deinitComponent(this->EventNtfAdvanceParkingInfo);
    BaseClass::deinitComponent(this->EventNtfHPAPathDetail);
    BaseClass::deinitComponent(this->EventNtfHPATrainigPathInfo);
    BaseClass::deinitComponent(this->EventNtfVPASelfBuildMapDate);
    BaseClass::deinitComponent(this->EventNtfMRAInfo);
    BaseClass::deinitComponent(this->EventNtfMEBInfo);
    BaseClass::deinitComponent(this->EventNtfMAAInfo);
    BaseClass::deinitComponent(this->EventNtfHPARepalyPathInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<ADCC_ParkingFuncInfoProxy::HandleType>>
ADCC_ParkingFuncInfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_ParkingFuncInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<ADCC_ParkingFuncInfoProxy::HandleType>>
ADCC_ParkingFuncInfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.ADCC_ParkingFuncInfo");
}

ara::core::Result<ara::com::FindServiceHandle> ADCC_ParkingFuncInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ADCC_ParkingFuncInfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_ParkingFuncInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> ADCC_ParkingFuncInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ADCC_ParkingFuncInfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.ADCC_ParkingFuncInfo");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
