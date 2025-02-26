//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Daemon_UT.hpp"

#include "pipc/daemon/SdEntry.hpp"
#include "pipc/utils/FixedString.hpp"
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
// clang-format off
/// @defgroup Daemon_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Daemon_UT
///     :id: TS_UT_Daemon
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class (e.g. in test case onConnectionRequest).
///         - **boundary testing**: applicable. Different superior or inferior limits are tested (e.g. test case start_stop_preallocation_ON).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///
///     .. doxygengroup:: Daemon_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class Daemon_UT : public ::testing::Test
{
public:
    Daemon_UT()
    {
        EXPECT_CALL(dispatcher, registerCbk_).Times(2).WillRepeatedly(Return(ReturnCode::kOk));
        daemonOptional.emplace();
        daemonGrantFailOptional.emplace();
        daemon.preallocateListenerThreads_          = false;
        daemonGrantFail.preallocateListenerThreads_ = false;
    }

    ~Daemon_UT()
    {
        EXPECT_CALL(dispatcher, unregisterCbk).Times(2);
    }

    virtual void SetUp() override
    {
        AccessControlList::MockAccessControlList = &acl;
        utils::mock::ErrorHandler                = &errorHandler;
    }

    virtual void TearDown() override
    {
        AccessControlList::MockAccessControlList = nullptr;
    }

    void addTestProcs()
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(12).WillRepeatedly(Return(ReturnCode::kOk));
        EXPECT_CALL(acl, writePermissionsToFile).Times(3).WillRepeatedly(Return(ReturnCode::kOk));

        registerProc(daemon, "proc_0", 42);
        registerProc(daemon, "proc_1", 43);
        registerProc(daemon, "proc_2", 44);

        procEntry0 = &daemon.procRegistry_.entries_[0];
        procEntry1 = &daemon.procRegistry_.entries_[1];
        procEntry2 = &daemon.procRegistry_.entries_[2];
    }

    void makeTestProcPair(const TestProcPairSettings& testSetting = {})
    {
        uint16_t segmentIdx         = 0;
        utils::FixedString<64> path = "";
        EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
        if (testSetting.userPermissionShouldFail)
        {
            EXPECT_CALL(acl, addPermissionEntry(ACL_USER, Permission::kRead, 43, false))
                .WillRepeatedly(Return(ReturnCode::kGeneralError));
        }
        if (testSetting.providerPermissionShouldFail)
        {
            EXPECT_CALL(acl, addPermissionEntry(ACL_USER, Permission::kReadWrite, 42, false))
                .WillOnce(Return(ReturnCode::kOk))
                .WillRepeatedly(Return(ReturnCode::kGeneralError));
        }
        EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));
        RegisterProviderSettings providerSettings;
        providerSettings.segmentSize              = testSetting.providerSegmentSize;
        providerSettings.expectedNumberOfTrySends = 3;
        if (testSetting.providerSegmentSize > 0)
        {
            providerSettings.expectedSegmentIdx = segmentIdx++;
        }
        sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
        if (testSetting.startOffer)
        {
            sendStartOfferNotification(daemon, procEntry0, appId, {procEntry1, procEntry2}, false, true);
        }

        RegisterUserSettings userSettings1;
        RegisterUserSettings userSettings2;
        userSettings1.expectedInitialState     = SdEntry::State::kRegistered;
        userSettings2.expectedInitialState     = SdEntry::State::kRegistered;
        userSettings1.expectedFinalState       = SdEntry::State::kRegistered;
        userSettings2.expectedFinalState       = SdEntry::State::kRegistered;
        userSettings1.segmentSuffix            = 1;
        userSettings2.segmentSuffix            = 2;
        userSettings1.expectedNumberOfTrySends = 2;
        userSettings2.expectedNumberOfTrySends = 2;
        userSettings1.segmentSize              = testSetting.userSegmentSize;
        userSettings2.segmentSize              = testSetting.userSegmentSize;
        if (testSetting.userSegmentSize > 0)
        {
            userSettings1.expectedSegmentIdx = segmentIdx++;
            EXPECT_CALL(daemon.segments_[static_cast<uint16_t>(segmentIdx - 1U)].file_, getPath)
                .WillOnce(Return(utils::StringView(path.data())));
            userSettings2.expectedSegmentIdx = segmentIdx++;
            userSettings1.expectUserIndex    = 0;
            userSettings2.expectUserIndex    = 1;
        }
        if (testSetting.startOffer)
        {
            userSettings1.finalIsPending = false;
            userSettings2.finalIsPending = false;
        }
        userSettings1.procPairIndex = 0;
        userSettings2.procPairIndex = 1;

        sendRegisterUserRequest(daemon, procEntry1, appId, userSettings1);
        sendRegisterUserRequest(daemon, procEntry2, appId, userSettings2);
    }

    /** @brief Mocked AccessControlList. */
    testing::NiceMock<psx::mock::Mock_AccessControlList> acl;

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;

    /** @brief Mocked(-in) msg dispatcher. */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief Units Under Test. */
    pipc::utils::Optional<Daemon> daemonOptional;
    DaemonBase& daemon = *daemonOptional;
    pipc::utils::Optional<DaemonFailingGrant> daemonGrantFailOptional;
    DaemonBase& daemonGrantFail = *daemonGrantFailOptional;
    /** @brief First proc in registry. */
    ProcEntry* procEntry0;
    /** @brief Second proc in registry. */
    ProcEntry* procEntry1;
    /** @brief Third proc in registry. */
    ProcEntry* procEntry2;
    /** @brief Test provider id. */
    session::ProviderId appId{10, 11, 12};
    /** @brief Test provider port. */
    transport::Port testPort = 16;
};

