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
 * \\file   updaterequest_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for UpdateRequest
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/update_request/updaterequest_factory.h"
#include "ara/sm/update_request/updaterequest_proxy.h"
#include "ara/sm/update_request/updaterequest_serializer.h"
#include "ara/sm/update_request/updaterequest_mapping.h"
#include "ara/sm/update_request/updaterequest_e2econfig.h"
#include "ara/sm/update_request/updaterequest_s2smapping.h"
#include "ara/sm/update_request/updaterequest_s2sserializer.h"

namespace ara 
{
namespace sm 
{
namespace update_request 
{
namespace proxy
{

UpdateRequestProxy::UpdateRequestProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for UpdateRequest PrepareUpdate
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::FunctionGroupList>> sp_PrepareUpdate_FunctionGroupList(std::make_unique<updaterequest_SD::Serializer_PrepareUpdate_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>> asc1p_PrepareUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(sp_PrepareUpdate_FunctionGroupList), std::move( asc0up)));
    // (de-)serializers and carriers for UpdateRequest VerifyUpdate
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::FunctionGroupList>> sp_VerifyUpdate_FunctionGroupList(std::make_unique<updaterequest_SD::Serializer_VerifyUpdate_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>> asc1p_VerifyUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(sp_VerifyUpdate_FunctionGroupList), std::move( asc0up)));
    // (de-)serializers and carriers for UpdateRequest PrepareRollback
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::FunctionGroupList>> sp_PrepareRollback_FunctionGroupList(std::make_unique<updaterequest_SD::Serializer_PrepareRollback_FunctionGroupList>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>> asc1p_PrepareRollback(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::FunctionGroupList>>(std::move(sp_PrepareRollback_FunctionGroupList), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, UpdateRequestCfg,
        this->ResetMachine,
            "ResetMachine", UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputResetMachine>>(std::make_unique<updaterequest_SD::Deserializer_Output_ResetMachine>()),UpdateRequestE2EConfig::getMethodChecker,
        this->StopUpdateSession,
            "StopUpdateSession", UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopUpdateSession>>(std::make_unique<updaterequest_SD::Deserializer_Output_StopUpdateSession>()),UpdateRequestE2EConfig::getMethodChecker,
        this->RequestUpdateSession,
            "RequestUpdateSession", UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRequestUpdateSession>>(std::make_unique<updaterequest_SD::Deserializer_Output_RequestUpdateSession>()),UpdateRequestE2EConfig::getMethodChecker,
        this->PrepareUpdate,
            "PrepareUpdate", std::move(asc1p_PrepareUpdate), UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPrepareUpdate>>(std::make_unique<updaterequest_SD::Deserializer_Output_PrepareUpdate>()),UpdateRequestE2EConfig::getMethodChecker,
        this->VerifyUpdate,
            "VerifyUpdate", std::move(asc1p_VerifyUpdate), UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyUpdate>>(std::make_unique<updaterequest_SD::Deserializer_Output_VerifyUpdate>()),UpdateRequestE2EConfig::getMethodChecker,
        this->PrepareRollback,
            "PrepareRollback", std::move(asc1p_PrepareRollback), UpdateRequestE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPrepareRollback>>(std::make_unique<updaterequest_SD::Deserializer_Output_PrepareRollback>()),UpdateRequestE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->ResetMachine, this->StopUpdateSession, this->RequestUpdateSession, this->PrepareUpdate, this->VerifyUpdate, this->PrepareRollback);
}

UpdateRequestProxy::~UpdateRequestProxy()
{
    BaseClass::deinit(this->ResetMachine, this->StopUpdateSession, this->RequestUpdateSession, this->PrepareUpdate, this->VerifyUpdate, this->PrepareRollback);
}

ara::core::Result<ara::com::ServiceHandleContainer<UpdateRequestProxy::HandleType>>
UpdateRequestProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, UpdateRequestCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<UpdateRequestProxy::HandleType>>
UpdateRequestProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    UpdateRequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, UpdateRequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> UpdateRequestProxy::StartFindService(
    ara::com::FindServiceHandler<UpdateRequestProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, UpdateRequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> UpdateRequestProxy::StartFindService(
    ara::com::FindServiceHandler<UpdateRequestProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    UpdateRequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, UpdateRequestCfg);
}

} // namespace proxy
} // namespace update_request
} // namespace sm
} // namespace ara
