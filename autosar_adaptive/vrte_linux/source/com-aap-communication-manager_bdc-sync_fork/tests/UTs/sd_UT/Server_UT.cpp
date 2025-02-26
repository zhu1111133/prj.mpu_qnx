/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "mockins/pipc/utils/FastSemaphore.hpp"

// COM mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "fakes/com/utils/Logger.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "Server.cpp"
#undef private
#undef protected

// Other includes
#include "Matchers.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static constexpr InstanceId instanceId0 = 0;
static constexpr InstanceId instanceId1 = 1;
static constexpr InstanceId instanceId2 = 2;
static constexpr InstanceId instanceId3 = 3;
static constexpr InstanceId instanceId4 = 4;
static constexpr MinorVersion minor0    = 0;
static constexpr VersionedServiceId versionedServiceId0{0, 1};
static VersionedInstanceId versionedInstanceId0{instanceId0, 0};
static VersionedInstanceId versionedInstanceId1{instanceId1, 0};
static VersionedInstanceId versionedInstanceId2{instanceId2, 0};
static VersionedInstanceId versionedInstanceId3{instanceId3, 0};
static VersionedInstanceId versionedInstanceId4{instanceId4, 0};
static VersionedInstanceId versionedInstanceIdAll{ALL_INSTANCE_IDS, 0U};

static RequiredVersionedInstanceId requiredVersionedInstanceId0{instanceId0, 0, false};
static RequiredVersionedInstanceId requiredVersionedInstanceId1{instanceId1, 0, false};
static RequiredVersionedInstanceId requiredVersionedInstanceId2{instanceId2, 0, false};
static RequiredVersionedInstanceId requiredVersionedInstanceId3{instanceId3, 0, false};
static RequiredVersionedInstanceId requiredVersionedInstanceId4{instanceId4, 0, false};

static constexpr FindServiceId findServiceId0 = 0;
static constexpr FindServiceId findServiceId1 = 1;
static constexpr FindServiceId findServiceId2 = 2;

static constexpr pipc::transport::Port serverPort = SdPortIpc;
static constexpr pipc::transport::Port port       = pipc::transport::MakePort(SdPortIpc);

using pipc::network::Socket;

