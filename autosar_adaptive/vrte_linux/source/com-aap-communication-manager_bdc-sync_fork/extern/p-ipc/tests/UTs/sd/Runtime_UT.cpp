/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common header
#include "common.hpp"

// Unit under Test
#define private public
#define protected public
#include "Runtime.cpp"
#undef protected
#undef private

using namespace pipc;
using namespace sd;
using namespace rte::mock;
using namespace utils;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
//////////////////////////////////////
/// TODO: Clean up the test itself
//////////////////////////////////////

inline void registerProvider(sd::Runtime& runtime,
                             rte::mock::Mock_IApp& app,
                             const session::ProviderId& appId,
                             transport::Port port = 16,
                             size_t segmentSize   = 0UL)
{
    EXPECT_CALL(app, isProvider).WillOnce(Return(true));
    EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    EXPECT_CALL(app, getPort).WillOnce(Return(port));
    EXPECT_CALL(app, getSegmentSize).WillOnce(Return(segmentSize));
    EXPECT_CALL(runtime.sdSocket_, trySend_).WillOnce([&](const void* msg) {
        auto clientMsg = reinterpret_cast<const transport::Datagram<sd::ClientMsgs::Container>*>(msg);
        auto request   = clientMsg->payload().get<ClientMsgs::RegisterProviderRequest>();
        EXPECT_EQ(request.segmentSize, segmentSize);
        return ReturnCode::kOk;
    });
    EXPECT_CALL(runtime.transactionSignal_, wait);
    EXPECT_CALL(app, init(_));
    runtime.lastRegisterResponse_ = ReturnCode::kOk;

    auto entrySize = runtime.apps_.size_;

    EXPECT_EQ(runtime.apps_.entries_[entrySize].state, sd::AppEntry::RegisterState::kNotRegistered);

    runtime.registerProvider(app);

    EXPECT_EQ(runtime.apps_.entries_[entrySize].state, sd::AppEntry::RegisterState::kRegistered);
}

inline void registerUser(sd::Runtime& runtime,
                         rte::mock::Mock_IApp& app,
                         const session::ProviderId& appId,
                         transport::Port port = 16,
                         size_t segmentSize   = 0UL)
{
    EXPECT_CALL(app, isProvider).WillOnce(Return(false));
    EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    EXPECT_CALL(app, getPort).WillOnce(Return(port));
    EXPECT_CALL(app, getSegmentSize).WillOnce(Return(segmentSize));
    EXPECT_CALL(runtime.sdSocket_, trySend_).WillOnce([&](const void* msg) {
        auto clientMsg = reinterpret_cast<const transport::Datagram<sd::ClientMsgs::Container>*>(msg);
        auto request   = clientMsg->payload().get<ClientMsgs::RegisterUserRequest>();
        EXPECT_EQ(request.segmentSize, segmentSize);
        return ReturnCode::kOk;
    });
    EXPECT_CALL(runtime.transactionSignal_, wait);
    EXPECT_CALL(app, init(_));
    runtime.lastRegisterResponse_ = ReturnCode::kOk;

    auto entrySize = runtime.apps_.size_;

    EXPECT_EQ(runtime.apps_.entries_[entrySize].state, sd::AppEntry::RegisterState::kNotRegistered);

    runtime.registerUser(app);

    EXPECT_EQ(runtime.apps_.entries_[entrySize].state, sd::AppEntry::RegisterState::kRegistered);
}

inline void startOffer(sd::Runtime& runtime, rte::mock::Mock_IApp& app, session::ProviderId& appId)
{
    EXPECT_CALL(app, isProvider).WillOnce(Return(true));
    EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    EXPECT_CALL(runtime.sdSocket_, trySend_);

    runtime.startOffer(app);
}