/** @test Calls to constructor with registration to dispatcher failing. */
TEST_F(Daemon_UT, ConstructorFail)
{
    utils::mock::CallExitInCriticalError = false;

    EXPECT_CALL(dispatcher, unregisterCbk);
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kGeneral,
                              "Could not register SdPort at MsgDispatcher!",
                              ReturnCode::kGeneralError));

    daemonOptional.emplace();
}

/** @test Calls to start & stop when threads preallocation is ON. */
TEST_F(Daemon_UT, start_stop_preallocation_ON)
{
    // Set threads preallocation to ON
    daemon.preallocateListenerThreads_ = true;
    EXPECT_CALL(daemon.procRegServer_, start);
    for (size_t i = 0U; i < daemon.procRegistry_.capacity(); i++)
    {
        EXPECT_CALL(daemon.procRegistry_.at(i)->listener, start);
    }
    daemon.start();

    for (size_t i = 0U; i < daemon.procRegistry_.capacity(); i++)
    {
        EXPECT_CALL(daemon.procRegistry_.at(i)->listener, stop);
    }
    EXPECT_CALL(daemon.procRegServer_, stop);
    daemon.stop();

    // Set back threads preallocation to OFF
    daemon.preallocateListenerThreads_ = false;
}

/** @test Calls to start & stop when threads preallocation is OFF. */
TEST_F(Daemon_UT, start_stoppreallocation_OFF)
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
    EXPECT_CALL(daemon.procRegistry_.begin()->socket, setPeerUID(1U));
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
    EXPECT_CALL(daemon.procRegistry_.begin()->socket, setPeerUID(1U));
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
 * @test Receive a message from a terminated process.
 *
 */
TEST_F(Daemon_UT, ReceiveSdMessage_TerminatedProcess)
{
    addTestProcs();
    transport::Datagram<pipc::sd::ClientMsgs::Container> clientMsg;
    procEntry0->state = ProcEntry::State::kTerminated;

    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that register provider without segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_WithoutSegment)
{
    addTestProcs();

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
}

/**
 * @test Check that register provider with segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_WithSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings settings;
    settings.expectedSegmentIdx = 0;
    settings.segmentSize        = 0x1FFFFFFFFUL;
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, settings);
}

/** @test Check that register provider request fails on grant deny. */
TEST_F(Daemon_UT, RegisterProviderRequest_GrantFail)
{
    // add test proc
    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    registerProc(daemonGrantFail, "proc_3", 45);
    auto* procEntry3 = &daemonGrantFail.procRegistry_.entries_[0];

    RegisterProviderSettings settings;
    settings.expectedNumberOfTrySends = 1;
    settings.expectedFinalState       = SdEntry::State::kFree;
    settings.segmentCreateSuccess     = false;

    session::ProviderId dummyId{1, 33, 7};

    sendRegisterProviderRequest(daemonGrantFail, procEntry3, dummyId, testPort, settings);
}

/**
 * @test Check whether a failed addPermissionEntry addition is detected
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_WithSegment_Wrong_addPermissionEntry_user)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize      = 1UL;
    testSetting.userSegmentSize          = 1UL;
    testSetting.userPermissionShouldFail = true;
    makeTestProcPair(testSetting);

    // TODO: Check that the stdout contained "Permission was not added!".
}

/**
 * @test Check whether a failed addPermissionEntry addition is detected
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_WithSegment_Wrong_addPermissionEntry_provider)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize          = 1UL;
    testSetting.userSegmentSize              = 1UL;
    testSetting.providerPermissionShouldFail = true;
    makeTestProcPair(testSetting);

    // TODO: Check that the stdout contained "Permission was not added!".
}

/**
 * @test Check that register provider fails when sd registry gets full.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_SDRegistryFull)
{
    addTestProcs();

    fillSDRegistry(daemon);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterProviderRequest>(appId,
                                                                                             testPort,
                                                                                             0x1FFFFFFFFUL);
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that register provider fails when provider already registered.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_SameProviderTwice)
{
    addTestProcs();

    // Initial register success
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);

    RegisterProviderSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    // Second register fails
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, settings);
}

/**
 * @test Check that register provider fails when a segment can't be created.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_CreateSegmentFail)
{
    addTestProcs();

    RegisterProviderSettings settings;
    settings.expectedFinalState   = SdEntry::State::kFree;
    settings.expectedSegmentIdx   = 0;
    settings.segmentSize          = 0x1FFFFFFFFUL;
    settings.segmentCreateSuccess = false;

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, settings);
}

/**
 * @test Check that register provider fails when permissions cannot be added to segment.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_SegmentPermissionsFail)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kGeneralError));

    RegisterProviderSettings settings;
    settings.expectedFinalState   = SdEntry::State::kFree;
    settings.expectedSegmentIdx   = 0;
    settings.segmentSize          = 0x1FFFFFFFFUL;
    settings.addPermissionSuccess = false;

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, settings);
}

/**
 * @test Check that register provider works correctly when a user isn't pending / registered.
 *
 */
