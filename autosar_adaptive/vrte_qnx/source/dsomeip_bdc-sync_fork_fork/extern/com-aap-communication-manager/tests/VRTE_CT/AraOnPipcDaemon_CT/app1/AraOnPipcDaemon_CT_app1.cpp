//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// Mockins
// clang-format off
// order of includes is important
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/Runtime.hpp"
#include "mockins/com/iam/Iam.hpp"
#include "mockins/com/sd/Server.hpp"
// clang-format on

// Mocks
#include "mocks/com/iam/Mock_Iam.hpp"

// Unit(s) under Test
#include "Definitions.hpp"
#define private public
#define protected public
#include "daemon/AraOnPipcDaemon.hpp"
#undef private
#undef protected

// Other includes
#include "ClientFlatConfig.cpp"
#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "ara/core/initialization.h"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Common.hpp"
#include "config/ipc/Service.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/sd/ClientMsg.hpp"
#include "pipc/sd/SdPort.hpp"
#include "pipc/transport/Runtime.hpp"
#include "pipc/utils/Placeholder.hpp"
#include "utils/Logger.hpp"

// Other includes
#include "Matchers.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace araonpipcdaemon
{
#define APP_NAME "/app1"

using namespace ::testing;

/// @brief IAM Integration Component Test
///
/// @page CT_AraOnPipcDaemon
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AraOnPipcDaemon_CT
///     :id: TS_CT_AraOnPipcDaemon
///     :status: accepted
///     :tests: SC_COM_IAM
///     :tags: test_interface, test_req_based
///
///     **Test Scope**
///         Test the AraOnPipcDaemon for messages received through the dispatcher.
///
///     **Test Design**
///         The AraOnPipcDaemon is instantiated with mocked-in Socket and mocked IAM. Grant are set with the mocked
///         IAM object. A message is then handed over to the AraOnPipcDaemon through the dispatcher. The response
///         is received on the mocked-in Socket and can be verified.
///
///     .. doxygenpage:: AraOnPipcDaemonTestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class AraOnPipcDaemon_CT : public Test
{
public:
    static void SetUpTestSuite()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(1);
    }

    void SetUp() override
    {
        ara::core::Result<void> initResult = ara::core::Initialize();
        ASSERT_TRUE(initResult.HasValue()) << "ara::core::Initialize error: " << initResult.Error().Message() << "["
                                           << initResult.Error().SupportData();

        iam_     = std::make_shared<iam::mock::Mock_Iam>();
        mockIam_ = static_cast<iam::mock::Mock_Iam*>(iam_.get());

        araOnPipcDaemon_ = std::make_unique<com::daemon::AraOnPipcDaemon>(iam_);

        araOnPipcDaemon_->preallocateListenerThreads_ = false;
        araOnPipcDaemon_->start();
    }

    void TearDown() override
    {
        araOnPipcDaemon_->stop();

        ara::core::Result<void> deinitResult = ara::core::Deinitialize();
        ASSERT_TRUE(deinitResult.HasValue()) << "ara::core::Deinitialize error: " << deinitResult.Error().Message()
                                             << "[" << deinitResult.Error().SupportData() << "]";
    }

protected:
    std::unique_ptr<com::daemon::AraOnPipcDaemon> araOnPipcDaemon_{};
    std::shared_ptr<iam::Iam> iam_{};
    iam::mock::Mock_Iam* mockIam_{};
};

/// @page AraOnPipcDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IAM Register User Request**
///
/// **Test Steps**
///     #. Simulate a connection request to the AraOnPipcDaemon
///     #. Generate a providerId and create a RegisterUserRequest message
///     #. Verify that the message send over Socket contains the correct reply code
///
/// **Expected Result**
///
///     +-------------+------------+----------------+---------------------+
///     | Instance id | Event name | Grant provided | Expected reply code |
///     +=============+============+================+=====================+
///     | ipc:20:22   | EventA     | true           | kOk                 |
///     +-------------+------------+----------------+---------------------+
///     | ipc:21:22   | EventA     | true           | kOk                 |
///     +-------------+------------+----------------+---------------------+
///     | ipc:20:22   | EventA     | false          | kSdIamGrantDenied   |
///     +-------------+------------+----------------+---------------------+
///     | ipc:21:22   | EventA     | false          | kSdIamGrantDenied   |
///     +-------------+------------+----------------+---------------------+
///
/// @endverbatim
/// @}