inline void stopOffer(sd::Runtime& runtime, rte::mock::Mock_IApp& app, session::ProviderId& appId)
{
    EXPECT_CALL(app, isProvider).WillOnce(Return(true));
    EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    EXPECT_CALL(runtime.sdSocket_, trySend_);

    runtime.stopOffer(app);
}

inline void unregisterProvider(sd::Runtime& runtime, rte::mock::Mock_IApp& app, session::ProviderId& appId)
{
    EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    EXPECT_CALL(runtime.sdSocket_, trySend_);

    runtime.unregisterProvider(app);
}

inline void unregisterOnlyUser(sd::Runtime& runtime,
                               rte::mock::Mock_IApp& app,
                               session::ProviderId& appId,
                               bool ignoreGetProviderId = false,
                               size_t segmentSize       = 0UL)
{
    if (!ignoreGetProviderId)
    {
        EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    }

    if (segmentSize > 0UL)
    {
        EXPECT_CALL(app, getPort).WillOnce(Return(16));
        EXPECT_CALL(runtime.sdSocket_, trySend_).Times(2);
    }
    else
    {
        EXPECT_CALL(runtime.sdSocket_, trySend_).Times(1);
    }

    EXPECT_CALL(app, getSegmentSize).WillOnce(Return(segmentSize));

    runtime.unregisterUser(app);
}

// the difference in this function (vs. unregisterOnlyUser) is one less call to send_
// because there will be no StopFindProviderNotification msg sent (still remaining registered users)
inline void unregisterOneOfManyUsers(sd::Runtime& runtime,
                                     rte::mock::Mock_IApp& app,
                                     session::ProviderId& appId,
                                     bool ignoreGetProviderId = false,
                                     size_t segmentSize       = 0UL)
{
    if (!ignoreGetProviderId)
    {
        EXPECT_CALL(app, getProviderId).WillOnce(ReturnRef(appId));
    }

    if (segmentSize > 0UL)
    {
        EXPECT_CALL(app, getPort).WillOnce(Return(16));
        EXPECT_CALL(runtime.sdSocket_, trySend_).Times(1);
    }

    EXPECT_CALL(app, getSegmentSize).WillOnce(Return(segmentSize));

    runtime.unregisterUser(app);
}

inline void sendSocketOnlineNotification(sd::Runtime& runtime,
                                         ProcSocketId socketId,
                                         ConnectionMode connectionMode       = ConnectionMode::kStraight,
                                         ConnectionMode getConnectionModeRet = ConnectionMode::kCrossover)
{
    auto serverMsg
        = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SocketOnlineNotification>(socketId,
                                                                                   static_cast<network::NodeId>(0U),
                                                                                   connectionMode);

    auto* procConnectionEntry = findEntry<sd::ProcConnectionEntry>(runtime.procConnectionsRegistry_, socketId);
    if (procConnectionEntry == runtime.procConnectionsRegistry_.end())
    {
        EXPECT_CALL(procConnectionEntry->socket, connect);
        EXPECT_CALL(procConnectionEntry->listener, start);
    }
    else
    {
        EXPECT_CALL(procConnectionEntry->listener, stop());
        EXPECT_CALL(procConnectionEntry->socket, getConnectionMode).WillOnce(Return(getConnectionModeRet));
        if (connectionMode == getConnectionModeRet)
        {
            EXPECT_CALL(procConnectionEntry->listener, start);
        }
    }
    runtime.receiveSdMessage(runtime.sdSocket_, serverMsg);
}

class Runtime_UT : public ::testing::Test
{
public:
    Runtime_UT()
    {
        // Redirect the mocks for static functions
        proc_reg::mock::MockClient = &procRegClient;
    }

    ~Runtime_UT()
    {
        EXPECT_CALL(dispatcher, unregisterCbk).WillRepeatedly(Return());
        EXPECT_CALL(testRuntime.sdListener_, stop()).WillRepeatedly(Return());
        for (auto& entry : testRuntime.procConnectionsRegistry_)
        {
            EXPECT_CALL(entry.listener, stop()).WillRepeatedly(Return());
        }

        // Skip missing unregistration warnings
        for (auto& entry : testRuntime.apps_)
        {
            entry.state = sd::AppEntry::RegisterState::kNotRegistered;
        }
    }

