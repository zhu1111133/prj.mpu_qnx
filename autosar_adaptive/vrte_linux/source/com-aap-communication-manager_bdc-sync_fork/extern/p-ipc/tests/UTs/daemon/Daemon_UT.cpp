/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Daemon_UT.hpp"

#include "pipc/utils/Optional.hpp"

using namespace pipc;
using namespace daemon;
using namespace proc_reg;
using namespace sd;
using namespace sd::ClientMsgs;
using namespace sd::ServerMsgs;
using namespace transport;
using namespace utils;
using namespace ::testing;
using namespace psx;

namespace test
{
namespace daemon_ut
{
/**
 * @brief Basic function test.
 */
class Daemon_UT : public ::testing::Test
{
public:
    Daemon_UT()
    {
        EXPECT_CALL(transport::Runtime::GetDispatcher(), registerCbk_).WillOnce(Return(ReturnCode::kOk));
        EXPECT_CALL(transport::Runtime::GetDispatcher(), unregisterCbk);
        daemonOptional.emplace();
    }

    virtual void SetUp() override
    {
        AccessControlList::MockAccessControlList = &acl;

        auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, appId);
        EXPECT_CALL(sdEntry->provider.segment.file_, create_).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, create_)
            .Times(AnyNumber())
            .WillRepeatedly(Return(true));
    }

    virtual void TearDown() override
    {
        AccessControlList::MockAccessControlList = nullptr;
    }

    void addTestProcs()
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(8).WillRepeatedly(Return(true));
        EXPECT_CALL(acl, writePermissionsToFile).Times(2).WillRepeatedly(Return(true));

        registerProc(daemon, "proc_0", 42);
        registerProc(daemon, "proc_1", 43);

        procEntry0 = &daemon.procRegistry_.entries_[0];
        procEntry1 = &daemon.procRegistry_.entries_[1];
    }

    void makeTestProcPair()
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(5).WillRepeatedly(Return(true));
        EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(true));
        // Expect socket connect notifications and replies
        EXPECT_CALL(procEntry0->socket, trySend_).Times(2);
        EXPECT_CALL(procEntry1->socket, trySend_).Times(2);
        sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
        sendRegisterUserRequest(daemon, procEntry1, appId, 0, 0, true);
    }

    /** @brief Mocked AccessControlList. */
    testing::NiceMock<psx::mock::Mock_AccessControlList> acl;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Daemon> daemonOptional;
    Daemon& daemon = *daemonOptional;
    /** @brief First proc in registry. */
    ProcEntry* procEntry0;
    /** @brief Second proc in registry. */
    ProcEntry* procEntry1;
    /** @brief Test provider id. */
    session::ProviderId appId{10, 11, 12};
    /** @brief Test provider port. */
    transport::Port testPort = 16;
};

/** @test Calls to constructor. */
TEST_F(Daemon_UT, Constructor)
{
    testing::Mock::AllowLeak(&daemon.procRegServer_);
    EXPECT_CALL(transport::Runtime::GetDispatcher(), registerCbk_)
        .Times(testing::AnyNumber())
        .WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_DEATH(daemonOptional.emplace(), "");
}

/** @test Calls to start & stop. */
TEST_F(Daemon_UT, start_stop)
{
    EXPECT_CALL(daemon.procRegServer_, start);
    daemon.start();

    // Add one proc for stopping its listener
    ProcEntry* proc = daemon.procRegistry_.get("MyProc");
    EXPECT_CALL(proc->listener, stop);
    EXPECT_CALL(daemon.procRegServer_, stop);
    daemon.stop();
}

