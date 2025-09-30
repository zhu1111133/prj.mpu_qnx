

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
 * \\file   drivemode_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for DriveMode
 *
 */
#include "rb/camera/service/drivemode_skeleton.h"
#include "rb/camera/service/drivemode_mapping.h"
#include "rb/camera/service/drivemode_serializer.h"
#include "rb/camera/service/drivemode_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetDriveModeProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance DriveMode_ProvidedImplicitServiceInstances
    {
        &(GetDriveModeServiceIntfCfg()),
        0U
    };
    return DriveMode_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for getDriveModetStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getDriveModetStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFailureRemind
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFailureRemind(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getPropulsionMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getPropulsionMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getSteeringModeMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSteeringModeMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getSuspensionDamping
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSuspensionDamping(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getSuspensionHeight
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSuspensionHeight(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getESPMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getESPMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getAirconditionMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getAirconditionMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getBrakePedalFeelMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getBrakePedalFeelMode(ara::core::ErrorCode code){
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


DriveModeSkeleton::DriveModeSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

DriveModeSkeleton::DriveModeSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

DriveModeSkeleton::DriveModeSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void DriveModeSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetDriveModeProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for DriveMode Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = drivemode_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifyDriveModeStatus, 
                "EventNotifyDriveModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Serializer_EventNotifyDriveModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyDriveModeStatus));
        factory.createObject(this->EventNotifyFailureRemind, 
                "EventNotifyFailureRemind", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FailureRemind>>(std::make_unique<drivemode_SD::Serializer_EventNotifyFailureRemind>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FailureRemind>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyFailureRemind));
        factory.createObject(this->EventNotifyPropulsionModeStatus, 
                "EventNotifyPropulsionModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PropulsionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyPropulsionModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyPropulsionModeStatus));
        factory.createObject(this->EventNotifySteeringModeStatus, 
                "EventNotifySteeringModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SteeringMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifySteeringModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SteeringMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySteeringModeStatus));
        factory.createObject(this->EventNotifySuspensionDamping, 
                "EventNotifySuspensionDamping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionDamping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionDamping));
        factory.createObject(this->EventNotifySuspensionHeight, 
                "EventNotifySuspensionHeight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionHeight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionHeight));
        factory.createObject(this->EventNotifyESPMode, 
                "EventNotifyESPMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ESPMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyESPMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ESPMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyESPMode));
        factory.createObject(this->EventNotifyAirconditionMode, 
                "EventNotifyAirconditionMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<AirconditionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyAirconditionMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyAirconditionMode));
        factory.createObject(this->EventNotifyBrakePedalFeelMode, 
                "EventNotifyBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifyBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyBrakePedalFeelMode));
        factory.createObject(this->EventNotifySetBrakePedalFeelMode, 
                "EventNotifySetBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifySetBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetDriveModetStatus,
            "getDriveModetStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Serializer_Output_getDriveModetStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getDriveModetStatus));
        factory.createObject(this->executerInstancegetFailureRemind,
            "getFailureRemind",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Serializer_Output_getFailureRemind>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFailureRemind));
        factory.createObject(this->executerInstancegetPropulsionMode,
            "getPropulsionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getPropulsionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPropulsionMode));
        factory.createObject(this->executerInstancegetSteeringModeMode,
            "getSteeringModeMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Serializer_Output_getSteeringModeMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSteeringModeMode));
        factory.createObject(this->executerInstancegetSuspensionDamping,
            "getSuspensionDamping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionDamping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionDamping));
        factory.createObject(this->executerInstancegetSuspensionHeight,
            "getSuspensionHeight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionHeight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionHeight));
        factory.createObject(this->executerInstancegetESPMode,
            "getESPMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Serializer_Output_getESPMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getESPMode));
        factory.createObject(this->executerInstancegetAirconditionMode,
            "getAirconditionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getAirconditionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAirconditionMode));
        factory.createObject(this->executerInstancegetBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Serializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrakePedalFeelMode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = drivemode_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifyDriveModeStatus, 
                "EventNotifyDriveModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Serializer_EventNotifyDriveModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyDriveModeStatus));
        factory.createObject(this->EventNotifyFailureRemind, 
                "EventNotifyFailureRemind", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FailureRemind>>(std::make_unique<drivemode_SD::Serializer_EventNotifyFailureRemind>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FailureRemind>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyFailureRemind));
        factory.createObject(this->EventNotifyPropulsionModeStatus, 
                "EventNotifyPropulsionModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PropulsionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyPropulsionModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyPropulsionModeStatus));
        factory.createObject(this->EventNotifySteeringModeStatus, 
                "EventNotifySteeringModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SteeringMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifySteeringModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SteeringMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySteeringModeStatus));
        factory.createObject(this->EventNotifySuspensionDamping, 
                "EventNotifySuspensionDamping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionDamping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionDamping));
        factory.createObject(this->EventNotifySuspensionHeight, 
                "EventNotifySuspensionHeight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionHeight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionHeight));
        factory.createObject(this->EventNotifyESPMode, 
                "EventNotifyESPMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ESPMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyESPMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ESPMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyESPMode));
        factory.createObject(this->EventNotifyAirconditionMode, 
                "EventNotifyAirconditionMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<AirconditionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyAirconditionMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyAirconditionMode));
        factory.createObject(this->EventNotifyBrakePedalFeelMode, 
                "EventNotifyBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifyBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyBrakePedalFeelMode));
        factory.createObject(this->EventNotifySetBrakePedalFeelMode, 
                "EventNotifySetBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifySetBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetDriveModetStatus,
            "getDriveModetStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Serializer_Output_getDriveModetStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getDriveModetStatus));
        factory.createObject(this->executerInstancegetFailureRemind,
            "getFailureRemind",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Serializer_Output_getFailureRemind>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFailureRemind));
        factory.createObject(this->executerInstancegetPropulsionMode,
            "getPropulsionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getPropulsionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPropulsionMode));
        factory.createObject(this->executerInstancegetSteeringModeMode,
            "getSteeringModeMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Serializer_Output_getSteeringModeMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSteeringModeMode));
        factory.createObject(this->executerInstancegetSuspensionDamping,
            "getSuspensionDamping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionDamping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionDamping));
        factory.createObject(this->executerInstancegetSuspensionHeight,
            "getSuspensionHeight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionHeight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionHeight));
        factory.createObject(this->executerInstancegetESPMode,
            "getESPMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Serializer_Output_getESPMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getESPMode));
        factory.createObject(this->executerInstancegetAirconditionMode,
            "getAirconditionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getAirconditionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAirconditionMode));
        factory.createObject(this->executerInstancegetBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Serializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrakePedalFeelMode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = drivemode_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifyDriveModeStatus, 
                "EventNotifyDriveModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Serializer_EventNotifyDriveModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyDriveModeStatus));
        factory.createObject(this->EventNotifyFailureRemind, 
                "EventNotifyFailureRemind", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FailureRemind>>(std::make_unique<drivemode_SD::Serializer_EventNotifyFailureRemind>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FailureRemind>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyFailureRemind));
        factory.createObject(this->EventNotifyPropulsionModeStatus, 
                "EventNotifyPropulsionModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PropulsionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyPropulsionModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyPropulsionModeStatus));
        factory.createObject(this->EventNotifySteeringModeStatus, 
                "EventNotifySteeringModeStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SteeringMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifySteeringModeStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SteeringMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySteeringModeStatus));
        factory.createObject(this->EventNotifySuspensionDamping, 
                "EventNotifySuspensionDamping", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionDamping>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionDamping));
        factory.createObject(this->EventNotifySuspensionHeight, 
                "EventNotifySuspensionHeight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_EventNotifySuspensionHeight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySuspensionHeight));
        factory.createObject(this->EventNotifyESPMode, 
                "EventNotifyESPMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ESPMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyESPMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ESPMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyESPMode));
        factory.createObject(this->EventNotifyAirconditionMode, 
                "EventNotifyAirconditionMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<AirconditionMode>>(std::make_unique<drivemode_SD::Serializer_EventNotifyAirconditionMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyAirconditionMode));
        factory.createObject(this->EventNotifyBrakePedalFeelMode, 
                "EventNotifyBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifyBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifyBrakePedalFeelMode));
        factory.createObject(this->EventNotifySetBrakePedalFeelMode, 
                "EventNotifySetBrakePedalFeelMode", 
                ara::com::UniquePtr<::com::serializer::ISerializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Serializer_EventNotifySetBrakePedalFeelMode>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventSerializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstancegetDriveModetStatus,
            "getDriveModetStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Serializer_Output_getDriveModetStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getDriveModetStatus));
        factory.createObject(this->executerInstancegetFailureRemind,
            "getFailureRemind",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Serializer_Output_getFailureRemind>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFailureRemind));
        factory.createObject(this->executerInstancegetPropulsionMode,
            "getPropulsionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getPropulsionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPropulsionMode));
        factory.createObject(this->executerInstancegetSteeringModeMode,
            "getSteeringModeMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Serializer_Output_getSteeringModeMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSteeringModeMode));
        factory.createObject(this->executerInstancegetSuspensionDamping,
            "getSuspensionDamping",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionDamping>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionDamping));
        factory.createObject(this->executerInstancegetSuspensionHeight,
            "getSuspensionHeight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Serializer_Output_getSuspensionHeight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSuspensionHeight));
        factory.createObject(this->executerInstancegetESPMode,
            "getESPMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Serializer_Output_getESPMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getESPMode));
        factory.createObject(this->executerInstancegetAirconditionMode,
            "getAirconditionMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Serializer_Output_getAirconditionMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAirconditionMode));
        factory.createObject(this->executerInstancegetBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Serializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getBrakePedalFeelMode));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancegetDriveModetStatus.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getDriveModetStatus, this));
    executerInstancegetFailureRemind.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getFailureRemind, this));
    executerInstancegetPropulsionMode.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getPropulsionMode, this));
    executerInstancegetSteeringModeMode.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getSteeringModeMode, this));
    executerInstancegetSuspensionDamping.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getSuspensionDamping, this));
    executerInstancegetSuspensionHeight.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getSuspensionHeight, this));
    executerInstancegetESPMode.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getESPMode, this));
    executerInstancegetAirconditionMode.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getAirconditionMode, this));
    executerInstancegetBrakePedalFeelMode.RegisterProcessingFunction(std::bind(&DriveModeSkeleton::getBrakePedalFeelMode, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNotifyDriveModeStatus);
    BaseClass::initComponent(this->EventNotifyFailureRemind);
    BaseClass::initComponent(this->EventNotifyPropulsionModeStatus);
    BaseClass::initComponent(this->EventNotifySteeringModeStatus);
    BaseClass::initComponent(this->EventNotifySuspensionDamping);
    BaseClass::initComponent(this->EventNotifySuspensionHeight);
    BaseClass::initComponent(this->EventNotifyESPMode);
    BaseClass::initComponent(this->EventNotifyAirconditionMode);
    BaseClass::initComponent(this->EventNotifyBrakePedalFeelMode);
    BaseClass::initComponent(this->EventNotifySetBrakePedalFeelMode);
    BaseClass::initComponent(this->executerInstancegetDriveModetStatus);
    BaseClass::initComponent(this->executerInstancegetFailureRemind);
    BaseClass::initComponent(this->executerInstancegetPropulsionMode);
    BaseClass::initComponent(this->executerInstancegetSteeringModeMode);
    BaseClass::initComponent(this->executerInstancegetSuspensionDamping);
    BaseClass::initComponent(this->executerInstancegetSuspensionHeight);
    BaseClass::initComponent(this->executerInstancegetESPMode);
    BaseClass::initComponent(this->executerInstancegetAirconditionMode);
    BaseClass::initComponent(this->executerInstancegetBrakePedalFeelMode);
}

DriveModeSkeleton::~DriveModeSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifyDriveModeStatus);
    BaseClass::deinitComponent(this->EventNotifyFailureRemind);
    BaseClass::deinitComponent(this->EventNotifyPropulsionModeStatus);
    BaseClass::deinitComponent(this->EventNotifySteeringModeStatus);
    BaseClass::deinitComponent(this->EventNotifySuspensionDamping);
    BaseClass::deinitComponent(this->EventNotifySuspensionHeight);
    BaseClass::deinitComponent(this->EventNotifyESPMode);
    BaseClass::deinitComponent(this->EventNotifyAirconditionMode);
    BaseClass::deinitComponent(this->EventNotifyBrakePedalFeelMode);
    BaseClass::deinitComponent(this->EventNotifySetBrakePedalFeelMode);
    BaseClass::deinitComponent(this->executerInstancegetDriveModetStatus);
    BaseClass::deinitComponent(this->executerInstancegetFailureRemind);
    BaseClass::deinitComponent(this->executerInstancegetPropulsionMode);
    BaseClass::deinitComponent(this->executerInstancegetSteeringModeMode);
    BaseClass::deinitComponent(this->executerInstancegetSuspensionDamping);
    BaseClass::deinitComponent(this->executerInstancegetSuspensionHeight);
    BaseClass::deinitComponent(this->executerInstancegetESPMode);
    BaseClass::deinitComponent(this->executerInstancegetAirconditionMode);
    BaseClass::deinitComponent(this->executerInstancegetBrakePedalFeelMode);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> DriveModeSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyDriveModeStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyFailureRemind)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyPropulsionModeStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySteeringModeStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySuspensionDamping)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySuspensionHeight)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyESPMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyAirconditionMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyBrakePedalFeelMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySetBrakePedalFeelMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetDriveModetStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFailureRemind)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetPropulsionMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSteeringModeMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSuspensionDamping)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSuspensionHeight)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetESPMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetAirconditionMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetBrakePedalFeelMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void DriveModeSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifyDriveModeStatus);
    BaseClass::stopOfferComponent(this->EventNotifyFailureRemind);
    BaseClass::stopOfferComponent(this->EventNotifyPropulsionModeStatus);
    BaseClass::stopOfferComponent(this->EventNotifySteeringModeStatus);
    BaseClass::stopOfferComponent(this->EventNotifySuspensionDamping);
    BaseClass::stopOfferComponent(this->EventNotifySuspensionHeight);
    BaseClass::stopOfferComponent(this->EventNotifyESPMode);
    BaseClass::stopOfferComponent(this->EventNotifyAirconditionMode);
    BaseClass::stopOfferComponent(this->EventNotifyBrakePedalFeelMode);
    BaseClass::stopOfferComponent(this->EventNotifySetBrakePedalFeelMode);
    BaseClass::stopOfferComponent(this->executerInstancegetDriveModetStatus);
    BaseClass::stopOfferComponent(this->executerInstancegetFailureRemind);
    BaseClass::stopOfferComponent(this->executerInstancegetPropulsionMode);
    BaseClass::stopOfferComponent(this->executerInstancegetSteeringModeMode);
    BaseClass::stopOfferComponent(this->executerInstancegetSuspensionDamping);
    BaseClass::stopOfferComponent(this->executerInstancegetSuspensionHeight);
    BaseClass::stopOfferComponent(this->executerInstancegetESPMode);
    BaseClass::stopOfferComponent(this->executerInstancegetAirconditionMode);
    BaseClass::stopOfferComponent(this->executerInstancegetBrakePedalFeelMode);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
