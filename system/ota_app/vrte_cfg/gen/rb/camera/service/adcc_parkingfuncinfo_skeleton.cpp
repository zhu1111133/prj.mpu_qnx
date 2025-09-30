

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
 * \\file   adcc_parkingfuncinfo_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ADCC_ParkingFuncInfo
 *
 */
#include "rb/camera/service/adcc_parkingfuncinfo_skeleton.h"
#include "rb/camera/service/adcc_parkingfuncinfo_mapping.h"
#include "rb/camera/service/adcc_parkingfuncinfo_serializer.h"
#include "rb/camera/service/adcc_parkingfuncinfo_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetADCC_ParkingFuncInfoProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ADCC_ParkingFuncInfo_ProvidedImplicitServiceInstances
    {
        &(GetADCC_ParkingFuncInfoServiceIntfCfg()),
        0U
    };
    return ADCC_ParkingFuncInfo_ProvidedImplicitServiceInstances;
}




ADCC_ParkingFuncInfoSkeleton::ADCC_ParkingFuncInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

ADCC_ParkingFuncInfoSkeleton::ADCC_ParkingFuncInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

ADCC_ParkingFuncInfoSkeleton::ADCC_ParkingFuncInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ADCC_ParkingFuncInfoSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetADCC_ParkingFuncInfoProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ADCC_ParkingFuncInfo Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNtfAPARPAInfo, 
                "EventNtfAPARPAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAPARPAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
        factory.createObject(this->EventNtfAdvanceParkingInfo, 
                "EventNtfAdvanceParkingInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAdvanceParkingInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
        factory.createObject(this->EventNtfHPAPathDetail, 
                "EventNtfHPAPathDetail", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPAPathDetail>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
        factory.createObject(this->EventNtfHPATrainigPathInfo, 
                "EventNtfHPATrainigPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPATrainigPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
        factory.createObject(this->EventNtfVPASelfBuildMapDate, 
                "EventNtfVPASelfBuildMapDate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfVPASelfBuildMapDate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
        factory.createObject(this->EventNtfMRAInfo, 
                "EventNtfMRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
        factory.createObject(this->EventNtfMEBInfo, 
                "EventNtfMEBInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMEBInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
        factory.createObject(this->EventNtfMAAInfo, 
                "EventNtfMAAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMAAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
        factory.createObject(this->EventNtfHPARepalyPathInfo, 
                "EventNtfHPARepalyPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPARepalyPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNtfAPARPAInfo, 
                "EventNtfAPARPAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAPARPAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
        factory.createObject(this->EventNtfAdvanceParkingInfo, 
                "EventNtfAdvanceParkingInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAdvanceParkingInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
        factory.createObject(this->EventNtfHPAPathDetail, 
                "EventNtfHPAPathDetail", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPAPathDetail>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
        factory.createObject(this->EventNtfHPATrainigPathInfo, 
                "EventNtfHPATrainigPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPATrainigPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
        factory.createObject(this->EventNtfVPASelfBuildMapDate, 
                "EventNtfVPASelfBuildMapDate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfVPASelfBuildMapDate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
        factory.createObject(this->EventNtfMRAInfo, 
                "EventNtfMRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
        factory.createObject(this->EventNtfMEBInfo, 
                "EventNtfMEBInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMEBInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
        factory.createObject(this->EventNtfMAAInfo, 
                "EventNtfMAAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMAAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
        factory.createObject(this->EventNtfHPARepalyPathInfo, 
                "EventNtfHPARepalyPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPARepalyPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = adcc_parkingfuncinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtfParkingGenaralInfo, 
                "EventNtfParkingGenaralInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfParkingGenaralInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo));
        factory.createObject(this->EventNtfAPARPAInfo, 
                "EventNtfAPARPAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_APARPAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAPARPAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo));
        factory.createObject(this->EventNtfAdvanceParkingInfo, 
                "EventNtfAdvanceParkingInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfAdvanceParkingInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo));
        factory.createObject(this->EventNtfHPAPathDetail, 
                "EventNtfHPAPathDetail", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_arr_HPAPathDetail>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPAPathDetail>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail));
        factory.createObject(this->EventNtfHPATrainigPathInfo, 
                "EventNtfHPATrainigPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPATrainigPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo));
        factory.createObject(this->EventNtfVPASelfBuildMapDate, 
                "EventNtfVPASelfBuildMapDate", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfVPASelfBuildMapDate>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate));
        factory.createObject(this->EventNtfMRAInfo, 
                "EventNtfMRAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_MRAInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMRAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo));
        factory.createObject(this->EventNtfMEBInfo, 
                "EventNtfMEBInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MEBSts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMEBInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo));
        factory.createObject(this->EventNtfMAAInfo, 
                "EventNtfMAAInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_enum_MAASts>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfMAAInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MAASts>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo));
        factory.createObject(this->EventNtfHPARepalyPathInfo, 
                "EventNtfHPARepalyPathInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<adcc_parkingfuncinfo_SD::Serializer_EventNtfHPARepalyPathInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>>(::com::InstanceId)>(getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo));
        break;
    }
    default:;
    }


    // Initialize all components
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

ADCC_ParkingFuncInfoSkeleton::~ADCC_ParkingFuncInfoSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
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

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ADCC_ParkingFuncInfoSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfParkingGenaralInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfAPARPAInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfAdvanceParkingInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHPAPathDetail)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHPATrainigPathInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfVPASelfBuildMapDate)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfMRAInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfMEBInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfMAAInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfHPARepalyPathInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void ADCC_ParkingFuncInfoSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtfParkingGenaralInfo);
    BaseClass::stopOfferComponent(this->EventNtfAPARPAInfo);
    BaseClass::stopOfferComponent(this->EventNtfAdvanceParkingInfo);
    BaseClass::stopOfferComponent(this->EventNtfHPAPathDetail);
    BaseClass::stopOfferComponent(this->EventNtfHPATrainigPathInfo);
    BaseClass::stopOfferComponent(this->EventNtfVPASelfBuildMapDate);
    BaseClass::stopOfferComponent(this->EventNtfMRAInfo);
    BaseClass::stopOfferComponent(this->EventNtfMEBInfo);
    BaseClass::stopOfferComponent(this->EventNtfMAAInfo);
    BaseClass::stopOfferComponent(this->EventNtfHPARepalyPathInfo);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
