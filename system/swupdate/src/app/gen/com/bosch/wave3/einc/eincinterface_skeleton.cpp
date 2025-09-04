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
 * \\file   eincinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EincInterface
 *
 */
#include "com/bosch/wave3/einc/eincinterface_factory.h"
#include "com/bosch/wave3/einc/eincinterface_skeleton.h"
#include "com/bosch/wave3/einc/eincinterface_mapping.h"
#include "com/bosch/wave3/einc/eincinterface_serializer.h"
#include "com/bosch/wave3/einc/eincinterface_e2econfig.h"
#include "com/bosch/wave3/einc/eincinterface_s2smapping.h"
#include "com/bosch/wave3/einc/eincinterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
using Logger = ::com::utils::Logger;

namespace bosch 
{
using Logger = ::com::utils::Logger;

namespace wave3 
{
using Logger = ::com::utils::Logger;

namespace einc 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    EincInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void EincInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (EincInterfaceCfg.getIpcProvidedServiceInstance() == nullptr)
    {
       Logger::GetInstance().LogError()
            << "Failed to get configuration when initializing skeleton with instance ID "
            << static_cast<uint32_t>(instanceIdContainer_[0])
            << ".";
        ara::com::ComErrorDomain ComErr;
        ComErr.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
    }
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent)
    {
        std::string processName = ::pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
        for (auto itr = instanceIdContainer_.begin(); itr != instanceIdContainer_.end(); ++itr)
        {
            if (EincInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
            {
                ara::com::ComErrorDomain ComErr;
                ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
            }
        }
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
    // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_MethodSendIncDataAsync_dest(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_dest>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_MethodSendIncDataAsync_channel(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_channel>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_MethodSendIncDataAsync_msg_id(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_MethodSendIncDataAsync_msg_data(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_MethodSendIncDataAsync_msg_data), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataAsync_msg_id), std::move( adc1p_MethodSendIncDataAsync)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataAsync_channel), std::move( adc2p_MethodSendIncDataAsync)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataAsync_dest), std::move( adc3p_MethodSendIncDataAsync)));
    // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_MethodSendIncDataSync_dest(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_dest>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_MethodSendIncDataSync_channel(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_channel>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_MethodSendIncDataSync_msg_id(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_MethodSendIncDataSync_msg_data(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_MethodSendIncDataSync_msg_data), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataSync_msg_id), std::move( adc1p_MethodSendIncDataSync)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataSync_channel), std::move( adc2p_MethodSendIncDataSync)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::move(dp_MethodSendIncDataSync_dest), std::move( adc3p_MethodSendIncDataSync)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, EincInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(EincInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(EincInterfaceCfg,
        this->EventIncData,
            "EventIncData",
            ara::com::UniquePtr<::com::serializer::ISerializer<IncData>>(std::make_unique<eincinterface_SD::Serializer_EventIncData>()),
            EincInterfaceE2EConfig::getProtector,
        this->EventIncStatus,
            "EventIncStatus",
            ara::com::UniquePtr<::com::serializer::ISerializer<IncStatus>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatus>()),
            EincInterfaceE2EConfig::getProtector,
        this->EventIncStatusMasterMcuInd,
            "EventIncStatusMasterMcuInd",
            ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusMasterMcuInd>()),
            EincInterfaceE2EConfig::getProtector,
        this->EventIncStatusSlaveMcuInd,
            "EventIncStatusSlaveMcuInd",
            ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusSlaveMcuInd>()),
            EincInterfaceE2EConfig::getProtector,
        this->EventCyclicMsgTimeoutInd,
            "EventCyclicMsgTimeoutInd",
            ara::com::UniquePtr<::com::serializer::ISerializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Serializer_EventCyclicMsgTimeoutInd>()),
            EincInterfaceE2EConfig::getProtector,
        this->executerInstanceMethodSendIncDataAsync,
            "MethodSendIncDataAsync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataAsync),
            EincInterfaceE2EConfig::getMethodChecker,
        this->executerInstanceMethodSendIncDataSync,
            "MethodSendIncDataSync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataSync),
            EincInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Serializer_Output_MethodSendIncDataSync>()),
            EincInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceMethodSendIncDataAsync.RegisterProcessingFunction(std::bind(&EincInterfaceSkeleton::MethodSendIncDataAsync, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3 , std::placeholders::_4  ));
    executerInstanceMethodSendIncDataSync.RegisterProcessingFunction(std::bind(&EincInterfaceSkeleton::MethodSendIncDataSync, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3 , std::placeholders::_4  ));

    // Initialize all components
    BaseClass::init(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->executerInstanceMethodSendIncDataAsync, this->executerInstanceMethodSendIncDataSync);
}

EincInterfaceSkeleton::~EincInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), EincInterfaceCfg);

    BaseClass::deinit(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->executerInstanceMethodSendIncDataAsync, this->executerInstanceMethodSendIncDataSync);
}

ara::core::Result<void> EincInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->executerInstanceMethodSendIncDataAsync, this->executerInstanceMethodSendIncDataSync);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), EincInterfaceCfg);

    return ara::core::Result<void>{};
}

void EincInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), EincInterfaceCfg);

    BaseClass::stopOffer(this->EventIncData, this->EventIncStatus, this->EventIncStatusMasterMcuInd, this->EventIncStatusSlaveMcuInd, this->EventCyclicMsgTimeoutInd, this->executerInstanceMethodSendIncDataAsync, this->executerInstanceMethodSendIncDataSync);
}

} // namespace skeleton
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
