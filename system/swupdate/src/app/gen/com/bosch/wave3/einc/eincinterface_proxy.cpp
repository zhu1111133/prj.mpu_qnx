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
#include "com/bosch/wave3/einc/eincinterface_factory.h"
#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_serializer.h"
#include "com/bosch/wave3/einc/eincinterface_mapping.h"
#include "com/bosch/wave3/einc/eincinterface_e2econfig.h"
#include "com/bosch/wave3/einc/eincinterface_s2smapping.h"
#include "com/bosch/wave3/einc/eincinterface_s2sserializer.h"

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

EincInterfaceProxy::EincInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_MethodSendIncDataAsync_dest(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_dest>());
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_MethodSendIncDataAsync_channel(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_channel>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_MethodSendIncDataAsync_msg_id(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_MethodSendIncDataAsync_msg_data(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataAsync_msg_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_MethodSendIncDataAsync_msg_data), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataAsync_msg_id), std::move( asc1p_MethodSendIncDataAsync)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataAsync_channel), std::move( asc2p_MethodSendIncDataAsync)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataAsync_dest), std::move( asc3p_MethodSendIncDataAsync)));
    // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_MethodSendIncDataSync_dest(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_dest>());
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_MethodSendIncDataSync_channel(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_channel>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_MethodSendIncDataSync_msg_id(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_MethodSendIncDataSync_msg_data(std::make_unique<eincinterface_SD::Serializer_MethodSendIncDataSync_msg_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_MethodSendIncDataSync_msg_data), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataSync_msg_id), std::move( asc1p_MethodSendIncDataSync)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>> asc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataSync_channel), std::move( asc2p_MethodSendIncDataSync)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> asc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::move(sp_MethodSendIncDataSync_dest), std::move( asc3p_MethodSendIncDataSync)));

    // Create all components
    this->createProxy(handle, EincInterfaceCfg,
        this->EventIncData,
            "EventIncData",
            ara::com::UniquePtr<::com::serializer::IDeserializer<IncData>>(std::make_unique<eincinterface_SD::Deserializer_EventIncData>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(EincInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EventIncData")),
        this->EventIncStatus,
            "EventIncStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatus>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatus>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(EincInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EventIncStatus")),
        this->EventIncStatusMasterMcuInd,
            "EventIncStatusMasterMcuInd",
            ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusMasterMcuInd>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(EincInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EventIncStatusMasterMcuInd")),
        this->EventIncStatusSlaveMcuInd,
            "EventIncStatusSlaveMcuInd",
            ara::com::UniquePtr<::com::serializer::IDeserializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Deserializer_EventIncStatusSlaveMcuInd>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(EincInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EventIncStatusSlaveMcuInd")),
        this->EventCyclicMsgTimeoutInd,
            "EventCyclicMsgTimeoutInd",
            ara::com::UniquePtr<::com::serializer::IDeserializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Deserializer_EventCyclicMsgTimeoutInd>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(EincInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EventCyclicMsgTimeoutInd")),
        this->MethodSendIncDataAsync,
            "MethodSendIncDataAsync", std::move(asc4p_MethodSendIncDataAsync), EincInterfaceE2EConfig::getMethodProtector,
        this->MethodSendIncDataSync,
            "MethodSendIncDataSync", std::move(asc4p_MethodSendIncDataSync), EincInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Deserializer_Output_MethodSendIncDataSync>()),EincInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->MethodSendIncDataAsync, this->MethodSendIncDataSync);
}

EincInterfaceProxy::~EincInterfaceProxy()
{
    BaseClass::deinit(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->MethodSendIncDataAsync, this->MethodSendIncDataSync);
}

ara::core::Result<ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType>>
EincInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, EincInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType>>
EincInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    EincInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, EincInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> EincInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, EincInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> EincInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    EincInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, EincInterfaceCfg);
}

} // namespace proxy
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
