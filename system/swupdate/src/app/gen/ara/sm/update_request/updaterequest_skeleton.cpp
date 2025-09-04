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
 * \\file   updaterequest_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for UpdateRequest
 *
 */
#include "ara/sm/update_request/updaterequest_factory.h"
#include "ara/sm/update_request/updaterequest_skeleton.h"
#include "ara/sm/update_request/updaterequest_mapping.h"
#include "ara/sm/update_request/updaterequest_serializer.h"
#include "ara/sm/update_request/updaterequest_e2econfig.h"
#include "ara/sm/update_request/updaterequest_s2smapping.h"
#include "ara/sm/update_request/updaterequest_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
using Logger = ::com::utils::Logger;

namespace sm 
{
using Logger = ::com::utils::Logger;

namespace update_request 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

UpdateRequestSkeleton::UpdateRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

UpdateRequestSkeleton::UpdateRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    UpdateRequestInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

UpdateRequestSkeleton::UpdateRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void UpdateRequestSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (UpdateRequestCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (UpdateRequestE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for UpdateRequest PrepareUpdate
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::FunctionGroupList>> dp_PrepareUpdate_FunctionGroupList(std::make_unique<updaterequest_SD::Deserializer_PrepareUpdate_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>> adc1p_PrepareUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(dp_PrepareUpdate_FunctionGroupList), std::move( adc0up)));
    // (de-)serializers and carriers for UpdateRequest VerifyUpdate
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::FunctionGroupList>> dp_VerifyUpdate_FunctionGroupList(std::make_unique<updaterequest_SD::Deserializer_VerifyUpdate_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>> adc1p_VerifyUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(dp_VerifyUpdate_FunctionGroupList), std::move( adc0up)));
    // (de-)serializers and carriers for UpdateRequest PrepareRollback
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::FunctionGroupList>> dp_PrepareRollback_FunctionGroupList(std::make_unique<updaterequest_SD::Deserializer_PrepareRollback_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>> adc1p_PrepareRollback(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(dp_PrepareRollback_FunctionGroupList), std::move( adc0up)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, UpdateRequestCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(UpdateRequest::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(UpdateRequestCfg,
        this->executerInstanceResetMachine,
            "ResetMachine",
            methodQueue_,
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputResetMachine>>(std::make_unique<updaterequest_SD::Serializer_Output_ResetMachine>()),
            UpdateRequestE2EConfig::getMethodProtector,
        this->executerInstanceStopUpdateSession,
            "StopUpdateSession",
            methodQueue_,
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopUpdateSession>>(std::make_unique<updaterequest_SD::Serializer_Output_StopUpdateSession>()),
            UpdateRequestE2EConfig::getMethodProtector,
        this->executerInstanceRequestUpdateSession,
            "RequestUpdateSession",
            methodQueue_,
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRequestUpdateSession>>(std::make_unique<updaterequest_SD::Serializer_Output_RequestUpdateSession>()),
            UpdateRequestE2EConfig::getMethodProtector,
        this->executerInstancePrepareUpdate,
            "PrepareUpdate",
            methodQueue_,
            std::move(adc1p_PrepareUpdate),
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPrepareUpdate>>(std::make_unique<updaterequest_SD::Serializer_Output_PrepareUpdate>()),
            UpdateRequestE2EConfig::getMethodProtector,
        this->executerInstanceVerifyUpdate,
            "VerifyUpdate",
            methodQueue_,
            std::move(adc1p_VerifyUpdate),
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyUpdate>>(std::make_unique<updaterequest_SD::Serializer_Output_VerifyUpdate>()),
            UpdateRequestE2EConfig::getMethodProtector,
        this->executerInstancePrepareRollback,
            "PrepareRollback",
            methodQueue_,
            std::move(adc1p_PrepareRollback),
            UpdateRequestE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPrepareRollback>>(std::make_unique<updaterequest_SD::Serializer_Output_PrepareRollback>()),
            UpdateRequestE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceResetMachine.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::ResetMachine, this ));
    executerInstanceStopUpdateSession.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::StopUpdateSession, this ));
    executerInstanceRequestUpdateSession.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::RequestUpdateSession, this ));
    executerInstancePrepareUpdate.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::PrepareUpdate, this, std::placeholders::_1  ));
    executerInstanceVerifyUpdate.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::VerifyUpdate, this, std::placeholders::_1  ));
    executerInstancePrepareRollback.RegisterProcessingFunction(std::bind(&UpdateRequestSkeleton::PrepareRollback, this, std::placeholders::_1  ));

    // Initialize all components
    BaseClass::init(this->executerInstanceResetMachine, this->executerInstanceStopUpdateSession, this->executerInstanceRequestUpdateSession, this->executerInstancePrepareUpdate, this->executerInstanceVerifyUpdate, this->executerInstancePrepareRollback);
}

UpdateRequestSkeleton::~UpdateRequestSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), UpdateRequestCfg);

    BaseClass::deinit(this->executerInstanceResetMachine, this->executerInstanceStopUpdateSession, this->executerInstanceRequestUpdateSession, this->executerInstancePrepareUpdate, this->executerInstanceVerifyUpdate, this->executerInstancePrepareRollback);
}

ara::core::Result<void> UpdateRequestSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceResetMachine, this->executerInstanceStopUpdateSession, this->executerInstanceRequestUpdateSession, this->executerInstancePrepareUpdate, this->executerInstanceVerifyUpdate, this->executerInstancePrepareRollback);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), UpdateRequestCfg);

    return ara::core::Result<void>{};
}

void UpdateRequestSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), UpdateRequestCfg);

    BaseClass::stopOffer(this->executerInstanceResetMachine, this->executerInstanceStopUpdateSession, this->executerInstanceRequestUpdateSession, this->executerInstancePrepareUpdate, this->executerInstanceVerifyUpdate, this->executerInstancePrepareRollback);
}

} // namespace skeleton
} // namespace update_request
} // namespace sm
} // namespace ara