TEST_F(Daemon_UT, RegisterProviderRequest_UserNotPending)
{
    addTestProcs();

    // User 1
    {
        RegisterUserSettings userSettings;
        // Only reply for register
        userSettings.expectedNumberOfTrySends = 1;
        sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
    }

    // User 2
    {
        RegisterUserSettings userSettings;
        userSettings.expectedInitialState = SdEntry::State::kReserved;
        userSettings.expectedFinalState   = SdEntry::State::kReserved;
        // Reply for register + reply from provider online
        userSettings.expectedNumberOfTrySends = 2;
        sendRegisterUserRequest(daemon, procEntry2, appId, userSettings);
    }

    // Unregister user 1
    {
        uint16_t segmentSuffix = 1U;
        auto clientMsg         = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId,
                                                                                                    segmentSuffix);
        daemon.receiveSdMessage(procEntry1->socket, clientMsg);
        sendStopFindProviderNotification(daemon, procEntry1, appId);
    }

    // Proc socket entry expects (only provider-user2)
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(5).WillRepeatedly(Return(ReturnCode::kOk));
        EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    }

    // Provider
    {
        RegisterProviderSettings providerSettings;
        providerSettings.expectedInitialState     = SdEntry::State::kReserved;
        providerSettings.expectedNumberOfTrySends = 2;
        sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
    }
}

/**
 * @test Check that register user without segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_WithoutSegment)
{
    addTestProcs();

    RegisterUserSettings settings;
    settings.expectedFinalState = SdEntry::State::kReserved;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
}

/**
 * @test Check that register user with segment works correctly.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_WithSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterUserSettings settings;
    settings.expectedFinalState = SdEntry::State::kReserved;
    settings.segmentSize        = 0x1FFFFFFFFUL;
    settings.expectedSegmentIdx = 0;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
}

/** @test Verify register user request with failing grant. */
TEST_F(Daemon_UT, RegisterUserRequest_GrantFail)
{
    // add test proc
    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    registerProc(daemonGrantFail, "proc_3", 45);
    auto* procEntry3 = &daemonGrantFail.procRegistry_.entries_[0];

    RegisterUserSettings userSettings;
    // Only reply for register
    userSettings.expectedNumberOfTrySends = 1;
    userSettings.expectedFinalState       = pipc::daemon::SdEntry::State::kFree;
    userSettings.finalIsRegistered        = false;
    userSettings.finalIsPending           = false;

    session::ProviderId dummyId{1, 33, 7};

    sendRegisterUserRequest(daemonGrantFail, procEntry3, dummyId, userSettings);
}

/**
 * @test Check that register user fails when sd registry gets full.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_SDRegistryFull)
{
    addTestProcs();

    fillSDRegistry(daemon);

    uint16_t segmentSuffix = 0U;
    auto clientMsg         = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(appId,
                                                                                         0x1FFFFFFFFUL,
                                                                                         segmentSuffix);
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that start find provider fails when user registry of a sd entry gets full.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_SDEntryUsersRegistryFull)
{
    addTestProcs();

    daemon.sdRegistry_.begin()->userProcs.size_ = PIPC_MAX_USERS_PER_PROVIDER;

    uint16_t segmentSuffix = 0U;
    auto clientMsg         = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(appId,
                                                                                         0x1FFFFFFFFUL,
                                                                                         segmentSuffix);
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that register user fails when a segment can't be created.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_CreateSegmentFail)
{
    addTestProcs();

    RegisterUserSettings settings;
    settings.expectedFinalState   = SdEntry::State::kFree;
    settings.segmentSize          = 0x1FFFFFFFFUL;
    settings.expectedSegmentIdx   = 0;
    settings.segmentCreateSuccess = false;
    settings.finalIsPending       = false;
    settings.finalIsRegistered    = false;

    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
}

/**
 * @test Check that register user fails when permissions cannot be added to segment.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_SegmentPermissionsFail)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kGeneralError));

    RegisterUserSettings settings;
    settings.expectedFinalState   = SdEntry::State::kFree;
    settings.segmentSize          = 0x1FFFFFFFFUL;
    settings.expectedSegmentIdx   = 0;
    settings.addPermissionSuccess = false;
    settings.finalIsPending       = false;
    settings.finalIsRegistered    = false;

    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
}

/**
 * @test Check that register user without segment works correctly when same user is registered twice.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_SameUserMultipleTimes)
{
    addTestProcs();

    // First register
    sendRegisterUserRequest(daemon, procEntry1, appId);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kReserved;
    settings.initialIsRegistered  = true;
    settings.initialIsPending     = true;
    // Second register
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
}

/**
 * @test Check that register user works correctly when provider is registered.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderRegistered)
{
    addTestProcs();
    makeTestProcPair();
}

/**
 * @test Check that register user works correctly with segment when provider is registered.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_WithSegment_ProviderRegistered)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize = 0x1FFFFFFFFUL;
    makeTestProcPair(testSetting);
}

/**
 * @test Check that register user works correctly when provider is offering.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderOffered)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);
}

/**
 * @test Check that register user fails correctly when provider is offered and socket registry is full.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderOffered_SocketRegistryFull)
{
    addTestProcs();
    daemon.procSocketRegistry_.size_ = PIPC_MAX_PROC_SOCKETS;
    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 1;
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
    sendStartOfferNotification(daemon, procEntry0, appId);
    RegisterUserSettings userSettings;
    userSettings.expectedNumberOfTrySends = 1;
    userSettings.expectedInitialState     = SdEntry::State::kRegistered;
    userSettings.expectedFinalState       = SdEntry::State::kRegistered;
    sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
}

/**
 * @test Check that register user fails correctly when provider is offered and user threadpool is full.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderOffered_UserThreadPoolFull)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 1;
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
    sendStartOfferNotification(daemon, procEntry0, appId);
    RegisterUserSettings userSettings;
    userSettings.expectedNumberOfTrySends = 2;
    userSettings.expectedInitialState     = SdEntry::State::kRegistered;
    userSettings.expectedFinalState       = SdEntry::State::kRegistered;
    // Set procEntry1 threadsCounter to the maximum supported
    procEntry1->threadsCounter            = procEntry1->threadPoolSize;
    sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
}

/**
 * @test Check that register user fails correctly when provider is offered and provider threadpool is full.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderOffered_ProviderThreadPoolFull)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 1;
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
    sendStartOfferNotification(daemon, procEntry0, appId);
    RegisterUserSettings userSettings;
    userSettings.expectedNumberOfTrySends = 2;
    userSettings.expectedInitialState     = SdEntry::State::kRegistered;
    userSettings.expectedFinalState       = SdEntry::State::kRegistered;
    // Set procEntry0 threadsCounter to the maximum supported
    procEntry0->threadsCounter            = procEntry0->threadPoolSize;
    sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
}

/**
 * @test Check that reregister user works correctly when provider is registered.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ReregisterUserProviderRegistered)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.userSegmentSize = 50;
    makeTestProcPair(testSetting);

    uint16_t segmentSuffix = 1U;
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, segmentSuffix);

    // UnregisterUser successfully do file unlinking (reset is done)
    utils::FixedString<64> path{PIPC_BASE_DIR};
    path += appId.toString(0, 1);
    EXPECT_CALL(daemon.segments_[0].file_, getPath).WillOnce(Return(utils::StringView(path.data())));
    EXPECT_CALL(daemon.segments_[0].file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[0].file_, unlink).Times(1).WillOnce(Return(true));
    daemon.receiveSdMessage(procEntry1->socket, clientMsg);
    sendStopFindProviderNotification(daemon, procEntry1, appId);

    RegisterUserSettings userSettings;
    userSettings.expectedInitialState = SdEntry::State::kRegistered;
    userSettings.expectedFinalState   = SdEntry::State::kRegistered;
    sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
}

/**
 * @test Check that register user works correctly when provider is registered and proc0 is already connected to proc1.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderRegistered_proc0Connected)
{
    addTestProcs();
    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));
    auto procSocketEntry                     = daemon.procSocketRegistry_.get({procEntry0, procEntry1});
    procSocketEntry->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;
    makeTestProcPair();

    // proc0 counter should be incremented only once, when connecting to proc2
    EXPECT_EQ(procEntry0->threadsCounter, 1U);
    EXPECT_EQ(procEntry1->threadsCounter, 1U);
    EXPECT_EQ(procEntry2->threadsCounter, 1U);
}

/**
 * @test Check that register user works correctly when provider is registered and proc1 is already connected to proc0.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_ProviderRegistered_proc1Connected)
{
    addTestProcs();
    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));
    auto procSocketEntry                     = daemon.procSocketRegistry_.get({procEntry0, procEntry1});
    procSocketEntry->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;
    makeTestProcPair();

    // proc1 threads counter should not be incremented
    EXPECT_EQ(procEntry0->threadsCounter, 2U);
    EXPECT_EQ(procEntry1->threadsCounter, 0U);
    EXPECT_EQ(procEntry2->threadsCounter, 1U);
}

/**
 * @test Check that register user works correctly when user is registered before provider.
 *
 */
