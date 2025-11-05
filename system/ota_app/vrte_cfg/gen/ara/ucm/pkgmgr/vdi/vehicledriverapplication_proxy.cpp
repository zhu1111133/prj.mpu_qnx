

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
 * \\file   vehicledriverapplication_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VehicleDriverApplication
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_proxy.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_serializer.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_mapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace vdi 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetVehicleDriverApplicationRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance VehicleDriverApplication_RequiredImplicitServiceInstances
    {
        &(GetVehicleDriverApplicationServiceIntfCfg()),
        0U
    };
    return VehicleDriverApplication_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode CancelCampaign_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode AllowCampaign_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DriverApproval_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetCampaignHistory_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwClusterDescription_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwPackageDescription_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwProcessProgress_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwTransferProgress_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
VehicleDriverApplicationProxy::VehicleDriverApplicationProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleDriverApplicationRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::ipcSettings;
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
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_CancelCampaign_DisableCampaign>(settings), std::move(asc0up)));
        factory.createObject(this->CancelCampaign,
            "CancelCampaign", 
            std::move(asc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_CancelCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CancelCampaign_ResolveErrorCode),
            false);
        factory.createObject(this->AllowCampaign,
            "AllowCampaign",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_AllowCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(AllowCampaign_ResolveErrorCode));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_SafetyStates>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>> asc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_Approval>(settings), std::move(asc1p_DriverApproval)));
        factory.createObject(this->DriverApproval,
            "DriverApproval", 
            std::move(asc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_DriverApproval>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DriverApproval_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampGE>(settings), std::move(asc1p_GetCampaignHistory)));
        factory.createObject(this->GetCampaignHistory,
            "GetCampaignHistory", 
            std::move(asc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetCampaignHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetCampaignHistory_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackageDescription,
            "GetSwPackageDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwPackageDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackageDescription_ResolveErrorCode));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode));
        factory.createObject(this->GetSwTransferProgress,
            "GetSwTransferProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwTransferProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwTransferProgress_ResolveErrorCode));
        factory.createObject(this->ApprovalRequired,
            "ApprovalRequired",
            ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->CampaignState,
            "CampaignState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyState,
            "SafetyState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::ipc::RequiredServiceInstance*>(requiredInstance));

        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_CancelCampaign_DisableCampaign>(settings), std::move(asc0up)));
        factory.createObject(this->CancelCampaign,
            "CancelCampaign", 
            std::move(asc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_CancelCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CancelCampaign_ResolveErrorCode),
            false);
        factory.createObject(this->AllowCampaign,
            "AllowCampaign",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_AllowCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(AllowCampaign_ResolveErrorCode));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_SafetyStates>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>> asc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_Approval>(settings), std::move(asc1p_DriverApproval)));
        factory.createObject(this->DriverApproval,
            "DriverApproval", 
            std::move(asc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_DriverApproval>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DriverApproval_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampGE>(settings), std::move(asc1p_GetCampaignHistory)));
        factory.createObject(this->GetCampaignHistory,
            "GetCampaignHistory", 
            std::move(asc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetCampaignHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetCampaignHistory_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackageDescription,
            "GetSwPackageDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwPackageDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackageDescription_ResolveErrorCode));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode));
        factory.createObject(this->GetSwTransferProgress,
            "GetSwTransferProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwTransferProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwTransferProgress_ResolveErrorCode));
        factory.createObject(this->ApprovalRequired,
            "ApprovalRequired",
            ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->CampaignState,
            "CampaignState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyState,
            "SafetyState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vehicledriverapplication_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::someip::RequiredServiceInstance*>(requiredInstance));

        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_CancelCampaign_DisableCampaign>(settings), std::move(asc0up)));
        factory.createObject(this->CancelCampaign,
            "CancelCampaign", 
            std::move(asc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_CancelCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CancelCampaign_ResolveErrorCode),
            false);
        factory.createObject(this->AllowCampaign,
            "AllowCampaign",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_AllowCampaign>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(AllowCampaign_ResolveErrorCode));
        // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_SafetyStates>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>> asc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_Approval>(settings), std::move(asc1p_DriverApproval)));
        factory.createObject(this->DriverApproval,
            "DriverApproval", 
            std::move(asc2p_DriverApproval),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_DriverApproval>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DriverApproval_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampGE>(settings), std::move(asc1p_GetCampaignHistory)));
        factory.createObject(this->GetCampaignHistory,
            "GetCampaignHistory", 
            std::move(asc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetCampaignHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetCampaignHistory_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackageDescription,
            "GetSwPackageDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwPackageDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackageDescription_ResolveErrorCode));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode));
        factory.createObject(this->GetSwTransferProgress,
            "GetSwTransferProgress",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwTransferProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwTransferProgress_ResolveErrorCode));
        factory.createObject(this->ApprovalRequired,
            "ApprovalRequired",
            ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->CampaignState,
            "CampaignState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        factory.createObject(this->SafetyState,
            "SafetyState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->CancelCampaign);
    BaseClass::initComponent(this->AllowCampaign);
    BaseClass::initComponent(this->DriverApproval);
    BaseClass::initComponent(this->GetCampaignHistory);
    BaseClass::initComponent(this->GetSwClusterDescription);
    BaseClass::initComponent(this->GetSwPackageDescription);
    BaseClass::initComponent(this->GetSwProcessProgress);
    BaseClass::initComponent(this->GetSwTransferProgress);
    BaseClass::initComponent(this->ApprovalRequired);
    BaseClass::initComponent(this->CampaignState);
    BaseClass::initComponent(this->SafetyConditions);
    BaseClass::initComponent(this->SafetyState);
}

VehicleDriverApplicationProxy::~VehicleDriverApplicationProxy()
{
    BaseClass::deinitComponent(this->CancelCampaign);
    BaseClass::deinitComponent(this->AllowCampaign);
    BaseClass::deinitComponent(this->DriverApproval);
    BaseClass::deinitComponent(this->GetCampaignHistory);
    BaseClass::deinitComponent(this->GetSwClusterDescription);
    BaseClass::deinitComponent(this->GetSwPackageDescription);
    BaseClass::deinitComponent(this->GetSwProcessProgress);
    BaseClass::deinitComponent(this->GetSwTransferProgress);
    BaseClass::deinitComponent(this->ApprovalRequired);
    BaseClass::deinitComponent(this->CampaignState);
    BaseClass::deinitComponent(this->SafetyConditions);
    BaseClass::deinitComponent(this->SafetyState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleDriverApplicationProxy::HandleType>>
VehicleDriverApplicationProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleDriverApplicationRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleDriverApplicationProxy::HandleType>>
VehicleDriverApplicationProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.ucm.pkgmgr.vdi.VehicleDriverApplication");
}

ara::core::Result<ara::com::FindServiceHandle> VehicleDriverApplicationProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetVehicleDriverApplicationRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleDriverApplicationProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.ucm.pkgmgr.vdi.VehicleDriverApplication");
}

} // namespace proxy
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
