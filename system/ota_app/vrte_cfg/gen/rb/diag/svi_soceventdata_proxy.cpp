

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
 * \\file   svi_soceventdata_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_SocEventData
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/diag/svi_soceventdata_proxy.h"
#include "rb/diag/svi_soceventdata_serializer.h"
#include "rb/diag/svi_soceventdata_mapping.h"
#include "rb/diag/svi_soceventdata_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace rb 
{
namespace diag 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSvi_SocEventDataRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Svi_SocEventData_RequiredImplicitServiceInstances
    {
        &(GetSvi_SocEventDataServiceIntfCfg()),
        0U
    };
    return Svi_SocEventData_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode setEventStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode setEventStatusVector_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Svi_SocEventDataProxy::Svi_SocEventDataProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SocEventDataRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = svi_soceventdata_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SocEventData setEventStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>> asc1p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_status>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>> asc2p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_id>(settings), std::move(asc1p_setEventStatus)));
        factory.createObject(this->setEventStatus,
            "setEventStatus", 
            std::move(asc2p_setEventStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatus>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SocEventData setEventStatusVector
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>> asc1p_setEventStatusVector(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatusVector_event_data>(settings), std::move(asc0up)));
        factory.createObject(this->setEventStatusVector,
            "setEventStatusVector", 
            std::move(asc1p_setEventStatusVector),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatusVector>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatusVector>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatusVector_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_soceventdata_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SocEventData setEventStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>> asc1p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_status>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>> asc2p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_id>(settings), std::move(asc1p_setEventStatus)));
        factory.createObject(this->setEventStatus,
            "setEventStatus", 
            std::move(asc2p_setEventStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatus>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SocEventData setEventStatusVector
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>> asc1p_setEventStatusVector(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatusVector_event_data>(settings), std::move(asc0up)));
        factory.createObject(this->setEventStatusVector,
            "setEventStatusVector", 
            std::move(asc1p_setEventStatusVector),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatusVector>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatusVector>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatusVector_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_soceventdata_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_SocEventData setEventStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>> asc1p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_status>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>> asc2p_setEventStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, EventID_type, EventStatus_type>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatus_event_id>(settings), std::move(asc1p_setEventStatus)));
        factory.createObject(this->setEventStatus,
            "setEventStatus", 
            std::move(asc2p_setEventStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatus>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_SocEventData setEventStatusVector
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>> asc1p_setEventStatusVector(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Vector_EventListItem>>(std::make_unique<svi_soceventdata_SD::Serializer_setEventStatusVector_event_data>(settings), std::move(asc0up)));
        factory.createObject(this->setEventStatusVector,
            "setEventStatusVector", 
            std::move(asc1p_setEventStatusVector),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetEventStatusVector>>(std::make_unique<svi_soceventdata_SD::Deserializer_Output_setEventStatusVector>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setEventStatusVector_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->setEventStatus);
    BaseClass::initComponent(this->setEventStatusVector);
}

Svi_SocEventDataProxy::~Svi_SocEventDataProxy()
{
    BaseClass::deinitComponent(this->setEventStatus);
    BaseClass::deinitComponent(this->setEventStatusVector);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SocEventDataProxy::HandleType>>
Svi_SocEventDataProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SocEventDataRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SocEventDataProxy::HandleType>>
Svi_SocEventDataProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.diag.Svi_SocEventData");
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SocEventDataProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SocEventDataProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SocEventDataRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SocEventDataProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SocEventDataProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.diag.Svi_SocEventData");
}

} // namespace proxy
} // namespace diag
} // namespace rb
