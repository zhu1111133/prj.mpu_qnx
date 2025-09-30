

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
 * \\file   svi_shadowmodedatatransfer_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_ShadowModeDataTransfer
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "shadow/mode/data/svi_shadowmodedatatransfer_proxy.h"
#include "shadow/mode/data/svi_shadowmodedatatransfer_serializer.h"
#include "shadow/mode/data/svi_shadowmodedatatransfer_mapping.h"
#include "shadow/mode/data/svi_shadowmodedatatransfer_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace shadow 
{
namespace mode 
{
namespace data 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSvi_ShadowModeDataTransferRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Svi_ShadowModeDataTransfer_RequiredImplicitServiceInstances
    {
        &(GetSvi_ShadowModeDataTransferServiceIntfCfg()),
        0U
    };
    return Svi_ShadowModeDataTransfer_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode checkItcMsgStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Svi_ShadowModeDataTransferProxy::Svi_ShadowModeDataTransferProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_ShadowModeDataTransferRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = svi_shadowmodedatatransfer_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->DtcDataTransfer,
          "DtcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_DtcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_DtcDataTransfer));
      factory.createObject(this->ItcDataTransfer,
          "ItcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_ItcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_ItcDataTransfer));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckItcMsgStatus>> npd_Output_checkItcMsgStatus(nullptr);
        factory.createObject(this->checkItcMsgStatus,
            "checkItcMsgStatus",
            std::move(npd_Output_checkItcMsgStatus),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkItcMsgStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_shadowmodedatatransfer_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->DtcDataTransfer,
          "DtcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_DtcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_DtcDataTransfer));
      factory.createObject(this->ItcDataTransfer,
          "ItcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_ItcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_ItcDataTransfer));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckItcMsgStatus>> npd_Output_checkItcMsgStatus(nullptr);
        factory.createObject(this->checkItcMsgStatus,
            "checkItcMsgStatus",
            std::move(npd_Output_checkItcMsgStatus),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkItcMsgStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_shadowmodedatatransfer_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->DtcDataTransfer,
          "DtcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_DtcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_DtcDataTransfer));
      factory.createObject(this->ItcDataTransfer,
          "ItcDataTransfer",
          ara::com::UniquePtr<::com::serializer::IDeserializer<string>>(std::make_unique<svi_shadowmodedatatransfer_SD::Deserializer_ItcDataTransfer>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(::com::InstanceId)>(getS2SEventDeserializer_Svi_ShadowModeDataTransfer_ItcDataTransfer));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcheckItcMsgStatus>> npd_Output_checkItcMsgStatus(nullptr);
        factory.createObject(this->checkItcMsgStatus,
            "checkItcMsgStatus",
            std::move(npd_Output_checkItcMsgStatus),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(checkItcMsgStatus_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->DtcDataTransfer);
    BaseClass::initComponent(this->ItcDataTransfer);
    BaseClass::initComponent(this->checkItcMsgStatus);
}

Svi_ShadowModeDataTransferProxy::~Svi_ShadowModeDataTransferProxy()
{
    BaseClass::deinitComponent(this->DtcDataTransfer);
    BaseClass::deinitComponent(this->ItcDataTransfer);
    BaseClass::deinitComponent(this->checkItcMsgStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_ShadowModeDataTransferProxy::HandleType>>
Svi_ShadowModeDataTransferProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_ShadowModeDataTransferRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_ShadowModeDataTransferProxy::HandleType>>
Svi_ShadowModeDataTransferProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "shadow.mode.data.Svi_ShadowModeDataTransfer");
}

ara::core::Result<ara::com::FindServiceHandle> Svi_ShadowModeDataTransferProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_ShadowModeDataTransferProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_ShadowModeDataTransferRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_ShadowModeDataTransferProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_ShadowModeDataTransferProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "shadow.mode.data.Svi_ShadowModeDataTransfer");
}

} // namespace proxy
} // namespace data
} // namespace mode
} // namespace shadow