TEST_F(Daemon_UT, RegisterUserRequest_UserBeforeProvider)
{
    addTestProcs();

    // User 1
    {
        RegisterUserSettings userSettings;
        userSettings.expectedNumberOfTrySends = 2;
        sendRegisterUserRequest(daemon, procEntry1, appId, userSettings);
    }

    // Proc socket entry expects (provider-user1 and provider-user2)
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(10).WillRepeatedly(Return(ReturnCode::kOk));
        EXPECT_CALL(acl, writePermissionsToFile).Times(2).WillRepeatedly(Return(ReturnCode::kOk));
    }

    // Provider
    {
        RegisterProviderSettings providerSettings;
        providerSettings.expectedInitialState     = SdEntry::State::kReserved;
        providerSettings.expectedNumberOfTrySends = 3;
        sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, providerSettings);
    }

    // User 2
    {
        RegisterUserSettings userSettings;
        userSettings.expectedInitialState     = SdEntry::State::kRegistered;
        userSettings.expectedFinalState       = SdEntry::State::kRegistered;
        userSettings.expectedNumberOfTrySends = 2;
        sendRegisterUserRequest(daemon, procEntry2, appId, userSettings);
    }
}

/**
 * @test Check that StartOffer/StopOffer works correctly.
 *
 */
TEST_F(Daemon_UT, OfferStopOfferProvider)
{
    addTestProcs();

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
    sendStartOfferNotification(daemon, procEntry0, appId, {}, false, false);

    // Double offer
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStartOfferNotification(daemon, procEntry0, appId, {}, false, true);
    sendStartOfferNotification(daemon, procEntry0, appId, {}, true, true);
}

/**
 * @test Check that ProviderOnlineNotifications works correctly in case a user isn't registered.
 *
 */
TEST_F(Daemon_UT, ProviderOnlineNotifications_UserNotRegistered)
{
    addTestProcs();
    makeTestProcPair();

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    // Expect that ProviderOnlineNotifications is sent to only proc2
    sendStartOfferNotification(daemon, procEntry0, appId, {procEntry2});
}