    /** @brief Mock test app. */
    Mock_IApp testApp;

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;

    /** @brief Mocked proc_reg client. */
    proc_reg::mock::Mock_Client procRegClient;

    /** @brief Mocked(-in) msg dispatcher. */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief Test provider id. */
    session::ProviderId providerId{10, 11, 12};

    /** @brief Test provider port. */
    transport::Port testPort = 16;

    /** @brief Test Runtime. */
    Runtime testRuntime;
};

/** @test Calls to GetInstance. */
TEST_F(Runtime_UT, GetInstance)
{
    // No valid name given
    EXPECT_DEATH(Runtime::GetInstance(nullptr), "");

    // Good case
    // TODO:
    // Need to replace static mockins with ones, that support a constructor hook for expectations
    // or have default expectations upon construction
    //
    // EXPECT_CALL(testRuntime.sdListener_, start);
    // EXPECT_CALL(procRegClient, sendRequest).WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
    //     repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
    //     return ReturnCode::kOk;
    // });
    // EXPECT_CALL(testRuntime.sdSocket_, connect).WillOnce(Return(ReturnCode::kOk));
    // EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kOk));
    // static_cast<void>(Runtime::GetInstance("abc"));
}

/** @test Destructor calls. */
TEST_F(Runtime_UT, Destructor)
{
    // One app is still registered
    {
        Runtime runtime;
        bool created;
        auto entry = runtime.apps_.get(&testApp, created);
        ASSERT_NE(entry, nullptr);
        entry->state = AppEntry::RegisterState::kRegistered;
        EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
        EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
        EXPECT_CALL(runtime.sdListener_, stop()).WillOnce(Return());
    }
}

/** @test Call to getNodeId. */
TEST_F(Runtime_UT, getNodeId)
{
    testRuntime.nodeId_ = 42;
    ASSERT_EQ(testRuntime.getNodeId(), testRuntime.nodeId_);
}

/** @test Call to getProcessId. */
TEST_F(Runtime_UT, getProcessId)
{
    strcpy(testRuntime.processId_, "MyProcess");
    ASSERT_STREQ(testRuntime.getProcessId(), "MyProcess");
}

/** @test Call to getSdSocket. */
TEST_F(Runtime_UT, getSdSocket)
{
    ASSERT_EQ(&testRuntime.getSdSocket(), &testRuntime.sdSocket_);
}

/** @test Call to init, no valid name given. */
TEST_F(Runtime_UT, init_Err_NoName)
{
    EXPECT_DEATH(testRuntime.init(nullptr), "");
}

/** @test Call to init, no valid env variable given. */
TEST_F(Runtime_UT, init_Err_EmptyEnvVariable)
{
    ASSERT_EQ(setenv("PROCESSIDENTIFIER", "", 1), 0);
    EXPECT_DEATH(testRuntime.init(nullptr), "");
    unsetenv("PROCESSIDENTIFIER");
}

/** @test Call to init, daemon not available. */
TEST_F(Runtime_UT, init_Err_DaemonNotAvailable)
{
    Mock::AllowLeak(&procRegClient);
    EXPECT_CALL(procRegClient, sendRequest).WillRepeatedly(Return(ReturnCode::kGeneralError));
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

/** @test Call to init, registration is denied. */
TEST_F(Runtime_UT, init_Err_RegistrationDenied)
{
    Mock::AllowLeak(&procRegClient);
    EXPECT_CALL(procRegClient, sendRequest)
        .Times(AnyNumber())
        .WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
            repMsg.id = proc_reg::ServerMsg::Id::kRegisterDeny;
            return ReturnCode::kGeneralError;
        });
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

