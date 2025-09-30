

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
 * \\file   svi_someipets_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_SomeipEts
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/vrte/someipets/svi_someipets_proxy.h"
#include "com/bosch/vrte/someipets/svi_someipets_serializer.h"
#include "com/bosch/vrte/someipets/svi_someipets_mapping.h"
#include "com/bosch/vrte/someipets/svi_someipets_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace vrte 
{
namespace someipets 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSvi_SomeipEtsRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Svi_SomeipEts_RequiredImplicitServiceInstances
    {
        &(GetSvi_SomeipEtsServiceIntfCfg()),
        0U
    };
    return Svi_SomeipEts_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode checkByteOrder_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceActivate_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceDeactivate_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceSubscribeEventGroup_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoCommonDataTypes_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoENUM_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoFLOAT64_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoINT64_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoINT8_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoStaticUINT8Array_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8Array_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8Array8BitLength_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8Array16BitLength_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8Array2Dim_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8ArrayMinSize_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8E2E_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUINT8RELIABLE_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUNION_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUTF16DYNAMIC_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUTF16FIXED_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUTF8DYNAMIC_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoUTF8FIXED_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode resetInterface_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode suspendInterface_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode triggerEventUINT8_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode triggerEventUINT8Array_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode triggerEventUINT8E2E_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode triggerEventUINT8Reliable_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode triggerEventUINT8Multicast_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceGetLastValueOfEventTCP_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceGetLastValueOfEventUDPUnicast_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode clientServiceGetLastValueOfEventUDPMulticast_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode echoBitfields_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Svi_SomeipEtsProxy::Svi_SomeipEtsProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEtsRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = svi_someipets_SD::ipcSettings;

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Array,
          "TestEventUINT8Array",
          ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Array>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<UINT8_Vector>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Array));
      factory.createObject(this->TestEventUINT8E2E,
          "TestEventUINT8E2E",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8E2E>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8E2E));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Multicast));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SomeipEts checkByteOrder
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg1>(settings), std::move(asc1p_checkByteOrder)));
        factory.createObject(this->checkByteOrder,
            "checkByteOrder", 
            std::move(asc2p_checkByteOrder),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckByteOrder>>(std::make_unique<svi_someipets_SD::Deserializer_Output_checkByteOrder>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkByteOrder_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceActivate>> npd_Output_clientServiceActivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceActivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceActivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceActivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceActivate,
            "clientServiceActivate", 
            std::move(asc1p_clientServiceActivate),
            std::move(npd_Output_clientServiceActivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceActivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceDeactivate>> npd_Output_clientServiceDeactivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceDeactivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceDeactivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceDeactivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceDeactivate,
            "clientServiceDeactivate", 
            std::move(asc1p_clientServiceDeactivate),
            std::move(npd_Output_clientServiceDeactivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceDeactivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceSubscribeEventGroup>> npd_Output_clientServiceSubscribeEventGroup(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceSubscribeEventGroup
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_delay>(settings), std::move(asc1p_clientServiceSubscribeEventGroup)));
        factory.createObject(this->clientServiceSubscribeEventGroup,
            "clientServiceSubscribeEventGroup", 
            std::move(asc2p_clientServiceSubscribeEventGroup),
            std::move(npd_Output_clientServiceSubscribeEventGroup),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceSubscribeEventGroup_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoCommonDataTypes
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg9>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, float, double>> asc2p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg8>(settings), std::move(asc1p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>> asc3p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg7>(settings), std::move(asc2p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>> asc4p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg6>(settings), std::move(asc3p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>> asc5p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg5>(settings), std::move(asc4p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>> asc6p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg4>(settings), std::move(asc5p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc7p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg3>(settings), std::move(asc6p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc8p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg2>(settings), std::move(asc7p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc9p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg1>(settings), std::move(asc8p_echoCommonDataTypes)));
        factory.createObject(this->echoCommonDataTypes,
            "echoCommonDataTypes", 
            std::move(asc9p_echoCommonDataTypes),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoCommonDataTypes>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoCommonDataTypes>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoCommonDataTypes_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoENUM
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoENUM(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoENUM_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoENUM,
            "echoENUM", 
            std::move(asc1p_echoENUM),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoENUM>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoENUM>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoENUM_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoFLOAT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoFLOAT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoFLOAT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoFLOAT64,
            "echoFLOAT64", 
            std::move(asc1p_echoFLOAT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoFLOAT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoFLOAT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoFLOAT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int64_t>> asc1p_echoINT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int64_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT64,
            "echoINT64", 
            std::move(asc1p_echoINT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int8_t>> asc1p_echoINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT8,
            "echoINT8", 
            std::move(asc1p_echoINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoStaticUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>> asc1p_echoStaticUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>>(std::make_unique<svi_someipets_SD::Serializer_echoStaticUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoStaticUINT8Array,
            "echoStaticUINT8Array", 
            std::move(asc1p_echoStaticUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoStaticUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoStaticUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoStaticUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8,
            "echoUINT8", 
            std::move(asc1p_echoUINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array,
            "echoUINT8Array", 
            std::move(asc1p_echoUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array8BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array8BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array8BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array8BitLength,
            "echoUINT8Array8BitLength", 
            std::move(asc1p_echoUINT8Array8BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array8BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array8BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array8BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array16BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array16BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array16BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array16BitLength,
            "echoUINT8Array16BitLength", 
            std::move(asc1p_echoUINT8Array16BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array16BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array16BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array16BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array2Dim
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>> asc1p_echoUINT8Array2Dim(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array2Dim_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array2Dim,
            "echoUINT8Array2Dim", 
            std::move(asc1p_echoUINT8Array2Dim),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array2Dim>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array2Dim>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array2Dim_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8ArrayMinSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8ArrayMinSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8ArrayMinSize_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8ArrayMinSize,
            "echoUINT8ArrayMinSize", 
            std::move(asc1p_echoUINT8ArrayMinSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8ArrayMinSize>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8ArrayMinSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8ArrayMinSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_value>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>> asc2p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_crc>(settings), std::move(asc1p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>> asc3p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_dataID>(settings), std::move(asc2p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>> asc4p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_counter>(settings), std::move(asc3p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>> asc5p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_len>(settings), std::move(asc4p_echoUINT8E2E)));
        factory.createObject(this->echoUINT8E2E,
            "echoUINT8E2E", 
            std::move(asc5p_echoUINT8E2E),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8E2E>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8E2E>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8E2E_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8RELIABLE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8RELIABLE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8RELIABLE_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8RELIABLE,
            "echoUINT8RELIABLE", 
            std::move(asc1p_echoUINT8RELIABLE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8RELIABLE>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8RELIABLE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8RELIABLE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUNION
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_echoUNION(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<svi_someipets_SD::Serializer_echoUNION_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUNION,
            "echoUNION", 
            std::move(asc1p_echoUNION),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUNION>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUNION>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUNION_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16DYNAMIC,
            "echoUTF16DYNAMIC", 
            std::move(asc1p_echoUTF16DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16FIXED,
            "echoUTF16FIXED", 
            std::move(asc1p_echoUTF16FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16FIXED_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8DYNAMIC,
            "echoUTF8DYNAMIC", 
            std::move(asc1p_echoUTF8DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8FIXED,
            "echoUTF8FIXED", 
            std::move(asc1p_echoUTF8FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8FIXED_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputresetInterface>> npd_Output_resetInterface(nullptr);
        factory.createObject(this->resetInterface,
            "resetInterface",
            std::move(npd_Output_resetInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(resetInterface_ResolveErrorCode));
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsuspendInterface>> npd_Output_suspendInterface(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts suspendInterface
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_delay>(settings), std::move(asc1p_suspendInterface)));
        factory.createObject(this->suspendInterface,
            "suspendInterface", 
            std::move(asc2p_suspendInterface),
            std::move(npd_Output_suspendInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(suspendInterface_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8>> npd_Output_triggerEventUINT8(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_duration>(settings), std::move(asc1p_triggerEventUINT8)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_delay>(settings), std::move(asc2p_triggerEventUINT8)));
        factory.createObject(this->triggerEventUINT8,
            "triggerEventUINT8", 
            std::move(asc3p_triggerEventUINT8),
            std::move(npd_Output_triggerEventUINT8),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Array>> npd_Output_triggerEventUINT8Array(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_duration>(settings), std::move(asc1p_triggerEventUINT8Array)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_delay>(settings), std::move(asc2p_triggerEventUINT8Array)));
        factory.createObject(this->triggerEventUINT8Array,
            "triggerEventUINT8Array", 
            std::move(asc3p_triggerEventUINT8Array),
            std::move(npd_Output_triggerEventUINT8Array),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Array_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8E2E>> npd_Output_triggerEventUINT8E2E(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_duration>(settings), std::move(asc1p_triggerEventUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_delay>(settings), std::move(asc2p_triggerEventUINT8E2E)));
        factory.createObject(this->triggerEventUINT8E2E,
            "triggerEventUINT8E2E", 
            std::move(asc3p_triggerEventUINT8E2E),
            std::move(npd_Output_triggerEventUINT8E2E),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8E2E_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Reliable>> npd_Output_triggerEventUINT8Reliable(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Reliable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_duration>(settings), std::move(asc1p_triggerEventUINT8Reliable)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_delay>(settings), std::move(asc2p_triggerEventUINT8Reliable)));
        factory.createObject(this->triggerEventUINT8Reliable,
            "triggerEventUINT8Reliable", 
            std::move(asc3p_triggerEventUINT8Reliable),
            std::move(npd_Output_triggerEventUINT8Reliable),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Reliable_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Multicast>> npd_Output_triggerEventUINT8Multicast(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Multicast
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_duration>(settings), std::move(asc1p_triggerEventUINT8Multicast)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_delay>(settings), std::move(asc2p_triggerEventUINT8Multicast)));
        factory.createObject(this->triggerEventUINT8Multicast,
            "triggerEventUINT8Multicast", 
            std::move(asc3p_triggerEventUINT8Multicast),
            std::move(npd_Output_triggerEventUINT8Multicast),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Multicast_ResolveErrorCode),
            false);
        factory.createObject(this->clientServiceGetLastValueOfEventTCP,
            "clientServiceGetLastValueOfEventTCP",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventTCP>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventTCP>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventTCP_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPUnicast,
            "clientServiceGetLastValueOfEventUDPUnicast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPUnicast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPUnicast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPUnicast_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPMulticast,
            "clientServiceGetLastValueOfEventUDPMulticast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPMulticast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPMulticast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPMulticast_ResolveErrorCode));
        // (de-)serializers and carriers for Svi_SomeipEts echoBitfields
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg3>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg2>(settings), std::move(asc1p_echoBitfields)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg1>(settings), std::move(asc2p_echoBitfields)));
        factory.createObject(this->echoBitfields,
            "echoBitfields", 
            std::move(asc3p_echoBitfields),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoBitfields>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoBitfields>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoBitfields_ResolveErrorCode),
            false);
        factory.createObject(this->InterfaceVersion,
            "InterfaceVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8,
            "TestFieldUINT8",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Array,
            "TestFieldUINT8Array",
            ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(ara::com::UniquePtr<::com::serializer::ISerializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Reliable,
            "TestFieldUINT8Reliable",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_SD::ipcSettings;

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Array,
          "TestEventUINT8Array",
          ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Array>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<UINT8_Vector>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Array));
      factory.createObject(this->TestEventUINT8E2E,
          "TestEventUINT8E2E",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8E2E>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8E2E));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Multicast));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SomeipEts checkByteOrder
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg1>(settings), std::move(asc1p_checkByteOrder)));
        factory.createObject(this->checkByteOrder,
            "checkByteOrder", 
            std::move(asc2p_checkByteOrder),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckByteOrder>>(std::make_unique<svi_someipets_SD::Deserializer_Output_checkByteOrder>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkByteOrder_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceActivate>> npd_Output_clientServiceActivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceActivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceActivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceActivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceActivate,
            "clientServiceActivate", 
            std::move(asc1p_clientServiceActivate),
            std::move(npd_Output_clientServiceActivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceActivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceDeactivate>> npd_Output_clientServiceDeactivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceDeactivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceDeactivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceDeactivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceDeactivate,
            "clientServiceDeactivate", 
            std::move(asc1p_clientServiceDeactivate),
            std::move(npd_Output_clientServiceDeactivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceDeactivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceSubscribeEventGroup>> npd_Output_clientServiceSubscribeEventGroup(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceSubscribeEventGroup
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_delay>(settings), std::move(asc1p_clientServiceSubscribeEventGroup)));
        factory.createObject(this->clientServiceSubscribeEventGroup,
            "clientServiceSubscribeEventGroup", 
            std::move(asc2p_clientServiceSubscribeEventGroup),
            std::move(npd_Output_clientServiceSubscribeEventGroup),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceSubscribeEventGroup_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoCommonDataTypes
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg9>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, float, double>> asc2p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg8>(settings), std::move(asc1p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>> asc3p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg7>(settings), std::move(asc2p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>> asc4p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg6>(settings), std::move(asc3p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>> asc5p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg5>(settings), std::move(asc4p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>> asc6p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg4>(settings), std::move(asc5p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc7p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg3>(settings), std::move(asc6p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc8p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg2>(settings), std::move(asc7p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc9p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg1>(settings), std::move(asc8p_echoCommonDataTypes)));
        factory.createObject(this->echoCommonDataTypes,
            "echoCommonDataTypes", 
            std::move(asc9p_echoCommonDataTypes),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoCommonDataTypes>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoCommonDataTypes>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoCommonDataTypes_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoENUM
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoENUM(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoENUM_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoENUM,
            "echoENUM", 
            std::move(asc1p_echoENUM),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoENUM>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoENUM>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoENUM_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoFLOAT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoFLOAT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoFLOAT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoFLOAT64,
            "echoFLOAT64", 
            std::move(asc1p_echoFLOAT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoFLOAT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoFLOAT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoFLOAT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int64_t>> asc1p_echoINT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int64_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT64,
            "echoINT64", 
            std::move(asc1p_echoINT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int8_t>> asc1p_echoINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT8,
            "echoINT8", 
            std::move(asc1p_echoINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoStaticUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>> asc1p_echoStaticUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>>(std::make_unique<svi_someipets_SD::Serializer_echoStaticUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoStaticUINT8Array,
            "echoStaticUINT8Array", 
            std::move(asc1p_echoStaticUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoStaticUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoStaticUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoStaticUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8,
            "echoUINT8", 
            std::move(asc1p_echoUINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array,
            "echoUINT8Array", 
            std::move(asc1p_echoUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array8BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array8BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array8BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array8BitLength,
            "echoUINT8Array8BitLength", 
            std::move(asc1p_echoUINT8Array8BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array8BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array8BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array8BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array16BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array16BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array16BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array16BitLength,
            "echoUINT8Array16BitLength", 
            std::move(asc1p_echoUINT8Array16BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array16BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array16BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array16BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array2Dim
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>> asc1p_echoUINT8Array2Dim(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array2Dim_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array2Dim,
            "echoUINT8Array2Dim", 
            std::move(asc1p_echoUINT8Array2Dim),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array2Dim>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array2Dim>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array2Dim_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8ArrayMinSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8ArrayMinSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8ArrayMinSize_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8ArrayMinSize,
            "echoUINT8ArrayMinSize", 
            std::move(asc1p_echoUINT8ArrayMinSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8ArrayMinSize>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8ArrayMinSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8ArrayMinSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_value>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>> asc2p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_crc>(settings), std::move(asc1p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>> asc3p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_dataID>(settings), std::move(asc2p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>> asc4p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_counter>(settings), std::move(asc3p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>> asc5p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_len>(settings), std::move(asc4p_echoUINT8E2E)));
        factory.createObject(this->echoUINT8E2E,
            "echoUINT8E2E", 
            std::move(asc5p_echoUINT8E2E),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8E2E>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8E2E>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8E2E_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8RELIABLE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8RELIABLE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8RELIABLE_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8RELIABLE,
            "echoUINT8RELIABLE", 
            std::move(asc1p_echoUINT8RELIABLE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8RELIABLE>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8RELIABLE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8RELIABLE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUNION
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_echoUNION(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<svi_someipets_SD::Serializer_echoUNION_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUNION,
            "echoUNION", 
            std::move(asc1p_echoUNION),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUNION>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUNION>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUNION_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16DYNAMIC,
            "echoUTF16DYNAMIC", 
            std::move(asc1p_echoUTF16DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16FIXED,
            "echoUTF16FIXED", 
            std::move(asc1p_echoUTF16FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16FIXED_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8DYNAMIC,
            "echoUTF8DYNAMIC", 
            std::move(asc1p_echoUTF8DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8FIXED,
            "echoUTF8FIXED", 
            std::move(asc1p_echoUTF8FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8FIXED_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputresetInterface>> npd_Output_resetInterface(nullptr);
        factory.createObject(this->resetInterface,
            "resetInterface",
            std::move(npd_Output_resetInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(resetInterface_ResolveErrorCode));
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsuspendInterface>> npd_Output_suspendInterface(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts suspendInterface
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_delay>(settings), std::move(asc1p_suspendInterface)));
        factory.createObject(this->suspendInterface,
            "suspendInterface", 
            std::move(asc2p_suspendInterface),
            std::move(npd_Output_suspendInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(suspendInterface_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8>> npd_Output_triggerEventUINT8(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_duration>(settings), std::move(asc1p_triggerEventUINT8)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_delay>(settings), std::move(asc2p_triggerEventUINT8)));
        factory.createObject(this->triggerEventUINT8,
            "triggerEventUINT8", 
            std::move(asc3p_triggerEventUINT8),
            std::move(npd_Output_triggerEventUINT8),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Array>> npd_Output_triggerEventUINT8Array(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_duration>(settings), std::move(asc1p_triggerEventUINT8Array)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_delay>(settings), std::move(asc2p_triggerEventUINT8Array)));
        factory.createObject(this->triggerEventUINT8Array,
            "triggerEventUINT8Array", 
            std::move(asc3p_triggerEventUINT8Array),
            std::move(npd_Output_triggerEventUINT8Array),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Array_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8E2E>> npd_Output_triggerEventUINT8E2E(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_duration>(settings), std::move(asc1p_triggerEventUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_delay>(settings), std::move(asc2p_triggerEventUINT8E2E)));
        factory.createObject(this->triggerEventUINT8E2E,
            "triggerEventUINT8E2E", 
            std::move(asc3p_triggerEventUINT8E2E),
            std::move(npd_Output_triggerEventUINT8E2E),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8E2E_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Reliable>> npd_Output_triggerEventUINT8Reliable(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Reliable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_duration>(settings), std::move(asc1p_triggerEventUINT8Reliable)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_delay>(settings), std::move(asc2p_triggerEventUINT8Reliable)));
        factory.createObject(this->triggerEventUINT8Reliable,
            "triggerEventUINT8Reliable", 
            std::move(asc3p_triggerEventUINT8Reliable),
            std::move(npd_Output_triggerEventUINT8Reliable),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Reliable_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Multicast>> npd_Output_triggerEventUINT8Multicast(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Multicast
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_duration>(settings), std::move(asc1p_triggerEventUINT8Multicast)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_delay>(settings), std::move(asc2p_triggerEventUINT8Multicast)));
        factory.createObject(this->triggerEventUINT8Multicast,
            "triggerEventUINT8Multicast", 
            std::move(asc3p_triggerEventUINT8Multicast),
            std::move(npd_Output_triggerEventUINT8Multicast),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Multicast_ResolveErrorCode),
            false);
        factory.createObject(this->clientServiceGetLastValueOfEventTCP,
            "clientServiceGetLastValueOfEventTCP",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventTCP>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventTCP>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventTCP_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPUnicast,
            "clientServiceGetLastValueOfEventUDPUnicast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPUnicast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPUnicast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPUnicast_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPMulticast,
            "clientServiceGetLastValueOfEventUDPMulticast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPMulticast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPMulticast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPMulticast_ResolveErrorCode));
        // (de-)serializers and carriers for Svi_SomeipEts echoBitfields
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg3>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg2>(settings), std::move(asc1p_echoBitfields)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg1>(settings), std::move(asc2p_echoBitfields)));
        factory.createObject(this->echoBitfields,
            "echoBitfields", 
            std::move(asc3p_echoBitfields),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoBitfields>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoBitfields>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoBitfields_ResolveErrorCode),
            false);
        factory.createObject(this->InterfaceVersion,
            "InterfaceVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8,
            "TestFieldUINT8",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Array,
            "TestFieldUINT8Array",
            ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(ara::com::UniquePtr<::com::serializer::ISerializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Reliable,
            "TestFieldUINT8Reliable",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_SD::someipSettings;

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Array,
          "TestEventUINT8Array",
          ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Array>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<UINT8_Vector>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Array));
      factory.createObject(this->TestEventUINT8E2E,
          "TestEventUINT8E2E",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8E2E>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8E2E));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Multicast));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SomeipEts checkByteOrder
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_checkByteOrder(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<svi_someipets_SD::Serializer_checkByteOrder_req_arg1>(settings), std::move(asc1p_checkByteOrder)));
        factory.createObject(this->checkByteOrder,
            "checkByteOrder", 
            std::move(asc2p_checkByteOrder),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckByteOrder>>(std::make_unique<svi_someipets_SD::Deserializer_Output_checkByteOrder>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkByteOrder_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceActivate>> npd_Output_clientServiceActivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceActivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceActivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceActivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceActivate,
            "clientServiceActivate", 
            std::move(asc1p_clientServiceActivate),
            std::move(npd_Output_clientServiceActivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceActivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceDeactivate>> npd_Output_clientServiceDeactivate(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceDeactivate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_clientServiceDeactivate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceDeactivate_delay>(settings), std::move(asc0up)));
        factory.createObject(this->clientServiceDeactivate,
            "clientServiceDeactivate", 
            std::move(asc1p_clientServiceDeactivate),
            std::move(npd_Output_clientServiceDeactivate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceDeactivate_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceSubscribeEventGroup>> npd_Output_clientServiceSubscribeEventGroup(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts clientServiceSubscribeEventGroup
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_clientServiceSubscribeEventGroup(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_clientServiceSubscribeEventGroup_delay>(settings), std::move(asc1p_clientServiceSubscribeEventGroup)));
        factory.createObject(this->clientServiceSubscribeEventGroup,
            "clientServiceSubscribeEventGroup", 
            std::move(asc2p_clientServiceSubscribeEventGroup),
            std::move(npd_Output_clientServiceSubscribeEventGroup),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceSubscribeEventGroup_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoCommonDataTypes
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg9>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, float, double>> asc2p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg8>(settings), std::move(asc1p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>> asc3p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg7>(settings), std::move(asc2p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>> asc4p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg6>(settings), std::move(asc3p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>> asc5p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg5>(settings), std::move(asc4p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>> asc6p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<6, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg4>(settings), std::move(asc5p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc7p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<7, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg3>(settings), std::move(asc6p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc8p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<8, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg2>(settings), std::move(asc7p_echoCommonDataTypes)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>> asc9p_echoCommonDataTypes(std::make_unique<::com::serializer::ArgumentSerializerCarrier<9, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>>(std::make_unique<svi_someipets_SD::Serializer_echoCommonDataTypes_req_arg1>(settings), std::move(asc8p_echoCommonDataTypes)));
        factory.createObject(this->echoCommonDataTypes,
            "echoCommonDataTypes", 
            std::move(asc9p_echoCommonDataTypes),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoCommonDataTypes>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoCommonDataTypes>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoCommonDataTypes_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoENUM
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoENUM(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoENUM_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoENUM,
            "echoENUM", 
            std::move(asc1p_echoENUM),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoENUM>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoENUM>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoENUM_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoFLOAT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, double>> asc1p_echoFLOAT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, double>>(std::make_unique<svi_someipets_SD::Serializer_echoFLOAT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoFLOAT64,
            "echoFLOAT64", 
            std::move(asc1p_echoFLOAT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoFLOAT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoFLOAT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoFLOAT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT64
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int64_t>> asc1p_echoINT64(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int64_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT64_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT64,
            "echoINT64", 
            std::move(asc1p_echoINT64),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT64>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT64>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT64_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, int8_t>> asc1p_echoINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, int8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoINT8,
            "echoINT8", 
            std::move(asc1p_echoINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoStaticUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>> asc1p_echoStaticUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Array>>(std::make_unique<svi_someipets_SD::Serializer_echoStaticUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoStaticUINT8Array,
            "echoStaticUINT8Array", 
            std::move(asc1p_echoStaticUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoStaticUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoStaticUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoStaticUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8,
            "echoUINT8", 
            std::move(asc1p_echoUINT8),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array,
            "echoUINT8Array", 
            std::move(asc1p_echoUINT8Array),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array8BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array8BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array8BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array8BitLength,
            "echoUINT8Array8BitLength", 
            std::move(asc1p_echoUINT8Array8BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array8BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array8BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array8BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array16BitLength
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8Array16BitLength(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array16BitLength_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array16BitLength,
            "echoUINT8Array16BitLength", 
            std::move(asc1p_echoUINT8Array16BitLength),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array16BitLength>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array16BitLength>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array16BitLength_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8Array2Dim
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>> asc1p_echoUINT8Array2Dim(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector2Dim>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8Array2Dim_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8Array2Dim,
            "echoUINT8Array2Dim", 
            std::move(asc1p_echoUINT8Array2Dim),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8Array2Dim>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8Array2Dim>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8Array2Dim_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8ArrayMinSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>> asc1p_echoUINT8ArrayMinSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8ArrayMinSize_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8ArrayMinSize,
            "echoUINT8ArrayMinSize", 
            std::move(asc1p_echoUINT8ArrayMinSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8ArrayMinSize>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8ArrayMinSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8ArrayMinSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_value>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>> asc2p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_crc>(settings), std::move(asc1p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>> asc3p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_dataID>(settings), std::move(asc2p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>> asc4p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_counter>(settings), std::move(asc3p_echoUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>> asc5p_echoUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8E2E_req_len>(settings), std::move(asc4p_echoUINT8E2E)));
        factory.createObject(this->echoUINT8E2E,
            "echoUINT8E2E", 
            std::move(asc5p_echoUINT8E2E),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8E2E>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8E2E>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8E2E_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUINT8RELIABLE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_echoUINT8RELIABLE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_echoUINT8RELIABLE_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUINT8RELIABLE,
            "echoUINT8RELIABLE", 
            std::move(asc1p_echoUINT8RELIABLE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUINT8RELIABLE>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUINT8RELIABLE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUINT8RELIABLE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUNION
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_echoUNION(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<svi_someipets_SD::Serializer_echoUNION_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUNION,
            "echoUNION", 
            std::move(asc1p_echoUNION),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUNION>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUNION>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUNION_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16DYNAMIC,
            "echoUTF16DYNAMIC", 
            std::move(asc1p_echoUTF16DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF16FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF16FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF16FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF16FIXED,
            "echoUTF16FIXED", 
            std::move(asc1p_echoUTF16FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF16FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF16FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF16FIXED_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8DYNAMIC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8DYNAMIC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8DYNAMIC_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8DYNAMIC,
            "echoUTF8DYNAMIC", 
            std::move(asc1p_echoUTF8DYNAMIC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8DYNAMIC>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8DYNAMIC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8DYNAMIC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SomeipEts echoUTF8FIXED
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_echoUTF8FIXED(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_someipets_SD::Serializer_echoUTF8FIXED_req_arg1>(settings), std::move(asc0up)));
        factory.createObject(this->echoUTF8FIXED,
            "echoUTF8FIXED", 
            std::move(asc1p_echoUTF8FIXED),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoUTF8FIXED>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoUTF8FIXED>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoUTF8FIXED_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputresetInterface>> npd_Output_resetInterface(nullptr);
        factory.createObject(this->resetInterface,
            "resetInterface",
            std::move(npd_Output_resetInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(resetInterface_ResolveErrorCode));
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsuspendInterface>> npd_Output_suspendInterface(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts suspendInterface
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_duration>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_suspendInterface(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_suspendInterface_delay>(settings), std::move(asc1p_suspendInterface)));
        factory.createObject(this->suspendInterface,
            "suspendInterface", 
            std::move(asc2p_suspendInterface),
            std::move(npd_Output_suspendInterface),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(suspendInterface_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8>> npd_Output_triggerEventUINT8(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_duration>(settings), std::move(asc1p_triggerEventUINT8)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8_delay>(settings), std::move(asc2p_triggerEventUINT8)));
        factory.createObject(this->triggerEventUINT8,
            "triggerEventUINT8", 
            std::move(asc3p_triggerEventUINT8),
            std::move(npd_Output_triggerEventUINT8),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Array>> npd_Output_triggerEventUINT8Array(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Array
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_duration>(settings), std::move(asc1p_triggerEventUINT8Array)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Array(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Array_delay>(settings), std::move(asc2p_triggerEventUINT8Array)));
        factory.createObject(this->triggerEventUINT8Array,
            "triggerEventUINT8Array", 
            std::move(asc3p_triggerEventUINT8Array),
            std::move(npd_Output_triggerEventUINT8Array),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Array_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8E2E>> npd_Output_triggerEventUINT8E2E(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8E2E
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_duration>(settings), std::move(asc1p_triggerEventUINT8E2E)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8E2E(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8E2E_delay>(settings), std::move(asc2p_triggerEventUINT8E2E)));
        factory.createObject(this->triggerEventUINT8E2E,
            "triggerEventUINT8E2E", 
            std::move(asc3p_triggerEventUINT8E2E),
            std::move(npd_Output_triggerEventUINT8E2E),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8E2E_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Reliable>> npd_Output_triggerEventUINT8Reliable(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Reliable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_duration>(settings), std::move(asc1p_triggerEventUINT8Reliable)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Reliable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Reliable_delay>(settings), std::move(asc2p_triggerEventUINT8Reliable)));
        factory.createObject(this->triggerEventUINT8Reliable,
            "triggerEventUINT8Reliable", 
            std::move(asc3p_triggerEventUINT8Reliable),
            std::move(npd_Output_triggerEventUINT8Reliable),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Reliable_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputtriggerEventUINT8Multicast>> npd_Output_triggerEventUINT8Multicast(nullptr);
        // (de-)serializers and carriers for Svi_SomeipEts triggerEventUINT8Multicast
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_debounceTime>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>> asc2p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_duration>(settings), std::move(asc1p_triggerEventUINT8Multicast)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>> asc3p_triggerEventUINT8Multicast(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint32_t, uint32_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_triggerEventUINT8Multicast_delay>(settings), std::move(asc2p_triggerEventUINT8Multicast)));
        factory.createObject(this->triggerEventUINT8Multicast,
            "triggerEventUINT8Multicast", 
            std::move(asc3p_triggerEventUINT8Multicast),
            std::move(npd_Output_triggerEventUINT8Multicast),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(triggerEventUINT8Multicast_ResolveErrorCode),
            false);
        factory.createObject(this->clientServiceGetLastValueOfEventTCP,
            "clientServiceGetLastValueOfEventTCP",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventTCP>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventTCP>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventTCP_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPUnicast,
            "clientServiceGetLastValueOfEventUDPUnicast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPUnicast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPUnicast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPUnicast_ResolveErrorCode));
        factory.createObject(this->clientServiceGetLastValueOfEventUDPMulticast,
            "clientServiceGetLastValueOfEventUDPMulticast",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclientServiceGetLastValueOfEventUDPMulticast>>(std::make_unique<svi_someipets_SD::Deserializer_Output_clientServiceGetLastValueOfEventUDPMulticast>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clientServiceGetLastValueOfEventUDPMulticast_ResolveErrorCode));
        // (de-)serializers and carriers for Svi_SomeipEts echoBitfields
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg3>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg2>(settings), std::move(asc1p_echoBitfields)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_echoBitfields(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<svi_someipets_SD::Serializer_echoBitfields_req_arg1>(settings), std::move(asc2p_echoBitfields)));
        factory.createObject(this->echoBitfields,
            "echoBitfields", 
            std::move(asc3p_echoBitfields),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputechoBitfields>>(std::make_unique<svi_someipets_SD::Deserializer_Output_echoBitfields>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(echoBitfields_ResolveErrorCode),
            false);
        factory.createObject(this->InterfaceVersion,
            "InterfaceVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_InterfaceVersion>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_InterfaceVersion>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8,
            "TestFieldUINT8",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Array,
            "TestFieldUINT8Array",
            ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Array>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UINT8_Vector>>(ara::com::UniquePtr<::com::serializer::ISerializer<UINT8_Vector>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Array>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->TestFieldUINT8Reliable,
            "TestFieldUINT8Reliable",
            ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_SD::Deserializer_TestFieldUINT8Reliable>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_SD::Serializer_TestFieldUINT8Reliable>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->TestEventUINT8);
    BaseClass::initComponent(this->TestEventUINT8Array);
    BaseClass::initComponent(this->TestEventUINT8E2E);
    BaseClass::initComponent(this->TestEventUINT8Reliable);
    BaseClass::initComponent(this->TestEventUINT8Multicast);
    BaseClass::initComponent(this->checkByteOrder);
    BaseClass::initComponent(this->clientServiceActivate);
    BaseClass::initComponent(this->clientServiceDeactivate);
    BaseClass::initComponent(this->clientServiceSubscribeEventGroup);
    BaseClass::initComponent(this->echoCommonDataTypes);
    BaseClass::initComponent(this->echoENUM);
    BaseClass::initComponent(this->echoFLOAT64);
    BaseClass::initComponent(this->echoINT64);
    BaseClass::initComponent(this->echoINT8);
    BaseClass::initComponent(this->echoStaticUINT8Array);
    BaseClass::initComponent(this->echoUINT8);
    BaseClass::initComponent(this->echoUINT8Array);
    BaseClass::initComponent(this->echoUINT8Array8BitLength);
    BaseClass::initComponent(this->echoUINT8Array16BitLength);
    BaseClass::initComponent(this->echoUINT8Array2Dim);
    BaseClass::initComponent(this->echoUINT8ArrayMinSize);
    BaseClass::initComponent(this->echoUINT8E2E);
    BaseClass::initComponent(this->echoUINT8RELIABLE);
    BaseClass::initComponent(this->echoUNION);
    BaseClass::initComponent(this->echoUTF16DYNAMIC);
    BaseClass::initComponent(this->echoUTF16FIXED);
    BaseClass::initComponent(this->echoUTF8DYNAMIC);
    BaseClass::initComponent(this->echoUTF8FIXED);
    BaseClass::initComponent(this->resetInterface);
    BaseClass::initComponent(this->suspendInterface);
    BaseClass::initComponent(this->triggerEventUINT8);
    BaseClass::initComponent(this->triggerEventUINT8Array);
    BaseClass::initComponent(this->triggerEventUINT8E2E);
    BaseClass::initComponent(this->triggerEventUINT8Reliable);
    BaseClass::initComponent(this->triggerEventUINT8Multicast);
    BaseClass::initComponent(this->clientServiceGetLastValueOfEventTCP);
    BaseClass::initComponent(this->clientServiceGetLastValueOfEventUDPUnicast);
    BaseClass::initComponent(this->clientServiceGetLastValueOfEventUDPMulticast);
    BaseClass::initComponent(this->echoBitfields);
    BaseClass::initComponent(this->InterfaceVersion);
    BaseClass::initComponent(this->TestFieldUINT8);
    BaseClass::initComponent(this->TestFieldUINT8Array);
    BaseClass::initComponent(this->TestFieldUINT8Reliable);
}

Svi_SomeipEtsProxy::~Svi_SomeipEtsProxy()
{
    BaseClass::deinitComponent(this->TestEventUINT8);
    BaseClass::deinitComponent(this->TestEventUINT8Array);
    BaseClass::deinitComponent(this->TestEventUINT8E2E);
    BaseClass::deinitComponent(this->TestEventUINT8Reliable);
    BaseClass::deinitComponent(this->TestEventUINT8Multicast);
    BaseClass::deinitComponent(this->checkByteOrder);
    BaseClass::deinitComponent(this->clientServiceActivate);
    BaseClass::deinitComponent(this->clientServiceDeactivate);
    BaseClass::deinitComponent(this->clientServiceSubscribeEventGroup);
    BaseClass::deinitComponent(this->echoCommonDataTypes);
    BaseClass::deinitComponent(this->echoENUM);
    BaseClass::deinitComponent(this->echoFLOAT64);
    BaseClass::deinitComponent(this->echoINT64);
    BaseClass::deinitComponent(this->echoINT8);
    BaseClass::deinitComponent(this->echoStaticUINT8Array);
    BaseClass::deinitComponent(this->echoUINT8);
    BaseClass::deinitComponent(this->echoUINT8Array);
    BaseClass::deinitComponent(this->echoUINT8Array8BitLength);
    BaseClass::deinitComponent(this->echoUINT8Array16BitLength);
    BaseClass::deinitComponent(this->echoUINT8Array2Dim);
    BaseClass::deinitComponent(this->echoUINT8ArrayMinSize);
    BaseClass::deinitComponent(this->echoUINT8E2E);
    BaseClass::deinitComponent(this->echoUINT8RELIABLE);
    BaseClass::deinitComponent(this->echoUNION);
    BaseClass::deinitComponent(this->echoUTF16DYNAMIC);
    BaseClass::deinitComponent(this->echoUTF16FIXED);
    BaseClass::deinitComponent(this->echoUTF8DYNAMIC);
    BaseClass::deinitComponent(this->echoUTF8FIXED);
    BaseClass::deinitComponent(this->resetInterface);
    BaseClass::deinitComponent(this->suspendInterface);
    BaseClass::deinitComponent(this->triggerEventUINT8);
    BaseClass::deinitComponent(this->triggerEventUINT8Array);
    BaseClass::deinitComponent(this->triggerEventUINT8E2E);
    BaseClass::deinitComponent(this->triggerEventUINT8Reliable);
    BaseClass::deinitComponent(this->triggerEventUINT8Multicast);
    BaseClass::deinitComponent(this->clientServiceGetLastValueOfEventTCP);
    BaseClass::deinitComponent(this->clientServiceGetLastValueOfEventUDPUnicast);
    BaseClass::deinitComponent(this->clientServiceGetLastValueOfEventUDPMulticast);
    BaseClass::deinitComponent(this->echoBitfields);
    BaseClass::deinitComponent(this->InterfaceVersion);
    BaseClass::deinitComponent(this->TestFieldUINT8);
    BaseClass::deinitComponent(this->TestFieldUINT8Array);
    BaseClass::deinitComponent(this->TestFieldUINT8Reliable);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SomeipEtsProxy::HandleType>>
Svi_SomeipEtsProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEtsRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SomeipEtsProxy::HandleType>>
Svi_SomeipEtsProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.vrte.someipets.Svi_SomeipEts");
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SomeipEtsProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SomeipEtsProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEtsRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SomeipEtsProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SomeipEtsProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.vrte.someipets.Svi_SomeipEts");
}

} // namespace proxy
} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com