/**
 * @test Check that UnregisterProvider works correctly when the provider isn't registered.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_NotRegisteredProvider)
{
    addTestProcs();

    UnregisterProviderSettings settings;
    settings.isRegistered = false;
    sendUnregisterProviderNotification(daemon, procEntry0, appId, settings);
}

/**
 * @test Check that UnregisterProvider works correctly when the provider is registered.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_RegisteredProvider)
{
    addTestProcs();

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendUnregisterProviderNotification(daemon, procEntry0, appId);
}

/**
 * @test Check that UnregisterProvider works correctly when the registered provider has segment.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_RegisteredProviderWithSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).Times(4).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    RegisterProviderSettings settings;
    settings.segmentSize        = 0x1FFFFFFFFUL;
    settings.expectedSegmentIdx = 0;

    UnregisterProviderSettings unregisterSettings;
    unregisterSettings.segmentIdx = 0;

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort, settings);
    sendUnregisterProviderNotification(daemon, procEntry0, appId, unregisterSettings);
}

/**
 * @test Check that UnregisterProvider works correctly when the provider and a user are registered.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_RegisteredProviderRegisteredUser)
{
    addTestProcs();
    makeTestProcPair();

    UnregisterProviderSettings settings;
    settings.isRegistered = true;
    sendUnregisterProviderNotification(daemon, procEntry0, appId, settings);
}

/**
 * @test Check that UnregisterProvider works correctly when the provider is registered and a user isn't.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_RegisteredProviderUnregisteredUser)
{
    addTestProcs();
    makeTestProcPair();

    sendStopFindProviderNotification(daemon, procEntry1, appId);
    UnregisterProviderSettings settings;
    settings.isRegistered = true;
    sendUnregisterProviderNotification(daemon, procEntry0, appId, settings);
}

/**
 * @test Check that UnregisterProvider works correctly when the provider is offering and a user is registered.
 *
 */
TEST_F(Daemon_UT, UnregisterProvider_OfferedProviderRegisteredUser)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    // Expect users to get provider offline notification
    UnregisterProviderSettings settings;
    settings.expectedRegisteredUsers = {procEntry1, procEntry2};
    settings.isOffering              = true;
    settings.isRegistered            = true;
    sendUnregisterProviderNotification(daemon, procEntry0, appId, settings);
}

/**
 * @test Check that StopFindProvider works correctly.
 *
 */
TEST_F(Daemon_UT, StopFindProvider)
{
    addTestProcs();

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
    sendStopOfferNotification(daemon, procEntry0, appId, {}, false, false);

    // Double stop offer
    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStartOfferNotification(daemon, procEntry0, appId, {}, false, true);
    sendStopOfferNotification(daemon, procEntry0, appId, {}, true, false);
    sendStopOfferNotification(daemon, procEntry0, appId, {}, false, false);
}

/**
 * @test Check that StopFindProvider works correctly when provider id isn't found.
 *
 */
TEST_F(Daemon_UT, StopFindProvider_NotFoundProvider)
{
    addTestProcs();
    session::ProviderId dummyId{1, 33, 7};

    sendRegisterUserRequest(daemon, procEntry1, appId);
    sendStopFindProviderNotification(daemon, procEntry1, dummyId, false);
}

/**
 * @test Check that StopFindProvider works correctly when sd entry has no users.
 *
 */
TEST_F(Daemon_UT, StopFindProvider_NotFoundUser)
{
    addTestProcs();

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);
    sendStopFindProviderNotification(daemon, procEntry0, appId, false);
}

/**
 * @test Check that ProviderOfflineNotifications works correctly while users are registered.
 *
 */
TEST_F(Daemon_UT, ProviderOfflineNotificationsUserRegistered)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    // Expect that ProviderOfflineNotifications is sent to proc1 and proc2
    sendStopOfferNotification(daemon, procEntry0, appId, {procEntry1, procEntry2});
}

/**
 * @test Check that receiveThreadPoolSizeNotification works correctly.
 *
 */
TEST_F(Daemon_UT, ThreadPoolSizeNotification)
{
    addTestProcs();

    sendThreadPoolSizeNotification(daemon, procEntry0, 10U);
}

/**
 * @test Check that receiveThreadPoolSizeNotification works correctly when process is not found in the registry.
 *
 */
TEST_F(Daemon_UT, ThreadPoolSizeNotification_processNotRegistered)
{
    addTestProcs();

    ProcEntry procEntry3;
    procEntry3.state = ProcEntry::State::kRunning;
    
    daemon::SdSocket socket;
    socket.setProcEntry(procEntry3);
    EXPECT_EQ(socket.getProcEntry().state, ProcEntry::State::kRunning);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::ThreadPoolSizeNotification>(static_cast<uint8_t>(10U));
    daemon.receiveSdMessage(socket, clientMsg);

    // The size of the threadpool should remain the default
    EXPECT_EQ(procEntry3.threadPoolSize, PIPC_MAX_PROC_CONNECTIONS);
}

/**
 * @test Check that ProviderOfflineNotifications works correctly while user is not registered.
 *
 */
TEST_F(Daemon_UT, ProviderOfflineNotifications_UserNotRegistered)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    // Expect that ProviderOfflineNotifications is sent only to proc2
    sendStopOfferNotification(daemon, procEntry0, appId, {procEntry2});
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

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be sent to proc1 and proc2
    sendShutDownNotification(daemon, procEntry0, {procEntry1, procEntry2});

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, true);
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

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be sent to proc0
    sendShutDownNotification(daemon, procEntry1, {procEntry0});

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
}

/**
 * @test Check that ShutDown works correctly if Proc0 and Proc1 are disconnected.
 *
 */
