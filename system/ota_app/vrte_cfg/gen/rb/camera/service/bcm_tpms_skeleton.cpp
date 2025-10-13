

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
 * \\file   bcm_tpms_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for BCM_TPMS
 *
 */
#include "rb/camera/service/bcm_tpms_skeleton.h"
#include "rb/camera/service/bcm_tpms_mapping.h"
#include "rb/camera/service/bcm_tpms_serializer.h"
#include "rb/camera/service/bcm_tpms_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetBCM_TPMSProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance BCM_TPMS_ProvidedImplicitServiceInstances
    {
        &(GetBCM_TPMSServiceIntfCfg()),
        0U
    };
    return BCM_TPMS_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for getSysErr
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSysErr(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getWarnLampSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getWarnLampSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFLWarnStuc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFLWarnStuc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFRWarnStuc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFRWarnStuc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRLWarnStuc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRLWarnStuc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRRWarnStuc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRRWarnStuc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFLWarnCANEnum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFLWarnCANEnum(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFRWarnCANEnum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFRWarnCANEnum(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRLWarnCANEnum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRLWarnCANEnum(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRRWarnCANEnum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRRWarnCANEnum(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFLTempCANCelcius
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFLTempCANCelcius(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFRTempCANCelcius
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFRTempCANCelcius(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRLTempCANCelcius
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRLTempCANCelcius(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRRTempCANCelcius
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRRTempCANCelcius(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFLPresCANKPa
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFLPresCANKPa(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFRPresCANKPa
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFRPresCANKPa(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRLPresCANKPa
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRLPresCANKPa(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRRPresCANKPa
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRRPresCANKPa(ara::core::ErrorCode code){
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


BCM_TPMSSkeleton::BCM_TPMSSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

BCM_TPMSSkeleton::BCM_TPMSSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

BCM_TPMSSkeleton::BCM_TPMSSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void BCM_TPMSSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetBCM_TPMSProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for BCM_TPMS Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifySysErr, 
                "EventNotifySysErr", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifySysErr>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifySysErr));
        factory.createObject(this->EventNotifyWarnLampSts, 
                "EventNotifyWarnLampSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyWarnLampSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyWarnLampSts));
        factory.createObject(this->EventNotifyFLWarnStuc, 
                "EventNotifyFLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnStuc));
        factory.createObject(this->EventNotifyFRWarnStuc, 
                "EventNotifyFRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnStuc));
        factory.createObject(this->EventNotifyRLWarnStuc, 
                "EventNotifyRLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnStuc));
        factory.createObject(this->EventNotifyRRWarnStuc, 
                "EventNotifyRRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnStuc));
        factory.createObject(this->EventNotifyFLWarnCANEnum, 
                "EventNotifyFLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
        factory.createObject(this->EventNotifyFRWarnCANEnum, 
                "EventNotifyFRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
        factory.createObject(this->EventNotifyRLWarnCANEnum, 
                "EventNotifyRLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
        factory.createObject(this->EventNotifyRRWarnCANEnum, 
                "EventNotifyRRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
        factory.createObject(this->EventNotifyFLTempCANCelcius, 
                "EventNotifyFLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
        factory.createObject(this->EventNotifyFRTempCANCelcius, 
                "EventNotifyFRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
        factory.createObject(this->EventNotifyRLTempCANCelcius, 
                "EventNotifyRLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
        factory.createObject(this->EventNotifyRRTempCANCelcius, 
                "EventNotifyRRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
        factory.createObject(this->EventNotifyFLPresCANKPa, 
                "EventNotifyFLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLPresCANKPa));
        factory.createObject(this->EventNotifyFRPresCANKPa, 
                "EventNotifyFRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRPresCANKPa));
        factory.createObject(this->EventNotifyRLPresCANKPa, 
                "EventNotifyRLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLPresCANKPa));
        factory.createObject(this->EventNotifyRRPresCANKPa, 
                "EventNotifyRRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRPresCANKPa));
        factory.createObject(this->EventNotifyTestModeSts, 
                "EventNotifyTestModeSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyTestModeSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyTestModeSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetSysErr,
            "getSysErr",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getSysErr>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSysErr));
        factory.createObject(this->executerInstancegetWarnLampSts,
            "getWarnLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getWarnLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getWarnLampSts));
        factory.createObject(this->executerInstancegetFLWarnStuc,
            "getFLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnStuc));
        factory.createObject(this->executerInstancegetFRWarnStuc,
            "getFRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnStuc));
        factory.createObject(this->executerInstancegetRLWarnStuc,
            "getRLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnStuc));
        factory.createObject(this->executerInstancegetRRWarnStuc,
            "getRRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnStuc));
        factory.createObject(this->executerInstancegetFLWarnCANEnum,
            "getFLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnCANEnum));
        factory.createObject(this->executerInstancegetFRWarnCANEnum,
            "getFRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnCANEnum));
        factory.createObject(this->executerInstancegetRLWarnCANEnum,
            "getRLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnCANEnum));
        factory.createObject(this->executerInstancegetRRWarnCANEnum,
            "getRRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnCANEnum));
        factory.createObject(this->executerInstancegetFLTempCANCelcius,
            "getFLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLTempCANCelcius));
        factory.createObject(this->executerInstancegetFRTempCANCelcius,
            "getFRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRTempCANCelcius));
        factory.createObject(this->executerInstancegetRLTempCANCelcius,
            "getRLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLTempCANCelcius));
        factory.createObject(this->executerInstancegetRRTempCANCelcius,
            "getRRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRTempCANCelcius));
        factory.createObject(this->executerInstancegetFLPresCANKPa,
            "getFLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLPresCANKPa));
        factory.createObject(this->executerInstancegetFRPresCANKPa,
            "getFRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRPresCANKPa));
        factory.createObject(this->executerInstancegetRLPresCANKPa,
            "getRLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLPresCANKPa));
        factory.createObject(this->executerInstancegetRRPresCANKPa,
            "getRRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRPresCANKPa));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifySysErr, 
                "EventNotifySysErr", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifySysErr>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifySysErr));
        factory.createObject(this->EventNotifyWarnLampSts, 
                "EventNotifyWarnLampSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyWarnLampSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyWarnLampSts));
        factory.createObject(this->EventNotifyFLWarnStuc, 
                "EventNotifyFLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnStuc));
        factory.createObject(this->EventNotifyFRWarnStuc, 
                "EventNotifyFRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnStuc));
        factory.createObject(this->EventNotifyRLWarnStuc, 
                "EventNotifyRLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnStuc));
        factory.createObject(this->EventNotifyRRWarnStuc, 
                "EventNotifyRRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnStuc));
        factory.createObject(this->EventNotifyFLWarnCANEnum, 
                "EventNotifyFLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
        factory.createObject(this->EventNotifyFRWarnCANEnum, 
                "EventNotifyFRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
        factory.createObject(this->EventNotifyRLWarnCANEnum, 
                "EventNotifyRLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
        factory.createObject(this->EventNotifyRRWarnCANEnum, 
                "EventNotifyRRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
        factory.createObject(this->EventNotifyFLTempCANCelcius, 
                "EventNotifyFLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
        factory.createObject(this->EventNotifyFRTempCANCelcius, 
                "EventNotifyFRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
        factory.createObject(this->EventNotifyRLTempCANCelcius, 
                "EventNotifyRLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
        factory.createObject(this->EventNotifyRRTempCANCelcius, 
                "EventNotifyRRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
        factory.createObject(this->EventNotifyFLPresCANKPa, 
                "EventNotifyFLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLPresCANKPa));
        factory.createObject(this->EventNotifyFRPresCANKPa, 
                "EventNotifyFRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRPresCANKPa));
        factory.createObject(this->EventNotifyRLPresCANKPa, 
                "EventNotifyRLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLPresCANKPa));
        factory.createObject(this->EventNotifyRRPresCANKPa, 
                "EventNotifyRRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRPresCANKPa));
        factory.createObject(this->EventNotifyTestModeSts, 
                "EventNotifyTestModeSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyTestModeSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyTestModeSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetSysErr,
            "getSysErr",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getSysErr>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSysErr));
        factory.createObject(this->executerInstancegetWarnLampSts,
            "getWarnLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getWarnLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getWarnLampSts));
        factory.createObject(this->executerInstancegetFLWarnStuc,
            "getFLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnStuc));
        factory.createObject(this->executerInstancegetFRWarnStuc,
            "getFRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnStuc));
        factory.createObject(this->executerInstancegetRLWarnStuc,
            "getRLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnStuc));
        factory.createObject(this->executerInstancegetRRWarnStuc,
            "getRRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnStuc));
        factory.createObject(this->executerInstancegetFLWarnCANEnum,
            "getFLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnCANEnum));
        factory.createObject(this->executerInstancegetFRWarnCANEnum,
            "getFRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnCANEnum));
        factory.createObject(this->executerInstancegetRLWarnCANEnum,
            "getRLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnCANEnum));
        factory.createObject(this->executerInstancegetRRWarnCANEnum,
            "getRRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnCANEnum));
        factory.createObject(this->executerInstancegetFLTempCANCelcius,
            "getFLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLTempCANCelcius));
        factory.createObject(this->executerInstancegetFRTempCANCelcius,
            "getFRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRTempCANCelcius));
        factory.createObject(this->executerInstancegetRLTempCANCelcius,
            "getRLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLTempCANCelcius));
        factory.createObject(this->executerInstancegetRRTempCANCelcius,
            "getRRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRTempCANCelcius));
        factory.createObject(this->executerInstancegetFLPresCANKPa,
            "getFLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLPresCANKPa));
        factory.createObject(this->executerInstancegetFRPresCANKPa,
            "getFRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRPresCANKPa));
        factory.createObject(this->executerInstancegetRLPresCANKPa,
            "getRLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLPresCANKPa));
        factory.createObject(this->executerInstancegetRRPresCANKPa,
            "getRRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRPresCANKPa));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifySysErr, 
                "EventNotifySysErr", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifySysErr>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifySysErr));
        factory.createObject(this->EventNotifyWarnLampSts, 
                "EventNotifyWarnLampSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyWarnLampSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyWarnLampSts));
        factory.createObject(this->EventNotifyFLWarnStuc, 
                "EventNotifyFLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnStuc));
        factory.createObject(this->EventNotifyFRWarnStuc, 
                "EventNotifyFRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnStuc));
        factory.createObject(this->EventNotifyRLWarnStuc, 
                "EventNotifyRLWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnStuc));
        factory.createObject(this->EventNotifyRRWarnStuc, 
                "EventNotifyRRWarnStuc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnStuc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnStuc));
        factory.createObject(this->EventNotifyFLWarnCANEnum, 
                "EventNotifyFLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
        factory.createObject(this->EventNotifyFRWarnCANEnum, 
                "EventNotifyFRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
        factory.createObject(this->EventNotifyRLWarnCANEnum, 
                "EventNotifyRLWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
        factory.createObject(this->EventNotifyRRWarnCANEnum, 
                "EventNotifyRRWarnCANEnum", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRWarnCANEnum>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
        factory.createObject(this->EventNotifyFLTempCANCelcius, 
                "EventNotifyFLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
        factory.createObject(this->EventNotifyFRTempCANCelcius, 
                "EventNotifyFRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
        factory.createObject(this->EventNotifyRLTempCANCelcius, 
                "EventNotifyRLTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
        factory.createObject(this->EventNotifyRRTempCANCelcius, 
                "EventNotifyRRTempCANCelcius", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRTempCANCelcius>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
        factory.createObject(this->EventNotifyFLPresCANKPa, 
                "EventNotifyFLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFLPresCANKPa));
        factory.createObject(this->EventNotifyFRPresCANKPa, 
                "EventNotifyFRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyFRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyFRPresCANKPa));
        factory.createObject(this->EventNotifyRLPresCANKPa, 
                "EventNotifyRLPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRLPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRLPresCANKPa));
        factory.createObject(this->EventNotifyRRPresCANKPa, 
                "EventNotifyRRPresCANKPa", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyRRPresCANKPa>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyRRPresCANKPa));
        factory.createObject(this->EventNotifyTestModeSts, 
                "EventNotifyTestModeSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Serializer_EventNotifyTestModeSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventSerializer_BCM_TPMS_EventNotifyTestModeSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetSysErr,
            "getSysErr",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getSysErr>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSysErr));
        factory.createObject(this->executerInstancegetWarnLampSts,
            "getWarnLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getWarnLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getWarnLampSts));
        factory.createObject(this->executerInstancegetFLWarnStuc,
            "getFLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnStuc));
        factory.createObject(this->executerInstancegetFRWarnStuc,
            "getFRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnStuc));
        factory.createObject(this->executerInstancegetRLWarnStuc,
            "getRLWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnStuc));
        factory.createObject(this->executerInstancegetRRWarnStuc,
            "getRRWarnStuc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnStuc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnStuc));
        factory.createObject(this->executerInstancegetFLWarnCANEnum,
            "getFLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLWarnCANEnum));
        factory.createObject(this->executerInstancegetFRWarnCANEnum,
            "getFRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRWarnCANEnum));
        factory.createObject(this->executerInstancegetRLWarnCANEnum,
            "getRLWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLWarnCANEnum));
        factory.createObject(this->executerInstancegetRRWarnCANEnum,
            "getRRWarnCANEnum",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRWarnCANEnum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRWarnCANEnum));
        factory.createObject(this->executerInstancegetFLTempCANCelcius,
            "getFLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLTempCANCelcius));
        factory.createObject(this->executerInstancegetFRTempCANCelcius,
            "getFRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRTempCANCelcius));
        factory.createObject(this->executerInstancegetRLTempCANCelcius,
            "getRLTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLTempCANCelcius));
        factory.createObject(this->executerInstancegetRRTempCANCelcius,
            "getRRTempCANCelcius",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRTempCANCelcius>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRTempCANCelcius));
        factory.createObject(this->executerInstancegetFLPresCANKPa,
            "getFLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFLPresCANKPa));
        factory.createObject(this->executerInstancegetFRPresCANKPa,
            "getFRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getFRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFRPresCANKPa));
        factory.createObject(this->executerInstancegetRLPresCANKPa,
            "getRLPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRLPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRLPresCANKPa));
        factory.createObject(this->executerInstancegetRRPresCANKPa,
            "getRRPresCANKPa",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Serializer_Output_getRRPresCANKPa>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRRPresCANKPa));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancegetSysErr.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getSysErr, this));
    executerInstancegetWarnLampSts.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getWarnLampSts, this));
    executerInstancegetFLWarnStuc.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFLWarnStuc, this));
    executerInstancegetFRWarnStuc.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFRWarnStuc, this));
    executerInstancegetRLWarnStuc.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRLWarnStuc, this));
    executerInstancegetRRWarnStuc.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRRWarnStuc, this));
    executerInstancegetFLWarnCANEnum.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFLWarnCANEnum, this));
    executerInstancegetFRWarnCANEnum.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFRWarnCANEnum, this));
    executerInstancegetRLWarnCANEnum.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRLWarnCANEnum, this));
    executerInstancegetRRWarnCANEnum.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRRWarnCANEnum, this));
    executerInstancegetFLTempCANCelcius.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFLTempCANCelcius, this));
    executerInstancegetFRTempCANCelcius.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFRTempCANCelcius, this));
    executerInstancegetRLTempCANCelcius.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRLTempCANCelcius, this));
    executerInstancegetRRTempCANCelcius.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRRTempCANCelcius, this));
    executerInstancegetFLPresCANKPa.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFLPresCANKPa, this));
    executerInstancegetFRPresCANKPa.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getFRPresCANKPa, this));
    executerInstancegetRLPresCANKPa.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRLPresCANKPa, this));
    executerInstancegetRRPresCANKPa.RegisterProcessingFunction(std::bind(&BCM_TPMSSkeleton::getRRPresCANKPa, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNotifySysErr);
    BaseClass::initComponent(this->EventNotifyWarnLampSts);
    BaseClass::initComponent(this->EventNotifyFLWarnStuc);
    BaseClass::initComponent(this->EventNotifyFRWarnStuc);
    BaseClass::initComponent(this->EventNotifyRLWarnStuc);
    BaseClass::initComponent(this->EventNotifyRRWarnStuc);
    BaseClass::initComponent(this->EventNotifyFLWarnCANEnum);
    BaseClass::initComponent(this->EventNotifyFRWarnCANEnum);
    BaseClass::initComponent(this->EventNotifyRLWarnCANEnum);
    BaseClass::initComponent(this->EventNotifyRRWarnCANEnum);
    BaseClass::initComponent(this->EventNotifyFLTempCANCelcius);
    BaseClass::initComponent(this->EventNotifyFRTempCANCelcius);
    BaseClass::initComponent(this->EventNotifyRLTempCANCelcius);
    BaseClass::initComponent(this->EventNotifyRRTempCANCelcius);
    BaseClass::initComponent(this->EventNotifyFLPresCANKPa);
    BaseClass::initComponent(this->EventNotifyFRPresCANKPa);
    BaseClass::initComponent(this->EventNotifyRLPresCANKPa);
    BaseClass::initComponent(this->EventNotifyRRPresCANKPa);
    BaseClass::initComponent(this->EventNotifyTestModeSts);
    BaseClass::initComponent(this->executerInstancegetSysErr);
    BaseClass::initComponent(this->executerInstancegetWarnLampSts);
    BaseClass::initComponent(this->executerInstancegetFLWarnStuc);
    BaseClass::initComponent(this->executerInstancegetFRWarnStuc);
    BaseClass::initComponent(this->executerInstancegetRLWarnStuc);
    BaseClass::initComponent(this->executerInstancegetRRWarnStuc);
    BaseClass::initComponent(this->executerInstancegetFLWarnCANEnum);
    BaseClass::initComponent(this->executerInstancegetFRWarnCANEnum);
    BaseClass::initComponent(this->executerInstancegetRLWarnCANEnum);
    BaseClass::initComponent(this->executerInstancegetRRWarnCANEnum);
    BaseClass::initComponent(this->executerInstancegetFLTempCANCelcius);
    BaseClass::initComponent(this->executerInstancegetFRTempCANCelcius);
    BaseClass::initComponent(this->executerInstancegetRLTempCANCelcius);
    BaseClass::initComponent(this->executerInstancegetRRTempCANCelcius);
    BaseClass::initComponent(this->executerInstancegetFLPresCANKPa);
    BaseClass::initComponent(this->executerInstancegetFRPresCANKPa);
    BaseClass::initComponent(this->executerInstancegetRLPresCANKPa);
    BaseClass::initComponent(this->executerInstancegetRRPresCANKPa);
}

BCM_TPMSSkeleton::~BCM_TPMSSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifySysErr);
    BaseClass::deinitComponent(this->EventNotifyWarnLampSts);
    BaseClass::deinitComponent(this->EventNotifyFLWarnStuc);
    BaseClass::deinitComponent(this->EventNotifyFRWarnStuc);
    BaseClass::deinitComponent(this->EventNotifyRLWarnStuc);
    BaseClass::deinitComponent(this->EventNotifyRRWarnStuc);
    BaseClass::deinitComponent(this->EventNotifyFLWarnCANEnum);
    BaseClass::deinitComponent(this->EventNotifyFRWarnCANEnum);
    BaseClass::deinitComponent(this->EventNotifyRLWarnCANEnum);
    BaseClass::deinitComponent(this->EventNotifyRRWarnCANEnum);
    BaseClass::deinitComponent(this->EventNotifyFLTempCANCelcius);
    BaseClass::deinitComponent(this->EventNotifyFRTempCANCelcius);
    BaseClass::deinitComponent(this->EventNotifyRLTempCANCelcius);
    BaseClass::deinitComponent(this->EventNotifyRRTempCANCelcius);
    BaseClass::deinitComponent(this->EventNotifyFLPresCANKPa);
    BaseClass::deinitComponent(this->EventNotifyFRPresCANKPa);
    BaseClass::deinitComponent(this->EventNotifyRLPresCANKPa);
    BaseClass::deinitComponent(this->EventNotifyRRPresCANKPa);
    BaseClass::deinitComponent(this->EventNotifyTestModeSts);
    BaseClass::deinitComponent(this->executerInstancegetSysErr);
    BaseClass::deinitComponent(this->executerInstancegetWarnLampSts);
    BaseClass::deinitComponent(this->executerInstancegetFLWarnStuc);
    BaseClass::deinitComponent(this->executerInstancegetFRWarnStuc);
    BaseClass::deinitComponent(this->executerInstancegetRLWarnStuc);
    BaseClass::deinitComponent(this->executerInstancegetRRWarnStuc);
    BaseClass::deinitComponent(this->executerInstancegetFLWarnCANEnum);
    BaseClass::deinitComponent(this->executerInstancegetFRWarnCANEnum);
    BaseClass::deinitComponent(this->executerInstancegetRLWarnCANEnum);
    BaseClass::deinitComponent(this->executerInstancegetRRWarnCANEnum);
    BaseClass::deinitComponent(this->executerInstancegetFLTempCANCelcius);
    BaseClass::deinitComponent(this->executerInstancegetFRTempCANCelcius);
    BaseClass::deinitComponent(this->executerInstancegetRLTempCANCelcius);
    BaseClass::deinitComponent(this->executerInstancegetRRTempCANCelcius);
    BaseClass::deinitComponent(this->executerInstancegetFLPresCANKPa);
    BaseClass::deinitComponent(this->executerInstancegetFRPresCANKPa);
    BaseClass::deinitComponent(this->executerInstancegetRLPresCANKPa);
    BaseClass::deinitComponent(this->executerInstancegetRRPresCANKPa);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> BCM_TPMSSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySysErr)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyWarnLampSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFLWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFRWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRRWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFLWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFRWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRRWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFLTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFRTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRRTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFLPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFRPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRLPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRRPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyTestModeSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSysErr)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetWarnLampSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFLWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFRWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRLWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRRWarnStuc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFLWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFRWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRLWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRRWarnCANEnum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFLTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFRTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRLTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRRTempCANCelcius)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFLPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFRPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRLPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRRPresCANKPa)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void BCM_TPMSSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifySysErr);
    BaseClass::stopOfferComponent(this->EventNotifyWarnLampSts);
    BaseClass::stopOfferComponent(this->EventNotifyFLWarnStuc);
    BaseClass::stopOfferComponent(this->EventNotifyFRWarnStuc);
    BaseClass::stopOfferComponent(this->EventNotifyRLWarnStuc);
    BaseClass::stopOfferComponent(this->EventNotifyRRWarnStuc);
    BaseClass::stopOfferComponent(this->EventNotifyFLWarnCANEnum);
    BaseClass::stopOfferComponent(this->EventNotifyFRWarnCANEnum);
    BaseClass::stopOfferComponent(this->EventNotifyRLWarnCANEnum);
    BaseClass::stopOfferComponent(this->EventNotifyRRWarnCANEnum);
    BaseClass::stopOfferComponent(this->EventNotifyFLTempCANCelcius);
    BaseClass::stopOfferComponent(this->EventNotifyFRTempCANCelcius);
    BaseClass::stopOfferComponent(this->EventNotifyRLTempCANCelcius);
    BaseClass::stopOfferComponent(this->EventNotifyRRTempCANCelcius);
    BaseClass::stopOfferComponent(this->EventNotifyFLPresCANKPa);
    BaseClass::stopOfferComponent(this->EventNotifyFRPresCANKPa);
    BaseClass::stopOfferComponent(this->EventNotifyRLPresCANKPa);
    BaseClass::stopOfferComponent(this->EventNotifyRRPresCANKPa);
    BaseClass::stopOfferComponent(this->EventNotifyTestModeSts);
    BaseClass::stopOfferComponent(this->executerInstancegetSysErr);
    BaseClass::stopOfferComponent(this->executerInstancegetWarnLampSts);
    BaseClass::stopOfferComponent(this->executerInstancegetFLWarnStuc);
    BaseClass::stopOfferComponent(this->executerInstancegetFRWarnStuc);
    BaseClass::stopOfferComponent(this->executerInstancegetRLWarnStuc);
    BaseClass::stopOfferComponent(this->executerInstancegetRRWarnStuc);
    BaseClass::stopOfferComponent(this->executerInstancegetFLWarnCANEnum);
    BaseClass::stopOfferComponent(this->executerInstancegetFRWarnCANEnum);
    BaseClass::stopOfferComponent(this->executerInstancegetRLWarnCANEnum);
    BaseClass::stopOfferComponent(this->executerInstancegetRRWarnCANEnum);
    BaseClass::stopOfferComponent(this->executerInstancegetFLTempCANCelcius);
    BaseClass::stopOfferComponent(this->executerInstancegetFRTempCANCelcius);
    BaseClass::stopOfferComponent(this->executerInstancegetRLTempCANCelcius);
    BaseClass::stopOfferComponent(this->executerInstancegetRRTempCANCelcius);
    BaseClass::stopOfferComponent(this->executerInstancegetFLPresCANKPa);
    BaseClass::stopOfferComponent(this->executerInstancegetFRPresCANKPa);
    BaseClass::stopOfferComponent(this->executerInstancegetRLPresCANKPa);
    BaseClass::stopOfferComponent(this->executerInstancegetRRPresCANKPa);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
