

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
 * \\file   bcm_rls_info_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for BCM_RLS_Info
 *
 */
#include "rb/camera/service/bcm_rls_info_skeleton.h"
#include "rb/camera/service/bcm_rls_info_mapping.h"
#include "rb/camera/service/bcm_rls_info_serializer.h"
#include "rb/camera/service/bcm_rls_info_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetBCM_RLS_InfoProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance BCM_RLS_Info_ProvidedImplicitServiceInstances
    {
        &(GetBCM_RLS_InfoServiceIntfCfg()),
        0U
    };
    return BCM_RLS_Info_ProvidedImplicitServiceInstances;
}




BCM_RLS_InfoSkeleton::BCM_RLS_InfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

BCM_RLS_InfoSkeleton::BCM_RLS_InfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

BCM_RLS_InfoSkeleton::BCM_RLS_InfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void BCM_RLS_InfoSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetBCM_RLS_InfoProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for BCM_RLS_Info Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyRLSInfo, 
                "EventNotifyRLSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSInfo));
        factory.createObject(this->EventNotifyRLSSt, 
                "EventNotifyRLSSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSSt));
        factory.createObject(this->EventNotifyRLSFltSt, 
                "EventNotifyRLSFltSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSFltSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSFltSt));
        factory.createObject(this->EventNotifyRLSCtrlReqInfo, 
                "EventNotifyRLSCtrlReqInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSCtrlReqInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyRLSInfo, 
                "EventNotifyRLSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSInfo));
        factory.createObject(this->EventNotifyRLSSt, 
                "EventNotifyRLSSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSSt));
        factory.createObject(this->EventNotifyRLSFltSt, 
                "EventNotifyRLSFltSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSFltSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSFltSt));
        factory.createObject(this->EventNotifyRLSCtrlReqInfo, 
                "EventNotifyRLSCtrlReqInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSCtrlReqInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_rls_info_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyRLSInfo, 
                "EventNotifyRLSInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSInfo));
        factory.createObject(this->EventNotifyRLSSt, 
                "EventNotifyRLSSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSSt));
        factory.createObject(this->EventNotifyRLSFltSt, 
                "EventNotifyRLSFltSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSFltSt>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSFltSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSFltSt>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSFltSt));
        factory.createObject(this->EventNotifyRLSCtrlReqInfo, 
                "EventNotifyRLSCtrlReqInfo", 
                ara::com::UniquePtr<::com::serializer::ISerializer<RLSCtrlReqInfo>>(std::make_unique<bcm_rls_info_SD::Serializer_EventNotifyRLSCtrlReqInfo>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSCtrlReqInfo>>(::com::InstanceId)>(getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->EventNotifyRLSInfo);
    BaseClass::initComponent(this->EventNotifyRLSSt);
    BaseClass::initComponent(this->EventNotifyRLSFltSt);
    BaseClass::initComponent(this->EventNotifyRLSCtrlReqInfo);
}

BCM_RLS_InfoSkeleton::~BCM_RLS_InfoSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyRLSInfo);
    BaseClass::deinitComponent(this->EventNotifyRLSSt);
    BaseClass::deinitComponent(this->EventNotifyRLSFltSt);
    BaseClass::deinitComponent(this->EventNotifyRLSCtrlReqInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> BCM_RLS_InfoSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLSInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLSSt)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLSFltSt)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLSCtrlReqInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void BCM_RLS_InfoSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyRLSInfo);
    BaseClass::stopOfferComponent(this->EventNotifyRLSSt);
    BaseClass::stopOfferComponent(this->EventNotifyRLSFltSt);
    BaseClass::stopOfferComponent(this->EventNotifyRLSCtrlReqInfo);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