/** @test Call to init, cannot connect to SD socket. */
TEST_F(Runtime_UT, init_Err_SocketConnect)
{
    Mock::AllowLeak(&procRegClient);
    Mock::AllowLeak(&testRuntime.sdSocket_);

    EXPECT_CALL(procRegClient, sendRequest)
        .Times(AnyNumber())
        .WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
            repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
            return ReturnCode::kOk;
        });
    EXPECT_CALL(testRuntime.sdSocket_, connect).Times(AnyNumber()).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

/** @test Call to init, cannot register callback. */
TEST_F(Runtime_UT, init_Err_RegisterCbk)
{
    Mock::AllowLeak(&procRegClient);
    Mock::AllowLeak(&testRuntime.sdSocket_);
    Mock::AllowLeak(&dispatcher);

    EXPECT_CALL(procRegClient, sendRequest)
        .Times(AnyNumber())
        .WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
            repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
            return ReturnCode::kOk;
        });
    EXPECT_CALL(testRuntime.sdSocket_, connect).Times(AnyNumber()).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(dispatcher, registerCbk_).Times(AnyNumber()).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

/** @test Call to init, good case - with provided name. */
TEST_F(Runtime_UT, init_Ok_provided_name)
{
    EXPECT_CALL(testRuntime.sdListener_, start);
    EXPECT_CALL(procRegClient, sendRequest).WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
        repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
        return ReturnCode::kOk;
    });
    EXPECT_CALL(testRuntime.sdSocket_, connect).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kOk));
    testRuntime.init("MyProcess");
    EXPECT_EQ(strcmp(testRuntime.getProcessId(), "MyProcess"), 0);
}

/** @test Call to init, good case - with env variable set. */
TEST_F(Runtime_UT, init_Ok_env_variable_set)
{
    EXPECT_CALL(testRuntime.sdListener_, start);
    EXPECT_CALL(procRegClient, sendRequest).WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
        repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
        return ReturnCode::kOk;
    });
    EXPECT_CALL(testRuntime.sdSocket_, connect).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kOk));
    ASSERT_EQ(setenv("PROCESSIDENTIFIER", "EnvVariableId", 1), 0);
    testRuntime.init(nullptr);
    EXPECT_EQ(strcmp(testRuntime.getProcessId(), "EnvVariableId"), 0);
    unsetenv("PROCESSIDENTIFIER");
}

/** @test Call to init, good case - with provided name and env variable set. */
TEST_F(Runtime_UT, init_Ok_provided_name_and_env_variable_set)
{
    EXPECT_CALL(testRuntime.sdListener_, start);
    EXPECT_CALL(procRegClient, sendRequest).WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
        repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
        return ReturnCode::kOk;
    });
    EXPECT_CALL(testRuntime.sdSocket_, connect).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kOk));
    ASSERT_EQ(setenv("PROCESSIDENTIFIER", "IHavePriority", 1), 0);
    testRuntime.init("MyProcess");
    EXPECT_EQ(strcmp(testRuntime.getProcessId(), "IHavePriority"), 0);
    unsetenv("PROCESSIDENTIFIER");
}

/** @test Calls to threadSync(). */
TEST_F(Runtime_UT, threadSync)
{
    // Call thread synchronization with one sd socket and one proc socket
    static_cast<void>(testRuntime.procConnectionsRegistry_.get(42));
    EXPECT_CALL(testRuntime.sdListener_, scheduleCommand_).WillOnce([]() { return true; });
    EXPECT_CALL(testRuntime.procConnectionsRegistry_.begin()->listener, scheduleCommand_).WillOnce([]() {
        return true;
    });
    EXPECT_CALL(testRuntime.threadSyncSignal_, wait);
    testRuntime.threadSync();
    EXPECT_EQ(testRuntime.threadSyncCnt_, 2U);
}

