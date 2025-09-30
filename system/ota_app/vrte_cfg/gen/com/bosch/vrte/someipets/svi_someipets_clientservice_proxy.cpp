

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
 * \\file   svi_someipets_clientservice_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_SomeipEts_ClientService
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_proxy.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_serializer.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_mapping.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetSvi_SomeipEts_ClientServiceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Svi_SomeipEts_ClientService_RequiredImplicitServiceInstances
    {
        &(GetSvi_SomeipEts_ClientServiceServiceIntfCfg()),
        0U
    };
    return Svi_SomeipEts_ClientService_RequiredImplicitServiceInstances;
}


/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
Svi_SomeipEts_ClientServiceProxy::Svi_SomeipEts_ClientServiceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEts_ClientServiceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->TestEventUINT8,
          "TestEventUINT8",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8));
      factory.createObject(this->TestEventUINT8Reliable,
          "TestEventUINT8Reliable",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Reliable>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
      factory.createObject(this->TestEventUINT8Multicast,
          "TestEventUINT8Multicast",
          ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Deserializer_TestEventUINT8Multicast>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->TestEventUINT8);
    BaseClass::initComponent(this->TestEventUINT8Reliable);
    BaseClass::initComponent(this->TestEventUINT8Multicast);
}

Svi_SomeipEts_ClientServiceProxy::~Svi_SomeipEts_ClientServiceProxy()
{
    BaseClass::deinitComponent(this->TestEventUINT8);
    BaseClass::deinitComponent(this->TestEventUINT8Reliable);
    BaseClass::deinitComponent(this->TestEventUINT8Multicast);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SomeipEts_ClientServiceProxy::HandleType>>
Svi_SomeipEts_ClientServiceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEts_ClientServiceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_SomeipEts_ClientServiceProxy::HandleType>>
Svi_SomeipEts_ClientServiceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.vrte.someipets.Svi_SomeipEts_ClientService");
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SomeipEts_ClientServiceProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SomeipEts_ClientServiceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_SomeipEts_ClientServiceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_SomeipEts_ClientServiceProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_SomeipEts_ClientServiceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.vrte.someipets.Svi_SomeipEts_ClientService");
}

} // namespace proxy
} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com
