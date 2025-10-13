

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
 * \\file   triggerinout_sysmoderequest_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerInOut_SysModeRequest
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_proxy.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_serializer.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_mapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
namespace sm 
{
namespace sysmode_request 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetTriggerInOut_SysModeRequestRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance TriggerInOut_SysModeRequest_RequiredImplicitServiceInstances
    {
        &(GetTriggerInOut_SysModeRequestServiceIntfCfg()),
        0U
    };
    return TriggerInOut_SysModeRequest_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
TriggerInOut_SysModeRequestProxy::TriggerInOut_SysModeRequestProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_SysModeRequestRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        factory.createObject(this->SysModeRequest,
            "SysModeRequest",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SysModeRequestResult,
            "SysModeRequestResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        factory.createObject(this->SysModeRequest,
            "SysModeRequest",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SysModeRequestResult,
            "SysModeRequestResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        factory.createObject(this->SysModeRequest,
            "SysModeRequest",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SysModeRequestResult,
            "SysModeRequestResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->SysModeRequest);
    BaseClass::initComponent(this->SysModeRequestResult);
}

TriggerInOut_SysModeRequestProxy::~TriggerInOut_SysModeRequestProxy()
{
    BaseClass::deinitComponent(this->SysModeRequest);
    BaseClass::deinitComponent(this->SysModeRequestResult);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_SysModeRequestProxy::HandleType>>
TriggerInOut_SysModeRequestProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_SysModeRequestRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_SysModeRequestProxy::HandleType>>
TriggerInOut_SysModeRequestProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.sm.sysmode_request.TriggerInOut_SysModeRequest");
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_SysModeRequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_SysModeRequestProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTriggerInOut_SysModeRequestRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_SysModeRequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_SysModeRequestProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.sm.sysmode_request.TriggerInOut_SysModeRequest");
}

} // namespace proxy
} // namespace sysmode_request
} // namespace sm
} // namespace ara