TEST_F(Daemon_UT, ShutDownBothProcs)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // proc1 and proc2 will be notified by proc0 shutdown but proc0 won't be notified after by proc1
    sendShutDownNotification(daemon, procEntry0, {procEntry1, procEntry2});

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
    daemon.contexts_.add(&daemon.procSocketRegistry_.entries_[0], nullptr, nullptr);
    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);

    sendShutDownNotification(daemon, procEntry1);

    // When procEntry1 disconnects, the context should be cleared out.
    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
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

    EXPECT_CALL(acl, addPermissionEntry).Times(5).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).Times(1).WillRepeatedly(Return(ReturnCode::kOk));

    sendRegisterProviderRequest(daemon, procEntry0, appId, testPort);

    RegisterUserSettings userSettings;
    userSettings.expectedInitialState     = SdEntry::State::kRegistered;
    userSettings.expectedFinalState       = SdEntry::State::kRegistered;
    userSettings.expectedNumberOfTrySends = 2;

    sendRegisterUserRequest(daemon, procEntry0, appId, userSettings);
    sendStartOfferNotification(daemon, procEntry0, appId, {procEntry0});

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Because the proc pair contains the same proc, no send will be called
    sendShutDownNotification(daemon, procEntry0);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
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

    TestProcPairSettings testSetting;
    testSetting.startOffer = true;
    makeTestProcPair(testSetting);

    sendStopFindProviderNotification(daemon, procEntry1, appId);

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kRegistered);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, true);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);

    // Expect SocketOfflineNotification to be sent to proc1 and proc2
    sendShutDownNotification(daemon, procEntry0, {procEntry1, procEntry2});

    EXPECT_EQ(daemon.sdRegistry_.entries_[0].state, SdEntry::State::kReserved);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].provider.isOffering, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isRegistered, false);
    EXPECT_EQ(daemon.sdRegistry_.entries_[0].userProcs.entries_[0].isPending, false);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p0ConnectionState,
              ProcEntryPair::ConnectionState::kNotConnected);
    EXPECT_EQ(daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState,
              ProcEntryPair::ConnectionState::kConnected);
}

/**
 * @test Check that UnregisterUser works correctly.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_Successfully)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize = 50UL;
    testSetting.userSegmentSize     = 50UL;
    makeTestProcPair(testSetting);

    uint16_t segmentSuffix = 1U;
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, segmentSuffix);

    // UnregisterUser successfully do File unlinking (reset is done)
    utils::FixedString<64> path = PIPC_BASE_DIR;
    path += appId.toString(0, 1);
    EXPECT_CALL(daemon.segments_[1].file_, getPath).WillOnce(Return(utils::StringView(path.data())));
    EXPECT_CALL(daemon.segments_[1].file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[1].file_, unlink).Times(1).WillOnce(Return(true));
    daemon.receiveSdMessage(procEntry1->socket, clientMsg);
}

/**
 * @test UnregisterUser no segment found for that user.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_NoSegmentEntryFound)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize = 50UL;
    testSetting.userSegmentSize     = 50UL;
    makeTestProcPair(testSetting);

    // use a different segmentSuffix
    utils::FixedString<64> userPath1 = PIPC_BASE_DIR;
    userPath1 += appId.toString(0, 1);
    utils::FixedString<64> userPath2 = PIPC_BASE_DIR;
    userPath2 += appId.toString(0, 2);
    uint16_t segmentSuffix = 3U;
    EXPECT_CALL(daemon.segments_[1].file_, getPath).WillOnce(Return(utils::StringView(userPath1.data())));
    EXPECT_CALL(daemon.segments_[2].file_, getPath).WillOnce(Return(utils::StringView(userPath2.data())));
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, segmentSuffix);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test UnregisterUser no sdEntry found for that user.
 *
 */
TEST_F(Daemon_UT, UnregisterUser_NoSdEntryFound)
{
    addTestProcs();

    uint16_t segmentSuffix = 1U;
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterUserNotification>(appId, segmentSuffix);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    // TODO: Check that the stdout contained "Received UnregisterUserNotification msg but could not find the providerId
    // [...] in the sdRegistry.".
}

/**
 * @test Receive a SyncIndication message.
 */
TEST_F(Daemon_UT, ReceiveSdMessage_SyncIndication)
{
    addTestProcs();

    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SyncIndication>();
    daemon.ReceiveSdMessage(daemon, procEntry0->socket, clientMsg);
}

/**
 * @test Receive a unknown sd message.
 */
TEST_F(Daemon_UT, ReceiveSdMessage_UnknownClientMsg)
{
    addTestProcs();

    transport::Datagram<pipc::sd::ClientMsgs::Container> clientMsg;

    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/**
 * @test Check that shmem segments of providers belonging to the disconnected processes are cleaned up
 */
TEST_F(Daemon_UT, processProcDisconnect_SegmentEntryFound_providers)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize = 1337UL;
    testSetting.userSegmentSize     = 50UL;
    makeTestProcPair(testSetting);

    // processProcDisconnect successfully do File unlinking (reset is done)
    EXPECT_CALL(daemon.segments_[0].file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[0].file_, unlink).Times(1).WillOnce(Return(true));

    sendShutDownNotification(daemon, procEntry0, {procEntry1, procEntry2});
}

/**
 * @test Check that shmem segments of users belonging to the disconnected processes are cleaned up
 */
TEST_F(Daemon_UT, processProcDisconnect_SegmentEntryFound_users)
{
    addTestProcs();

    TestProcPairSettings testSetting;
    testSetting.providerSegmentSize = 1UL;
    testSetting.userSegmentSize     = 50UL;
    makeTestProcPair(testSetting);

    EXPECT_CALL(daemon.segments_[1].file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[1].file_, unlink).Times(1).WillOnce(Return(true));
    sendShutDownNotification(daemon, procEntry1, {procEntry0});
}

/** @test Fail call to send over socket. */
TEST_F(Daemon_UT, failSend)
{
    network::Socket dummySocket;
    transport::Datagram<sd::ServerMsg> dummyMsg;

    EXPECT_CALL(dummySocket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));

    EXPECT_EQ(daemon.sendAndHandleErrors(dummySocket, dummyMsg), ReturnCode::kGeneralError);
}

