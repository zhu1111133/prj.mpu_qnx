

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
 * \\file   icc_sdmapinfo_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ICC_SDmapInfo
 *
 */
#include "rb/camera/service/icc_sdmapinfo_skeleton.h"
#include "rb/camera/service/icc_sdmapinfo_mapping.h"
#include "rb/camera/service/icc_sdmapinfo_serializer.h"
#include "rb/camera/service/icc_sdmapinfo_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetICC_SDmapInfoProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ICC_SDmapInfo_ProvidedImplicitServiceInstances
    {
        &(GetICC_SDmapInfoServiceIntfCfg()),
        0U
    };
    return ICC_SDmapInfo_ProvidedImplicitServiceInstances;
}




ICC_SDmapInfoSkeleton::ICC_SDmapInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

ICC_SDmapInfoSkeleton::ICC_SDmapInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

ICC_SDmapInfoSkeleton::ICC_SDmapInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ICC_SDmapInfoSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetICC_SDmapInfoProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ICC_SDmapInfo Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtfSDmapInfo, 
                "EventNtfSDmapInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo));
        factory.createObject(this->EventNotifyNOA_SDMapPosInfo, 
                "EventNotifyNOA_SDMapPosInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapPosInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
        factory.createObject(this->EventNotifyNOA_SDMapStubInfo, 
                "EventNotifyNOA_SDMapStubInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapStubInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
        factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo, 
                "EventNotifyNOA_SDMapSegmentInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapSegmentInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
        factory.createObject(this->EventNotifyNOA_SDMapShortInfo, 
                "EventNotifyNOA_SDMapShortInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapShortInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
        factory.createObject(this->EventNotifyNOA_SDMapLongInfo, 
                "EventNotifyNOA_SDMapLongInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapLongInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
        factory.createObject(this->EventNotifyNOA_SDMapMetaInfo, 
                "EventNotifyNOA_SDMapMetaInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapMetaInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
        factory.createObject(this->EventNtfSDmapInfo_international, 
                "EventNtfSDmapInfo_international", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo_international>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
        factory.createObject(this->EventNtfSDmapLaneInfo, 
                "EventNtfSDmapLaneInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapLaneInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtfSDmapInfo, 
                "EventNtfSDmapInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo));
        factory.createObject(this->EventNotifyNOA_SDMapPosInfo, 
                "EventNotifyNOA_SDMapPosInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapPosInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
        factory.createObject(this->EventNotifyNOA_SDMapStubInfo, 
                "EventNotifyNOA_SDMapStubInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapStubInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
        factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo, 
                "EventNotifyNOA_SDMapSegmentInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapSegmentInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
        factory.createObject(this->EventNotifyNOA_SDMapShortInfo, 
                "EventNotifyNOA_SDMapShortInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapShortInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
        factory.createObject(this->EventNotifyNOA_SDMapLongInfo, 
                "EventNotifyNOA_SDMapLongInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapLongInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
        factory.createObject(this->EventNotifyNOA_SDMapMetaInfo, 
                "EventNotifyNOA_SDMapMetaInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapMetaInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
        factory.createObject(this->EventNtfSDmapInfo_international, 
                "EventNtfSDmapInfo_international", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo_international>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
        factory.createObject(this->EventNtfSDmapLaneInfo, 
                "EventNtfSDmapLaneInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapLaneInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = icc_sdmapinfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtfSDmapInfo, 
                "EventNtfSDmapInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo));
        factory.createObject(this->EventNotifyNOA_SDMapPosInfo, 
                "EventNotifyNOA_SDMapPosInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapPosInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo));
        factory.createObject(this->EventNotifyNOA_SDMapStubInfo, 
                "EventNotifyNOA_SDMapStubInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapStubInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo));
        factory.createObject(this->EventNotifyNOA_SDMapSegmentInfo, 
                "EventNotifyNOA_SDMapSegmentInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapSegmentInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo));
        factory.createObject(this->EventNotifyNOA_SDMapShortInfo, 
                "EventNotifyNOA_SDMapShortInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapShortInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo));
        factory.createObject(this->EventNotifyNOA_SDMapLongInfo, 
                "EventNotifyNOA_SDMapLongInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapLongInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo));
        factory.createObject(this->EventNotifyNOA_SDMapMetaInfo, 
                "EventNotifyNOA_SDMapMetaInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNotifyNOA_SDMapMetaInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo));
        factory.createObject(this->EventNtfSDmapInfo_international, 
                "EventNtfSDmapInfo_international", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapInfo_international>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo_international));
        factory.createObject(this->EventNtfSDmapLaneInfo, 
                "EventNtfSDmapLaneInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<icc_sdmapinfo_SD::Serializer_EventNtfSDmapLaneInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>>(::com::InstanceId)>(getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo));
        break;
    }
    default:;
    }


    // Initialize all components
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

ICC_SDmapInfoSkeleton::~ICC_SDmapInfoSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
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

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ICC_SDmapInfoSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfSDmapInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapPosInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapStubInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapSegmentInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapShortInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapLongInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyNOA_SDMapMetaInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfSDmapInfo_international)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtfSDmapLaneInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void ICC_SDmapInfoSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtfSDmapInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapPosInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapStubInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapSegmentInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapShortInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapLongInfo);
    BaseClass::stopOfferComponent(this->EventNotifyNOA_SDMapMetaInfo);
    BaseClass::stopOfferComponent(this->EventNtfSDmapInfo_international);
    BaseClass::stopOfferComponent(this->EventNtfSDmapLaneInfo);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