namespace test
{
namespace sd_ut
{
class Server_UT : public Test
{
public:
    Server_UT()
    {
        // com::mock::ErrorHandler = &errorHandler;
        EXPECT_CALL(pipcRuntime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipcRuntime, registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(dispatcher, unregisterCbk).WillRepeatedly(Return());
        EXPECT_CALL(pipcRuntime, unregisterProvider).WillRepeatedly(Return());
        testServerOptional.emplace(serverPort, pipcRuntime);
        testServer.doRegistration();
    }

    ~Server_UT()
    {
        testServer.doUnregistration();
    }

    /** @brief The mocked PIPC Runtime. */
    pipc::rte::mock::Mock_IRuntime pipcRuntime;

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief The mocked(-in) PIMP Socket. */
    pipc::network::Socket socket;

    /** @brief Mocked error handler. */
    // com::mock::Mock_ErrorHandler errorHandler;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Server> testServerOptional;
    Server& testServer = *testServerOptional;
};

/** @test Calls to the doRegistration. */
TEST_F(Server_UT, doRegistration)
{
    // The dispatcher's registerCbk fails
    EXPECT_CALL(dispatcher, registerCbk_).Times(AnyNumber()).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_DEATH(testServer.doRegistration(), "");

    // The runtime's registerProvider fails
    EXPECT_CALL(dispatcher, registerCbk_).Times(AnyNumber()).WillOnce(Return(pipc::ReturnCode::kOk));
    EXPECT_CALL(pipcRuntime, registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_DEATH(testServer.doRegistration(), "");
}

/** @test Call to getProviderId. */
TEST_F(Server_UT, getProviderId)
{
    ASSERT_EQ(testServer.getProviderId(), sd::ProviderIdIpc);
}

/** @test Call to getPort. */
TEST_F(Server_UT, getPort)
{
    ASSERT_EQ(testServer.getPort(), sd::SdPortIpc);
}

/** @test Call to isProvider. */
TEST_F(Server_UT, isProvider)
{
    ASSERT_TRUE(testServer.isProvider());
}

/** @test Call to init. */
TEST_F(Server_UT, init)
{
    testServer.init();
}

/** @test Call to onProviderOnline. */
TEST_F(Server_UT, onProviderOnline)
{
    testServer.onProviderOnline(socket, {});
}

/** @test Call to onProviderOnline. */
TEST_F(Server_UT, onProviderOffline)
{
    testServer.onProviderOffline();
}

/** @test Call to onSocketOffline. */
TEST_F(Server_UT, onSocketOffline)
{
    pipc::network::Socket notAffectedSocket;
    auto& serviceInfo = testServer.services_[versionedServiceId0];
    auto& instances   = serviceInfo.instances;
    instances.emplace_back(&notAffectedSocket, versionedInstanceId0, false);
    instances.emplace_back(&socket, versionedInstanceId1, false);
    instances.emplace_back(&socket, versionedInstanceId2, true);

    testServer.onSocketOffline(socket);

    EXPECT_NE(serviceInfo.find(instanceId0), instances.end());
    EXPECT_EQ(serviceInfo.find(instanceId1), instances.end());
    EXPECT_EQ(serviceInfo.find(instanceId2), instances.end());
}

/** @test Calls to getAvailableInstanceIds. */
TEST_F(Server_UT, getAvailableInstanceIds)
{
    testServer.services_[versionedServiceId0].instances.emplace_back(&socket, versionedInstanceId0, false);
    testServer.services_[versionedServiceId0].instances.emplace_back(&socket, versionedInstanceId1, true);

    // Ask for instanceId0
    {
        auto instanceIds = testServer.getAvailableInstanceIds(versionedServiceId0, {requiredVersionedInstanceId0});
        ASSERT_EQ(instanceIds.size(), 1U);
        ASSERT_EQ(static_cast<InstanceId>(instanceIds[0].instanceId), NO_INSTANCE_IDS);
        ASSERT_EQ(instanceIds[0].minorVersion, NO_MINOR_VERSION);
    }

    // Ask for instanceId1
    {
        auto instanceIds = testServer.getAvailableInstanceIds(versionedServiceId0, {requiredVersionedInstanceId1});
        ASSERT_EQ(instanceIds.size(), 1U);
        ASSERT_EQ(static_cast<InstanceId>(instanceIds[0].instanceId), versionedInstanceId1.instanceId);
        ASSERT_EQ(instanceIds[0].minorVersion, versionedInstanceId1.minorVersion);
    }

    // Ask for all instanceIds
    {
        auto instanceIds = testServer.getAvailableInstanceIds(versionedServiceId0,
                                                              {RequiredVersionedInstanceId{ALL_INSTANCE_IDS, 3, false}});
        ASSERT_EQ(instanceIds.size(), 1U);
        ASSERT_EQ(static_cast<InstanceId>(instanceIds[0].instanceId), versionedInstanceId1.instanceId);
        ASSERT_EQ(instanceIds[0].minorVersion, versionedInstanceId1.minorVersion);
    }
}

/** @test Wrapper to receive a message. */
TEST_F(Server_UT, Receive)
{
    // Sending an invalid message
    pipc::transport::Datagram<ClientMsg> msg{};
    msg.payload().idx_ = 0xFFU;
    Server::Receive(testServer, socket, &msg);
}

/** @test Receive a RegisterServiceRequest. */
TEST_F(Server_UT, receive_RegisterServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::RegisterServiceRequest>(port,
                                                                              versionedServiceId0,
                                                                              versionedInstanceIdAll);
    auto& msgContent = msg.payload().get<ClientMsgs::RegisterServiceRequest>();

    Socket socket;

    // Registering with invalid instanceId shall not work
    EXPECT_CALL(socket,
                trySend_(ContainsMsg(ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk))));
    testServer.receive(socket, msg);

    msgContent.instanceId = instanceId0;

    // First registration with valid instanceId shall work
    EXPECT_CALL(socket,
                trySend_(ContainsMsg(ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk))));
    testServer.receive(socket, msg);