/** @test Register user segment with the same path should not work. */
TEST_F(Daemon_UT, registerTheSameUserSegment)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterUserSettings settings;
    settings.expectedFinalState = SdEntry::State::kReserved;
    settings.segmentSize        = 1024UL;
    settings.expectedSegmentIdx = 0;
    sendRegisterUserRequest(daemon, procEntry0, appId, settings);

    utils::FixedString<64> userPath = PIPC_BASE_DIR;
    userPath += appId.toString(0, 0);
    EXPECT_CALL(daemon.segments_[0].file_, getPath).WillOnce(Return(utils::StringView(userPath.data())));
    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(appId,
                                                                                         settings.segmentSize,
                                                                                         settings.segmentSuffix);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/** @test User segment is not registered if the user segments container is full. */
TEST_F(Daemon_UT, userSegmentsIsFull)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    utils::FixedString<64> userPath = "";
    for (uint16_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; i++)
    {
        EXPECT_CALL(daemon.segments_[i].file_, getPath).WillRepeatedly(Return(utils::StringView(userPath.data())));
    }

    for (uint16_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; i++)
    {
        RegisterUserSettings settings;
        if (i == 0)
        {
            settings.expectedInitialState = SdEntry::State::kFree;
            settings.initialIsPending     = false;
            settings.initialIsRegistered  = false;
        }
        else
        {
            settings.expectedInitialState = SdEntry::State::kReserved;
            settings.initialIsPending     = true;
            settings.initialIsRegistered  = true;
        }
        settings.segmentSize        = 1024UL;
        settings.segmentSuffix      = i;
        settings.expectedSegmentIdx = i;
        settings.expectUserIndex    = i;
        sendRegisterUserRequest(daemon, procEntry0, appId, settings);
    }

    EXPECT_CALL(procEntry0->socket, trySend_).Times(1);

    size_t segmentSize     = 1024UL;
    uint16_t segmentSuffix = 0U;
    EXPECT_CALL(daemon.segments_[PIPC_MAX_USERS_PER_PROVIDER].file_, create_(_, _, 1024, _)).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[PIPC_MAX_USERS_PER_PROVIDER].file_, getFd).Times(true);

    // Segment will be unlinked because there is no space in userSegments
    EXPECT_CALL(daemon.segments_[PIPC_MAX_USERS_PER_PROVIDER].file_, close).Times(1).WillOnce(Return(true));
    EXPECT_CALL(daemon.segments_[PIPC_MAX_USERS_PER_PROVIDER].file_, unlink).Times(1).WillOnce(Return(true));
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(appId,
                                                                                         segmentSize,
                                                                                         segmentSuffix);
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/// @addtogroup Daemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proc socket data is not found**
///
/// **Test Steps**
///  1. Set parameters.
///  2. Set isPending parameter to true.
///  3. Set proc socket to nullptr.
///  4. Call the sendProviderOnlineNotification function.
///
/// **Expected Result**
///  The isPending parameter remains true and unchanged.
///
/// @endverbatim
TEST_F(Daemon_UT, sendProviderOnlineNotification_procSocketNotFound)
{
    SdEntry* sdEntry         = findEntry<SdEntry>(daemon.sdRegistry_, appId);
    SdUserEntry* sdUserEntry = findEntry<SdUserEntry>(sdEntry->userProcs, procEntry0);

    sdUserEntry->isPending = true;
    sdUserEntry->proc      = nullptr;
    daemon.sendProviderOnlineNotification(*sdEntry, *sdUserEntry);

    EXPECT_EQ(sdUserEntry->isPending, true);
}

/** @test Test possible scenarios for readThreadAllocationMade*/
TEST_F(Daemon_UT, test_readThreadAllocationMade)
{
    // The initial value for preallocateListenerThreads_ is false.
    // PIPC_PREALLOCATE_THREADS not set, the value should remain the default
    daemon.readThreadAllocationMode();
    EXPECT_FALSE(daemon.preallocateListenerThreads_);

    // Unsupported value for the PIPC_PREALLOCATE_THREADS, the value should remain the default
    ASSERT_EQ(setenv("PIPC_PREALLOCATE_THREADS", "INVALID", 1), 0);
    daemon.readThreadAllocationMode();
    EXPECT_FALSE(daemon.preallocateListenerThreads_);

    // Set PIPC_PREALLOCATE_THREADS to ON, the value should be true
    ASSERT_EQ(setenv("PIPC_PREALLOCATE_THREADS", "ON", 1), 0);
    daemon.readThreadAllocationMode();
    EXPECT_TRUE(daemon.preallocateListenerThreads_);

    // Set PIPC_PREALLOCATE_THREADS to OFF, the value should be false
    ASSERT_EQ(setenv("PIPC_PREALLOCATE_THREADS", "OFF", 1), 0);
    daemon.readThreadAllocationMode();
    EXPECT_FALSE(daemon.preallocateListenerThreads_);

    // Reset the environment variable
    ASSERT_EQ(unsetenv("PIPC_PREALLOCATE_THREADS"), 0);
}

