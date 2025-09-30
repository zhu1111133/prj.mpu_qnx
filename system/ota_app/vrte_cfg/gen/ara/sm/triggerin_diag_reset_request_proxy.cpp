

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
 * \\file   triggerin_diag_reset_request_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerIn_Diag_Reset_Request
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/triggerin_diag_reset_request_proxy.h"
#include "ara/sm/triggerin_diag_reset_request_serializer.h"
#include "ara/sm/triggerin_diag_reset_request_mapping.h"
#include "ara/sm/triggerin_diag_reset_request_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetTriggerIn_Diag_Reset_RequestRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance TriggerIn_Diag_Reset_Request_RequiredImplicitServiceInstances
    {
        &(GetTriggerIn_Diag_Reset_RequestServiceIntfCfg()),
        0U
    };
    return TriggerIn_Diag_Reset_Request_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode DiagResetRequest_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
TriggerIn_Diag_Reset_RequestProxy::TriggerIn_Diag_Reset_RequestProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerIn_Diag_Reset_RequestRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = triggerin_diag_reset_request_SD::ipcSettings;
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
        // (de-)serializers and carriers for TriggerIn_Diag_Reset_Request DiagResetRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>> asc1p_DiagResetRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>>(std::make_unique<triggerin_diag_reset_request_SD::Serializer_DiagResetRequest_reqResetType>(settings), std::move(asc0up)));
        factory.createObject(this->DiagResetRequest,
            "DiagResetRequest", 
            std::move(asc1p_DiagResetRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDiagResetRequest>>(std::make_unique<triggerin_diag_reset_request_SD::Deserializer_Output_DiagResetRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DiagResetRequest_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerin_diag_reset_request_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for TriggerIn_Diag_Reset_Request DiagResetRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>> asc1p_DiagResetRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>>(std::make_unique<triggerin_diag_reset_request_SD::Serializer_DiagResetRequest_reqResetType>(settings), std::move(asc0up)));
        factory.createObject(this->DiagResetRequest,
            "DiagResetRequest", 
            std::move(asc1p_DiagResetRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDiagResetRequest>>(std::make_unique<triggerin_diag_reset_request_SD::Deserializer_Output_DiagResetRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DiagResetRequest_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerin_diag_reset_request_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for TriggerIn_Diag_Reset_Request DiagResetRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>> asc1p_DiagResetRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::diagResetType>>(std::make_unique<triggerin_diag_reset_request_SD::Serializer_DiagResetRequest_reqResetType>(settings), std::move(asc0up)));
        factory.createObject(this->DiagResetRequest,
            "DiagResetRequest", 
            std::move(asc1p_DiagResetRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDiagResetRequest>>(std::make_unique<triggerin_diag_reset_request_SD::Deserializer_Output_DiagResetRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DiagResetRequest_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->DiagResetRequest);
}

TriggerIn_Diag_Reset_RequestProxy::~TriggerIn_Diag_Reset_RequestProxy()
{
    BaseClass::deinitComponent(this->DiagResetRequest);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerIn_Diag_Reset_RequestProxy::HandleType>>
TriggerIn_Diag_Reset_RequestProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerIn_Diag_Reset_RequestRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerIn_Diag_Reset_RequestProxy::HandleType>>
TriggerIn_Diag_Reset_RequestProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.sm.TriggerIn_Diag_Reset_Request");
}

ara::core::Result<ara::com::FindServiceHandle> TriggerIn_Diag_Reset_RequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerIn_Diag_Reset_RequestProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerIn_Diag_Reset_RequestRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerIn_Diag_Reset_RequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerIn_Diag_Reset_RequestProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.sm.TriggerIn_Diag_Reset_Request");
}

} // namespace proxy
} // namespace sm
} // namespace ara