/** @test Calls to sdSync(). */
TEST_F(Runtime_UT, sdSync)
{
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testRuntime.transactionSignal_, wait);
    testRuntime.sdSync();
}

/** @test Calls to ProcessThreadSync. */
TEST_F(Runtime_UT, ProcessThreadSync)
{
    testRuntime.threadSyncCnt_ = 2U;

    Runtime::ProcessThreadSync(&testRuntime);

    EXPECT_CALL(testRuntime.threadSyncSignal_, post);
    Runtime::ProcessThreadSync(&testRuntime);
}

/**
 * @test Check that register provider works correctly.
 *
 */
TEST_F(Runtime_UT, registerProviderOk)
{
    registerProvider(testRuntime, testApp, providerId);
}

/**
 * @test Call registerProvider with a user app.
 */
TEST_F(Runtime_UT, registerProvider_Err_IsNotProvider)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(false));
    ASSERT_EQ(testRuntime.registerProvider(testApp), ReturnCode::kSdInvalidInput);
}

/**
 * @test Call registerProvider with an already registered provider id.
 */
TEST_F(Runtime_UT, registerProvider_Err_AlreadyRegistered)
{
    // Reserve one entry
    auto entry   = testRuntime.apps_.get(&testApp);
    entry->state = AppEntry::RegisterState::kRegistered;

    EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    ASSERT_EQ(testRuntime.registerProvider(testApp), ReturnCode::kSdAlreadyRegistered);
}

/**
 * @test Check that register user works correctly.
 *
 */
TEST_F(Runtime_UT, registerUserOk)
{
    registerUser(testRuntime, testApp, providerId);
}

/**
 * @test Call registerUser with a user app.
 */
TEST_F(Runtime_UT, registerUser_Err_IsNotUser)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
    ASSERT_EQ(testRuntime.registerUser(testApp), ReturnCode::kSdInvalidInput);
}

/**
 * @test Call registerUser with an already registered provider id.
 */
TEST_F(Runtime_UT, registerUser_Err_AlreadyRegistered)
{
    // Reserve one entry
    auto entry   = testRuntime.apps_.get(&testApp);
    entry->state = AppEntry::RegisterState::kRegistered;

    EXPECT_CALL(testApp, isProvider).WillOnce(Return(false));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    ASSERT_EQ(testRuntime.registerUser(testApp), ReturnCode::kSdAlreadyRegistered);
}

/**
 * @test Check that start offer works correctly.
 *
 */
TEST_F(Runtime_UT, startOfferOk)
{
    registerProvider(testRuntime, testApp, providerId);
    startOffer(testRuntime, testApp, providerId);
}

/**
 * @test Call to startOffer with a non-existing app.
 */
TEST_F(Runtime_UT, startOffer_InvalidApp)
{
    testRuntime.startOffer(testApp);
}

/**
 * @test Check that stop offer works correctly.
 *
 */
TEST_F(Runtime_UT, stopOfferOk)
{
    registerProvider(testRuntime, testApp, providerId);
    stopOffer(testRuntime, testApp, providerId);
}

/**
 * @test Call to startOffer with a non-existing app.
 */
TEST_F(Runtime_UT, stopOffer_InvalidApp)
{
    testRuntime.stopOffer(testApp);
}

/**
 * @test Check that unregister provider works correctly.
 *
 */
TEST_F(Runtime_UT, unregisterProviderOk)
{
    registerProvider(testRuntime, testApp, providerId);
    unregisterProvider(testRuntime, testApp, providerId);
}

/**
 * @test Call to unregisterProvider with invalid app.
 *
 */
TEST_F(Runtime_UT, unregisterProvider_Err_InvalidApp)
{
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    testRuntime.unregisterProvider(testApp);
}

/**
 * @test Check that unregister user works correctly.
 *
 */
TEST_F(Runtime_UT, unregisterUserOk)
{
    registerUser(testRuntime, testApp, providerId);
    unregisterOnlyUser(testRuntime, testApp, providerId);
}

