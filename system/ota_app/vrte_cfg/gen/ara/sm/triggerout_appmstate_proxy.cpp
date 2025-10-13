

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
 * \\file   triggerout_appmstate_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerOut_AppMState
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/triggerout_appmstate_proxy.h"
#include "ara/sm/triggerout_appmstate_serializer.h"
#include "ara/sm/triggerout_appmstate_mapping.h"
#include "ara/sm/triggerout_appmstate_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
namespace sm 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetTriggerOut_AppMStateRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance TriggerOut_AppMState_RequiredImplicitServiceInstances
    {
        &(GetTriggerOut_AppMStateServiceIntfCfg()),
        0U
    };
    return TriggerOut_AppMState_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode reportClientState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getAppMState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
TriggerOut_AppMStateProxy::TriggerOut_AppMStateProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerOut_AppMStateRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->Ev_NotifyAppMState,
          "Ev_NotifyAppMState",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Ev_NotifyAppMState>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportClientState>> npd_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>> asc1p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>> asc2p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_client_name>(settings), std::move(asc1p_reportClientState)));
        factory.createObject(this->reportClientState,
            "reportClientState", 
            std::move(asc2p_reportClientState),
            std::move(npd_Output_reportClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getAppMState,
            "getAppMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Output_getAppMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAppMState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->Ev_NotifyAppMState,
          "Ev_NotifyAppMState",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Ev_NotifyAppMState>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportClientState>> npd_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>> asc1p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>> asc2p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_client_name>(settings), std::move(asc1p_reportClientState)));
        factory.createObject(this->reportClientState,
            "reportClientState", 
            std::move(asc2p_reportClientState),
            std::move(npd_Output_reportClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getAppMState,
            "getAppMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Output_getAppMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAppMState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->Ev_NotifyAppMState,
          "Ev_NotifyAppMState",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Ev_NotifyAppMState>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportClientState>> npd_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>> asc1p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>> asc2p_reportClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Serializer_reportClientState_client_name>(settings), std::move(asc1p_reportClientState)));
        factory.createObject(this->reportClientState,
            "reportClientState", 
            std::move(asc2p_reportClientState),
            std::move(npd_Output_reportClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getAppMState,
            "getAppMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Deserializer_Output_getAppMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAppMState_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->Ev_NotifyAppMState);
    BaseClass::initComponent(this->reportClientState);
    BaseClass::initComponent(this->getAppMState);
}

TriggerOut_AppMStateProxy::~TriggerOut_AppMStateProxy()
{
    BaseClass::deinitComponent(this->Ev_NotifyAppMState);
    BaseClass::deinitComponent(this->reportClientState);
    BaseClass::deinitComponent(this->getAppMState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerOut_AppMStateProxy::HandleType>>
TriggerOut_AppMStateProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerOut_AppMStateRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerOut_AppMStateProxy::HandleType>>
TriggerOut_AppMStateProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.sm.TriggerOut_AppMState");
}

ara::core::Result<ara::com::FindServiceHandle> TriggerOut_AppMStateProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerOut_AppMStateProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerOut_AppMStateRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerOut_AppMStateProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerOut_AppMStateProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.sm.TriggerOut_AppMState");
}

} // namespace proxy
} // namespace sm
} // namespace ara
