/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins & co
// First
#include "mockins/pipc/transport/MsgDispatcher.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "mockins/pipc/utils/Semaphore.hpp"
// Second
// Rest
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/rte/StandaloneRuntime.hpp"

// COM mockins & co
// First
#include "mockins/com/ErrorHandler.hpp"
// Second
#include "fakes/com/someip/logger/someip_log.hpp"
#include "fakes/com/utils/Logger.hpp"
#include "mockins/com/sd/FindServiceDispatcher.hpp"
#include "stubs/ara/com/runtime/runtime.h"

// Unit Under Test
#define private public
#define protected public
#include "Client.cpp"
#undef private
#undef protected

// Other includes
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static constexpr VersionedServiceId versionedServiceId{42, 1};
static InstanceId instanceId{43U};
static VersionedInstanceId versionedInstanceId{42U, 1U};
static const RequiredVersionedInstanceId requiredVersionedInstanceId{42U, 0U, false};
static constexpr FindServiceId findServiceId            = 44;
static constexpr FindServiceHandle findServiceHandleIpc = {ara::com::DeploymentType::IPC, findServiceId};
static constexpr pipc::transport::Port port = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));

namespace test
{
namespace sd_ut
{
class Client_UT : public Test
{
public:
    Client_UT()
    {
        EXPECT_CALL(pipcRuntime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(dispatcher, unregisterCbk).WillRepeatedly(Return());
        testClientOptional.emplace(findServiceDispatcher, socket, port);
        testClient.doRegistration();

        com::mock::ErrorHandler = &errorHandler;
    }

    ~Client_UT()
    {
        testClient.doUnregistration();
    }

    /** @brief The mocked(-in) findServiceDispatcher. */
    FindServiceDispatcher findServiceDispatcher;

    /** @brief The mocked PIPC Runtime. */
    pipc::rte::mock::Mock_StandaloneRuntime& pipcRuntime = pipc::rte::StandaloneRuntime::GetInstance();

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief The mocked(-in) PIMP Socket. */
    pipc::network::Socket socket;

    /** @brief Mocked error handler. */
    mock::Mock_ErrorHandler errorHandler;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Client> testClientOptional;
    Client& testClient = *testClientOptional;
};

/** @test Calls to the Constructor. */
TEST_F(Client_UT, doRegistration)
{
    // The dispatcher's registerCbk fails
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.doRegistration();
}

/** @test Calls to registerSkeleton. */
TEST_F(Client_UT, registerSkeleton)
{
    // The server returns kOk
    EXPECT_CALL(socket, trySend_);
    testClient.replyBuffer_.msg.emplace<ServerMsgs::RegisterServiceReply>(ComErrc::kOk);
    EXPECT_CALL(testClient.replyReceivedSignal_, wait);
    ASSERT_TRUE(testClient.registerSkeleton(versionedServiceId, versionedInstanceId).HasValue());

    // The server returns some error
    EXPECT_CALL(socket, trySend_);
    testClient.replyBuffer_.msg.emplace<ServerMsgs::RegisterServiceReply>(ComErrc::kNetworkBindingFailure);
    EXPECT_CALL(testClient.replyReceivedSignal_, wait);
    ASSERT_FALSE(testClient.registerSkeleton(versionedServiceId, versionedInstanceId).HasValue());
}

/** @test Calls to unregisterSkeleton. */
TEST_F(Client_UT, unregisterSkeleton)
{
    EXPECT_CALL(socket, trySend_);
    testClient.unregisterSkeleton(versionedServiceId, versionedInstanceId);
}

/** @test Calls to registerProxy. */
TEST_F(Client_UT, registerProxy)
{
    ASSERT_TRUE(testClient.registerProxy(versionedServiceId, versionedInstanceId).HasValue());
}

/** @test Calls to offerService. */
TEST_F(Client_UT, offerService)
{
    testClient.offerService(versionedServiceId, versionedInstanceId);
}

/** @test Calls to stopOfferService. */
TEST_F(Client_UT, stopOfferService)
{
    testClient.stopOfferService(versionedServiceId, versionedInstanceId);
}

/**
 * @test Calls to findService with an InstanceIdContainer.
 */
TEST_F(Client_UT, findService_InstanceIdContainer)
{
    // Call returns some list of instances
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::FindServiceReply>(ComErrc::kOk,
                                                                          NO_INSTANCE_IDS,
                                                                          0,
                                                                          static_cast<uint8_t>(0U));
        auto result = testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_TRUE(result.HasValue());
    }

    // Call returns an error
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::FindServiceReply>(ComErrc::kGrantEnforcementError,
                                                                          NO_INSTANCE_IDS,
                                                                          0,
                                                                          static_cast<uint8_t>(0U));
        auto result = testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kGrantEnforcementError);
    }
}

/**
 * @test Calls to startFindService with an InstanceIdContainer.
 */