/**
 * @test Call to unregisterUser with invalid app.
 *
 */
TEST_F(Runtime_UT, unregisterUser_Err_InvalidApp)
{
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    testRuntime.unregisterUser(testApp);
}

/**
 * @test Check that multiple provider and user registers works correctly.
 *
 */
TEST_F(Runtime_UT, registerMultipleProviderUserAndUnregister)
{
    Mock_IApp provider1;
    Mock_IApp provider2;
    Mock_IApp provider3;
    Mock_IApp provider4;
    Mock_IApp provider5;

    Mock_IApp user1;
    Mock_IApp user2;
    Mock_IApp user3;
    Mock_IApp user4;
    Mock_IApp user5;

    session::ProviderId provider1Id{10, 11, 12};
    session::ProviderId provider2Id{10, 11, 13};
    session::ProviderId provider3Id{10, 11, 14};
    session::ProviderId provider4Id{10, 11, 15};
    session::ProviderId provider5Id{10, 11, 16};

    // Register All
    registerProvider(testRuntime, provider1, provider1Id);
    registerProvider(testRuntime, provider2, provider2Id);
    registerProvider(testRuntime, provider3, provider3Id);
    registerProvider(testRuntime, provider4, provider4Id);
    registerProvider(testRuntime, provider5, provider5Id, testPort, 0x1FFFFFFFFUL);

    registerUser(testRuntime, user1, provider1Id);
    registerUser(testRuntime, user2, provider2Id);
    registerUser(testRuntime, user3, provider3Id);
    registerUser(testRuntime, user4, provider4Id, testPort, 0x1FFFFFFFFUL);
    registerUser(testRuntime, user5, provider5Id);

    // Unregister All
    unregisterProvider(testRuntime, provider1, provider1Id);
    unregisterProvider(testRuntime, provider2, provider2Id);
    unregisterProvider(testRuntime, provider3, provider3Id);
    unregisterProvider(testRuntime, provider4, provider4Id);
    unregisterProvider(testRuntime, provider5, provider5Id);

    EXPECT_CALL(user1, getProviderId).WillRepeatedly(ReturnRef(provider1Id));
    EXPECT_CALL(user2, getProviderId).WillRepeatedly(ReturnRef(provider2Id));
    EXPECT_CALL(user3, getProviderId).WillRepeatedly(ReturnRef(provider3Id));
    EXPECT_CALL(user4, getProviderId).WillRepeatedly(ReturnRef(provider4Id));
    EXPECT_CALL(user5, getProviderId).WillRepeatedly(ReturnRef(provider5Id));

    EXPECT_CALL(user1, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user2, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user3, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user4, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user5, isProvider).WillRepeatedly(Return(false));

    unregisterOnlyUser(testRuntime, user1, provider1Id, true);
    unregisterOnlyUser(testRuntime, user2, provider2Id, true);
    unregisterOnlyUser(testRuntime, user3, provider3Id, true);
    unregisterOnlyUser(testRuntime, user4, provider4Id, true);
    unregisterOnlyUser(testRuntime, user5, provider5Id, true);
}

/**
 * @test Receive a Sd message from an invalid socket.
 */
TEST_F(Runtime_UT, receiveSdMessageInvalidSocket)
{
    transport::Datagram<sd::ServerMsgs::Container> serverMsg;

    network::Socket invalidSocket;
    Runtime::ReceiveSdMessage(testRuntime, invalidSocket, &serverMsg);
}

/**
 * @test Receive a Sd message with an invalid index.
 */
TEST_F(Runtime_UT, receiveSdMessage_Err_InvalidIndex)
{
    transport::Datagram<sd::ServerMsgs::Container> serverMsg;
    serverMsg.payload().idx_ = 100;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that RegisterProviderReply works correctly.
 */
TEST_F(Runtime_UT, receiveRegisterProviderReply)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::RegisterProviderReply>(providerId, ReturnCode::kOk);

    EXPECT_CALL(testRuntime.transactionSignal_, post);
    testRuntime.lastRegisterResponse_ = ReturnCode::kSdAlreadyRegistered;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);

    EXPECT_EQ(testRuntime.lastRegisterResponse_, ReturnCode::kOk);
}

