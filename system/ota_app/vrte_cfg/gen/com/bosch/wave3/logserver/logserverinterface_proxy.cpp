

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
 * \\file   logserverinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for logServerInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/logserver/logserverinterface_proxy.h"
#include "com/bosch/wave3/logserver/logserverinterface_serializer.h"
#include "com/bosch/wave3/logserver/logserverinterface_mapping.h"
#include "com/bosch/wave3/logserver/logserverinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace logserver 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetLogServerInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance logServerInterface_RequiredImplicitServiceInstances
    {
        &(GetLogServerInterfaceServiceIntfCfg()),
        0U
    };
    return logServerInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode clearLog_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getClearLogResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode gatherLog_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getGatherLogResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
LogServerInterfaceProxy::LogServerInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetLogServerInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = logserverinterface_SD::ipcSettings;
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
        factory.createObject(this->clearLog,
            "clearLog",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclearLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_clearLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clearLog_ResolveErrorCode));
        factory.createObject(this->getClearLogResult,
            "getClearLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetClearLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getClearLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getClearLogResult_ResolveErrorCode));
        // (de-)serializers and carriers for logServerInterface gatherLog
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>> asc1p_gatherLog(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>>(std::make_unique<logserverinterface_SD::Serializer_gatherLog_orin>(settings), std::move(asc0up)));
        factory.createObject(this->gatherLog,
            "gatherLog", 
            std::move(asc1p_gatherLog),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgatherLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_gatherLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(gatherLog_ResolveErrorCode),
            false);
        factory.createObject(this->getGatherLogResult,
            "getGatherLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGatherLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getGatherLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGatherLogResult_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = logserverinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->clearLog,
            "clearLog",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclearLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_clearLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clearLog_ResolveErrorCode));
        factory.createObject(this->getClearLogResult,
            "getClearLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetClearLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getClearLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getClearLogResult_ResolveErrorCode));
        // (de-)serializers and carriers for logServerInterface gatherLog
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>> asc1p_gatherLog(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>>(std::make_unique<logserverinterface_SD::Serializer_gatherLog_orin>(settings), std::move(asc0up)));
        factory.createObject(this->gatherLog,
            "gatherLog", 
            std::move(asc1p_gatherLog),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgatherLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_gatherLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(gatherLog_ResolveErrorCode),
            false);
        factory.createObject(this->getGatherLogResult,
            "getGatherLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGatherLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getGatherLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGatherLogResult_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = logserverinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->clearLog,
            "clearLog",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclearLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_clearLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(clearLog_ResolveErrorCode));
        factory.createObject(this->getClearLogResult,
            "getClearLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetClearLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getClearLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getClearLogResult_ResolveErrorCode));
        // (de-)serializers and carriers for logServerInterface gatherLog
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>> asc1p_gatherLog(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, orinInfo>>(std::make_unique<logserverinterface_SD::Serializer_gatherLog_orin>(settings), std::move(asc0up)));
        factory.createObject(this->gatherLog,
            "gatherLog", 
            std::move(asc1p_gatherLog),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgatherLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_gatherLog>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(gatherLog_ResolveErrorCode),
            false);
        factory.createObject(this->getGatherLogResult,
            "getGatherLogResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGatherLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getGatherLogResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGatherLogResult_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->clearLog);
    BaseClass::initComponent(this->getClearLogResult);
    BaseClass::initComponent(this->gatherLog);
    BaseClass::initComponent(this->getGatherLogResult);
}

LogServerInterfaceProxy::~LogServerInterfaceProxy()
{
    BaseClass::deinitComponent(this->clearLog);
    BaseClass::deinitComponent(this->getClearLogResult);
    BaseClass::deinitComponent(this->gatherLog);
    BaseClass::deinitComponent(this->getGatherLogResult);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<LogServerInterfaceProxy::HandleType>>
LogServerInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetLogServerInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<LogServerInterfaceProxy::HandleType>>
LogServerInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.logserver.logServerInterface");
}

ara::core::Result<ara::com::FindServiceHandle> LogServerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<LogServerInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetLogServerInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> LogServerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<LogServerInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.logserver.logServerInterface");
}

} // namespace proxy
} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com
