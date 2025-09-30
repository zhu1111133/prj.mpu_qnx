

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
 * \\file   bcm_power_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for BCM_Power
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/bcm_power_proxy.h"
#include "rb/camera/service/bcm_power_serializer.h"
#include "rb/camera/service/bcm_power_mapping.h"
#include "rb/camera/service/bcm_power_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetBCM_PowerRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance BCM_Power_RequiredImplicitServiceInstances
    {
        &(GetBCM_PowerServiceIntfCfg()),
        0U
    };
    return BCM_Power_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode setEna_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFltSt_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getPwrSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode setPowerMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getPowerMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
BCM_PowerProxy::BCM_PowerProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_PowerRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = bcm_power_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifyPwrSts,
          "EventNotifyPwrSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PowerStatus>>(std::make_unique<bcm_power_SD::Deserializer_EventNotifyPwrSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PowerStatus>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_Power_EventNotifyPwrSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>> asc1p_setEna(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Serializer_setEna_param>(settings), std::move(asc0up)));
        factory.createObject(this->setEna,
            "setEna", 
            std::move(asc1p_setEna),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Deserializer_Output_setEna>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEna_ResolveErrorCode),
            false);
        factory.createObject(this->getFltSt,
            "getFltSt",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Deserializer_Output_getFltSt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFltSt_ResolveErrorCode));
        factory.createObject(this->getPwrSts,
            "getPwrSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPwrSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPwrSts_ResolveErrorCode));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>> asc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Serializer_setPowerMode_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPowerMode,
            "setPowerMode", 
            std::move(asc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_setPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPowerMode_ResolveErrorCode),
            false);
        factory.createObject(this->getPowerMode,
            "getPowerMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPowerMode_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = bcm_power_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifyPwrSts,
          "EventNotifyPwrSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PowerStatus>>(std::make_unique<bcm_power_SD::Deserializer_EventNotifyPwrSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PowerStatus>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_Power_EventNotifyPwrSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>> asc1p_setEna(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Serializer_setEna_param>(settings), std::move(asc0up)));
        factory.createObject(this->setEna,
            "setEna", 
            std::move(asc1p_setEna),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Deserializer_Output_setEna>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEna_ResolveErrorCode),
            false);
        factory.createObject(this->getFltSt,
            "getFltSt",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Deserializer_Output_getFltSt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFltSt_ResolveErrorCode));
        factory.createObject(this->getPwrSts,
            "getPwrSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPwrSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPwrSts_ResolveErrorCode));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>> asc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Serializer_setPowerMode_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPowerMode,
            "setPowerMode", 
            std::move(asc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_setPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPowerMode_ResolveErrorCode),
            false);
        factory.createObject(this->getPowerMode,
            "getPowerMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPowerMode_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = bcm_power_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifyPwrSts,
          "EventNotifyPwrSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PowerStatus>>(std::make_unique<bcm_power_SD::Deserializer_EventNotifyPwrSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PowerStatus>>(::com::InstanceId)>(getS2SEventDeserializer_BCM_Power_EventNotifyPwrSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for BCM_Power setEna
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>> asc1p_setEna(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Powerenable>>(std::make_unique<bcm_power_SD::Serializer_setEna_param>(settings), std::move(asc0up)));
        factory.createObject(this->setEna,
            "setEna", 
            std::move(asc1p_setEna),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEna>>(std::make_unique<bcm_power_SD::Deserializer_Output_setEna>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEna_ResolveErrorCode),
            false);
        factory.createObject(this->getFltSt,
            "getFltSt",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFltSt>>(std::make_unique<bcm_power_SD::Deserializer_Output_getFltSt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFltSt_ResolveErrorCode));
        factory.createObject(this->getPwrSts,
            "getPwrSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPwrSts>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPwrSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPwrSts_ResolveErrorCode));
        // (de-)serializers and carriers for BCM_Power setPowerMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>> asc1p_setPowerMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PowerMode>>(std::make_unique<bcm_power_SD::Serializer_setPowerMode_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPowerMode,
            "setPowerMode", 
            std::move(asc1p_setPowerMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_setPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPowerMode_ResolveErrorCode),
            false);
        factory.createObject(this->getPowerMode,
            "getPowerMode",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPowerMode>>(std::make_unique<bcm_power_SD::Deserializer_Output_getPowerMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPowerMode_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNotifyPwrSts);
    BaseClass::initComponent(this->setEna);
    BaseClass::initComponent(this->getFltSt);
    BaseClass::initComponent(this->getPwrSts);
    BaseClass::initComponent(this->setPowerMode);
    BaseClass::initComponent(this->getPowerMode);
}

BCM_PowerProxy::~BCM_PowerProxy()
{
    BaseClass::deinitComponent(this->EventNotifyPwrSts);
    BaseClass::deinitComponent(this->setEna);
    BaseClass::deinitComponent(this->getFltSt);
    BaseClass::deinitComponent(this->getPwrSts);
    BaseClass::deinitComponent(this->setPowerMode);
    BaseClass::deinitComponent(this->getPowerMode);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_PowerProxy::HandleType>>
BCM_PowerProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_PowerRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<BCM_PowerProxy::HandleType>>
BCM_PowerProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.BCM_Power");
}

ara::core::Result<ara::com::FindServiceHandle> BCM_PowerProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_PowerProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetBCM_PowerRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> BCM_PowerProxy::StartFindService(
    ara::com::FindServiceHandler<BCM_PowerProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.BCM_Power");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
