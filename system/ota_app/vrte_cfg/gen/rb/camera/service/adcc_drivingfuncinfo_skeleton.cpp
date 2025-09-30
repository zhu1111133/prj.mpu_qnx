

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
 * \\file   adcc_drivingfuncinfo_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ADCC_DrivingFuncInfo
 *
 */
#include "rb/camera/service/adcc_drivingfuncinfo_skeleton.h"
#include "rb/camera/service/adcc_drivingfuncinfo_mapping.h"
#include "rb/camera/service/adcc_drivingfuncinfo_serializer.h"
#include "rb/camera/service/adcc_drivingfuncinfo_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetADCC_DrivingFuncInfoProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ADCC_DrivingFuncInfo_ProvidedImplicitServiceInstances
    {
        &(GetADCC_DrivingFuncInfoServiceIntfCfg()),
        0U
    };
    return ADCC_DrivingFuncInfo_ProvidedImplicitServiceInstances;
}




ADCC_DrivingFuncInfoSkeleton::ADCC_DrivingFuncInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

ADCC_DrivingFuncInfoSkeleton::ADCC_DrivingFuncInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

ADCC_DrivingFuncInfoSkeleton::ADCC_DrivingFuncInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ADCC_DrivingFuncInfoSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetADCC_DrivingFuncInfoProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ADCC_DrivingFuncInfo Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtfTrafficSign, 
                "EventNtfTrafficSign", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfTrafficSign>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
        factory.createObject(this->EventNtfISLIInfo, 
                "EventNtfISLIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfISLIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
        factory.createObject(this->EventNtfACCInfo, 
                "EventNtfACCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfACCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
        factory.createObject(this->EventNtfALCInfo, 
                "EventNtfALCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfALCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
        factory.createObject(this->EventNtfICAInfo, 
                "EventNtfICAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfICAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
        factory.createObject(this->EventNtfIntelligentEvasionInfo, 
                "EventNtfIntelligentEvasionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfIntelligentEvasionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
        factory.createObject(this->EventNtfHNOPfunctionInfo, 
                "EventNtfHNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
        factory.createObject(this->EventNtfUNOPfunctionInfo, 
                "EventNtfUNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfUNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
        factory.createObject(this->EventNtfHodDmsInfo, 
                "EventNtfHodDmsInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHodDmsInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
        factory.createObject(this->EventNtfLSSInfo, 
                "EventNtfLSSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfLSSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
        factory.createObject(this->EventNtfESSInfo, 
                "EventNtfESSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfESSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
        factory.createObject(this->EventNtfDAIInfo, 
                "EventNtfDAIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfDAIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
        factory.createObject(this->EventNtfNRAInfo, 
                "EventNtfNRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfNRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtfTrafficSign, 
                "EventNtfTrafficSign", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfTrafficSign>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
        factory.createObject(this->EventNtfISLIInfo, 
                "EventNtfISLIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfISLIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
        factory.createObject(this->EventNtfACCInfo, 
                "EventNtfACCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfACCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
        factory.createObject(this->EventNtfALCInfo, 
                "EventNtfALCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfALCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
        factory.createObject(this->EventNtfICAInfo, 
                "EventNtfICAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfICAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
        factory.createObject(this->EventNtfIntelligentEvasionInfo, 
                "EventNtfIntelligentEvasionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfIntelligentEvasionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
        factory.createObject(this->EventNtfHNOPfunctionInfo, 
                "EventNtfHNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
        factory.createObject(this->EventNtfUNOPfunctionInfo, 
                "EventNtfUNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfUNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
        factory.createObject(this->EventNtfHodDmsInfo, 
                "EventNtfHodDmsInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHodDmsInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
        factory.createObject(this->EventNtfLSSInfo, 
                "EventNtfLSSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfLSSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
        factory.createObject(this->EventNtfESSInfo, 
                "EventNtfESSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfESSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
        factory.createObject(this->EventNtfDAIInfo, 
                "EventNtfDAIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfDAIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
        factory.createObject(this->EventNtfNRAInfo, 
                "EventNtfNRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfNRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adcc_drivingfuncinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtfTrafficSign, 
                "EventNtfTrafficSign", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_TrafficSign>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfTrafficSign>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign));
        factory.createObject(this->EventNtfISLIInfo, 
                "EventNtfISLIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ISLIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfISLIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo));
        factory.createObject(this->EventNtfACCInfo, 
                "EventNtfACCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ACCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfACCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfACCInfo));
        factory.createObject(this->EventNtfALCInfo, 
                "EventNtfALCInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ALCInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfALCInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfALCInfo));
        factory.createObject(this->EventNtfICAInfo, 
                "EventNtfICAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ICAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfICAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfICAInfo));
        factory.createObject(this->EventNtfIntelligentEvasionInfo, 
                "EventNtfIntelligentEvasionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfIntelligentEvasionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo));
        factory.createObject(this->EventNtfHNOPfunctionInfo, 
                "EventNtfHNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo));
        factory.createObject(this->EventNtfUNOPfunctionInfo, 
                "EventNtfUNOPfunctionInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfUNOPfunctionInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo));
        factory.createObject(this->EventNtfHodDmsInfo, 
                "EventNtfHodDmsInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HodDmsInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfHodDmsInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo));
        factory.createObject(this->EventNtfLSSInfo, 
                "EventNtfLSSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_LSSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfLSSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo));
        factory.createObject(this->EventNtfESSInfo, 
                "EventNtfESSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ESSInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfESSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfESSInfo));
        factory.createObject(this->EventNtfDAIInfo, 
                "EventNtfDAIInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_DAIInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfDAIInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo));
        factory.createObject(this->EventNtfNRAInfo, 
                "EventNtfNRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_struct_NRAInfo>>(std::make_unique<adcc_drivingfuncinfo_SD::Serializer_EventNtfNRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo));
        break;
    }
    default:;
    }


    // Initialize all components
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

ADCC_DrivingFuncInfoSkeleton::~ADCC_DrivingFuncInfoSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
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

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ADCC_DrivingFuncInfoSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfTrafficSign)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfISLIInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfACCInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfALCInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfICAInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfIntelligentEvasionInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHNOPfunctionInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfUNOPfunctionInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHodDmsInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfLSSInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfESSInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfDAIInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfNRAInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void ADCC_DrivingFuncInfoSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtfTrafficSign);
    BaseClass::stopOfferComponent(this->EventNtfISLIInfo);
    BaseClass::stopOfferComponent(this->EventNtfACCInfo);
    BaseClass::stopOfferComponent(this->EventNtfALCInfo);
    BaseClass::stopOfferComponent(this->EventNtfICAInfo);
    BaseClass::stopOfferComponent(this->EventNtfIntelligentEvasionInfo);
    BaseClass::stopOfferComponent(this->EventNtfHNOPfunctionInfo);
    BaseClass::stopOfferComponent(this->EventNtfUNOPfunctionInfo);
    BaseClass::stopOfferComponent(this->EventNtfHodDmsInfo);
    BaseClass::stopOfferComponent(this->EventNtfLSSInfo);
    BaseClass::stopOfferComponent(this->EventNtfESSInfo);
    BaseClass::stopOfferComponent(this->EventNtfDAIInfo);
    BaseClass::stopOfferComponent(this->EventNtfNRAInfo);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