    // Second registration with same serviceId/instanceId shall fail
    EXPECT_CALL(socket,
                trySend_(ContainsMsg(
                    ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                 ComErrc::kNetworkBindingFailure))));
    testServer.receive(socket, msg);
}

/** @test Receive an UnregisterServiceNotification. */
TEST_F(Server_UT, receive_UnregisterServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterServiceNotification>(port,
                                                                                     versionedServiceId0,
                                                                                     versionedInstanceId0);

    Socket invalidSocket;

    // Unregister without a matching instance
    testServer.receive(socket, msg);

    // instanceId0 is registered now
    auto& service   = testServer.services_[versionedServiceId0];
    auto& instances = service.instances;
    instances.emplace_back(&socket, versionedInstanceId0, false);

    // Unregister from invalid socket
    testServer.receive(invalidSocket, msg);
    ASSERT_NE(service.find(instanceId0), instances.end());

    // Unregister from valid socket while not offering
    testServer.receive(socket, msg);
    ASSERT_EQ(service.find(instanceId0), instances.end());

    // Unregister from valid socket while offering
    instances.emplace_back(&socket, versionedInstanceId0, true);
    testServer.receive(socket, msg);
    ASSERT_EQ(service.find(instanceId0), instances.end());
}

/** @test Receive a StartOfferServiceNotification. */
TEST_F(Server_UT, receive_StartOfferServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferServiceNotification>(port,
                                                                                     versionedServiceId0,
                                                                                     versionedInstanceId0);

    Socket invalidSocket;

    // Receive without a matching instance
    testServer.receive(socket, msg);

    // instanceId0 is registered now
    auto& service   = testServer.services_[versionedServiceId0];
    auto& instances = service.instances;
    instances.emplace_back(&socket, versionedInstanceId0, false);
    auto instance = service.find(instanceId0);

    // Receive from invalid socket
    testServer.receive(invalidSocket, msg);
    ASSERT_FALSE(instance->isOffered);

    // Receive from valid socket while not offering
    testServer.receive(socket, msg);
    ASSERT_TRUE(instance->isOffered);

    // Receive from valid socket while offering
    testServer.receive(socket, msg);
    ASSERT_TRUE(instance->isOffered);
}

/** @test Receive a StopOfferServiceNotification. */
TEST_F(Server_UT, receive_StopOfferServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopOfferServiceNotification>(port,
                                                                                    versionedServiceId0,
                                                                                    versionedInstanceId0);

    Socket invalidSocket;

    // Receive without a matching instance
    testServer.receive(socket, msg);

    // instanceId0 is registered and offering now
    auto& service   = testServer.services_[versionedServiceId0];
    auto& instances = service.instances;
    instances.emplace_back(&socket, versionedInstanceId0, false);
    auto instance       = service.find(instanceId0);
    instance->isOffered = true;

    // Receive from invalid socket
    testServer.receive(invalidSocket, msg);
    ASSERT_TRUE(instance->isOffered);

    // Receive from valid socket while offering
    testServer.receive(socket, msg);
    ASSERT_FALSE(instance->isOffered);

    // Receive from valid socket while not offering
    testServer.receive(socket, msg);
    ASSERT_FALSE(instance->isOffered);
}

/** @test Receive a FindServiceRequest. */
TEST_F(Server_UT, receive_FindServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::FindServiceRequest>(port,
                                                                          versionedServiceId0,
                                                                          requiredVersionedInstanceId0);
    auto& msgContent = msg.payload().get<ClientMsgs::FindServiceRequest>();

    // Receive a request with only one message
    EXPECT_CALL(socket, trySend_);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 0U);

    // Receive a multi-part message
    msgContent.remainingInstanceIds++;
    EXPECT_CALL(socket, trySend_).Times(0);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);

    // Receive a multi-part message, while the old one is not fully received yet
    EXPECT_CALL(socket, trySend_).Times(0);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);
}

