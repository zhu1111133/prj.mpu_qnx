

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
 * \\file   drivemode_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for DriveMode
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/drivemode_proxy.h"
#include "rb/camera/service/drivemode_serializer.h"
#include "rb/camera/service/drivemode_mapping.h"
#include "rb/camera/service/drivemode_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetDriveModeRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance DriveMode_RequiredImplicitServiceInstances
    {
        &(GetDriveModeServiceIntfCfg()),
        0U
    };
    return DriveMode_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getDriveModetStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getFailureRemind_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getPropulsionMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSteeringModeMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSuspensionDamping_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSuspensionHeight_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getESPMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getAirconditionMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getBrakePedalFeelMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
DriveModeProxy::DriveModeProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDriveModeRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = drivemode_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifyDriveModeStatus,
          "EventNotifyDriveModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyDriveModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyDriveModeStatus));
      factory.createObject(this->EventNotifyFailureRemind,
          "EventNotifyFailureRemind",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FailureRemind>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyFailureRemind>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FailureRemind>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyFailureRemind));
      factory.createObject(this->EventNotifyPropulsionModeStatus,
          "EventNotifyPropulsionModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyPropulsionModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyPropulsionModeStatus));
      factory.createObject(this->EventNotifySteeringModeStatus,
          "EventNotifySteeringModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SteeringMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySteeringModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SteeringMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySteeringModeStatus));
      factory.createObject(this->EventNotifySuspensionDamping,
          "EventNotifySuspensionDamping",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionDamping>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionDamping));
      factory.createObject(this->EventNotifySuspensionHeight,
          "EventNotifySuspensionHeight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionHeight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionHeight));
      factory.createObject(this->EventNotifyESPMode,
          "EventNotifyESPMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ESPMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyESPMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ESPMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyESPMode));
      factory.createObject(this->EventNotifyAirconditionMode,
          "EventNotifyAirconditionMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<AirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyAirconditionMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyAirconditionMode));
      factory.createObject(this->EventNotifyBrakePedalFeelMode,
          "EventNotifyBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyBrakePedalFeelMode));
      factory.createObject(this->EventNotifySetBrakePedalFeelMode,
          "EventNotifySetBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySetBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getDriveModetStatus,
            "getDriveModetStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Deserializer_Output_getDriveModetStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getDriveModetStatus_ResolveErrorCode));
        factory.createObject(this->getFailureRemind,
            "getFailureRemind",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Deserializer_Output_getFailureRemind>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFailureRemind_ResolveErrorCode));
        factory.createObject(this->getPropulsionMode,
            "getPropulsionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getPropulsionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPropulsionMode_ResolveErrorCode));
        factory.createObject(this->getSteeringModeMode,
            "getSteeringModeMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getSteeringModeMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSteeringModeMode_ResolveErrorCode));
        factory.createObject(this->getSuspensionDamping,
            "getSuspensionDamping",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionDamping>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionDamping_ResolveErrorCode));
        factory.createObject(this->getSuspensionHeight,
            "getSuspensionHeight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionHeight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionHeight_ResolveErrorCode));
        factory.createObject(this->getESPMode,
            "getESPMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getESPMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getESPMode_ResolveErrorCode));
        factory.createObject(this->getAirconditionMode,
            "getAirconditionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getAirconditionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAirconditionMode_ResolveErrorCode));
        factory.createObject(this->getBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getBrakePedalFeelMode_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = drivemode_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifyDriveModeStatus,
          "EventNotifyDriveModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyDriveModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyDriveModeStatus));
      factory.createObject(this->EventNotifyFailureRemind,
          "EventNotifyFailureRemind",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FailureRemind>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyFailureRemind>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FailureRemind>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyFailureRemind));
      factory.createObject(this->EventNotifyPropulsionModeStatus,
          "EventNotifyPropulsionModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyPropulsionModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyPropulsionModeStatus));
      factory.createObject(this->EventNotifySteeringModeStatus,
          "EventNotifySteeringModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SteeringMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySteeringModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SteeringMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySteeringModeStatus));
      factory.createObject(this->EventNotifySuspensionDamping,
          "EventNotifySuspensionDamping",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionDamping>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionDamping));
      factory.createObject(this->EventNotifySuspensionHeight,
          "EventNotifySuspensionHeight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionHeight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionHeight));
      factory.createObject(this->EventNotifyESPMode,
          "EventNotifyESPMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ESPMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyESPMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ESPMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyESPMode));
      factory.createObject(this->EventNotifyAirconditionMode,
          "EventNotifyAirconditionMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<AirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyAirconditionMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyAirconditionMode));
      factory.createObject(this->EventNotifyBrakePedalFeelMode,
          "EventNotifyBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyBrakePedalFeelMode));
      factory.createObject(this->EventNotifySetBrakePedalFeelMode,
          "EventNotifySetBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySetBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getDriveModetStatus,
            "getDriveModetStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Deserializer_Output_getDriveModetStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getDriveModetStatus_ResolveErrorCode));
        factory.createObject(this->getFailureRemind,
            "getFailureRemind",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Deserializer_Output_getFailureRemind>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFailureRemind_ResolveErrorCode));
        factory.createObject(this->getPropulsionMode,
            "getPropulsionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getPropulsionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPropulsionMode_ResolveErrorCode));
        factory.createObject(this->getSteeringModeMode,
            "getSteeringModeMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getSteeringModeMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSteeringModeMode_ResolveErrorCode));
        factory.createObject(this->getSuspensionDamping,
            "getSuspensionDamping",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionDamping>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionDamping_ResolveErrorCode));
        factory.createObject(this->getSuspensionHeight,
            "getSuspensionHeight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionHeight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionHeight_ResolveErrorCode));
        factory.createObject(this->getESPMode,
            "getESPMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getESPMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getESPMode_ResolveErrorCode));
        factory.createObject(this->getAirconditionMode,
            "getAirconditionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getAirconditionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAirconditionMode_ResolveErrorCode));
        factory.createObject(this->getBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getBrakePedalFeelMode_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = drivemode_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifyDriveModeStatus,
          "EventNotifyDriveModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<DriveMode_u8>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyDriveModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveMode_u8>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyDriveModeStatus));
      factory.createObject(this->EventNotifyFailureRemind,
          "EventNotifyFailureRemind",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FailureRemind>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyFailureRemind>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FailureRemind>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyFailureRemind));
      factory.createObject(this->EventNotifyPropulsionModeStatus,
          "EventNotifyPropulsionModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyPropulsionModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PropulsionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyPropulsionModeStatus));
      factory.createObject(this->EventNotifySteeringModeStatus,
          "EventNotifySteeringModeStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SteeringMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySteeringModeStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SteeringMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySteeringModeStatus));
      factory.createObject(this->EventNotifySuspensionDamping,
          "EventNotifySuspensionDamping",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionDamping>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionDamping>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionDamping));
      factory.createObject(this->EventNotifySuspensionHeight,
          "EventNotifySuspensionHeight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySuspensionHeight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionHeight>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySuspensionHeight));
      factory.createObject(this->EventNotifyESPMode,
          "EventNotifyESPMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ESPMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyESPMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ESPMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyESPMode));
      factory.createObject(this->EventNotifyAirconditionMode,
          "EventNotifyAirconditionMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<AirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyAirconditionMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<AirconditionMode>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyAirconditionMode));
      factory.createObject(this->EventNotifyBrakePedalFeelMode,
          "EventNotifyBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifyBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifyBrakePedalFeelMode));
      factory.createObject(this->EventNotifySetBrakePedalFeelMode,
          "EventNotifySetBrakePedalFeelMode",
          ara::com::UniquePtr<::com::serializer::IDeserializer<BrakePedalFeel>>(std::make_unique<drivemode_SD::Deserializer_EventNotifySetBrakePedalFeelMode>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(::com::InstanceId)>(getS2SEventDeserializer_DriveMode_EventNotifySetBrakePedalFeelMode));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getDriveModetStatus,
            "getDriveModetStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetDriveModetStatus>>(std::make_unique<drivemode_SD::Deserializer_Output_getDriveModetStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getDriveModetStatus_ResolveErrorCode));
        factory.createObject(this->getFailureRemind,
            "getFailureRemind",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFailureRemind>>(std::make_unique<drivemode_SD::Deserializer_Output_getFailureRemind>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFailureRemind_ResolveErrorCode));
        factory.createObject(this->getPropulsionMode,
            "getPropulsionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPropulsionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getPropulsionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPropulsionMode_ResolveErrorCode));
        factory.createObject(this->getSteeringModeMode,
            "getSteeringModeMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSteeringModeMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getSteeringModeMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSteeringModeMode_ResolveErrorCode));
        factory.createObject(this->getSuspensionDamping,
            "getSuspensionDamping",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionDamping>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionDamping>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionDamping_ResolveErrorCode));
        factory.createObject(this->getSuspensionHeight,
            "getSuspensionHeight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSuspensionHeight>>(std::make_unique<drivemode_SD::Deserializer_Output_getSuspensionHeight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSuspensionHeight_ResolveErrorCode));
        factory.createObject(this->getESPMode,
            "getESPMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetESPMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getESPMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getESPMode_ResolveErrorCode));
        factory.createObject(this->getAirconditionMode,
            "getAirconditionMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAirconditionMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getAirconditionMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAirconditionMode_ResolveErrorCode));
        factory.createObject(this->getBrakePedalFeelMode,
            "getBrakePedalFeelMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetBrakePedalFeelMode>>(std::make_unique<drivemode_SD::Deserializer_Output_getBrakePedalFeelMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getBrakePedalFeelMode_ResolveErrorCode));
        break;
    }
    default:;
    }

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
    BaseClass::initComponent(this->getDriveModetStatus);
    BaseClass::initComponent(this->getFailureRemind);
    BaseClass::initComponent(this->getPropulsionMode);
    BaseClass::initComponent(this->getSteeringModeMode);
    BaseClass::initComponent(this->getSuspensionDamping);
    BaseClass::initComponent(this->getSuspensionHeight);
    BaseClass::initComponent(this->getESPMode);
    BaseClass::initComponent(this->getAirconditionMode);
    BaseClass::initComponent(this->getBrakePedalFeelMode);
}

DriveModeProxy::~DriveModeProxy()
{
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
    BaseClass::deinitComponent(this->getDriveModetStatus);
    BaseClass::deinitComponent(this->getFailureRemind);
    BaseClass::deinitComponent(this->getPropulsionMode);
    BaseClass::deinitComponent(this->getSteeringModeMode);
    BaseClass::deinitComponent(this->getSuspensionDamping);
    BaseClass::deinitComponent(this->getSuspensionHeight);
    BaseClass::deinitComponent(this->getESPMode);
    BaseClass::deinitComponent(this->getAirconditionMode);
    BaseClass::deinitComponent(this->getBrakePedalFeelMode);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<DriveModeProxy::HandleType>>
DriveModeProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDriveModeRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<DriveModeProxy::HandleType>>
DriveModeProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.DriveMode");
}

ara::core::Result<ara::com::FindServiceHandle> DriveModeProxy::StartFindService(
    ara::com::FindServiceHandler<DriveModeProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDriveModeRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> DriveModeProxy::StartFindService(
    ara::com::FindServiceHandler<DriveModeProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.DriveMode");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
