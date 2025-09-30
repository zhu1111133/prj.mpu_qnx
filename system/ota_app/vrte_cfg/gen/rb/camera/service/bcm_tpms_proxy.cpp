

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
 * \\file   bcm_tpms_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for BCM_TPMS
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/bcm_tpms_proxy.h"
#include "rb/camera/service/bcm_tpms_serializer.h"
#include "rb/camera/service/bcm_tpms_mapping.h"
#include "rb/camera/service/bcm_tpms_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetBCM_TPMSRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance BCM_TPMS_RequiredImplicitServiceInstances
    {
        &(GetBCM_TPMSServiceIntfCfg()),
        0U
    };
    return BCM_TPMS_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSysErr_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getWarnLampSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFLWarnStuc_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFRWarnStuc_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRLWarnStuc_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRRWarnStuc_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFLWarnCANEnum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFRWarnCANEnum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRLWarnCANEnum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRRWarnCANEnum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFLTempCANCelcius_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFRTempCANCelcius_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRLTempCANCelcius_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRRTempCANCelcius_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFLPresCANKPa_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFRPresCANKPa_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRLPresCANKPa_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRRPresCANKPa_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
BCM_TPMSProxy::BCM_TPMSProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_TPMSRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifySysErr,
          "EventNotifySysErr",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifySysErr>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifySysErr));
      factory.createObject(this->EventNotifyWarnLampSts,
          "EventNotifyWarnLampSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyWarnLampSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyWarnLampSts));
      factory.createObject(this->EventNotifyFLWarnStuc,
          "EventNotifyFLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnStuc));
      factory.createObject(this->EventNotifyFRWarnStuc,
          "EventNotifyFRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnStuc));
      factory.createObject(this->EventNotifyRLWarnStuc,
          "EventNotifyRLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnStuc));
      factory.createObject(this->EventNotifyRRWarnStuc,
          "EventNotifyRRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnStuc));
      factory.createObject(this->EventNotifyFLWarnCANEnum,
          "EventNotifyFLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
      factory.createObject(this->EventNotifyFRWarnCANEnum,
          "EventNotifyFRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
      factory.createObject(this->EventNotifyRLWarnCANEnum,
          "EventNotifyRLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
      factory.createObject(this->EventNotifyRRWarnCANEnum,
          "EventNotifyRRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
      factory.createObject(this->EventNotifyFLTempCANCelcius,
          "EventNotifyFLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
      factory.createObject(this->EventNotifyFRTempCANCelcius,
          "EventNotifyFRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
      factory.createObject(this->EventNotifyRLTempCANCelcius,
          "EventNotifyRLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
      factory.createObject(this->EventNotifyRRTempCANCelcius,
          "EventNotifyRRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
      factory.createObject(this->EventNotifyFLPresCANKPa,
          "EventNotifyFLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLPresCANKPa));
      factory.createObject(this->EventNotifyFRPresCANKPa,
          "EventNotifyFRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRPresCANKPa));
      factory.createObject(this->EventNotifyRLPresCANKPa,
          "EventNotifyRLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLPresCANKPa));
      factory.createObject(this->EventNotifyRRPresCANKPa,
          "EventNotifyRRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRPresCANKPa));
      factory.createObject(this->EventNotifyTestModeSts,
          "EventNotifyTestModeSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyTestModeSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyTestModeSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getSysErr,
            "getSysErr",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getSysErr>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSysErr_ResolveErrorCode));
        factory.createObject(this->getWarnLampSts,
            "getWarnLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getWarnLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getWarnLampSts_ResolveErrorCode));
        factory.createObject(this->getFLWarnStuc,
            "getFLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFRWarnStuc,
            "getFRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRLWarnStuc,
            "getRLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRRWarnStuc,
            "getRRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFLWarnCANEnum,
            "getFLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFRWarnCANEnum,
            "getFRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRLWarnCANEnum,
            "getRLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRRWarnCANEnum,
            "getRRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFLTempCANCelcius,
            "getFLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFRTempCANCelcius,
            "getFRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRLTempCANCelcius,
            "getRLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRRTempCANCelcius,
            "getRRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFLPresCANKPa,
            "getFLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getFRPresCANKPa,
            "getFRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRLPresCANKPa,
            "getRLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRRPresCANKPa,
            "getRRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRPresCANKPa_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifySysErr,
          "EventNotifySysErr",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifySysErr>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifySysErr));
      factory.createObject(this->EventNotifyWarnLampSts,
          "EventNotifyWarnLampSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyWarnLampSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyWarnLampSts));
      factory.createObject(this->EventNotifyFLWarnStuc,
          "EventNotifyFLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnStuc));
      factory.createObject(this->EventNotifyFRWarnStuc,
          "EventNotifyFRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnStuc));
      factory.createObject(this->EventNotifyRLWarnStuc,
          "EventNotifyRLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnStuc));
      factory.createObject(this->EventNotifyRRWarnStuc,
          "EventNotifyRRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnStuc));
      factory.createObject(this->EventNotifyFLWarnCANEnum,
          "EventNotifyFLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
      factory.createObject(this->EventNotifyFRWarnCANEnum,
          "EventNotifyFRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
      factory.createObject(this->EventNotifyRLWarnCANEnum,
          "EventNotifyRLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
      factory.createObject(this->EventNotifyRRWarnCANEnum,
          "EventNotifyRRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
      factory.createObject(this->EventNotifyFLTempCANCelcius,
          "EventNotifyFLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
      factory.createObject(this->EventNotifyFRTempCANCelcius,
          "EventNotifyFRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
      factory.createObject(this->EventNotifyRLTempCANCelcius,
          "EventNotifyRLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
      factory.createObject(this->EventNotifyRRTempCANCelcius,
          "EventNotifyRRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
      factory.createObject(this->EventNotifyFLPresCANKPa,
          "EventNotifyFLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLPresCANKPa));
      factory.createObject(this->EventNotifyFRPresCANKPa,
          "EventNotifyFRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRPresCANKPa));
      factory.createObject(this->EventNotifyRLPresCANKPa,
          "EventNotifyRLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLPresCANKPa));
      factory.createObject(this->EventNotifyRRPresCANKPa,
          "EventNotifyRRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRPresCANKPa));
      factory.createObject(this->EventNotifyTestModeSts,
          "EventNotifyTestModeSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyTestModeSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyTestModeSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getSysErr,
            "getSysErr",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getSysErr>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSysErr_ResolveErrorCode));
        factory.createObject(this->getWarnLampSts,
            "getWarnLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getWarnLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getWarnLampSts_ResolveErrorCode));
        factory.createObject(this->getFLWarnStuc,
            "getFLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFRWarnStuc,
            "getFRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRLWarnStuc,
            "getRLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRRWarnStuc,
            "getRRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFLWarnCANEnum,
            "getFLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFRWarnCANEnum,
            "getFRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRLWarnCANEnum,
            "getRLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRRWarnCANEnum,
            "getRRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFLTempCANCelcius,
            "getFLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFRTempCANCelcius,
            "getFRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRLTempCANCelcius,
            "getRLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRRTempCANCelcius,
            "getRRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFLPresCANKPa,
            "getFLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getFRPresCANKPa,
            "getFRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRLPresCANKPa,
            "getRLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRRPresCANKPa,
            "getRRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRPresCANKPa_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_tpms_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifySysErr,
          "EventNotifySysErr",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_SysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifySysErr>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_SysErr>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifySysErr));
      factory.createObject(this->EventNotifyWarnLampSts,
          "EventNotifyWarnLampSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyWarnLampSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyWarnLampSts));
      factory.createObject(this->EventNotifyFLWarnStuc,
          "EventNotifyFLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnStuc));
      factory.createObject(this->EventNotifyFRWarnStuc,
          "EventNotifyFRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnStuc));
      factory.createObject(this->EventNotifyRLWarnStuc,
          "EventNotifyRLWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnStuc));
      factory.createObject(this->EventNotifyRRWarnStuc,
          "EventNotifyRRWarnStuc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_Warn_S>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnStuc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnStuc));
      factory.createObject(this->EventNotifyFLWarnCANEnum,
          "EventNotifyFLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnCANEnum));
      factory.createObject(this->EventNotifyFRWarnCANEnum,
          "EventNotifyFRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnCANEnum));
      factory.createObject(this->EventNotifyRLWarnCANEnum,
          "EventNotifyRLWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnCANEnum));
      factory.createObject(this->EventNotifyRRWarnCANEnum,
          "EventNotifyRRWarnCANEnum",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_WarnCAN_E>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRWarnCANEnum>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnCANEnum));
      factory.createObject(this->EventNotifyFLTempCANCelcius,
          "EventNotifyFLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLTempCANCelcius));
      factory.createObject(this->EventNotifyFRTempCANCelcius,
          "EventNotifyFRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRTempCANCelcius));
      factory.createObject(this->EventNotifyRLTempCANCelcius,
          "EventNotifyRLTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLTempCANCelcius));
      factory.createObject(this->EventNotifyRRTempCANCelcius,
          "EventNotifyRRTempCANCelcius",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TemVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRTempCANCelcius>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRTempCANCelcius));
      factory.createObject(this->EventNotifyFLPresCANKPa,
          "EventNotifyFLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFLPresCANKPa));
      factory.createObject(this->EventNotifyFRPresCANKPa,
          "EventNotifyFRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyFRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyFRPresCANKPa));
      factory.createObject(this->EventNotifyRLPresCANKPa,
          "EventNotifyRLPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRLPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRLPresCANKPa));
      factory.createObject(this->EventNotifyRRPresCANKPa,
          "EventNotifyRRPresCANKPa",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_PreVal>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyRRPresCANKPa>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyRRPresCANKPa));
      factory.createObject(this->EventNotifyTestModeSts,
          "EventNotifyTestModeSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TPMS_TestModeSts>>(std::make_unique<bcm_tpms_SD::Deserializer_EventNotifyTestModeSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TestModeSts>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_TPMS_EventNotifyTestModeSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getSysErr,
            "getSysErr",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSysErr>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getSysErr>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSysErr_ResolveErrorCode));
        factory.createObject(this->getWarnLampSts,
            "getWarnLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetWarnLampSts>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getWarnLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getWarnLampSts_ResolveErrorCode));
        factory.createObject(this->getFLWarnStuc,
            "getFLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFRWarnStuc,
            "getFRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRLWarnStuc,
            "getRLWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnStuc_ResolveErrorCode));
        factory.createObject(this->getRRWarnStuc,
            "getRRWarnStuc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnStuc>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnStuc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnStuc_ResolveErrorCode));
        factory.createObject(this->getFLWarnCANEnum,
            "getFLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFRWarnCANEnum,
            "getFRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRLWarnCANEnum,
            "getRLWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getRRWarnCANEnum,
            "getRRWarnCANEnum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRWarnCANEnum>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRWarnCANEnum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRWarnCANEnum_ResolveErrorCode));
        factory.createObject(this->getFLTempCANCelcius,
            "getFLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFRTempCANCelcius,
            "getFRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRLTempCANCelcius,
            "getRLTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getRRTempCANCelcius,
            "getRRTempCANCelcius",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRTempCANCelcius>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRTempCANCelcius>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRTempCANCelcius_ResolveErrorCode));
        factory.createObject(this->getFLPresCANKPa,
            "getFLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getFRPresCANKPa,
            "getFRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getFRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFRPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRLPresCANKPa,
            "getRLPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRLPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRLPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRLPresCANKPa_ResolveErrorCode));
        factory.createObject(this->getRRPresCANKPa,
            "getRRPresCANKPa",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRRPresCANKPa>>(std::make_unique<bcm_tpms_SD::Deserializer_Output_getRRPresCANKPa>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRRPresCANKPa_ResolveErrorCode));
        break;
    }
    default:;
    }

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
    BaseClass::initComponent(this->getSysErr);
    BaseClass::initComponent(this->getWarnLampSts);
    BaseClass::initComponent(this->getFLWarnStuc);
    BaseClass::initComponent(this->getFRWarnStuc);
    BaseClass::initComponent(this->getRLWarnStuc);
    BaseClass::initComponent(this->getRRWarnStuc);
    BaseClass::initComponent(this->getFLWarnCANEnum);
    BaseClass::initComponent(this->getFRWarnCANEnum);
    BaseClass::initComponent(this->getRLWarnCANEnum);
    BaseClass::initComponent(this->getRRWarnCANEnum);
    BaseClass::initComponent(this->getFLTempCANCelcius);
    BaseClass::initComponent(this->getFRTempCANCelcius);
    BaseClass::initComponent(this->getRLTempCANCelcius);
    BaseClass::initComponent(this->getRRTempCANCelcius);
    BaseClass::initComponent(this->getFLPresCANKPa);
    BaseClass::initComponent(this->getFRPresCANKPa);
    BaseClass::initComponent(this->getRLPresCANKPa);
    BaseClass::initComponent(this->getRRPresCANKPa);
}

BCM_TPMSProxy::~BCM_TPMSProxy()
{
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
    BaseClass::deinitComponent(this->getSysErr);
    BaseClass::deinitComponent(this->getWarnLampSts);
    BaseClass::deinitComponent(this->getFLWarnStuc);
    BaseClass::deinitComponent(this->getFRWarnStuc);
    BaseClass::deinitComponent(this->getRLWarnStuc);
    BaseClass::deinitComponent(this->getRRWarnStuc);
    BaseClass::deinitComponent(this->getFLWarnCANEnum);
    BaseClass::deinitComponent(this->getFRWarnCANEnum);
    BaseClass::deinitComponent(this->getRLWarnCANEnum);
    BaseClass::deinitComponent(this->getRRWarnCANEnum);
    BaseClass::deinitComponent(this->getFLTempCANCelcius);
    BaseClass::deinitComponent(this->getFRTempCANCelcius);
    BaseClass::deinitComponent(this->getRLTempCANCelcius);
    BaseClass::deinitComponent(this->getRRTempCANCelcius);
    BaseClass::deinitComponent(this->getFLPresCANKPa);
    BaseClass::deinitComponent(this->getFRPresCANKPa);
    BaseClass::deinitComponent(this->getRLPresCANKPa);
    BaseClass::deinitComponent(this->getRRPresCANKPa);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_TPMSProxy::HandleType>>
BCM_TPMSProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_TPMSRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_TPMSProxy::HandleType>>
BCM_TPMSProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.BCM_TPMS");
}

ara::core::Result<ara::com::FindServiceHandle> BCM_TPMSProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_TPMSProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_TPMSRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> BCM_TPMSProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_TPMSProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.BCM_TPMS");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