/**
 * @test Check that RegisterUserReply works correctly.
 */
TEST_F(Runtime_UT, receiveRegisterUserReply)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::RegisterUserReply>(providerId, ReturnCode::kOk);

    EXPECT_CALL(testRuntime.transactionSignal_, post);
    testRuntime.lastRegisterResponse_ = ReturnCode::kSdAlreadyRegistered;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);

    EXPECT_EQ(testRuntime.lastRegisterResponse_, ReturnCode::kOk);
}

/**
 * @test Check that receiveProviderOnlineNotification works correctly.
 */
TEST_F(Runtime_UT, receiveProviderOnlineNotification)
{
    registerUser(testRuntime, testApp, providerId);
    sendSocketOnlineNotification(testRuntime, 0);

    EXPECT_CALL(testApp, getProviderId).WillRepeatedly(ReturnRef(providerId));
    EXPECT_CALL(testApp, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(testApp, onProviderOnline(_, testPort));

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOnlineNotification>(providerId,
                                                                                            testPort,
                                                                                            static_cast<ProcSocketId>(
                                                                                                0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveProviderOnlineNotification works correctly with unknown socket.
 *
 */
TEST_F(Runtime_UT, receiveProviderOnlineNotificationUnknownSocket)
{
    registerUser(testRuntime, testApp, providerId);
    sendSocketOnlineNotification(testRuntime, 0);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOnlineNotification>(providerId,
                                                                                            testPort,
                                                                                            static_cast<ProcSocketId>(
                                                                                                1U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveProviderOnlineNotification works correctly with different Users registered.
 *
 */
TEST_F(Runtime_UT, receiveProviderOnlineNotificationToDifferentUsers)
{
    Mock_IApp user1;
    Mock_IApp user2;

    session::ProviderId provider1Id{10, 11, 12};
    session::ProviderId provider2Id{10, 11, 13};

    registerUser(testRuntime, user1, provider1Id);
    registerUser(testRuntime, user2, provider2Id);
    sendSocketOnlineNotification(testRuntime, 0);

    EXPECT_CALL(user1, getProviderId).WillRepeatedly(ReturnRef(provider1Id));
    EXPECT_CALL(user1, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user1, onProviderOnline(_, testPort)).Times(1);

    EXPECT_CALL(user2, getProviderId).WillRepeatedly(ReturnRef(provider2Id));
    EXPECT_CALL(user2, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user2, onProviderOnline(_, _)).Times(0);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOnlineNotification>(providerId,
                                                                                            testPort,
                                                                                            static_cast<ProcSocketId>(
                                                                                                0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveProviderOfflineNotification works correctly.
 *
 */
TEST_F(Runtime_UT, receiveProviderOfflineNotification)
{
    registerUser(testRuntime, testApp, providerId);

    EXPECT_CALL(testApp, getProviderId).WillRepeatedly(ReturnRef(providerId));
    EXPECT_CALL(testApp, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(testApp, onProviderOffline());

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOfflineNotification>(providerId);

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveProviderOfflineNotification works correctly with different Users registered.
 *
 */
TEST_F(Runtime_UT, receiveProviderOfflineNotificationToSelectUser)
{
    Mock_IApp user1;
    Mock_IApp user2;

    session::ProviderId provider1Id{10, 11, 12};
    session::ProviderId provider2Id{10, 11, 13};

    registerUser(testRuntime, user1, provider1Id);
    registerUser(testRuntime, user2, provider2Id);

    EXPECT_CALL(user1, getProviderId).WillRepeatedly(ReturnRef(provider1Id));
    EXPECT_CALL(user1, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user1, onProviderOffline()).Times(1);

    EXPECT_CALL(user2, getProviderId).WillRepeatedly(ReturnRef(provider2Id));
    EXPECT_CALL(user2, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user2, onProviderOffline()).Times(0);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOfflineNotification>(provider1Id);

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveSocketOnlineNotification works correctly.
 *
 */
TEST_F(Runtime_UT, receiveSocketOnlineNotification)
{
    sendSocketOnlineNotification(testRuntime, 0);
}

/**
 * @test Check that receiveSocketOnlineNotification works correctly in case of error cases.
 *
 */
TEST_F(Runtime_UT, receiveSocketOnlineNotificationFail)
{
    sendSocketOnlineNotification(testRuntime, 0);

    // Socket connection will fail because crossover and getConnectionMode does not match
    sendSocketOnlineNotification(testRuntime, 0);
}

/**
 * @test Check that receiveSocketOfflineNotification works correctly.
 *
 */
TEST_F(Runtime_UT, receiveSocketOfflineNotification)
{
    registerUser(testRuntime, testApp, providerId);
    sendSocketOnlineNotification(testRuntime, 0);

    EXPECT_CALL(testApp, getProviderId).WillRepeatedly(ReturnRef(providerId));
    EXPECT_CALL(testApp, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(testApp, onSocketOffline(_));

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveSocketOfflineNotification works correctly with an unknown socket.
 *
 */
TEST_F(Runtime_UT, receiveSocketOfflineNotificationUnknownSocket)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Check that receiveSocketOfflineNotification works correctly for unregistered users.
 *
 */
TEST_F(Runtime_UT, receiveSocketOfflineNotificationUserNotRegistered)
{
    registerUser(testRuntime, testApp, providerId);
    sendSocketOnlineNotification(testRuntime, 0);
    unregisterOnlyUser(testRuntime, testApp, providerId);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

/**
 * @test Receive a SyncAcknowledge message.
 */
TEST_F(Runtime_UT, receiveSyncAcknowledge)
{
    EXPECT_CALL(testRuntime.transactionSignal_, post);
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>();
    testRuntime.ReceiveSdMessage(testRuntime, testRuntime.sdSocket_, &serverMsg);
}

/**
 * @test Check that UnregisterUserNotification is sent to unregister users.
 *
 */
TEST_F(Runtime_UT, UnregisterUserNotification_OneUserRegistered)
{
    registerUser(testRuntime, testApp, providerId, testPort, 50);
    sendSocketOnlineNotification(testRuntime, 0);
    unregisterOnlyUser(testRuntime, testApp, providerId, false, 50);
}

/**
 * @test unregister user but still existing more (don't send StopFindProviderNotification).
 *
 */
TEST_F(Runtime_UT, UnregisterUserNotification_TwoUserRegistered)
{
    Mock_IApp user1;
    Mock_IApp user2;

    registerUser(testRuntime, user1, providerId, testPort, 50);
    registerUser(testRuntime, user2, providerId, testPort, 50);

    sendSocketOnlineNotification(testRuntime, 0);

    // calling unregisterUser() will loop the remaining users and compare their ProviderId (here user2)
    EXPECT_CALL(user2, getProviderId).WillOnce(ReturnRef(providerId));
    EXPECT_CALL(user2, isProvider).WillOnce(Return(false));
    unregisterOneOfManyUsers(testRuntime, user1, providerId, false, 50);
}

/**
 * @test Call to send returns some error.
 */
TEST_F(Runtime_UT, send_Err)
{
    Mock::AllowLeak(&testRuntime.sdSocket_);
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).Times(AnyNumber()).WillOnce(Return(ReturnCode::kGeneralError));

    transport::Datagram<sd::ClientMsg> clientMsg;
    EXPECT_DEATH(testRuntime.send(clientMsg), "");
}

} // namespace sd_ut
} // namespace test
