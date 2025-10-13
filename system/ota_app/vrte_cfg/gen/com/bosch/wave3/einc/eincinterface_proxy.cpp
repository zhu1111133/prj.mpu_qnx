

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
 * \\file   eincinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for EincInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_serializer.h"
#include "com/bosch/wave3/einc/eincinterface_mapping.h"
#include "com/bosch/wave3/einc/eincinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace einc 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetEincInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance EincInterface_RequiredImplicitServiceInstances
    {
        &(GetEincInterfaceServiceIntfCfg()),
        0U
    };
    return EincInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode MethodSendIncDataAsync_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode MethodSendIncDataSync_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
EincInterfaceProxy::EincInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEincInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = eincinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventIncData,
          "EventIncData",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncData>>(std::make_unique<eincinterface_SD::Deserializer_EventIncData>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncData>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncData));
      factory.createObject(this->EventIncStatus,
          "EventIncStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatus>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatus>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatus));
      factory.createObject(this->EventIncStatusMasterMcuInd,
          "EventIncStatusMasterMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusMasterMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusMasterMcuInd));
      factory.createObject(this->EventIncStatusSlaveMcuInd,
          "EventIncStatusSlaveMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusSlaveMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusSlaveMcuInd));
      factory.createObject(this->EventCyclicMsgTimeoutInd,
          "EventCyclicMsgTimeoutInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Deserializer_EventCyclicMsgTimeoutInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventCyclicMsgTimeoutInd));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataAsync>> npd_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_id>(settings), std::move(asc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_channel>(settings), std::move(asc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_dest>(settings), std::move(asc3p_MethodSendIncDataAsync)));
        factory.createObject(this->MethodSendIncDataAsync,
            "MethodSendIncDataAsync", 
            std::move(asc4p_MethodSendIncDataAsync),
            std::move(npd_Output_MethodSendIncDataAsync),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataAsync_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_id>(settings), std::move(asc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_channel>(settings), std::move(asc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_dest>(settings), std::move(asc3p_MethodSendIncDataSync)));
        factory.createObject(this->MethodSendIncDataSync,
            "MethodSendIncDataSync", 
            std::move(asc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Deserializer_Output_MethodSendIncDataSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataSync_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = eincinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventIncData,
          "EventIncData",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncData>>(std::make_unique<eincinterface_SD::Deserializer_EventIncData>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncData>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncData));
      factory.createObject(this->EventIncStatus,
          "EventIncStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatus>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatus>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatus));
      factory.createObject(this->EventIncStatusMasterMcuInd,
          "EventIncStatusMasterMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusMasterMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusMasterMcuInd));
      factory.createObject(this->EventIncStatusSlaveMcuInd,
          "EventIncStatusSlaveMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusSlaveMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusSlaveMcuInd));
      factory.createObject(this->EventCyclicMsgTimeoutInd,
          "EventCyclicMsgTimeoutInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Deserializer_EventCyclicMsgTimeoutInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventCyclicMsgTimeoutInd));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataAsync>> npd_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_id>(settings), std::move(asc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_channel>(settings), std::move(asc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_dest>(settings), std::move(asc3p_MethodSendIncDataAsync)));
        factory.createObject(this->MethodSendIncDataAsync,
            "MethodSendIncDataAsync", 
            std::move(asc4p_MethodSendIncDataAsync),
            std::move(npd_Output_MethodSendIncDataAsync),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataAsync_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_id>(settings), std::move(asc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_channel>(settings), std::move(asc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_dest>(settings), std::move(asc3p_MethodSendIncDataSync)));
        factory.createObject(this->MethodSendIncDataSync,
            "MethodSendIncDataSync", 
            std::move(asc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Deserializer_Output_MethodSendIncDataSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataSync_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = eincinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventIncData,
          "EventIncData",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncData>>(std::make_unique<eincinterface_SD::Deserializer_EventIncData>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncData>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncData));
      factory.createObject(this->EventIncStatus,
          "EventIncStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatus>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatus>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatus));
      factory.createObject(this->EventIncStatusMasterMcuInd,
          "EventIncStatusMasterMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusMasterMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusMasterMcuInd));
      factory.createObject(this->EventIncStatusSlaveMcuInd,
          "EventIncStatusSlaveMcuInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusSlaveMcuInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventIncStatusSlaveMcuInd));
      factory.createObject(this->EventCyclicMsgTimeoutInd,
          "EventCyclicMsgTimeoutInd",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Deserializer_EventCyclicMsgTimeoutInd>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventDeserializer_EincInterface_EventCyclicMsgTimeoutInd));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataAsync>> npd_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_id>(settings), std::move(asc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_channel>(settings), std::move(asc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_dest>(settings), std::move(asc3p_MethodSendIncDataAsync)));
        factory.createObject(this->MethodSendIncDataAsync,
            "MethodSendIncDataAsync", 
            std::move(asc4p_MethodSendIncDataAsync),
            std::move(npd_Output_MethodSendIncDataAsync),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataAsync_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_id>(settings), std::move(asc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_channel>(settings), std::move(asc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_dest>(settings), std::move(asc3p_MethodSendIncDataSync)));
        factory.createObject(this->MethodSendIncDataSync,
            "MethodSendIncDataSync", 
            std::move(asc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Deserializer_Output_MethodSendIncDataSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(MethodSendIncDataSync_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventIncData);
    BaseClass::initComponent(this->EventIncStatus);
    BaseClass::initComponent(this->EventIncStatusMasterMcuInd);
    BaseClass::initComponent(this->EventIncStatusSlaveMcuInd);
    BaseClass::initComponent(this->EventCyclicMsgTimeoutInd);
    BaseClass::initComponent(this->MethodSendIncDataAsync);
    BaseClass::initComponent(this->MethodSendIncDataSync);
}

EincInterfaceProxy::~EincInterfaceProxy()
{
    BaseClass::deinitComponent(this->EventIncData);
    BaseClass::deinitComponent(this->EventIncStatus);
    BaseClass::deinitComponent(this->EventIncStatusMasterMcuInd);
    BaseClass::deinitComponent(this->EventIncStatusSlaveMcuInd);
    BaseClass::deinitComponent(this->EventCyclicMsgTimeoutInd);
    BaseClass::deinitComponent(this->MethodSendIncDataAsync);
    BaseClass::deinitComponent(this->MethodSendIncDataSync);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType>>
EincInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEincInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType>>
EincInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.einc.EincInterface");
}

ara::core::Result<ara::com::FindServiceHandle> EincInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEincInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> EincInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.einc.EincInterface");
}

} // namespace proxy
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
