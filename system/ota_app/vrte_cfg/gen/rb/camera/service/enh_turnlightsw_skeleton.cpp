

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
 * \\file   enh_turnlightsw_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Enh_TurnLightSW
 *
 */
#include "rb/camera/service/enh_turnlightsw_skeleton.h"
#include "rb/camera/service/enh_turnlightsw_mapping.h"
#include "rb/camera/service/enh_turnlightsw_serializer.h"
#include "rb/camera/service/enh_turnlightsw_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEnh_TurnLightSWProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Enh_TurnLightSW_ProvidedImplicitServiceInstances
    {
        &(GetEnh_TurnLightSWServiceIntfCfg()),
        0U
    };
    return Enh_TurnLightSW_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for getLTurnSWStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getLTurnSWStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for getRTurnSWStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRTurnSWStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for getHazardSWStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getHazardSWStatus(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}


Enh_TurnLightSWSkeleton::Enh_TurnLightSWSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Enh_TurnLightSWSkeleton::Enh_TurnLightSWSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Enh_TurnLightSWSkeleton::Enh_TurnLightSWSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Enh_TurnLightSWSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEnh_TurnLightSWProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Enh_TurnLightSW Skeleton not configured."}
            .c_str()
        );
    }

    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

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
        ::com::serializer::SerializerSettings settings = enh_turnlightsw_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyLTurnSWStatus, 
                "EventNotifyLTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyLTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyLTurnSWStatus));
        factory.createObject(this->EventNotifyRTurnSWStatus, 
                "EventNotifyRTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyRTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyRTurnSWStatus));
        factory.createObject(this->EventNotifyHazardSWStatus, 
                "EventNotifyHazardSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyHazardSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyHazardSWStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetLTurnSWStatus,
            "getLTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getLTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLTurnSWStatus));
        factory.createObject(this->executerInstancegetRTurnSWStatus,
            "getRTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getRTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRTurnSWStatus));
        factory.createObject(this->executerInstancegetHazardSWStatus,
            "getHazardSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetHazardSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getHazardSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getHazardSWStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_turnlightsw_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyLTurnSWStatus, 
                "EventNotifyLTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyLTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyLTurnSWStatus));
        factory.createObject(this->EventNotifyRTurnSWStatus, 
                "EventNotifyRTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyRTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyRTurnSWStatus));
        factory.createObject(this->EventNotifyHazardSWStatus, 
                "EventNotifyHazardSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyHazardSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyHazardSWStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetLTurnSWStatus,
            "getLTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getLTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLTurnSWStatus));
        factory.createObject(this->executerInstancegetRTurnSWStatus,
            "getRTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getRTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRTurnSWStatus));
        factory.createObject(this->executerInstancegetHazardSWStatus,
            "getHazardSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetHazardSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getHazardSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getHazardSWStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_turnlightsw_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyLTurnSWStatus, 
                "EventNotifyLTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyLTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyLTurnSWStatus));
        factory.createObject(this->EventNotifyRTurnSWStatus, 
                "EventNotifyRTurnSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyRTurnSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyRTurnSWStatus));
        factory.createObject(this->EventNotifyHazardSWStatus, 
                "EventNotifyHazardSWStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TurnLightSWSts_E>>(std::make_unique<enh_turnlightsw_SD::Serializer_EventNotifyHazardSWStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TurnLightSW_EventNotifyHazardSWStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetLTurnSWStatus,
            "getLTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getLTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLTurnSWStatus));
        factory.createObject(this->executerInstancegetRTurnSWStatus,
            "getRTurnSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRTurnSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getRTurnSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRTurnSWStatus));
        factory.createObject(this->executerInstancegetHazardSWStatus,
            "getHazardSWStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetHazardSWStatus>>(std::make_unique<enh_turnlightsw_SD::Serializer_Output_getHazardSWStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getHazardSWStatus));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancegetLTurnSWStatus.RegisterProcessingFunction(std::bind(&Enh_TurnLightSWSkeleton::getLTurnSWStatus, this));
    executerInstancegetRTurnSWStatus.RegisterProcessingFunction(std::bind(&Enh_TurnLightSWSkeleton::getRTurnSWStatus, this));
    executerInstancegetHazardSWStatus.RegisterProcessingFunction(std::bind(&Enh_TurnLightSWSkeleton::getHazardSWStatus, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNotifyLTurnSWStatus);
    BaseClass::initComponent(this->EventNotifyRTurnSWStatus);
    BaseClass::initComponent(this->EventNotifyHazardSWStatus);
    BaseClass::initComponent(this->executerInstancegetLTurnSWStatus);
    BaseClass::initComponent(this->executerInstancegetRTurnSWStatus);
    BaseClass::initComponent(this->executerInstancegetHazardSWStatus);
}

Enh_TurnLightSWSkeleton::~Enh_TurnLightSWSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyLTurnSWStatus);
    BaseClass::deinitComponent(this->EventNotifyRTurnSWStatus);
    BaseClass::deinitComponent(this->EventNotifyHazardSWStatus);
    BaseClass::deinitComponent(this->executerInstancegetLTurnSWStatus);
    BaseClass::deinitComponent(this->executerInstancegetRTurnSWStatus);
    BaseClass::deinitComponent(this->executerInstancegetHazardSWStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Enh_TurnLightSWSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyLTurnSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRTurnSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyHazardSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetLTurnSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRTurnSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetHazardSWStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Enh_TurnLightSWSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyLTurnSWStatus);
    BaseClass::stopOfferComponent(this->EventNotifyRTurnSWStatus);
    BaseClass::stopOfferComponent(this->EventNotifyHazardSWStatus);
    BaseClass::stopOfferComponent(this->executerInstancegetLTurnSWStatus);
    BaseClass::stopOfferComponent(this->executerInstancegetRTurnSWStatus);
    BaseClass::stopOfferComponent(this->executerInstancegetHazardSWStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
