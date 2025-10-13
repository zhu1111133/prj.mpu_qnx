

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
 * \\file   enh_frontwiper_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Enh_FrontWiper
 *
 */
#include "rb/camera/service/enh_frontwiper_skeleton.h"
#include "rb/camera/service/enh_frontwiper_mapping.h"
#include "rb/camera/service/enh_frontwiper_serializer.h"
#include "rb/camera/service/enh_frontwiper_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEnh_FrontWiperProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Enh_FrontWiper_ProvidedImplicitServiceInstances
    {
        &(GetEnh_FrontWiperServiceIntfCfg()),
        0U
    };
    return Enh_FrontWiper_ProvidedImplicitServiceInstances;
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

// Method to check for unmodelled application error codes for get_isWiping
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_isWiping(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_ParkStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_ParkStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for WiperDisable_Req
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_WiperDisable_Req(ara::core::ErrorCode code){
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


Enh_FrontWiperSkeleton::Enh_FrontWiperSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Enh_FrontWiperSkeleton::Enh_FrontWiperSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Enh_FrontWiperSkeleton::Enh_FrontWiperSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Enh_FrontWiperSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEnh_FrontWiperProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Enh_FrontWiper Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = enh_frontwiper_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtf_isWiping, 
                "EventNtf_isWiping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiping>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_isWiping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiping>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_isWiping));
        factory.createObject(this->EventNtf_ParkStatus, 
                "EventNtf_ParkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiperParkFb>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_ParkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiperParkFb>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_ParkStatus));
        factory.createObject(this->EventNtf_WiperDisableSts, 
                "EventNtf_WiperDisableSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<WiperDisable>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_WiperDisableSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<WiperDisable>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_WiperDisableSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_FrontWiper RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>>(std::make_unique<enh_frontwiper_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_isWiping,
            "get_isWiping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_isWiping>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_isWiping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_isWiping));
        factory.createObject(this->executerInstanceget_ParkStatus,
            "get_ParkStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_ParkStatus>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_ParkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_ParkStatus));
        // (de-)serializers and carriers for Enh_FrontWiper WiperDisable_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>> adc1p_WiperDisable_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>>(std::make_unique<enh_frontwiper_SD::Deserializer_WiperDisable_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceWiperDisable_Req,
            "WiperDisable_Req",
            methodQueue_,
            std::move(adc1p_WiperDisable_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWiperDisable_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_WiperDisable_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WiperDisable_Req));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_frontwiper_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtf_isWiping, 
                "EventNtf_isWiping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiping>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_isWiping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiping>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_isWiping));
        factory.createObject(this->EventNtf_ParkStatus, 
                "EventNtf_ParkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiperParkFb>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_ParkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiperParkFb>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_ParkStatus));
        factory.createObject(this->EventNtf_WiperDisableSts, 
                "EventNtf_WiperDisableSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<WiperDisable>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_WiperDisableSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<WiperDisable>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_WiperDisableSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_FrontWiper RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>>(std::make_unique<enh_frontwiper_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_isWiping,
            "get_isWiping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_isWiping>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_isWiping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_isWiping));
        factory.createObject(this->executerInstanceget_ParkStatus,
            "get_ParkStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_ParkStatus>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_ParkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_ParkStatus));
        // (de-)serializers and carriers for Enh_FrontWiper WiperDisable_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>> adc1p_WiperDisable_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>>(std::make_unique<enh_frontwiper_SD::Deserializer_WiperDisable_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceWiperDisable_Req,
            "WiperDisable_Req",
            methodQueue_,
            std::move(adc1p_WiperDisable_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWiperDisable_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_WiperDisable_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WiperDisable_Req));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_frontwiper_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtf_isWiping, 
                "EventNtf_isWiping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiping>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_isWiping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiping>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_isWiping));
        factory.createObject(this->EventNtf_ParkStatus, 
                "EventNtf_ParkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<wiperParkFb>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_ParkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<wiperParkFb>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_ParkStatus));
        factory.createObject(this->EventNtf_WiperDisableSts, 
                "EventNtf_WiperDisableSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<WiperDisable>>(std::make_unique<enh_frontwiper_SD::Serializer_EventNtf_WiperDisableSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<WiperDisable>>(::com::InstanceId)>(getS2SEventSerializer_Enh_FrontWiper_EventNtf_WiperDisableSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_FrontWiper RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FrontWiperReq_S>>(std::make_unique<enh_frontwiper_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_isWiping,
            "get_isWiping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_isWiping>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_isWiping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_isWiping));
        factory.createObject(this->executerInstanceget_ParkStatus,
            "get_ParkStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_ParkStatus>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_get_ParkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_ParkStatus));
        // (de-)serializers and carriers for Enh_FrontWiper WiperDisable_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>> adc1p_WiperDisable_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, WiperDisable>>(std::make_unique<enh_frontwiper_SD::Deserializer_WiperDisable_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceWiperDisable_Req,
            "WiperDisable_Req",
            methodQueue_,
            std::move(adc1p_WiperDisable_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWiperDisable_Req>>(std::make_unique<enh_frontwiper_SD::Serializer_Output_WiperDisable_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WiperDisable_Req));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceRR_Req.RegisterProcessingFunction(std::bind(&Enh_FrontWiperSkeleton::RR_Req, this, std::placeholders::_1));
    executerInstanceget_isWiping.RegisterProcessingFunction(std::bind(&Enh_FrontWiperSkeleton::get_isWiping, this));
    executerInstanceget_ParkStatus.RegisterProcessingFunction(std::bind(&Enh_FrontWiperSkeleton::get_ParkStatus, this));
    executerInstanceWiperDisable_Req.RegisterProcessingFunction(std::bind(&Enh_FrontWiperSkeleton::WiperDisable_Req, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->EventNtf_isWiping);
    BaseClass::initComponent(this->EventNtf_ParkStatus);
    BaseClass::initComponent(this->EventNtf_WiperDisableSts);
    BaseClass::initComponent(this->executerInstanceRR_Req);
    BaseClass::initComponent(this->executerInstanceget_isWiping);
    BaseClass::initComponent(this->executerInstanceget_ParkStatus);
    BaseClass::initComponent(this->executerInstanceWiperDisable_Req);
}

Enh_FrontWiperSkeleton::~Enh_FrontWiperSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtf_isWiping);
    BaseClass::deinitComponent(this->EventNtf_ParkStatus);
    BaseClass::deinitComponent(this->EventNtf_WiperDisableSts);
    BaseClass::deinitComponent(this->executerInstanceRR_Req);
    BaseClass::deinitComponent(this->executerInstanceget_isWiping);
    BaseClass::deinitComponent(this->executerInstanceget_ParkStatus);
    BaseClass::deinitComponent(this->executerInstanceWiperDisable_Req);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Enh_FrontWiperSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_isWiping)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_ParkStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_WiperDisableSts)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_isWiping)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_ParkStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceWiperDisable_Req)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Enh_FrontWiperSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtf_isWiping);
    BaseClass::stopOfferComponent(this->EventNtf_ParkStatus);
    BaseClass::stopOfferComponent(this->EventNtf_WiperDisableSts);
    BaseClass::stopOfferComponent(this->executerInstanceRR_Req);
    BaseClass::stopOfferComponent(this->executerInstanceget_isWiping);
    BaseClass::stopOfferComponent(this->executerInstanceget_ParkStatus);
    BaseClass::stopOfferComponent(this->executerInstanceWiperDisable_Req);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
