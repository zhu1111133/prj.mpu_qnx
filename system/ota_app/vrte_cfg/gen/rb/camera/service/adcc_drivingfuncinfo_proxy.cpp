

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
 * \\file   adcc_drivingfuncinfo_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for ADCC_DrivingFuncInfo
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/adcc_drivingfuncinfo_proxy.h"
#include "rb/camera/service/adcc_drivingfuncinfo_serializer.h"
#include "rb/camera/service/adcc_drivingfuncinfo_mapping.h"
#include "rb/camera/service/adcc_drivingfuncinfo_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetADCC_DrivingFuncInfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance ADCC_DrivingFuncInfo_RequiredImplicitServiceInstances
    {
        &(GetADCC_DrivingFuncInfoServiceIntfCfg()),
        0U
    };
    return ADCC_DrivingFuncInfo_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
ADCC_DrivingFuncInfoProxy::ADCC_DrivingFuncInfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_DrivingFuncInfoRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtfTrafficSign,
          "EventNtfTrafficSign",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfTrafficSign>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
      factory.createObject(this->EventNtfISLIInfo,
          "EventNtfISLIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfISLIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
      factory.createObject(this->EventNtfACCInfo,
          "EventNtfACCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfACCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
      factory.createObject(this->EventNtfALCInfo,
          "EventNtfALCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfALCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
      factory.createObject(this->EventNtfICAInfo,
          "EventNtfICAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfICAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
      factory.createObject(this->EventNtfIntelligentEvasionInfo,
          "EventNtfIntelligentEvasionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfIntelligentEvasionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
      factory.createObject(this->EventNtfHNOPfunctionInfo,
          "EventNtfHNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
      factory.createObject(this->EventNtfUNOPfunctionInfo,
          "EventNtfUNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfUNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
      factory.createObject(this->EventNtfHodDmsInfo,
          "EventNtfHodDmsInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHodDmsInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
      factory.createObject(this->EventNtfLSSInfo,
          "EventNtfLSSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfLSSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
      factory.createObject(this->EventNtfESSInfo,
          "EventNtfESSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfESSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
      factory.createObject(this->EventNtfDAIInfo,
          "EventNtfDAIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfDAIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
      factory.createObject(this->EventNtfNRAInfo,
          "EventNtfNRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfNRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtfTrafficSign,
          "EventNtfTrafficSign",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfTrafficSign>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
      factory.createObject(this->EventNtfISLIInfo,
          "EventNtfISLIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfISLIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
      factory.createObject(this->EventNtfACCInfo,
          "EventNtfACCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfACCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
      factory.createObject(this->EventNtfALCInfo,
          "EventNtfALCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfALCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
      factory.createObject(this->EventNtfICAInfo,
          "EventNtfICAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfICAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
      factory.createObject(this->EventNtfIntelligentEvasionInfo,
          "EventNtfIntelligentEvasionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfIntelligentEvasionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
      factory.createObject(this->EventNtfHNOPfunctionInfo,
          "EventNtfHNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
      factory.createObject(this->EventNtfUNOPfunctionInfo,
          "EventNtfUNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfUNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
      factory.createObject(this->EventNtfHodDmsInfo,
          "EventNtfHodDmsInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHodDmsInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
      factory.createObject(this->EventNtfLSSInfo,
          "EventNtfLSSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfLSSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
      factory.createObject(this->EventNtfESSInfo,
          "EventNtfESSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfESSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
      factory.createObject(this->EventNtfDAIInfo,
          "EventNtfDAIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfDAIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
      factory.createObject(this->EventNtfNRAInfo,
          "EventNtfNRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfNRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtfTrafficSign,
          "EventNtfTrafficSign",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfTrafficSign>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
      factory.createObject(this->EventNtfISLIInfo,
          "EventNtfISLIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfISLIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
      factory.createObject(this->EventNtfACCInfo,
          "EventNtfACCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfACCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
      factory.createObject(this->EventNtfALCInfo,
          "EventNtfALCInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfALCInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
      factory.createObject(this->EventNtfICAInfo,
          "EventNtfICAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfICAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
      factory.createObject(this->EventNtfIntelligentEvasionInfo,
          "EventNtfIntelligentEvasionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfIntelligentEvasionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
      factory.createObject(this->EventNtfHNOPfunctionInfo,
          "EventNtfHNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
      factory.createObject(this->EventNtfUNOPfunctionInfo,
          "EventNtfUNOPfunctionInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfUNOPfunctionInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
      factory.createObject(this->EventNtfHodDmsInfo,
          "EventNtfHodDmsInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfHodDmsInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
      factory.createObject(this->EventNtfLSSInfo,
          "EventNtfLSSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfLSSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
      factory.createObject(this->EventNtfESSInfo,
          "EventNtfESSInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfESSInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
      factory.createObject(this->EventNtfDAIInfo,
          "EventNtfDAIInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfDAIInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
      factory.createObject(this->EventNtfNRAInfo,
          "EventNtfNRAInfo",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Deserializer_EventNtfNRAInfo>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNtfTrafficSign);
    BaseClass::initComponent(this->EventNtfISLIInfo);
    BaseClass::initComponent(this->EventNtfACCInfo);
    BaseClass::initComponent(this->EventNtfALCInfo);
    BaseClass::initComponent(this->EventNtfICAInfo);
    BaseClass::initComponent(this->EventNtfIntelligentEvasionInfo);
    BaseClass::initComponent(this->EventNtfHNOPfunctionInfo);
    BaseClass::initComponent(this->EventNtfUNOPfunctionInfo);
    BaseClass::initComponent(this->EventNtfHodDmsInfo);
    BaseClass::initComponent(this->EventNtfLSSInfo);
    BaseClass::initComponent(this->EventNtfESSInfo);
    BaseClass::initComponent(this->EventNtfDAIInfo);
    BaseClass::initComponent(this->EventNtfNRAInfo);
}

ADCC_DrivingFuncInfoProxy::~ADCC_DrivingFuncInfoProxy()
{
    BaseClass::deinitComponent(this->EventNtfTrafficSign);
    BaseClass::deinitComponent(this->EventNtfISLIInfo);
    BaseClass::deinitComponent(this->EventNtfACCInfo);
    BaseClass::deinitComponent(this->EventNtfALCInfo);
    BaseClass::deinitComponent(this->EventNtfICAInfo);
    BaseClass::deinitComponent(this->EventNtfIntelligentEvasionInfo);
    BaseClass::deinitComponent(this->EventNtfHNOPfunctionInfo);
    BaseClass::deinitComponent(this->EventNtfUNOPfunctionInfo);
    BaseClass::deinitComponent(this->EventNtfHodDmsInfo);
    BaseClass::deinitComponent(this->EventNtfLSSInfo);
    BaseClass::deinitComponent(this->EventNtfESSInfo);
    BaseClass::deinitComponent(this->EventNtfDAIInfo);
    BaseClass::deinitComponent(this->EventNtfNRAInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<ADCC_DrivingFuncInfoProxy::HandleType>>
ADCC_DrivingFuncInfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_DrivingFuncInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<ADCC_DrivingFuncInfoProxy::HandleType>>
ADCC_DrivingFuncInfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.ADCC_DrivingFuncInfo");
}

ara::core::Result<ara::com::FindServiceHandle> ADCC_DrivingFuncInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ADCC_DrivingFuncInfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetADCC_DrivingFuncInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> ADCC_DrivingFuncInfoProxy::StartFindService(
    ara::com::FindServiceHandler<ADCC_DrivingFuncInfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.ADCC_DrivingFuncInfo");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