/** @test Receive a StartFindServiceRequest. */
TEST_F(Server_UT, receive_StartFindServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                               versionedServiceId0,
                                                                               requiredVersionedInstanceId0);
    auto& msgContent = msg.payload().get<ClientMsgs::StartFindServiceRequest>();

    // Receive a request with only one message
    EXPECT_CALL(socket, trySend_).Times(2);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 0U);

    // Receive a multi-part message
    msgContent.remainingInstanceIds++;
    EXPECT_CALL(socket, trySend_).Times(0);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);

    // Receive a multi-part message, while the old one is not fully received yet
    EXPECT_CALL(socket, trySend_).Times(0);
    testServer.receive(socket, msg);
    ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);
}

/** @test Receive a StopFindServiceNotification. */
TEST_F(Server_UT, receive_StopFindServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindServiceNotification>(port, findServiceId2);
    auto& stopFindServiceNotification = msg.payload().get<ClientMsgs::StopFindServiceNotification>();
    auto& service                     = testServer.services_[versionedServiceId0];
    Socket invalidSocket;

    // Fill the requester list with some data
    RequiredVersionedInstanceIdContainer requestedInstanceIds0{{InstanceId{instanceId0}, 0, false}};
    service.addRequester(socket, requestedInstanceIds0, findServiceId0);
    RequiredVersionedInstanceIdContainer requestedInstanceIdsAll{{InstanceId{ALL_INSTANCE_IDS}, 0, false}};
    service.addRequester(socket, requestedInstanceIdsAll, findServiceId1);

    // Receive a stop notification with invalid handle
    testServer.receive(socket, msg);
    ASSERT_EQ(service.allInstanceRequesters.size(), 1U);
    ASSERT_EQ(service.someInstanceRequesters.size(), 1U);

    // Receive a stop notification for a request of some instanceId ...
    {
        stopFindServiceNotification.findServiceId = findServiceId0;

        // ... from an invalid socket
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(service.allInstanceRequesters.size(), 1U);
        ASSERT_EQ(service.someInstanceRequesters.size(), 1U);

        // ... from a valid socket
        testServer.receive(socket, msg);
        ASSERT_EQ(service.allInstanceRequesters.size(), 1U);
        ASSERT_EQ(service.someInstanceRequesters.size(), 0U);
    }

    // Receive a stop notification for a request of all instanceIds ...
    {
        stopFindServiceNotification.findServiceId = findServiceId1;

        // ... from an invalid socket
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(service.allInstanceRequesters.size(), 1U);
        ASSERT_EQ(service.someInstanceRequesters.size(), 0U);

        // ... from a valid socket
        testServer.receive(socket, msg);
        ASSERT_EQ(service.allInstanceRequesters.size(), 0U);
        ASSERT_EQ(service.someInstanceRequesters.size(), 0U);
    }
}

/** @test Receive an VersionedInstanceIdList. */
TEST_F(Server_UT, receive_VersionedInstanceIdList)
{
    size_t num = sizeof(ClientMsgs::VersionedInstanceIdList{}.instanceIds)
                 / sizeof(ClientMsgs::VersionedInstanceIdList{}.instanceIds[0]);
    auto msg      = ClientMsgs::CreateDatagram<ClientMsgs::VersionedInstanceIdList>(port);
    auto& service = testServer.services_[versionedServiceId0];

    // Receive an invalid msg
    testServer.receive(socket, msg);

    // Receive a multi-part FindServiceRequest
    {
        testServer.pendingRequests_.addOrReplace(socket,
                                                 ClientMsgs::FindServiceRequest{versionedServiceId0,
                                                                                requiredVersionedInstanceId0,
                                                                                static_cast<uint8_t>(2U * num - 1U)});
        ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);
        ASSERT_EQ(testServer.pendingRequests_.items[0].requestedInstanceIds.size(), 1U);

        // Intermediate list
        testServer.receive(socket, msg);

        // Last list
        EXPECT_CALL(socket, trySend_).Times(1);
        testServer.receive(socket, msg);
        ASSERT_EQ(testServer.pendingRequests_.items.size(), 0U);
    }

    // Receive a multi-part StartFindServiceRequest
    {
        testServer.pendingRequests_.addOrReplace(socket,
                                                 ClientMsgs::StartFindServiceRequest{versionedServiceId0,
                                                                                     requiredVersionedInstanceId0,
                                                                                     static_cast<uint8_t>(2 * num)});
        ASSERT_EQ(testServer.pendingRequests_.items.size(), 1U);
        ASSERT_EQ(testServer.pendingRequests_.items[0].requestedInstanceIds.size(), 1U);

        // Intermediate list
        testServer.receive(socket, msg);
        ASSERT_EQ(testServer.pendingRequests_.items[0].requestedInstanceIds.size(), 1U + num);

        // Last list
        EXPECT_CALL(socket, trySend_).Times(2);
        testServer.receive(socket, msg);
        ASSERT_EQ(service.someInstanceRequesters.size(), 1U);
        ASSERT_EQ(service.someInstanceRequesters[0].instanceIds.size(), 2 * num + 1);
        ASSERT_EQ(testServer.pendingRequests_.items.size(), 0U);
    }
}