TEST_F(Client_UT, startFindService_InstanceIdContainer)
{
    // Return OK
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::StartFindServiceReply>(ComErrc::kOk, findServiceId);
        auto result = testClient.startFindService({}, versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(*result, findServiceHandleIpc);
    }

    // Return an error
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::StartFindServiceReply>(ComErrc::kGrantEnforcementError,
                                                                               findServiceId);
        auto result = testClient.startFindService({}, versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kGrantEnforcementError);
    }
}

/** @test Calls to stopFindService. */
TEST_F(Client_UT, stopFindService)
{
    // Remove an existing FindServiceHandler
    EXPECT_CALL(socket, trySend_);
    EXPECT_CALL(testClient.findServiceDispatcher_, removeFindServiceHandler).WillOnce(Return(true));
    testClient.stopFindService(findServiceHandleIpc);

    // Remove a non-existing FindServiceHandler
    EXPECT_CALL(testClient.findServiceDispatcher_, removeFindServiceHandler).WillOnce(Return(false));
    testClient.stopFindService(findServiceHandleIpc);
}

/** @test Calls to sdSync. */
TEST_F(Client_UT, sdSync)
{
    EXPECT_CALL(socket, trySend_);
    EXPECT_CALL(testClient.replyReceivedSignal_, wait);
    testClient.sdSync();
}

/** @test Wrapper to receive a message. */
TEST_F(Client_UT, Receive)
{
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
    Client::Receive(testClient, socket, &msg);
}

/** @test Calls to receive. */
TEST_F(Client_UT, receive)
{
    auto msg           = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port);
    msg.payload().idx_ = 0xFFU;

    // Receive an invalid message from an invalid sender
    pipc::network::Socket invalidSocket;
    testClient.receive(invalidSocket, msg);

    // Receive in invalid messaage from a valid sender
    testClient.receive(socket, msg);
}

/** @test Receive a RegisterServiceReply. */
TEST_F(Client_UT, receive_RegisterServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        testClient.receive(socket, msg);
    }

    // Receive an expected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
        testClient.expectedReply_ = ServerMsgs::Type::kRegisterServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
    }
}

/** @test Receive a FindServiceReply. */
TEST_F(Client_UT, receive_FindServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            ComErrc::kOk,
                                                                            instanceId,
                                                                            0,
                                                                            static_cast<uint8_t>(0U));
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        testClient.receive(socket, msg);
    }

    // Receive an expected reply with no instanceId
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            ComErrc::kOk,
                                                                            NO_INSTANCE_IDS,
                                                                            0,
                                                                            static_cast<uint8_t>(0U));
        testClient.expectedReply_ = ServerMsgs::Type::kFindServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
        ASSERT_TRUE(testClient.replyBuffer_.serviceHandles.empty());
    }

    // Receive an expected reply with one instanceId
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            ComErrc::kOk,
                                                                            instanceId,
                                                                            0,
                                                                            static_cast<uint8_t>(0U));
        testClient.expectedReply_ = ServerMsgs::Type::kFindServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
        ASSERT_EQ(testClient.replyBuffer_.serviceHandles.size(), 1U);
        testClient.replyBuffer_.serviceHandles.clear();
    }

    // Receive an expected reply with more than one instanceId
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            ComErrc::kOk,
                                                                            instanceId,
                                                                            0,
                                                                            static_cast<uint8_t>(1U));
        testClient.expectedReply_ = ServerMsgs::Type::kFindServiceReply;
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
        ASSERT_EQ(testClient.replyBuffer_.serviceHandles.size(), 1U);
        testClient.replyBuffer_.serviceHandles.clear();
    }
}

/** @test Receive a StartFindServiceReply. */
TEST_F(Client_UT, receive_StartFindServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port, ComErrc::kOk, findServiceId);
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        testClient.receive(socket, msg);
    }

    FindServiceHandler handler;
    testClient.lastFindServiceHandler_ = &handler;

    // Receive an expected reply with a valid findServiceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port, ComErrc::kOk, findServiceId);
        testClient.expectedReply_ = ServerMsgs::Type::kStartFindServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceHandler);
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
        ASSERT_TRUE(testClient.replyBuffer_.serviceHandles.empty());
    }

    // Receive an expected reply with an error
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port,
                                                                                 ComErrc::kGrantEnforcementError,
                                                                                 findServiceId);
        testClient.expectedReply_ = ServerMsgs::Type::kStartFindServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceHandler).Times(0);
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
        ASSERT_TRUE(testClient.replyBuffer_.serviceHandles.empty());
    }
}

