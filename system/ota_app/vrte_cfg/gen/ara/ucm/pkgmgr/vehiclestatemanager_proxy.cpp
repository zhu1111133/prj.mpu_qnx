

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
 * \\file   vehiclestatemanager_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VehicleStateManager
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/vehiclestatemanager_proxy.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_serializer.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_mapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetVehicleStateManagerRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance VehicleStateManager_RequiredImplicitServiceInstances
    {
        &(GetVehicleStateManagerServiceIntfCfg()),
        0U
    };
    return VehicleStateManager_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode SafetyState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode VehicleCheck_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
VehicleStateManagerProxy::VehicleStateManagerProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleStateManagerRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::implicit::RequiredServiceInstance*>(requiredInstance));

        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_SafetyState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyState_SafetyState>(settings), std::move(asc0up)));
        factory.createObject(this->SafetyState,
            "SafetyState", 
            std::move(asc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_SafetyState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SafetyState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Serializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(asc0up)));
        factory.createObject(this->VehicleCheck,
            "VehicleCheck", 
            std::move(asc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_VehicleCheck>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VehicleCheck_ResolveErrorCode),
            false);
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::ipc::RequiredServiceInstance*>(requiredInstance));
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_SafetyState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyState_SafetyState>(settings), std::move(asc0up)));
        factory.createObject(this->SafetyState,
            "SafetyState", 
            std::move(asc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_SafetyState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SafetyState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Serializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(asc0up)));
        factory.createObject(this->VehicleCheck,
            "VehicleCheck", 
            std::move(asc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_VehicleCheck>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VehicleCheck_ResolveErrorCode),
            false);
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vehiclestatemanager_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::someip::RequiredServiceInstance*>(requiredInstance));
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for VehicleStateManager SafetyState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_SafetyState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyState_SafetyState>(settings), std::move(asc0up)));
        factory.createObject(this->SafetyState,
            "SafetyState", 
            std::move(asc1p_SafetyState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_SafetyState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SafetyState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleStateManager VehicleCheck
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehiclestatemanager_SD::Serializer_VehicleCheck_VehicleCheckResolution>(settings), std::move(asc0up)));
        factory.createObject(this->VehicleCheck,
            "VehicleCheck", 
            std::move(asc1p_VehicleCheck),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_VehicleCheck>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VehicleCheck_ResolveErrorCode),
            false);
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->SafetyState);
    BaseClass::initComponent(this->VehicleCheck);
    BaseClass::initComponent(this->SafetyConditions);
}

VehicleStateManagerProxy::~VehicleStateManagerProxy()
{
    BaseClass::deinitComponent(this->SafetyState);
    BaseClass::deinitComponent(this->VehicleCheck);
    BaseClass::deinitComponent(this->SafetyConditions);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleStateManagerProxy::HandleType>>
VehicleStateManagerProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleStateManagerRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleStateManagerProxy::HandleType>>
VehicleStateManagerProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.ucm.pkgmgr.VehicleStateManager");
}

ara::core::Result<ara::com::FindServiceHandle> VehicleStateManagerProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleStateManagerProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleStateManagerRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleStateManagerProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleStateManagerProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.ucm.pkgmgr.VehicleStateManager");
}

} // namespace proxy
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