/** @test Calls to onConnectionRequest. */
TEST_F(Daemon_UT, onConnectionRequest)
{
    char proc0[PIPC_MAX_PROCID_STRING_LENGTH] = "abc";
    char proc1[PIPC_MAX_PROCID_STRING_LENGTH] = "def";
    proc_reg::ServerMsg reply;

    // Register a new proc
    EXPECT_CALL(daemon.procRegistry_.begin()->listener, start);
    daemon.onConnectionRequest(ClientInfo{proc0, 1U, 1U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterAck);
    ASSERT_EQ(daemon.procRegistry_.size(), 1U);

    // Error: Different id string, but same pid
    daemon.onConnectionRequest(ClientInfo{proc1, 1U, 1U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterDeny);
    ASSERT_EQ(daemon.procRegistry_.size(), 1U);

    // Error: Different pid, but same id string
    daemon.onConnectionRequest(ClientInfo{proc0, 1U, 2U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterDeny);
    ASSERT_EQ(daemon.procRegistry_.size(), 1U);

    // Error: Reconnect with same id string, but different uid
    daemon.onDisconnectNotification(1U);
    daemon.onConnectionRequest(ClientInfo{proc0, 2U, 1U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterDeny);
    ASSERT_EQ(daemon.procRegistry_.size(), 1U);

    // Ok: Same process reconnects
    daemon.onDisconnectNotification(1U);
    EXPECT_CALL(daemon.procRegistry_.begin()->listener, start).Times(0);
    daemon.onConnectionRequest(ClientInfo{proc0, 1U, 1U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterAck);
    ASSERT_EQ(daemon.procRegistry_.size(), 1U);

    // Error: Everything different, but registry full
    daemon.procRegistry_.size_ = daemon.procRegistry_.capacity();
    daemon.onConnectionRequest(ClientInfo{proc1, 2U, 2U}, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterDeny);
}

/**
 * @test Check that process registration works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterProcs)
{
    addTestProcs();
}

/**
 * @test Check that register provider without segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequestWithoutSegment)
{
    addTestProcs();

    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
}

/**
 * @test Check that register provider with segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequestWithSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(true));

    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 0x1FFFFFFFFUL);
}

/**
 * @test Check that start find provider without segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequestWithoutSegment)
{
    addTestProcs();

    // Expect reply to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);

    sendRegisterUserRequest(daemon, procEntry1, appId);
}

/**
 * @test Check that start find provider with segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequestWithSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(true));

    // Expect reply to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);

    sendRegisterUserRequest(daemon, procEntry1, appId, 0x1FFFFFFFFUL);
}

/**
 * @test Check that StartOffer/StopOffer works correctly.
 *
 */
TEST_F(Daemon_UT, OfferStopOfferProvider)
{
    addTestProcs();

    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStartOfferNotification(daemon, procEntry0, appId);
    sendStopOfferNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that StartOffer works correctly in case of errors.
 *
 */
TEST_F(Daemon_UT, StartOfferErrorCases)
{
    addTestProcs();

    // Offer before registering
    sendStartOfferNotification(daemon, procEntry0, appId, false, false);

    // Double offer
    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStartOfferNotification(daemon, procEntry0, appId, false, true);
    sendStartOfferNotification(daemon, procEntry0, appId, true, true);
}

/**
 * @test Check that ProviderOnlineNotifications works correctly in case no users are registered.
 *
 */
TEST_F(Daemon_UT, ProviderOnlineNotificationsUserNotRegistered)
{
    addTestProcs();
    makeTestProcPair();

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    // Expect that ProviderOnlineNotifications is not sent to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(0);
    sendStartOfferNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that UnregisterProvider works correctly.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider)
{
    addTestProcs();

    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendUnregisterProviderNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that StopFindProvider works correctly.
 *
 */
TEST_F(Daemon_UT, StopFindProvider)
{
    addTestProcs();

    // Expect reply to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);

    sendRegisterUserRequest(daemon, procEntry1, appId);
    sendStopFindProviderNotification(daemon, procEntry1, appId);
}

/**
 * @test Check that StopFindProvider works correctly in case of errors.
 *
 */
TEST_F(Daemon_UT, StopFindProviderErrorCases)
{
    addTestProcs();

    // Stop Offer before registering
    sendStopOfferNotification(daemon, procEntry0, appId, false, false);

    // Double stop offer
    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStartOfferNotification(daemon, procEntry0, appId, false, true);
    sendStopOfferNotification(daemon, procEntry0, appId, true, false);
    sendStopOfferNotification(daemon, procEntry0, appId, false, false);
}

/**
 * @test Check that ProviderOfflineNotifications works correctly while users are registered.
 *
 */
TEST_F(Daemon_UT, ProviderOfflineNotificationsUserRegistered)
{
    addTestProcs();
    makeTestProcPair();

    // Expect that ProviderOnlineNotifications is sent to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    // Expect that ProviderOfflineNotifications is sent to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStopOfferNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that ProviderOfflineNotifications works correctly while users are not registered.
 *
 */
TEST_F(Daemon_UT, ProviderOfflineNotificationsUserNotRegistered)
{
    addTestProcs();
    makeTestProcPair();

    // Expect that ProviderOnlineNotifications is sent to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    // Expect that ProviderOfflineNotifications is not sent to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(0);
    sendStopOfferNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that ShutDown works correctly while nothing is registered.
 *
 */
TEST_F(Daemon_UT, ShutDownNothingRegistered)
{
    addTestProcs();

    sendShutDownNotification(daemon, procEntry0);
}

/**
 * @test Check that ShutDown works correctly if Proc0 is disconnected.
 *
 */
TEST_F(Daemon_UT, ShutDownProc0FromPair)
{
    addTestProcs();
    makeTestProcPair();

    // Expect ProviderOnlineNotifications to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_);

    sendShutDownNotification(daemon, procEntry0);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, true);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
}

/**
 * @test Check that ShutDown works correctly if Proc1 is disconnected.
 *
 */
TEST_F(Daemon_UT, ShutDownProc1FromPair)
{
    addTestProcs();
    makeTestProcPair();

    // Expect ProviderOnlineNotifications to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_);

    sendShutDownNotification(daemon, procEntry1);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
}

/**
 * @test Check that ShutDown works correctly if Proc0 and Proc1 are disconnected.
 *
 */
TEST_F(Daemon_UT, ShutDownBouthProcs)
{
    addTestProcs();
    makeTestProcPair();

    // Expect ProviderOnlineNotifications to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Only proc1 will be notified because proc0 is shutdown first
    EXPECT_CALL(procEntry1->socket, trySend_);

    sendShutDownNotification(daemon, procEntry0);
    sendShutDownNotification(daemon, procEntry1);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
}

/**
 * @test Check that ShutDown works correctly if the ProcPair contains the same proc.
 *
 */
TEST_F(Daemon_UT, ShutDownProcPairWithSameProc)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(5).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(true));
    // Expect socket connect notifications and replies (2 replies + 1 connect)
    EXPECT_CALL(procEntry0->socket, trySend_).Times(3);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendRegisterUserRequest(daemon, procEntry0, appId, 0, 0, true);

    // Expect ProviderOnlineNotifications to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Because the proc pair contains the same proc, no send will be called
    EXPECT_CALL(procEntry1->socket, trySend_).Times(0);
    sendShutDownNotification(daemon, procEntry0);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
}

/**
 * @test Check that ShutDown works correctly if the user from Proc1 unregisters before ShutDown from Proc0.
 *
 */
TEST_F(Daemon_UT, ShutDownAfterStartStopFindProvider)
{
    addTestProcs();
    makeTestProcPair();

    // Expect ProviderOnlineNotifications to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_).Times(1);
    sendStartOfferNotification(daemon, procEntry0, appId);

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be send to proc1
    EXPECT_CALL(procEntry1->socket, trySend_);

    sendShutDownNotification(daemon, procEntry0);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].users.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
}

/**
 * @test Check that UnregisterUser works correctly.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_Error)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(true));
    // Expect socket connect notifications and replies
    EXPECT_CALL(procEntry0->socket, trySend_).Times(2);
    EXPECT_CALL(procEntry1->socket, trySend_).Times(2);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 50);
    sendRegisterUserRequest(daemon, procEntry1, appId, 50, testPort, true);

    auto* sdEntry  = findEntry<SdEntry>(daemon.sdRegistry_, appId);
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, testPort);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    // UnregisterUser unsuccessful File closing - reset is done
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, close).Times(1).WillOnce(Return(false));
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, unlink).Times(0);
    daemon.ReceiveSdMessage(daemon, procEntry0->socket, &clientMsg);

    // one more unregister finds nothing - no call to unlink
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, close).Times(0);
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, unlink).Times(0);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that UnregisterUser works correctly.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_Successfully)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(true));
    // Expect socket connect notifications and replies
    EXPECT_CALL(procEntry0->socket, trySend_).Times(2);
    EXPECT_CALL(procEntry1->socket, trySend_).Times(2);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 50);
    sendRegisterUserRequest(daemon, procEntry1, appId, 50, testPort, true);

    auto* sdEntry  = findEntry<SdEntry>(daemon.sdRegistry_, appId);
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, testPort);

    // UnregisterUser successfuly do File unlinking (reset is done)
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, unlink).Times(1).WillOnce(Return(true));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test UnregisterUser no segment found for that user.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_NoSegmentEntryFound)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(true));
    // Expect socket connect notifications and replies
    EXPECT_CALL(procEntry0->socket, trySend_).Times(2);
    EXPECT_CALL(procEntry1->socket, trySend_).Times(2);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 50);
    sendRegisterUserRequest(daemon, procEntry1, appId, 50, testPort, true);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, appId);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, unlink).Times(0);

    // use a different segmentSuffix
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId,
                                                                                                static_cast<uint16_t>(
                                                                                                    5u));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Receive a SyncIndication message.
 */
TEST_F(Daemon_UT, ReceiveSdMessage_SyncIndication)
{
    addTestProcs();

    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SyncIndication>();
    daemon.ReceiveSdMessage(daemon, procEntry0->socket, &clientMsg);
}

/**
 * @test Check that shmem segments of providers belonging to the disconnected processes are cleaned up
 */
TEST_F(Daemon_UT, processProcDisconnect_SegmentEntryFound_providers)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(true));

    // Expect reply to be send to proc0
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 1024);

    // processProcDisconnect successfuly do File unlinking (reset is done)
    EXPECT_CALL(daemon.sdRegistry_.entries_[0].provider.segment.file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.sdRegistry_.entries_[0].provider.segment.file_, unlink).Times(1).WillOnce(Return(true));

    sendShutDownNotification(daemon, procEntry0);
}

/**
 * @test Check that shmem segments of users belonging to the disconnected processes are cleaned up
 */
TEST_F(Daemon_UT, processProcDisconnect_SegmentEntryFound_users)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(true));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(true));
    // Expect socket connect notifications and replies
    // proc0 should be notified about proc1 shutdown
    EXPECT_CALL(procEntry0->socket, trySend_).Times(3);
    EXPECT_CALL(procEntry1->socket, trySend_).Times(2);
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, 50);
    sendRegisterUserRequest(daemon, procEntry1, appId, 50, testPort, true);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, appId);
    // processProcDisconnect successfuly do File unlinking (reset is done)
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(sdEntry->userSegments.begin()->segment.file_, unlink).Times(1).WillOnce(Return(true));

    sendShutDownNotification(daemon, procEntry1);
}

} // namespace daemon_ut
} // namespace test