/** @test Check that no provider online notification is sent to a user whose process in not connected. */
TEST_F(Daemon_UT, sendProviderOnlineNotification_procsNotConnected)
{
    addTestProcs();
    makeTestProcPair();

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, appId);

    ASSERT_EQ(sdEntry->userProcs.entries_[0].isPending, true);
    ASSERT_EQ(sdEntry->userProcs.entries_[0].isRegistered, true);
    ASSERT_EQ(sdEntry->userProcs.entries_[1].isPending, true);
    ASSERT_EQ(sdEntry->userProcs.entries_[1].isRegistered, true);
    daemon.procSocketRegistry_.entries_[0].procs.p1ConnectionState = ProcEntryPair::ConnectionState::kNotConnected;
    sendStartOfferNotification(daemon, procEntry0, appId, {procEntry2});

    // user0 should still remain in pending.
    // user1 should be updated
    ASSERT_EQ(sdEntry->userProcs.entries_[0].isPending, true);
    ASSERT_EQ(sdEntry->userProcs.entries_[0].isRegistered, true);
    ASSERT_EQ(sdEntry->userProcs.entries_[1].isPending, false);
    ASSERT_EQ(sdEntry->userProcs.entries_[1].isRegistered, true);
}

/** @test Check that no context is saved in case of a loopback connection. */
TEST_F(Daemon_UT, connectProcs_noContext_loopback)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel);
    RegisterUserSettings settings;
    settings.expectedInitialState     = SdEntry::State::kRegistered;
    settings.expectedFinalState       = SdEntry::State::kRegistered;
    settings.expectedNumberOfTrySends = 2;
    sendRegisterUserRequest(daemon, procEntry0, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that no SocketOnlineNotification is sent to connected processes in case tx channel is dirty (daemon
 * perspective) and the context gets saved. */
TEST_F(Daemon_UT, connectProcs_saveContext_txIsDirty)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.txIsDirty            = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);
}

/** @test Check that no SocketOnlineNotification is sent to connected processes in case rx channel is dirty (daemon
 * perspective) and the context gets saved. */
TEST_F(Daemon_UT, connectProcs_saveContext_rxIsDirty)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.rxIsDirty            = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);
}

/** @test Check that process context doesn't get duplicated in case user registers multiple times. */
TEST_F(Daemon_UT, connectProcs_saveContext_AlreadyPresent)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.rxIsDirty            = true;
    // Register the same user multiple times
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);
    settings.initialIsRegistered = true;
    settings.initialIsPending    = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    // Only one context should be saved.
    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);
    EXPECT_EQ(daemon.contexts_.entries_[1].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification works correctly when no context exists for a given proc socket id. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_NoContexts)
{
    addTestProcs();

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);
}

/** @test Check that SocketOfflineCompleteNotification connects the processes correctly in case context is found. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_ProcessContexts_OK)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 2;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState     = SdEntry::State::kRegistered;
    settings.expectedFinalState       = SdEntry::State::kRegistered;
    settings.procPairIndex            = 0;
    settings.rxIsDirty                = true;
    settings.expectedNumberOfTrySends = 2;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).WillOnce(Return(false));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).WillOnce(Return(false));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification fails in case tx channel remains dirty. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_ProcessContexts_TxFlagStillDirty)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.rxIsDirty            = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).WillOnce(Return(true));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel).Times(0);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification fails in case rx channel remains dirty. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_ProcessContexts_RxFlagStillDirty)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.rxIsDirty            = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).WillOnce(Return(false));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).WillOnce(Return(true));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel).Times(0);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification doesn't process the context if an entry becomes unregistered. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_UserUnregistersInMeanTime)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState = SdEntry::State::kRegistered;
    settings.expectedFinalState   = SdEntry::State::kRegistered;
    settings.procPairIndex        = 0;
    settings.rxIsDirty            = true;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    auto stopFindMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StopFindProviderNotification>(appId);
    daemon.receiveSdMessage(procEntry1->socket, stopFindMsg);

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel).Times(0);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification connects the processes correctly in case only p1 was not connected. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_ProcessContexts_P0IsConnected)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 2;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState     = SdEntry::State::kRegistered;
    settings.expectedFinalState       = SdEntry::State::kRegistered;
    settings.procPairIndex            = 0;
    settings.rxIsDirty                = true;
    settings.expectedNumberOfTrySends = 2;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    daemon.contexts_.entries_[0].procSocketEntry->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).WillOnce(Return(false));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel).Times(1);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

/** @test Check that SocketOfflineCompleteNotification connects the processes correctly in case only p0 was not connected. */
TEST_F(Daemon_UT, SocketOfflineCompleteNotification_ProcessContexts_P1IsConnected)
{
    addTestProcs();

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillRepeatedly(Return(ReturnCode::kOk));

    RegisterProviderSettings providerSettings;
    providerSettings.expectedNumberOfTrySends = 2;
    sendRegisterProviderRequest(daemon, procEntry0, appId, 0, providerSettings);

    RegisterUserSettings settings;
    settings.expectedInitialState     = SdEntry::State::kRegistered;
    settings.expectedFinalState       = SdEntry::State::kRegistered;
    settings.procPairIndex            = 0;
    settings.rxIsDirty                = true;
    settings.expectedNumberOfTrySends = 2;
    sendRegisterUserRequest(daemon, procEntry1, appId, settings);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, false);
    EXPECT_EQ(daemon.contexts_.entries_[0].procSocketEntry, &daemon.procSocketRegistry_.entries_[0]);

    daemon.contexts_.entries_[0].procSocketEntry->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;

    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isTxDirty).WillOnce(Return(false));
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetTxChannel).Times(1);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, isRxDirty).Times(0);
    EXPECT_CALL(daemon.procSocketRegistry_.entries_[0].socket, resetRxChannel).Times(0);

    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::SocketOfflineCompleteNotification>(
        static_cast<pipc::ProcSocketId>(0));
    daemon.receiveSdMessage(procEntry0->socket, clientMsg);

    EXPECT_EQ(daemon.contexts_.entries_[0].isFree, true);
}

} // namespace daemon_ut
} // namespace test
