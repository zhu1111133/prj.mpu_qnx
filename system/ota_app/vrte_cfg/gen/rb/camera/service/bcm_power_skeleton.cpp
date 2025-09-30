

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
 * \\file   bcm_power_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for BCM_Power
 *
 */
#include "rb/camera/service/bcm_power_skeleton.h"
#include "rb/camera/service/bcm_power_mapping.h"
#include "rb/camera/service/bcm_power_serializer.h"
#include "rb/camera/service/bcm_power_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetBCM_PowerProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance BCM_Power_ProvidedImplicitServiceInstances
    {
        &(GetBCM_PowerServiceIntfCfg()),
        0U
    };
    return BCM_Power_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for setEna
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_setEna(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFltSt
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFltSt(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getPwrSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getPwrSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for setPowerMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_setPowerMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getPowerMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getPowerMode(ara::core::ErrorCode code){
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


BCM_PowerSkeleton::BCM_PowerSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

BCM_PowerSkeleton::BCM_PowerSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

BCM_PowerSkeleton::BCM_PowerSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void BCM_PowerSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetBCM_PowerProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for BCM_Power Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = bcm_power_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyPwrSts, 
                "EventNotifyPwrSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PowerStatus>>(std::make_unique<bcm_power_SD::Serializer_EventNotifyPwrSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PowerStatus>>(::com::InstanceId)>(getS2SEventSerializer_BCM_Power_EventNotifyPwrSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>> adc1p_setEna(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Deserializer_setEna_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetEna,
            "setEna",
            methodQueue_,
            std::move(adc1p_setEna),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Serializer_Output_setEna>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setEna));
        factory.createObject(this->executerInstancegetFltSt,
            "getFltSt",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Serializer_Output_getFltSt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFltSt));
        factory.createObject(this->executerInstancegetPwrSts,
            "getPwrSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Serializer_Output_getPwrSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPwrSts));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>> adc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Deserializer_setPowerMode_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPowerMode,
            "setPowerMode",
            methodQueue_,
            std::move(adc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_setPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPowerMode));
        factory.createObject(this->executerInstancegetPowerMode,
            "getPowerMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_getPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPowerMode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_power_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyPwrSts, 
                "EventNotifyPwrSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PowerStatus>>(std::make_unique<bcm_power_SD::Serializer_EventNotifyPwrSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PowerStatus>>(::com::InstanceId)>(getS2SEventSerializer_BCM_Power_EventNotifyPwrSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>> adc1p_setEna(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Deserializer_setEna_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetEna,
            "setEna",
            methodQueue_,
            std::move(adc1p_setEna),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Serializer_Output_setEna>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setEna));
        factory.createObject(this->executerInstancegetFltSt,
            "getFltSt",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Serializer_Output_getFltSt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFltSt));
        factory.createObject(this->executerInstancegetPwrSts,
            "getPwrSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Serializer_Output_getPwrSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPwrSts));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>> adc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Deserializer_setPowerMode_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPowerMode,
            "setPowerMode",
            methodQueue_,
            std::move(adc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_setPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPowerMode));
        factory.createObject(this->executerInstancegetPowerMode,
            "getPowerMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_getPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPowerMode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_power_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyPwrSts, 
                "EventNotifyPwrSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PowerStatus>>(std::make_unique<bcm_power_SD::Serializer_EventNotifyPwrSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PowerStatus>>(::com::InstanceId)>(getS2SEventSerializer_BCM_Power_EventNotifyPwrSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>> adc1p_setEna(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Deserializer_setEna_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetEna,
            "setEna",
            methodQueue_,
            std::move(adc1p_setEna),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Serializer_Output_setEna>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setEna));
        factory.createObject(this->executerInstancegetFltSt,
            "getFltSt",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Serializer_Output_getFltSt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFltSt));
        factory.createObject(this->executerInstancegetPwrSts,
            "getPwrSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Serializer_Output_getPwrSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPwrSts));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>> adc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Deserializer_setPowerMode_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPowerMode,
            "setPowerMode",
            methodQueue_,
            std::move(adc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_setPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPowerMode));
        factory.createObject(this->executerInstancegetPowerMode,
            "getPowerMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Serializer_Output_getPowerMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPowerMode));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancesetEna.RegisterProcessingFunction(std::bind(&BCM_PowerSkeleton::setEna, this, std::placeholders::_1));
    executerInstancegetFltSt.RegisterProcessingFunction(std::bind(&BCM_PowerSkeleton::getFltSt, this));
    executerInstancegetPwrSts.RegisterProcessingFunction(std::bind(&BCM_PowerSkeleton::getPwrSts, this));
    executerInstancesetPowerMode.RegisterProcessingFunction(std::bind(&BCM_PowerSkeleton::setPowerMode, this, std::placeholders::_1));
    executerInstancegetPowerMode.RegisterProcessingFunction(std::bind(&BCM_PowerSkeleton::getPowerMode, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNotifyPwrSts);
    BaseClass::initComponent(this->executerInstancesetEna);
    BaseClass::initComponent(this->executerInstancegetFltSt);
    BaseClass::initComponent(this->executerInstancegetPwrSts);
    BaseClass::initComponent(this->executerInstancesetPowerMode);
    BaseClass::initComponent(this->executerInstancegetPowerMode);
}

BCM_PowerSkeleton::~BCM_PowerSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyPwrSts);
    BaseClass::deinitComponent(this->executerInstancesetEna);
    BaseClass::deinitComponent(this->executerInstancegetFltSt);
    BaseClass::deinitComponent(this->executerInstancegetPwrSts);
    BaseClass::deinitComponent(this->executerInstancesetPowerMode);
    BaseClass::deinitComponent(this->executerInstancegetPowerMode);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> BCM_PowerSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyPwrSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancesetEna)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFltSt)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetPwrSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancesetPowerMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetPowerMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void BCM_PowerSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyPwrSts);
    BaseClass::stopOfferComponent(this->executerInstancesetEna);
    BaseClass::stopOfferComponent(this->executerInstancegetFltSt);
    BaseClass::stopOfferComponent(this->executerInstancegetPwrSts);
    BaseClass::stopOfferComponent(this->executerInstancesetPowerMode);
    BaseClass::stopOfferComponent(this->executerInstancegetPowerMode);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