/** @test Receive a SyncIndication. */
TEST_F(Server_UT, receive_SyncIndication)
{
    EXPECT_CALL(socket, trySend_);
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>(port);
    testServer.receive(socket, msg);
}

/** @test Calls to handleRegistration. */
TEST_F(Server_UT, handleRegistration)
{
    // Nothing to test
    VersionedServiceId versionedServiceId{0, 0};
    testServer.handleRegistration(versionedServiceId, {});
}

/** @test calls to handleFindServiceNotifications. */
TEST_F(Server_UT, handleFindServiceNotifications)
{
    auto& service = testServer.services_[versionedServiceId0];
    service.instances.emplace_back(&socket, versionedInstanceId0, true);
    service.allInstanceRequesters.emplace_back(socket, minor0, false, findServiceId0);
    RequiredVersionedInstanceIdContainer requiredVersionedInstanceIds{{instanceId0, 0, false}};
    service.someInstanceRequesters.emplace_back(socket, requiredVersionedInstanceIds, findServiceId1);

    // Handle an update of instanceId0
    EXPECT_CALL(socket, trySend_).Times(2);
    testServer.handleFindServiceNotifications(service, versionedServiceId0, instanceId0);

    // Handle an update of instanceId1
    EXPECT_CALL(socket, trySend_).Times(1);
    testServer.handleFindServiceNotifications(service, versionedServiceId0, instanceId1);
}

/** @test calls to send. */
TEST_F(Server_UT, send)
{
    // Sending to the socket fails
    auto msg = pipc::transport::Datagram<ServerMsg>{};
    EXPECT_CALL(socket, trySend_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    testServer.send(socket, msg);
}

/** @test calls to sendRemainingInstanceIds. */
TEST_F(Server_UT, sendRemainingInstanceIds)
{
    // The number of remainingInstanceIds is 0.
    {
        VersionedInstanceIdContainer instanceIds{versionedInstanceId0};
        EXPECT_CALL(socket, trySend_).Times(0);
        testServer.sendRemainingInstanceIds(socket, instanceIds);
    }

    // The number of remainingInstanceIds is less than the number that can be sent in one message.
    {
        VersionedInstanceIdContainer instanceIds{versionedInstanceId0, versionedInstanceId1};
        EXPECT_CALL(socket, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket, instanceIds);
    }

    // The number of RemainingInstanceIds is the same as the number that can be sent in one message.
    {
        VersionedInstanceIdContainer instanceIds{versionedInstanceId0,
                                                 versionedInstanceId1,
                                                 versionedInstanceId2,
                                                 versionedInstanceId3};
        EXPECT_CALL(socket, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket, instanceIds);
    }

    // The number of RemainingInstanceIds is the greater than the number that can be sent in one message.
    {
        VersionedInstanceIdContainer instanceIds{versionedInstanceId0,
                                                 versionedInstanceId1,
                                                 versionedInstanceId2,
                                                 versionedInstanceId3,
                                                 versionedInstanceId4};
        EXPECT_CALL(socket, trySend_).Times(2).WillOnce(Return(pipc::ReturnCode::kOk)).WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket, instanceIds);
    }
}

} // namespace sd_ut
} // namespace test