TEST_F(AraOnPipcDaemon_CT, TestRequiredComponentGranted)
{
    auto& dispatcher       = pipc::transport::Runtime::GetDispatcher();
    const uid_t uid        = APP1_UID;
    const pid_t pid        = 123; // value doesn't matter
    const char procId[128] = "procId";

    // simulate a connection request
    pipc::proc_reg::ClientInfo clientInfo{procId, uid, pid};
    pipc::proc_reg::ServerMsg connectionRequestReply{};
    bool created{false};
    auto proc{araOnPipcDaemon_->procRegistry_.get(clientInfo.procIdentifier, created)};
    proc->uid = uid;
    pipc::daemon::SdSocket& socket{proc->socket};
    EXPECT_CALL(socket, setPeerUID(uid)).Times(AtLeast(1));
    EXPECT_CALL(socket, getPeerUID()).Times(AtLeast(1)).WillRepeatedly(Return(uid));
    static_cast<void>(created);
    araOnPipcDaemon_->onConnectionRequest(clientInfo, connectionRequestReply);
    ASSERT_EQ(connectionRequestReply.id, pipc::proc_reg::ServerMsg::Id::kRegisterAck);

    size_t index = 0;
    for (const auto& param : params)
    {
        // get event config
        ASSERT_EQ(param.instanceIdentifier.getDeploymentType(), ara::com::DeploymentType::IPC) << "Index: " << index;
        auto serviceInstance         = param.providedServiceInstance;
        serviceInstance.instanceId_  = param.instanceId;
        auto providedInstanceVariant = ::com::config::Service::GetProvidedInstance(param.instanceIdentifier, serviceInstance);
        auto* providedInstance       = *providedInstanceVariant.get<const com::config::ipc::ProvidedServiceInstance*>();
        ASSERT_NE(providedInstance, nullptr) << "Index: " << index;
        ASSERT_NE(providedInstance->deployment(), nullptr) << "Index: " << index;
        ASSERT_NE(providedInstance->deployment()->events(), nullptr) << "Index: " << index;
        auto& events = *(providedInstance->deployment()->events());
        ASSERT_GE(events.size(), 1) << "Index: " << index;
        auto context      = com::config::Service::GetDeploymentContext(*providedInstance);
        auto* eventConfig = com::config::Service::GetEvent<com::config::ipc::Event>(&events, param.eventName.c_str());
        ASSERT_NE(eventConfig, nullptr) << "Index: " << index;

        // generate provider id
        pipc::session::ProviderId providerId{com::binding_pipc::ProviderIdGenerator::Generate(context, *eventConfig)};

        // create message
        auto clientMsg
            = pipc::sd::ClientMsgs::CreateDatagram<pipc::sd::ClientMsgs::RegisterUserRequest>(providerId,
                                                                                              0,
                                                                                              pipc::sd::SdPort);

        // set expectations
        // - correct IAM function is called with correct parameters
        EXPECT_CALL(*mockIam_, isRequiredComponentGranted(_))
            .Times(1)
            .WillRepeatedly(Invoke([&](iam::ComponentGrantInfo grantInfo) {
                EXPECT_EQ(grantInfo.uid, uid) << "Index: " << index;
                EXPECT_EQ(grantInfo.instanceId, param.instanceId) << "Index: " << index;
                EXPECT_EQ(grantInfo.serviceId, param.interfaceId) << "Index: " << index;
                EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC) << "Index: " << index;
                return param.granted;
            }));
        // - correct reply is sent
        pipc::ReturnCode expectedReplyCode{param.granted ? pipc::ReturnCode::kOk : pipc::ReturnCode::kSdIamGrantDenied};
        auto expectedMsg{
            pipc::sd::ServerMsgs::CreateDatagram<pipc::sd::ServerMsgs::RegisterUserReply>(providerId,
                                                                                          expectedReplyCode)};
        EXPECT_CALL(socket, trySend_(ContainsMsg(expectedMsg)));

        // send message
        pipc::ReturnCode receiveResult = dispatcher.receive(socket,
                                                            reinterpret_cast<pipc::utils::Placeholder&>(clientMsg));

        ASSERT_EQ(receiveResult, pipc::ReturnCode::kOk) << "Index: " << index;

        ++index;
    }
}

/// @page AraOnPipcDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IAM Register Provider Request**
///
/// **Test Steps**
///     #. Simulate a connection request to the AraOnPipcDaemon
///     #. Generate a providerId and create a RegisterProviderRequest message
///     #. Verify that the message send over Socket contains the correct reply code
///
/// **Expected Result**
///
///     +-------------+------------+----------------+---------------------+
///     | Instance id | Event name | Grant provided | Expected reply code |
///     +=============+============+================+=====================+
///     | ipc:20:22   | EventA     | true           | kOk                 |
///     +-------------+------------+----------------+---------------------+
///     | ipc:21:22   | EventA     | true           | kOk                 |
///     +-------------+------------+----------------+---------------------+
///     | ipc:20:22   | EventA     | false          | kSdIamGrantDenied   |
///     +-------------+------------+----------------+---------------------+
///     | ipc:21:22   | EventA     | false          | kSdIamGrantDenied   |
///     +-------------+------------+----------------+---------------------+
///
/// @endverbatim
/// @}

