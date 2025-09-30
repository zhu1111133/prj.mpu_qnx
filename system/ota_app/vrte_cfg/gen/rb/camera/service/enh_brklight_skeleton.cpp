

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
 * \\file   enh_brklight_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Enh_BrkLight
 *
 */
#include "rb/camera/service/enh_brklight_skeleton.h"
#include "rb/camera/service/enh_brklight_mapping.h"
#include "rb/camera/service/enh_brklight_serializer.h"
#include "rb/camera/service/enh_brklight_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEnh_BrkLightProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Enh_BrkLight_ProvidedImplicitServiceInstances
    {
        &(GetEnh_BrkLightServiceIntfCfg()),
        0U
    };
    return Enh_BrkLight_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for RR_Req
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_Req(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_BrkLightSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_BrkLightSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getBrkLightFaults
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getBrkLightFaults(ara::core::ErrorCode code){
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


Enh_BrkLightSkeleton::Enh_BrkLightSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Enh_BrkLightSkeleton::Enh_BrkLightSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Enh_BrkLightSkeleton::Enh_BrkLightSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Enh_BrkLightSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEnh_BrkLightProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Enh_BrkLight Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = enh_brklight_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtf_BrkLightSts, 
                "EventNtf_BrkLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNtf_BrkLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNtf_BrkLightSts));
        factory.createObject(this->EventNotifyBrkLightFaults, 
                "EventNotifyBrkLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNotifyBrkLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNotifyBrkLightFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_BrkLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>>(std::make_unique<enh_brklight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_brklight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_BrkLightSts,
            "get_BrkLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_BrkLightSts>>(std::make_unique<enh_brklight_SD::Serializer_Output_get_BrkLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_BrkLightSts));
        factory.createObject(this->executerInstancegetBrkLightFaults,
            "getBrkLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrkLightFaults>>(std::make_unique<enh_brklight_SD::Serializer_Output_getBrkLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrkLightFaults));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_brklight_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtf_BrkLightSts, 
                "EventNtf_BrkLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNtf_BrkLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNtf_BrkLightSts));
        factory.createObject(this->EventNotifyBrkLightFaults, 
                "EventNotifyBrkLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNotifyBrkLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNotifyBrkLightFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_BrkLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>>(std::make_unique<enh_brklight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_brklight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_BrkLightSts,
            "get_BrkLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_BrkLightSts>>(std::make_unique<enh_brklight_SD::Serializer_Output_get_BrkLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_BrkLightSts));
        factory.createObject(this->executerInstancegetBrkLightFaults,
            "getBrkLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrkLightFaults>>(std::make_unique<enh_brklight_SD::Serializer_Output_getBrkLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrkLightFaults));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_brklight_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtf_BrkLightSts, 
                "EventNtf_BrkLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNtf_BrkLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNtf_BrkLightSts));
        factory.createObject(this->EventNotifyBrkLightFaults, 
                "EventNotifyBrkLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_brklight_SD::Serializer_EventNotifyBrkLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_BrkLight_EventNotifyBrkLightFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_BrkLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, BrkLightReq_S>>(std::make_unique<enh_brklight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_brklight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_BrkLightSts,
            "get_BrkLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_BrkLightSts>>(std::make_unique<enh_brklight_SD::Serializer_Output_get_BrkLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_BrkLightSts));
        factory.createObject(this->executerInstancegetBrkLightFaults,
            "getBrkLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrkLightFaults>>(std::make_unique<enh_brklight_SD::Serializer_Output_getBrkLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrkLightFaults));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceRR_Req.RegisterProcessingFunction(std::bind(&Enh_BrkLightSkeleton::RR_Req, this, std::placeholders::_1));
    executerInstanceget_BrkLightSts.RegisterProcessingFunction(std::bind(&Enh_BrkLightSkeleton::get_BrkLightSts, this));
    executerInstancegetBrkLightFaults.RegisterProcessingFunction(std::bind(&Enh_BrkLightSkeleton::getBrkLightFaults, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNtf_BrkLightSts);
    BaseClass::initComponent(this->EventNotifyBrkLightFaults);
    BaseClass::initComponent(this->executerInstanceRR_Req);
    BaseClass::initComponent(this->executerInstanceget_BrkLightSts);
    BaseClass::initComponent(this->executerInstancegetBrkLightFaults);
}

Enh_BrkLightSkeleton::~Enh_BrkLightSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtf_BrkLightSts);
    BaseClass::deinitComponent(this->EventNotifyBrkLightFaults);
    BaseClass::deinitComponent(this->executerInstanceRR_Req);
    BaseClass::deinitComponent(this->executerInstanceget_BrkLightSts);
    BaseClass::deinitComponent(this->executerInstancegetBrkLightFaults);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Enh_BrkLightSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_BrkLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyBrkLightFaults)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_Req)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_BrkLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetBrkLightFaults)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Enh_BrkLightSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtf_BrkLightSts);
    BaseClass::stopOfferComponent(this->EventNotifyBrkLightFaults);
    BaseClass::stopOfferComponent(this->executerInstanceRR_Req);
    BaseClass::stopOfferComponent(this->executerInstanceget_BrkLightSts);
    BaseClass::stopOfferComponent(this->executerInstancegetBrkLightFaults);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