/** @test Receive a FindServiceNotification. */
TEST_F(Client_UT, receive_FindServiceNotification)
{
    // Receive a notification with no instanceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port,
                                                                                   NO_INSTANCE_IDS,
                                                                                   0,
                                                                                   findServiceId,
                                                                                   static_cast<uint8_t>(0U));
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceInvocation);
        testClient.receive(socket, msg);
    }

    // Receive a notification with one instanceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port,
                                                                                   instanceId,
                                                                                   0,
                                                                                   findServiceId,
                                                                                   static_cast<uint8_t>(0U));
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceInvocation);
        testClient.receive(socket, msg);
        testClient.msgBuffer_.serviceHandles.clear();
    }

    // Receive a notification with more than one instanceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port,
                                                                                   instanceId,
                                                                                   0,
                                                                                   findServiceId,
                                                                                   static_cast<uint8_t>(1U));
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.msgBuffer_.serviceHandles.size(), 1U);
        testClient.msgBuffer_.serviceHandles.clear();
    }
}

/** @test Receive a InstanceIdList. */
TEST_F(Client_UT, receive_InstanceIdList)
{
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::VersionedInstanceIdList>(port);

    testClient.activeServiceHandleBuffer_ = &testClient.msgBuffer_.serviceHandles;

    // Receive an unexpected InstanceIdList
    {
        testClient.remainingInstanceIds_ = 0U;
        testClient.receive(socket, msg);
        ASSERT_TRUE(testClient.msgBuffer_.serviceHandles.empty());
    }

    // Receive an intermediate InstanceIdList
    {
        testClient.remainingInstanceIds_ = 5U;
        testClient.receive(socket, msg);
    }

    // Receive a last InstanceIdList of a FindServiceReply
    {
        testClient.remainingInstanceIds_ = 1U;
        testClient.msgBuffer_.msg.emplace<ServerMsgs::FindServiceReply>();
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
    }

    // Receive a last InstanceIdList of a FindServiceNotification
    {
        testClient.remainingInstanceIds_ = 1U;
        testClient.msgBuffer_.msg.emplace<ServerMsgs::FindServiceNotification>(instanceId,
                                                                               0,
                                                                               findServiceId,
                                                                               static_cast<uint8_t>(0U));
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceInvocation);
        testClient.receive(socket, msg);
    }
}

/** @test Receive a SyncAcknowledge. */
TEST_F(Client_UT, receive_SyncAcknowledge)
{
    EXPECT_CALL(testClient.replyReceivedSignal_, post);
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>(port);
    testClient.receive(socket, msg);
}

/** @test Calls to send. */
TEST_F(Client_UT, send)
{
    // Sending to the socket fails
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::VersionedInstanceIdList>(port);
    EXPECT_CALL(socket, trySend_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.send(msg);
}

/** @test Calls to sendRemainingInstanceIds. */
TEST_F(Client_UT, sendRemainingInstanceIds)
{
    const RequiredVersionedInstanceId requiredVersionedInstanceId0{0U, 0, false};
    const RequiredVersionedInstanceId requiredVersionedInstanceId1{0U, 0, false};
    const RequiredVersionedInstanceId requiredVersionedInstanceId2{1U, 0, false};
    const RequiredVersionedInstanceId requiredVersionedInstanceId3{2U, 0, false};
    const RequiredVersionedInstanceId requiredVersionedInstanceId4{3U, 0, false};

    // The number of remainingInstanceIds is 0.
    {
        RequiredVersionedInstanceIdContainer instanceIds{requiredVersionedInstanceId0};
        EXPECT_CALL(socket, trySend_).Times(0);
        testClient.sendRemainingInstanceIds(instanceIds);
    }

    // The number of remainingInstanceIds is less than the number that can be sent in one message.
    {
        RequiredVersionedInstanceIdContainer instanceIds{requiredVersionedInstanceId0, requiredVersionedInstanceId1};
        EXPECT_CALL(socket, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testClient.sendRemainingInstanceIds(instanceIds);
    }

    // The number of RemainingInstanceIds is the same as the number that can be sent in one message.
    {
        RequiredVersionedInstanceIdContainer instanceIds{requiredVersionedInstanceId0,
                                                         requiredVersionedInstanceId1,
                                                         requiredVersionedInstanceId2,
                                                         requiredVersionedInstanceId3};
        EXPECT_CALL(socket, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testClient.sendRemainingInstanceIds(instanceIds);
    }

    // The number of RemainingInstanceIds is the greater than the number that can be sent in one message.
    {
        RequiredVersionedInstanceIdContainer instanceIds{requiredVersionedInstanceId0,
                                                         requiredVersionedInstanceId1,
                                                         requiredVersionedInstanceId2,
                                                         requiredVersionedInstanceId3,
                                                         requiredVersionedInstanceId4};
        EXPECT_CALL(socket, trySend_).Times(2).WillOnce(Return(pipc::ReturnCode::kOk)).WillOnce(Return(pipc::ReturnCode::kOk));
        testClient.sendRemainingInstanceIds(instanceIds);
    }
}

} // namespace sd_ut
} // namespace test