TEST_F(AraOnPipcDaemon_CT, TestProvidedComponentGranted)
{
    auto& dispatcher       = pipc::transport::Runtime::GetDispatcher();
    const uid_t uid        = APP1_UID;
    const pid_t pid        = 123; // value doesn't matter
    const char procId[128] = "procId";

    // simulate a connection request
    pipc::proc_reg::ClientInfo clientInfo{procId, uid, pid};
    pipc::proc_reg::ServerMsg connectionRequestReply{};
    bool created{false};
    auto proc{araOnPipcDaemon_->procRegistry_.get(clientInfo.procIdentifier, created)};
    proc->uid = uid;
    pipc::daemon::SdSocket& socket{proc->socket};
    EXPECT_CALL(socket, setPeerUID(uid)).Times(AtLeast(1));
    EXPECT_CALL(socket, getPeerUID()).Times(AtLeast(1)).WillRepeatedly(Return(uid));
    static_cast<void>(created);
    araOnPipcDaemon_->onConnectionRequest(clientInfo, connectionRequestReply);
    ASSERT_EQ(connectionRequestReply.id, pipc::proc_reg::ServerMsg::Id::kRegisterAck);

    size_t index = 0;
    for (const auto& param : params)
    {
        // get event config
        ASSERT_EQ(param.instanceIdentifier.getDeploymentType(), ara::com::DeploymentType::IPC) << "Index: " << index;
        auto serviceInstance         = param.providedServiceInstance;
        serviceInstance.instanceId_  = param.instanceId;
        auto providedInstanceVariant = ::com::config::Service::GetProvidedInstance(param.instanceIdentifier, serviceInstance);
        auto* providedInstance       = *providedInstanceVariant.get<const com::config::ipc::ProvidedServiceInstance*>();
        ASSERT_NE(providedInstance, nullptr) << "Index: " << index;
        ASSERT_NE(providedInstance->deployment(), nullptr) << "Index: " << index;
        ASSERT_NE(providedInstance->deployment()->events(), nullptr) << "Index: " << index;
        auto& events = *(providedInstance->deployment()->events());
        ASSERT_GE(events.size(), 1) << "Index: " << index;
        auto context      = com::config::Service::GetDeploymentContext(*providedInstance);
        auto* eventConfig = com::config::Service::GetEvent<com::config::ipc::Event>(&events, param.eventName.c_str());
        ASSERT_NE(eventConfig, nullptr) << "Index: " << index;

        // generate provider id
        pipc::session::ProviderId providerId{com::binding_pipc::ProviderIdGenerator::Generate(context, *eventConfig)};

        // create message
        auto clientMsg
            = pipc::sd::ClientMsgs::CreateDatagram<pipc::sd::ClientMsgs::RegisterProviderRequest>(providerId,
                                                                                                  pipc::sd::SdPort,
                                                                                                  0UL);

        // set expectations
        // - correct IAM function is called with correct parameters
        EXPECT_CALL(*mockIam_, isOfferGranted(_)).Times(1).WillRepeatedly(Invoke([&](iam::OfferGrantInfo grantInfo) {
            EXPECT_EQ(grantInfo.uid, uid) << "Index: " << index;
            EXPECT_EQ(grantInfo.instanceId, param.instanceId) << "Index: " << index;
            EXPECT_EQ(grantInfo.serviceId, param.interfaceId) << "Index: " << index;
            EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC) << "Index: " << index;
            return param.granted;
        }));
        // - correct reply is sent
        pipc::ReturnCode expectedReplyCode{param.granted ? pipc::ReturnCode::kOk : pipc::ReturnCode::kSdIamGrantDenied};
        auto expectedMsg{
            pipc::sd::ServerMsgs::CreateDatagram<pipc::sd::ServerMsgs::RegisterProviderReply>(providerId,
                                                                                              expectedReplyCode)};
        EXPECT_CALL(socket, trySend_(ContainsMsg(expectedMsg)));

        // send message
        pipc::ReturnCode receiveResult = dispatcher.receive(socket,
                                                            reinterpret_cast<pipc::utils::Placeholder&>(clientMsg));

        ASSERT_EQ(receiveResult, pipc::ReturnCode::kOk) << "Index: " << index;

        ++index;
    }
}

} // namespace araonpipcdaemon
} // namespace ct
} // namespace testing
} // namespace com
