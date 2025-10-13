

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
 * \\file   triggerinout_vmstate_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerInOut_VmState
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/triggerinout_vmstate_proxy.h"
#include "ara/sm/triggerinout_vmstate_serializer.h"
#include "ara/sm/triggerinout_vmstate_mapping.h"
#include "ara/sm/triggerinout_vmstate_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetTriggerInOut_VmStateRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance TriggerInOut_VmState_RequiredImplicitServiceInstances
    {
        &(GetTriggerInOut_VmStateServiceIntfCfg()),
        0U
    };
    return TriggerInOut_VmState_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode registVMClient_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode reportVMClientState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getVMState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
TriggerInOut_VmStateProxy::TriggerInOut_VmStateProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_VmStateRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->Ev_NotifyVMStates,
          "Ev_NotifyVMStates",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Ev_NotifyVMStates>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputregistVMClient>> npd_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_reserved>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>> asc2p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_regist_client_name>(settings), std::move(asc1p_registVMClient)));
        factory.createObject(this->registVMClient,
            "registVMClient", 
            std::move(asc2p_registVMClient),
            std::move(npd_Output_registVMClient),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(registVMClient_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportVMClientState>> npd_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>> asc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>> asc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_client_name>(settings), std::move(asc1p_reportVMClientState)));
        factory.createObject(this->reportVMClientState,
            "reportVMClientState", 
            std::move(asc2p_reportVMClientState),
            std::move(npd_Output_reportVMClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportVMClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getVMState,
            "getVMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Output_getVMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVMState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->Ev_NotifyVMStates,
          "Ev_NotifyVMStates",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Ev_NotifyVMStates>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputregistVMClient>> npd_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_reserved>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>> asc2p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_regist_client_name>(settings), std::move(asc1p_registVMClient)));
        factory.createObject(this->registVMClient,
            "registVMClient", 
            std::move(asc2p_registVMClient),
            std::move(npd_Output_registVMClient),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(registVMClient_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportVMClientState>> npd_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>> asc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>> asc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_client_name>(settings), std::move(asc1p_reportVMClientState)));
        factory.createObject(this->reportVMClientState,
            "reportVMClientState", 
            std::move(asc2p_reportVMClientState),
            std::move(npd_Output_reportVMClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportVMClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getVMState,
            "getVMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Output_getVMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVMState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->Ev_NotifyVMStates,
          "Ev_NotifyVMStates",
          ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Ev_NotifyVMStates>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventDeserializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputregistVMClient>> npd_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_reserved>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>> asc2p_registVMClient(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Serializer_registVMClient_regist_client_name>(settings), std::move(asc1p_registVMClient)));
        factory.createObject(this->registVMClient,
            "registVMClient", 
            std::move(asc2p_registVMClient),
            std::move(npd_Output_registVMClient),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(registVMClient_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputreportVMClientState>> npd_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>> asc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_type>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>> asc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Serializer_reportVMClientState_report_client_name>(settings), std::move(asc1p_reportVMClientState)));
        factory.createObject(this->reportVMClientState,
            "reportVMClientState", 
            std::move(asc2p_reportVMClientState),
            std::move(npd_Output_reportVMClientState),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(reportVMClientState_ResolveErrorCode),
            false);
        factory.createObject(this->getVMState,
            "getVMState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_Output_getVMState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVMState_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->Ev_NotifyVMStates);
    BaseClass::initComponent(this->registVMClient);
    BaseClass::initComponent(this->reportVMClientState);
    BaseClass::initComponent(this->getVMState);
}

TriggerInOut_VmStateProxy::~TriggerInOut_VmStateProxy()
{
    BaseClass::deinitComponent(this->Ev_NotifyVMStates);
    BaseClass::deinitComponent(this->registVMClient);
    BaseClass::deinitComponent(this->reportVMClientState);
    BaseClass::deinitComponent(this->getVMState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_VmStateProxy::HandleType>>
TriggerInOut_VmStateProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_VmStateRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_VmStateProxy::HandleType>>
TriggerInOut_VmStateProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.sm.TriggerInOut_VmState");
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_VmStateProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_VmStateProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_VmStateRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_VmStateProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_VmStateProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.sm.TriggerInOut_VmState");
}

} // namespace proxy
} // namespace sm
} // namespace ara
