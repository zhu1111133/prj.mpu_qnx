//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
// clang-format off
/// @defgroup Runtime_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Runtime_UT
///     :id: TS_UT_Runtime
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Design**
///         The main scope of this test is to check the SD Runtime class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is applicable, please see extended rationale below.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of sd Runtime class are tested.
///
///     **Extended test techniques rationale**
///
///         - void registerProvider(sd::Runtime& runtime, rte::mock::Mock\_IApp, const session::ProviderId& appId, unint32\_t expectedIndexInRegistry, ReturnCode responseCode, transport::Port port = 16, size\_t segmentSize = 0UL) helper function that does the following
///             - mock app.isProvider() to return true once
///             - mock app.getProviderId() to return reference to appId 
///             - mock app.getPort() to return port
///             - mock app.getSegmentSize() to return segment size
///             - mock runtime.sdSocket\_.trySend(const void\* msg) to convert the message to transport::Datagram\<sd::ClientMsgs::Container\> and register provider request
///               then return kOk
///             - expect call of runtime.transaction\_.wait()
///             - set runtime.lastRegisterResponse\_ to responseCode
///             - if responseCode is kOk then:
///                 - expect call of app.init()
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///                 - call runtime.registerProvider(app)
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kUsed
///
///             - if responseCode is different than kOk
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///                 - call runtime.registerProvider(app)
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///
///         - void registerUser(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, const session::ProviderId& appId, uint32\_t expectedIndexInRegistry, ReturnCode responseCode, transport::Port port = 16, size\_t segmentSize = 0UL) helper function that does the following
///             - mock app.isProvider() to return false once
///             - mock app.getProviderId() to return reference to appId 
///             - mock app.getPort() to return port
///             - mock app.getSegmentSize() to return segment size
///             - mock runtime.sdSocket\_.trySend(const void\* msg) to convert the message to transport::Datagram\<sd::ClientMsgs::Container\> and register provider request
///               then return kOk
///             - expect call of runtime.transaction\_.wait()
///             - set runtime.lastRegisterResponse\_ to responseCode
///             - if responseCode is kOk then:
///                 - expect call of app.init()
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///                 - call runtime.registerUser(app)
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kUsed
///
///             - if responseCode is different than kOk
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///                 - call runtime.registerUser(app)
///                 - check the the runtime.apps.\_entries[expectedIndexInRegistry].state is kFree
///
///         - void startOffer(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, session::ProviderId& appId) helper function that does the following
///             - mock app.isProvider() to return true once
///             - mock app.getProvider() to return reference to appId
///             - expect call runtime.sdSocket\_.trySend\_()
///             - call runtime.startOffer(app)
///
///         - void stopOffer(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, session::ProviderId& appId) helper function that does the following
///             - mock app.isProvider() to return true once
///             - mock app.getProviderId() to return reference to appId
///             - expect call runtime.sdSocket\_.trySend\_()
///             - call runtime.stopOffer(app)
///
///         - void unregisterProvider(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, session::ProviderId& appId) helper function that does the following
///             - mock app.getProviderId() to return reference to appId
///             - expect call runtime.sdSocket\_.trySend\_()
///             - call runtime.unregisterProvider()
///
///         - void unregisterOnlyUser(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, session::ProviderId& appId, bool ignoreGetProviderId = false, size\_t segmentSize = 0UL) helper function that does the following
///             - if ignoreGetProviderId is false then mock app.getProviderId() to return reference to appId
///             - if segmentSize \> 0UL then:
///                 - mock app.getPort() to return 16
///                 - expect two calls of runtime.sdSocket\_.trySend\_()
///
///             - else expect single call of runtime.sdSocket\_.trySend\_()
///             - mock app.getSegmentSize() to return segmentSize
///             - call runtime.unregisterUser(app)
///
///         - void unregisterOneOfManyUsers(sd::Runtime& runtime, rte::mock::Mock\_IApp& app, session::ProviderId& appId, bool ignoreGetProviderId = false, size\_t segmentSize = 0UL) helper function that does the following
///             - if ignoreGetProviderId is false then mock app.getProviderId() to return reference to appId
///             - if segmentSize \> 0UL then:
///                 - mock app.getPort() to return 16
///                 - expect call of runtime.sdSocket\_.trySend\_()
///
///             - mock app.getSegmentSize() to return segmentSize()
///             - call runtime.unregisterUser(app)
///
///         - void sendSocketOnlineNotification(sd::Runtime& runtime, ProcSocketId socketId, ConnectionMode connectionMode = ConnectionMode::kStraight, ConnectionMode getConnectionModeRet = ConnectionMode::kCrossover) helper function that does the following
///             - declare and initialize auto socketPeerUID to uid\_t 132
///             - declare and initialize auto serverMsg to sd::ServerMsgs::CreateDatagram\<sd::ServerMsgs::SocketOnlineNotification\>(socketPeerUID, socketId, static\_cast\<network::NodeId\>(0U), connectionMode)
///             - declare and initialize auto\* procConnectionEntry to findEntry\<sd::ProcConnectionEntry\>(runtime.procConnectionsRegistry\_, socketId)
///             - if procConnectionEntry is equal to runtime.procConnectionsRegistry\_.end() then:
///                 - expect call procConnection->socket.connect()
///                 - expect call procConnection->socket.setPeerUID(socketPeerUID)
///                 - expect call procConnection->listener.start()
///
///             - else
///                 - expect call procConnection->listener.stop()
///                 - mock call of procConnection->socket.getConnectionMode() to return getConnectionModeRet once
///                 - if connectionMode is equal to getConnectionModeRet then expect call of procConnectionEntry->listener.start()
///
///             - call runtime.receiveSdMessage(runtime.sdSocket\_, serverMsg)
///
///         - Runtime& pipc::sd::Runtime::GetInstance(const char\* name = nullptr)
///             - equivalence classes testing: applicable, valid and not valid values tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, *GetInstance* is a public function of the Runtime class and it is tested
///
///         - char\* pipc::sd::Runtime::getProcessId()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - network::Socket& pipc::sd::Runtime::getSdSocket()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::threadSync()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::sdSync(bool ignoreFillLevel = false)
///             - equivalence classes testing: not applicable, default value used
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - ReturnCode pipc::sd::Runtime::registerProvider(rte::IApp& app)
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered and standard use case)
///             - boundary testing: applicable, tested registering provider when registry is full
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - ReturnCode pipc::sd::Runtime::registerUser(rte::IApp& app)
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered and standard use case)
///             - boundary testing: applicable, tested registering user when registry is full
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::startOffer(rte::IApp& app)
///             - equivalence classes testing: applicable, tested with user app, provider app, registered provider app
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::stopOffer(rte::IApp& app)
///             - equivalence classes testing: applicable, tested with user app, provider app, registered provider app
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::unregisterProvider(rte::IApp& app)
///             - equivalence classes testing: applicable, tested in different scenarios (app is registered, app is not registered, app is a user)
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::unregisterUser(rte::IApp& app)
///             - equivalence classes testing: applicable, tested in different scenarios (app is registered, app is not registered, app is a provider)
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///         - void pipc::sd::Runtime::init(const char\* name)
///             - equivalence classes testing: applicable, valid, not valid values tested and combinations of provided name and env variable
///             - boundary testing: applicable, nullptr, empty env variable and exceeding max length name for parameter and env variable
///             - interface testing: not applicable, this is a private function of the Runtime class
///
///         - void pipc::sd::Runtime::ProcessThreadSync(Runtime\* obj)
///             - equivalence classes testing: applicable, valid Runtime obj and nullptr used as parameters
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: not applicable, this is a private function of the Runtime class
///
///         - void pipc::sd::Runtime::ReceiveSdMessage(Runtime& obj, network::Socket& socket, transport::Datagram\<ServerMsgs::Container\>& msg)
///             - equivalence classes testing: applicable, valid and invalid values used as socket
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: not applicable, this is a private function of the Runtime class
///
///         - void pipc::sd::Runtime::receiveSdMessage(network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg)
///             - equivalence classes testing: applicable, valid and invalid values used as serverMsg index
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: not applicable, this is a private function of the Runtime class
///
///         - void pipc::sd::Runtime::send(T& msg)
///
///         - void pipc::sd::Runtime::setConnectionThreadPoolSize(uint8_t threadPoolSize)
///             - equivalence classes testing: applicable, tested in different scenarios (threadPoolSize is 0, threadPoolSize is bigger than 0)
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Runtime class and it is tested
///
///     .. doxygengroup:: Runtime_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
inline void registerProvider(sd::Runtime& runtime,
                             rte::mock::Mock_IApp& app,
                             const session::ProviderId& appId,
                             uint32_t expectedIndexInRegistry,
                             ReturnCode responseCode,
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
    runtime.lastRegisterResponse_ = responseCode;

    if (responseCode == ReturnCode::kOk)
    {
        EXPECT_CALL(app, init(_));
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
        runtime.registerProvider(app);
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kUsed);
    }
    else
    {
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
        runtime.registerProvider(app);
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
    }
}

inline void registerUser(sd::Runtime& runtime,
                         rte::mock::Mock_IApp& app,
                         const session::ProviderId& appId,
                         uint32_t expectedIndexInRegistry,
                         ReturnCode responseCode,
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
    runtime.lastRegisterResponse_ = responseCode;

    if (responseCode == ReturnCode::kOk)
    {
        EXPECT_CALL(app, init(_));
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
        runtime.registerUser(app);
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kUsed);
    }
    else
    {
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
        runtime.registerUser(app);
        EXPECT_EQ(runtime.apps_.entries_[expectedIndexInRegistry].state, sd::AppEntry::EntryState::kFree);
    }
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

// the difference in this function (vs. unregisterOnlyUser) is one less call to trySend_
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
    auto socketPeerUID = static_cast<uid_t>(123);
    auto serverMsg
        = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SocketOnlineNotification>(socketPeerUID,
                                                                                   socketId,
                                                                                   static_cast<network::NodeId>(0U),
                                                                                   connectionMode);

    auto* procConnectionEntry = findEntry<sd::ProcConnectionEntry>(runtime.procConnectionsRegistry_, socketId);
    if (procConnectionEntry == runtime.procConnectionsRegistry_.end())
    {
        EXPECT_CALL(procConnectionEntry->socket, connect);
        EXPECT_CALL(procConnectionEntry->socket, setPeerUID(socketPeerUID));
        EXPECT_CALL(procConnectionEntry->listener, init);
        EXPECT_CALL(runtime.procConnectionsRegistry_.threadPool_, assignThreadToExecute).WillOnce(Return(true));
    }
    else
    {
        EXPECT_CALL(procConnectionEntry->listener, stop());
        EXPECT_CALL(procConnectionEntry->socket, getConnectionMode).WillOnce(Return(getConnectionModeRet));
        if (connectionMode == getConnectionModeRet)
        {
            EXPECT_CALL(procConnectionEntry->listener, init);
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
        proc_reg::mock::MockClient           = &procRegClient;
        utils::mock::CallExitInCriticalError = true;
        utils::mock::ErrorHandler            = nullptr;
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
            entry.state = sd::AppEntry::EntryState::kFree;
        }
    }

    /** @brief Mock test app. */
    Mock_IApp testApp;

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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetInstance test with invalid name**
///
/// **Test Steps**
///     #. Call Runtime::GetInstance(nullptr).
///
/// **Expected Result**
///     #. Call of Runtime::GetInstance(nullptr) produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, GetInstance)
{
    // No valid name given
    EXPECT_DEATH(Runtime::GetInstance(nullptr), "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to GetInstance with provided name.**
///
/// **Test Steps**
///     #. Set Mock sendRequest for setting RegisterAck correctly.
///     #. Set Mock registerCbk for returning ReturnCode::kOk.
///     #. Calls to GetInstance with provided name(and GetInstance calls to sdListener start).
///     #. Do sdListener stop.
///
/// **Expected Result**
///     #. Return Code is ReturnCode::kOk.
///     #. Return Code is ReturnCode::kOk.
///     #. GetInstance returns Reference of Runtime.
///     #. sdListener stop succeed.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, GetInstanceOk)
{
    // Check GetInstance
    EXPECT_CALL(procRegClient, sendRequest).WillOnce([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
        repMsg.id = proc_reg::ServerMsg::Id::kRegisterAck;
        return ReturnCode::kOk;
    });
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(ReturnCode::kOk));

    Runtime& testGetInstance = testRuntime.GetInstance("MyProcess");
    EXPECT_CALL(testGetInstance.sdListener_, stop()).WillOnce(Return());
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime destructor**
///
/// **Test Steps**
///     #. One app is still registered.
///     #. Declare Runtime runtime.
///     #. Declare and initialize auto entry to be the test app.
///     #. Assert that the entry is not nullptr (test app is still registered).
///     #. Mock testApp.isProvider() to return true once.
///     #. Mock testApp.getProviderId() to return a reference to providerId once.
///     #. Do sdListener stop.
///
/// **Expected Result**
///     #. Test passes and the runtime destructor behaves as described above in test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, Destructor)
{
    // One app is still registered
    {
        Runtime runtime;
        auto entry = runtime.apps_.get(&testApp);
        ASSERT_NE(entry, nullptr);
        EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
        EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
        EXPECT_CALL(runtime.sdListener_, stop()).WillOnce(Return());
    }
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime getNodeId**
///
/// **Tests Steps**
///     #. Set the testRuntime nodeId to 42.
///     #. Call testRuntime.getNodeId().
///
/// **Expected Result**
///     #. Expect that the returned value is the same as the one that was set above.
///     #. Test passes and getNodeId() behaves as described above in test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, getNodeId)
{
    testRuntime.nodeId_ = 42;
    ASSERT_EQ(testRuntime.getNodeId(), testRuntime.nodeId_);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime getProcessId**
///
/// **Test Steps**
///     #. Set the testRuntime processId to \"MyProcess\".
///     #. Call testRuntime.getProcessId().
///
/// **Expected Result**
///     #. Expect that the returned value is the same as the one that was set above.
///     #. Test passes and getProcessId() behaves as described above in test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, getProcessId)
{
    strcpy(testRuntime.processId_, "MyProcess");
    ASSERT_STREQ(testRuntime.getProcessId(), "MyProcess");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime getSdSocket**
///
/// **Test Steps**
///     #. Call testRuntime.getSdSocket().
///
/// **Expected Result**
///     #. Expect that the returned value is the same as the internal testRuntime.SdSocket\_ value.
///     #. Test passes and getSdSocket() behaves as described above in test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, getSdSocket)
{
    ASSERT_EQ(&testRuntime.getSdSocket(), &testRuntime.sdSocket_);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call operator for casting from SdSocket to TISocket.**
///
/// **Test Steps**
///     #. Call operator for casting from SdSocket to TISocket.
///     #. Call trySend of TISocket.
///
/// **Expected Result**
///     #. Cast succeed.
///     #. Return Code is ReturnCode::kOk.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, operator_cast_from_SdSocket_to_TISocket)
{
    network::TISocket<SdSocket>& tiSocket = static_cast<network::TISocket<SdSocket>&>(testRuntime.sdSocket_);
    ASSERT_EQ(tiSocket.trySend(proc_reg::ServerMsg::Id::kRegisterAck), ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with nullptr parameter**
///
/// **Test Steps**
///     #. Call testRuntime.init(nullptr).
///
/// **Expected Result**
///     #. Call of Runtime::init(nullptr) produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err_NoName)
{
    EXPECT_DEATH(testRuntime.init(nullptr), "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with name length exceeding maximum length allowed (128)**
///
/// **Test Steps**
///     #. Call testRuntime.init() with a value that exceeds the maximum length allowed (128).
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err_Exceeding_Max_Length_Name)
{
    EXPECT_DEATH(testRuntime.init("MyProcessABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVW"
                                  "XYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ"),
                 "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with empty env variable**
///
/// **Test Steps**
///     #. Set PROCESSIDENTIFIER env variable to an empty value.
///     #. Assert that the setting was successful.
///     #. Call testRuntime.init(nullptr).
///     #. Unset PROCESSIDENTIFIER env variable.
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err_EmptyEnvVariable)
{
    ASSERT_EQ(setenv("PROCESSIDENTIFIER", "", 1), 0);
    EXPECT_DEATH(testRuntime.init(nullptr), "");
    unsetenv("PROCESSIDENTIFIER");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with env variable name length exceeding maximum length allowed (128)**
///
/// **Test Steps**
///     #. Set PROCCESSIDENTIFIER env variable to a value that exceeds the maximum length allowed.
///     #. Assert that the setting was successful.
///     #. Call testRuntime.init(nullptr).
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err__Max_Length_EmptyEnvVariable)
{
    ASSERT_EQ(setenv("PROCESSIDENTIFIER",
                     "MyProcessABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJ"
                     "KLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ",
                     1),
              0);
    EXPECT_DEATH(testRuntime.init(nullptr), "");
    unsetenv("PROCESSIDENTIFIER");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init while daemon is not available**
///
/// **Test Steps**
///     #. Set AllowLeak for procRegClient.
///     #. Mock procRegClient.sendRequest() to repeatedly return kGeneralError.
///     #. Call testRuntime.init("MyProcess").
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err_DaemonNotAvailable)
{
    Mock::AllowLeak(&procRegClient);
    EXPECT_CALL(procRegClient, sendRequest).WillRepeatedly(Return(ReturnCode::kGeneralError));
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init when registration is denied**
///
/// **Test Steps**
///     #. Set AllowLeak for procRegClient.
///     #. Mock procRegClient.sendRequest to set the server message response id to kRegisterDeny and return kOk.
///     #. Call testRuntime.init("MyProcess").
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, init_Err_RegistrationDenied)
{
    Mock::AllowLeak(&procRegClient);
    EXPECT_CALL(procRegClient, sendRequest)
        .Times(AnyNumber())
        .WillRepeatedly([](const proc_reg::ClientMsg&, proc_reg::ServerMsg& repMsg) {
            repMsg.id = proc_reg::ServerMsg::Id::kRegisterDeny;
            return ReturnCode::kOk;
        });
    EXPECT_DEATH(testRuntime.init("MyProcess"), "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with error at sdSocket connect**
///
/// **Test Steps**
///     #. Set AllowLeak for procRegClient and testRuntime.sdSocket\_.
///     #. Mock procRegClient.sendRequest() to set the server message response id to kRegisterAck and return kOk.
///     #. Mock testRuntime.sdSocket\_.connect() to return kGeneralError once.
///     #. Call testRuntime.init("MyProcess").
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with error at registerCbk**
///
/// **Test Steps**
///     #. Set AllowLeak for procRegClient, testRuntime.sdSocket\_ and dispatcher.
///     #. Mock procRegClient.sendRequest() to set the server message response id to kRegisterAck and return kOk.
///     #. Mock testRuntime.sdSocket\_.connect() to return kOk.
///     #. Mock dispatcher.registerCbk\_() to return kGeneralError.
///     #. Call testRuntime.init("MyProcess").
///
/// **Expected Result**
///     #. Call of Runtime::init() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with valid provided name**
///
/// **Test Steps**
///     #. Expect call of testRuntime.sdListener\_.start().
///     #. Mock procRegClient.sendRequest() to set the server message response id to kRegisterAck and return kOk.
///     #. Mock testRuntime.sdSocket\_.connect() to return kOk.
///     #. Mock dispatcher.registerCbk\_() to return kOk.
///     #. Call testRuntime.init("MyProcess").
///     #. Expect that the call was successful by calling testRuntime.getProcessId() and comparing the returned value to the one that was used when initializing.
///
/// **Expected Result**
///     #. Call of Runtime::init() was successful and the behaviour is the expected one described above in test steps.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with valid env name**
///
/// **Test Steps**
///     #. Expect call of testRuntime.sdListener\_.start().
///     #. Mock procRegClient.sendRequest() to set the server message response id to kRegisterAck and return kOk.
///     #. Mock testRuntime.sdSocket\_.connect() to return kOk.
///     #. Mock dispatcher.registerCbk\_() to return kOk.
///     #. Set PROCESSIDENTIFIER env variable to EnvVariableId.
///     #. Call testRuntime.init(nullptr).
///     #. Expect that the call was successful by calling testRuntime.getProcessId() and comparing the returned value to the one that was used when initializing.
///     #. Unset PROCESSIDENTIFIER env variable.
///
/// **Expected Result**
///     #. Call of Runtime::init() was successful and the behaviour is the expected one described above in test steps.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime init with valid provided name and env name**
///
/// **Test Steps**
///     #. Expect call of testRuntime.sdListener\_.start().
///     #. Mock procRegClient.sendRequest() to set the server message response id to kRegisterAck and return kOk.
///     #. Mock testRuntime.sdSocket\_.connect() to return kOk.
///     #. Mock dispatcher.registerCbk\_() to return kOk.
///     #. Set PROCESSIDENTIFIER env variable to IHavePriority.
///     #. Call testRuntime.init("MyProcess").
///     #. Expect that the call was successful by calling testRuntime.getProcessId() and comparing the returned value to the one that was set using the env variable
///        because the env variable has priority over the provided name.
///     #. Unset PROCESSIDENTIFIER env variable.
///
/// **Expected Result**
///     #. Call of Runtime::init() was successful and the behaviour is the expected one described above in test steps.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime threadSync**
///
/// **Test Steps**
///     #. Create a new entry in the procConnectionRegistry that has the key set to 42.
///     #. Mock testRuntime.sdListener\_.scheduleCommand\_() to return true once.
///     #. Mock testRuntime.procConnectionsRegistry\_.begin()->listener.scheduleCommand\_() to return true once.
///     #. Expect call of testRuntime.threadSyncSignal\_().
///     #. Call testRuntime.threadSync().
///     #. Assert that the call was successful by checking that the testRuntime.threadSyncCnt\_ is 2U.
///
/// **Expected Result**
///     #. Runtime threadSync() executes successfully and behave as described in the test spec above.
///
/// @endverbatim
// clang-format on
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Runtime sdSync**
///
/// **Test Steps**
///     #. Mock testRuntime.sdSocket\_.isHalfFull() to return true once, this is used in sdSync().
///     #. Mock testRuntime.sdSocket\_.trySend() to return kOk once.
///     #. Expect call of testRuntime.transactionSignal\_.wait() (sdSync calls this function when it finishes execution successfully).
///
/// **Expected Result**
///     #. Call of Runtime sdSync() is successful.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, sdSync)
{
    EXPECT_CALL(testRuntime.sdSocket_, isHalfFull).WillOnce(Return(true));
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testRuntime.transactionSignal_, wait);
    testRuntime.sdSync();
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of ProcessThreadSync**
///
/// **Test Steps**
///     #. Set the testRuntime threadSyncCnt to 2U.
///     #. Call testRuntime.processThreadSync() which atomically decrements threadSyncCnt by 1.
///     #. Expect call of testRuntime.threadSyncSignal\_.post().
///     #. Call testRuntime.processThreadSync() which atomically decrements threadSyncCnt by 1 and when
///        threadSyncCnt is 1 then calls threadSyncSignal\_.post().
///
/// **Expected Result**
///     #. ProcessThreadSync works as expected, as described above in test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, ProcessThreadSync)
{
    testRuntime.threadSyncCnt_ = 2U;

    testRuntime.processThreadSync();

    EXPECT_CALL(testRuntime.threadSyncSignal_, post);
    testRuntime.processThreadSync();
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider() with lastRegisterResponse set to kGeneralError.**
///
/// **Test Steps**
///     #. Mock testApp.isProvider() to return true once.
///     #. Mock testApp.getProviderId() to return reference to providerId once.
///     #. Mock testApp.getPort() to return 16U once.
///     #. Mock testApp.getSegmentSize() to return 0 once.
///     #. Mock testRuntime.sdSocket\_.trySend\_() to return kOk.
///     #. Set the testRuntime.lastRegisterResponse\_ to kGeneralError.
///     #. Call testRuntime.registerProvider(testApp).
///     #. Expect testApp.init() is not called.
///
/// **Expected Result:**
///     #. registerProvider() works as intended when lastRegisterResponse\_ is a ReturnCode that is an error.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProviderError)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    EXPECT_CALL(testApp, getPort).WillOnce(Return(16U));
    EXPECT_CALL(testApp, getSegmentSize).WillOnce(Return(0));
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce([&](const void* msg) {
        auto clientMsg = reinterpret_cast<const transport::Datagram<sd::ClientMsgs::Container>*>(msg);
        auto request   = clientMsg->payload().get<ClientMsgs::RegisterProviderRequest>();
        EXPECT_EQ(request.segmentSize, 0);
        return ReturnCode::kOk;
    });
    EXPECT_CALL(testApp, init(_)).Times(0);
    testRuntime.lastRegisterResponse_ = ReturnCode::kGeneralError;

    testRuntime.registerProvider(testApp);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider normal functioning**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProviderOk)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider, returnCode set to kSdRegistryFull**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kSdRegistryFull) helper function.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProviderNotOk)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kSdRegistryFull);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider, app is not provider**
///
/// **Test Steps**
///     #. Mock testApp.isProvider() to return false once.
///     #. Call testRuntime.registerProvider(testApp) and expect that the return code is kSdInvalidInput.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, as described in test steps above.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProvider_Err_IsNotProvider)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(false));
    ASSERT_EQ(testRuntime.registerProvider(testApp), ReturnCode::kSdInvalidInput);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider, app is already registered**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Mock testApp.isProvider() to return true once.
///     #. Mock testApp.getProviderId() to return a reference to providerId.
///     #. Call testRuntime.registerProvider(testApp) and expect that the return code is kSdAlreadyRegistered.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProvider_Err_AlreadyRegistered)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    ASSERT_EQ(testRuntime.registerProvider(testApp), ReturnCode::kSdAlreadyRegistered);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider, returnCode set to kSdIamGrantDenied**
///
/// **Test Steps**
///     #. Expect call of testApp.setGrantDenied().
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kSdIamGrantDenied) helper function.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProviderGrantDenied)
{
    EXPECT_CALL(testApp, setGrantDenied());
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kSdIamGrantDenied);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerProvider when sd registry is full**
///
/// **Test Steps**
///     #. Declare a vector appForRegistoryFull of *PIPC_DAEMON_MAX_SERVICE_COMPONENTS* (512) Mock_IApps.
///     #. For values from count = 0 to count = 255
///         #. Declare and initialize session::ProviderId appId{10, 11, count}.
///         #. Call registerProvider(testRuntime, appForRegistoryFull\[count\], appId, count, ReturnCode::kOk) helper function.
///
///     #. For values from count = 256 to count = *PIPC_DAEMON_MAX_SERVICE_COMPONENTS* (512)
///         #. Declare and initialize session::ProviderId appId{10, 11, count}.
///         #. Call registerUser(testRuntime, appForRegistoryFull\[count\], appId, count, ReturnCode::kOk) helper function.
///
///     #. Declare Mock_IApp errProvider.
///     #. Declare and initialize session::ProviderId appId{10, 11, 0}.
///     #. Mock errProvider.isProvider() to return true once.
///     #. Mock errProvider.getProviderId() to return a reference to appId.
///     #. Call testRuntime.registerProvider(errProvider) and expect that the return code is kSdRegistryFull.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///     #. Runtime::registerUser() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerProvider_Err_SdRegistryFull)
{
    // fill SdRegistry
    std::vector<Mock_IApp> appForRegistoryFull(PIPC_DAEMON_MAX_SERVICE_COMPONENTS);

    for (int count = 0; count < (static_cast<int>(256)); count++)
    {
        session::ProviderId appId{10, 11, static_cast<uint8_t>(count)};
        registerProvider(testRuntime, appForRegistoryFull[count], appId, count, ReturnCode::kOk);
    }

    for (int count = 256; count < (static_cast<int>(PIPC_DAEMON_MAX_SERVICE_COMPONENTS)); count++)
    {
        session::ProviderId appId{10, 11, static_cast<uint8_t>(count)};
        registerUser(testRuntime, appForRegistoryFull[count], appId, count, ReturnCode::kOk);
    }

    // register provider with SdRegistryFull
    Mock_IApp errProvider;
    session::ProviderId appId{10, 11, 0};
    EXPECT_CALL(errProvider, isProvider).WillOnce(Return(true));
    EXPECT_CALL(errProvider, getProviderId).WillOnce(ReturnRef(appId));
    ASSERT_EQ(testRuntime.registerProvider(errProvider), ReturnCode::kSdRegistryFull);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser with lastRegisterResponse\_ set to kGeneralError**
///
/// **Test Steps**
///     #. Mock testApp.isProvider() to return false once.
///     #. Mock testApp.getProviderId() to return reference to providerId once.
///     #. Mock testApp.getPort() to return 16U once.
///     #. Mock testApp.getSegmentSize() to return 0 once.
///     #. Mock testRuntime.sdSocket\_.trySend\_() to return kOk.
///     #. Set the testRuntime.lastRegisterResponse\_ to kGeneralError.
///     #. Call testRuntime.registerUser(testApp).
///     #. Expect testApp.init() is not called.
///
/// **Expected Result:**
///     #. registerUser() works as intended when lastRegisterResponse\_ is a ReturnCode that is an error.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUserError)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(false));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    EXPECT_CALL(testApp, getPort).WillOnce(Return(16U));
    EXPECT_CALL(testApp, getSegmentSize).WillOnce(Return(0));
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce([&](const void* msg) {
        auto clientMsg = reinterpret_cast<const transport::Datagram<sd::ClientMsgs::Container>*>(msg);
        auto request   = clientMsg->payload().get<ClientMsgs::RegisterUserRequest>();
        EXPECT_EQ(request.segmentSize, 0);
        return ReturnCode::kOk;
    });
    EXPECT_CALL(testApp, init(_)).Times(0);
    testRuntime.lastRegisterResponse_ = ReturnCode::kGeneralError;

    testRuntime.registerUser(testApp);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser, returnCode set to kOk**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///
/// **Expected Result**
///     #. Runtime::registerUser() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUserOk)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser, returnCode set to kSdRegistryFull**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kSdRegistryFull) helper function.
///
/// **Expected Result**
///     #. Runtime::registerUser() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUserNotOk)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kSdRegistryFull);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser, app is a provider**
///
/// **Test Steps**
///     #. Mock testApp.isProvider() to return true once.
///     #. Call testRuntime.registerUser(testApp) and expect that the return code is kSdInvalidInput.
///
/// **Expected Result**
///     #. Runtime::registerUser() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUser_Err_IsNotUser)
{
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(true));
    ASSERT_EQ(testRuntime.registerUser(testApp), ReturnCode::kSdInvalidInput);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser, app is already registered**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Mock testApp.isProvider() to return true once.
///     #. Mock testApp.getProviderId() to return a reference to providerId once.
///     #. Call testRuntime.registerUser(testApp) and expect that the return code is kSdAlreadyRegistered.
///
/// **Expected Result**
///     #. Runtime::registerUser() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUser_Err_AlreadyRegistered)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    EXPECT_CALL(testApp, isProvider).WillOnce(Return(false));
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    ASSERT_EQ(testRuntime.registerUser(testApp), ReturnCode::kSdAlreadyRegistered);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of registerUser when sd registry is full**
///
/// **Test Steps**
///     #. Declare appForRegistoryFull vector of *PIPC_DAEMON_MAX_SERVICE_COMPONENTS* (512) Mock_IApps.
///     #. For values from count = 0 to count = 255
///         #. Declare and initialize session::ProviderId appId{10, 11, count}.
///         #. Call registerProvider(testRuntime, appForRegistoryFull\[count\], appId, count, ReturnCode::kOk) helper function.
///
///     #. For values from count = 256 to count = *PIPC_DAEMON_MAX_SERVICE_COMPONENTS* (512)
///         #. Declare and initialize session::ProviderId appId{10, 11, count}.
///         #. Call registerUser(testRuntime, appForRegistoryFull\[count\], appId, count, ReturnCode::kOk) helper function.
///
///     #. Declare Mock_IApp errUser.
///     #. Declare and initialize session::ProviderId appId{10, 11, 0}.
///     #. Mock errUser.isProvider() to return false once.
///     #. Mock errUser.getProviderId() to return a reference to appId once.
///     #. Call testRuntime.registerUser(errUser) and expect that the return code is kSdRegistryFull.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, see extended rationale for helper function.
///     #. Runtime::registerUser() works as intended, see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, registerUser_Err_SdRegistryFull)
{
    // fill SdRegistry
    std::vector<Mock_IApp> appForRegistoryFull(PIPC_DAEMON_MAX_SERVICE_COMPONENTS);

    for (int count = 0; count < (static_cast<int>(256)); count++)
    {
        session::ProviderId appId{10, 11, static_cast<uint8_t>(count)};
        registerProvider(testRuntime, appForRegistoryFull[count], appId, count, ReturnCode::kOk);
    }

    for (int count = 256; count < (static_cast<int>(PIPC_DAEMON_MAX_SERVICE_COMPONENTS)); count++)
    {
        session::ProviderId appId{10, 11, static_cast<uint8_t>(count)};
        registerUser(testRuntime, appForRegistoryFull[count], appId, count, ReturnCode::kOk);
    }

    // register user with SdRegistryFull
    Mock_IApp errUser;
    session::ProviderId appId{10, 11, 0};
    EXPECT_CALL(errUser, isProvider).WillOnce(Return(false));
    EXPECT_CALL(errUser, getProviderId).WillOnce(ReturnRef(appId));
    ASSERT_EQ(testRuntime.registerUser(errUser), ReturnCode::kSdRegistryFull);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of startOffer with app that is a user and there is no previously registered provider**
///
/// **Test Steps**
///     #. Declare Mock_IApp app.
///     #. Mock app.isProvider() to return false.
///     #. Call testRuntime.startOffer(app).
///     #. Expect testRuntime.sdSocket\_.trySend\_() is not called.
///
/// **Expected Result**
///     #. Runtime::startOffer() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, startOffer_NoRegisterProvider)
{
    Mock_IApp app;
    EXPECT_CALL(app, isProvider).WillOnce(Return(false));
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).Times(0);
    testRuntime.startOffer(app);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of stopOffer with app that is a user and no registered provider**
///
/// **Test Steps**
///     #. Declare Mock_IApp app.
///     #. Mock app.isProvider() to return false once.
///     #. Call testRuntime.stopOffer(app).
///     #. Expect testRuntime.sdSocket\_.trySend\_() is not called.
///
/// **Expected Result**
///     #. Runtime::stopOffer() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, stopOffer_NoRegisterProvider)
{
    Mock_IApp app;
    EXPECT_CALL(app, isProvider).WillOnce(Return(false));
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).Times(0);
    testRuntime.stopOffer(app);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of startOffer with registered provider**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call startOffer(testRuntime, testApp, providerId) helper function.
///
/// **Expected Result**
///     #. Runtime::startOffer() works as intended, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, startOfferOk)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    startOffer(testRuntime, testApp, providerId);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of stopOffer with registered provider**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call stopOffer(testRuntime, testApp, providerId) helper function.
///
/// **Expected Result**
///     #. Runtime::stopOffer() works as intended, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, stopOfferOk)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    stopOffer(testRuntime, testApp, providerId);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of unregisterProvider**
///
/// **Test Steps**
///     #. Call registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call unregisterProvider(testRuntime, testApp, providerId) helper function.
///
/// **Expected Result**
///     #. Runtime::unregisterProvider() works as intended, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, unregisterProviderOk)
{
    registerProvider(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    unregisterProvider(testRuntime, testApp, providerId);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of unregisterProvider, invalid app**
///
/// **Test Steps**
///     #. Mock testApp.getProviderId() to return a reference to providerId once, this app is not registered.
///     #. Call testRuntime.unregisterProvider(testApp).
///
/// **Expected Result**
///     #. Runtime::unregisterProvider() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, unregisterProvider_Err_InvalidApp)
{
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    testRuntime.unregisterProvider(testApp);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of unregisterUser**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call unregisterOnlyUser(testRuntime, testApp, providerId) helper function.
///
/// **Expected Result**
///     #. Runtime::unregisterUser() works as intended, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, unregisterUserOk)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    unregisterOnlyUser(testRuntime, testApp, providerId);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of unregisterUser with lastRegisterResponse\_ set to kSdIamGrantDenied**
///
/// **Test Steps**
///     #. Expect call of testApp.setGrantDenied().
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kSdIamGrantDenied) helper function.
///     #. Call unregisterOnlyUser(testRuntime, testApp, providerId) helper function.
///
/// **Expected Result**
///     #. Runtime::unregisterUser() works as intended, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, unregisterUserOkGrantDenied)
{
    EXPECT_CALL(testApp, setGrantDenied());
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kSdIamGrantDenied);
    unregisterOnlyUser(testRuntime, testApp, providerId);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of unregisterUser, invalid app**
///
/// **Test Steps**
///     #. Mock testApp.getProviderId() to return a reference to providerId once.
///     #. Mock testApp.getSegmentSize() to return 0 once.
///     #. Call testRuntime.unregisterUser().
///
/// **Expected Result**
///     #. Runtime::unregisterUser() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, unregisterUser_Err_InvalidApp)
{
    EXPECT_CALL(testApp, getProviderId).WillOnce(ReturnRef(providerId));
    EXPECT_CALL(testApp, getSegmentSize).WillOnce(Return(0));
    testRuntime.unregisterUser(testApp);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register and unregister multiple users and multiple providers**
///
/// **Test Steps**
///     #. Declare Mock_IApp provider 1 through 5 and user 1 through 5.
///     #. Declare and initialize session::ProviderId.
///         #. provider1Id{10, 11, 12}
///         #. provider2Id{10, 11, 13}
///         #. provider3Id{10, 11, 14}
///         #. provider4Id{10, 11, 15}
///         #. provider5Id{10, 11, 16}
///
///     #. Call registerProvider() helper function with following arguments
///         #. testRuntime, provider1, provider1Id, 0, ReturnCode::kOk
///         #. testRuntime, provider2, provider2Id, 1, ReturnCode::kOk
///         #. testRuntime, provider3, provider3Id, 2, ReturnCode::kOk
///         #. testRuntime, provider4, provider4Id, 3, ReturnCode::kOk
///         #. testRuntime, provider5, provider5Id, 4, ReturnCode::kOk, testPort, 0x1FFFFFFFFUL
///
///     #. Call registerUser() helper function with following arguments
///         #. testRuntime, user1, provider1Id, 5, ReturnCode::kOk
///         #. testRuntime, user2, provider2Id, 6, ReturnCode::kOk
///         #. testRuntime, user3, provider3Id, 7, ReturnCode::kOk
///         #. testRuntime, user4, provider4Id, 8, ReturnCode::kOk, testPort, 0x1FFFFFFFFUL
///         #. testRuntime, user5, provider5Id, 9, ReturnCode::kOk
///
///     #. Unregister all providers by calling unregisterProvider() helper function with arguments for each provider.
///     #. Mock getProviderId() for all registered users to repeatedly return a reference to their providerId.
///     #. Mock isProvider() for all registered users to repeatedly return false.
///     #. Unregister all users by calling unregisterOnlyUser() helper function with arguments for each user and ignoreGetProviderId set to true.
///
/// **Expected Result**
///     #. Runtime::registerProvider() works as intended, please see extended rationale for helper function.
///     #. Runtime::unregisterProvider() works as intended, please see extended rationale for helper function.
///     #. Runtime::registerUser() works as intended, please see extended rationale for helper function.
///     #. Runtime::unregisterUser() works as intended, please see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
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
    registerProvider(testRuntime, provider1, provider1Id, 0, ReturnCode::kOk);
    registerProvider(testRuntime, provider2, provider2Id, 1, ReturnCode::kOk);
    registerProvider(testRuntime, provider3, provider3Id, 2, ReturnCode::kOk);
    registerProvider(testRuntime, provider4, provider4Id, 3, ReturnCode::kOk);
    registerProvider(testRuntime, provider5, provider5Id, 4, ReturnCode::kOk, testPort, 0x1FFFFFFFFUL);

    registerUser(testRuntime, user1, provider1Id, 5, ReturnCode::kOk);
    registerUser(testRuntime, user2, provider2Id, 6, ReturnCode::kOk);
    registerUser(testRuntime, user3, provider3Id, 7, ReturnCode::kOk);
    registerUser(testRuntime, user4, provider4Id, 8, ReturnCode::kOk, testPort, 0x1FFFFFFFFUL);
    registerUser(testRuntime, user5, provider5Id, 9, ReturnCode::kOk);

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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive sd message with invalid socket**
///
/// **Test Steps**
///     #. Declare transport::Datagram\<sd::ServerMsgs::Container\> serverMsg.
///     #. Declare network::Socket invalidSocket.
///     #. Call Runtime::ReceiveSdMessage(testRuntime, invalidSocket, serverMsg).
///
/// **Expected Result**
///     #. Runtime::ReceiveSdMessage() works as intended (printing of a error message regarding the socket).
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSdMessageInvalidSocket)
{
    transport::Datagram<sd::ServerMsgs::Container> serverMsg;

    network::Socket invalidSocket;
    Runtime::ReceiveSdMessage(testRuntime, invalidSocket, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive sd message with invalid message index**
///
/// **Test Steps**
///     #. Declare transport::Datagram\<sd::ServerMsgs::Container\> serverMsg.
///     #. Set serverMsg.payload().idx\_ to 100 (invalid value).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. Runtime::receiveSdMessage() works as intended (printing of a error message regarding the server msg index).
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSdMessage_Err_InvalidIndex)
{
    transport::Datagram<sd::ServerMsgs::Container> serverMsg;
    serverMsg.payload().idx_ = 100;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveRegisterProviderReply works correctly**
///
/// **Test Steps**
///     #. Declare and initialize serverMsg to sd::ServerMsgs::CreateDatagram\<ServerMsgs::RegisterProviderReply\>(providerId, ReturnCode::kOk).
///     #. Expect call of testRuntime.transactionSignal\_.post().
///     #. Set testRuntime.lastRegisterResponse\_ to ReturnCode::kSdAlreadyRegistered.
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///     #. Expect that the testRuntime.lastRegisterResponse\_ is ReturnCode::kOk.
///
/// **Expected Result**
///     #. receiveRegisterProviderReply works as expected, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveRegisterProviderReply)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::RegisterProviderReply>(providerId, ReturnCode::kOk);

    EXPECT_CALL(testRuntime.transactionSignal_, post);
    testRuntime.lastRegisterResponse_ = ReturnCode::kSdAlreadyRegistered;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);

    EXPECT_EQ(testRuntime.lastRegisterResponse_, ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveRegisterUserReply works correctly**
///
/// **Test Steps**
///     #. Declare and initialize serverMsg to sd::ServerMsgs::CreateDatagram\<ServerMsgs::RegisterUserReply\>(providerId, ReturnCode::kOk).
///     #. Expect call of testRuntime.transactionSignal\_.post().
///     #. Set testRuntime.lastRegisterResponse\_ to ReturnCode::kSdAlreadyRegistered.
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///     #. Expect that the testRuntime.lastRegisterResponse\_ is ReturnCode::kOk.
///
/// **Expected Result**
///     #. receiveRegisterUserReply works as expected, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveRegisterUserReply)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::RegisterUserReply>(providerId, ReturnCode::kOk);

    EXPECT_CALL(testRuntime.transactionSignal_, post);
    testRuntime.lastRegisterResponse_ = ReturnCode::kSdAlreadyRegistered;

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);

    EXPECT_EQ(testRuntime.lastRegisterResponse_, ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveProviderOnlineNotification works correctly**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Mock testApp.getProviderId() to repeatedly return a reference to providerId.
///     #. Mock testApp.isProvider() to repeatedly return false.
///     #. Expect call of testApp.onProviderOnline().
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::ProviderOnlineNotification\>(providerId, testPort, static_cast\<ProcSocketId\>(0U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveProviderOnlineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveProviderOnlineNotification)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveProviderOnlineNotification works correctly with unknown socket**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::ProviderOnlineNotification\>(providerId, testPort, static_cast\<ProcSocketId\>(1U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveProviderOnlineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveProviderOnlineNotificationUnknownSocket)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    sendSocketOnlineNotification(testRuntime, 0);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOnlineNotification>(providerId,
                                                                                            testPort,
                                                                                            static_cast<ProcSocketId>(
                                                                                                1U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveProviderOnlineNotification works correctly with multiple registered users**
///
/// **Test Steps**
///     #. Declare Mock_IApp user1 and user2
///     #. Declare and initialize session::ProviderId provider1Id{10, 11, 12} and provider2Id{10, 11, 13}.
///     #. Call registerUser(testRuntime, user1, provider1Id, 0, ReturnCode::kOk) helper function.
///     #. Call registerUser(testRuntime, user2, provider2Id, 1, ReturnCode::kOk) helper function.
///     #. Mock user1.getProviderId() to repeatedly return reference to provider1Id.
///     #. Mock user1.isProvider() to repeatedly return false.
///     #. Expect one call of user1.onProviderOnline(\_, testPort).
///     #. Mock user2.getProviderId() to repeatedly return reference to provider2Id.
///     #. Mock user2.isProvider() to repeatedly return false.
///     #. Expect of user2.onProviderOnline(\_, \_) is not called.
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::ProviderOnlineNotification\>(providerId, testPort, static_cast\<ProcSocketId\>(0U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveProviderOnlineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveProviderOnlineNotificationToDifferentUsers)
{
    Mock_IApp user1;
    Mock_IApp user2;

    session::ProviderId provider1Id{10, 11, 12};
    session::ProviderId provider2Id{10, 11, 13};

    registerUser(testRuntime, user1, provider1Id, 0, ReturnCode::kOk);
    registerUser(testRuntime, user2, provider2Id, 1, ReturnCode::kOk);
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

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveProviderOfflineNotification works correctly**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Mock testApp.getProviderId() to repeatedly return a reference to providerId.
///     #. Mock testApp.isProvider() to repeatedly return false.
///     #. Expect call of testApp.onProviderOffline().
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::ProviderOfflineNotification\>(providerId).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveProviderOfflineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveProviderOfflineNotification)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);

    EXPECT_CALL(testApp, getProviderId).WillRepeatedly(ReturnRef(providerId));
    EXPECT_CALL(testApp, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(testApp, onProviderOffline());

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOfflineNotification>(providerId);

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveProviderOfflineNotification works correctly with multiple registered users**
///
/// **Test Steps**
///     #. Declare Mock_IApp user1 and user2.
///     #. Declare and initialize session::ProviderId provider1Id{10, 11, 12} and provider2Id{10, 11, 13}.
///     #. Call registerUser(testRuntime, user1, provider1Id, 0, ReturnCode::kOk) helper function.
///     #. Call registerUser(testRuntime, user2, provider2Id, 1, ReturnCode::kOk) helper function.
///     #. Mock user1.getProviderId() to repeatedly return a reference to provider1Id.
///     #. Mock user1.isProvider() to repeatedly return false.
///     #. Expect one call of user1.onProviderOffline().
///     #. Mock user2.getProviderId() to repeatedly return a reference to provider2Id.
///     #. Mock user2.isProvider() to repeatedly return false.
///     #. Expect of user2.onProviderOffline() is not called.
///     #. Declare and initialize sd::ServerMsgs::CreateDatagram\<ServerMsgs::ProviderOfflineNotification\>(provider1Id).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveProviderOfflineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveProviderOfflineNotificationToSelectUser)
{
    Mock_IApp user1;
    Mock_IApp user2;

    session::ProviderId provider1Id{10, 11, 12};
    session::ProviderId provider2Id{10, 11, 13};

    registerUser(testRuntime, user1, provider1Id, 0, ReturnCode::kOk);
    registerUser(testRuntime, user2, provider2Id, 1, ReturnCode::kOk);

    EXPECT_CALL(user1, getProviderId).WillRepeatedly(ReturnRef(provider1Id));
    EXPECT_CALL(user1, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user1, onProviderOffline()).Times(1);

    EXPECT_CALL(user2, getProviderId).WillRepeatedly(ReturnRef(provider2Id));
    EXPECT_CALL(user2, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(user2, onProviderOffline()).Times(0);

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::ProviderOfflineNotification>(provider1Id);

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSocketOnlineNotification works correctly**
///
/// **Test Steps**
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///
/// **Expected Result**
///     #. receiveSocketOnlineNotification works as expected, please see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSocketOnlineNotification)
{
    sendSocketOnlineNotification(testRuntime, 0);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSocketOnlineNotification fails**
///
/// **Test Steps**
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function for the second time, the socket connection will fail
///        because crossover and getConnectionMode do not match.
///
/// **Expected Result**
///     #. receiveSocketOnlineNotification works as expected, please see extended rationale for helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSocketOnlineNotificationFail)
{
    sendSocketOnlineNotification(testRuntime, 0);

    // Socket connection will fail because crossover and getConnectionMode does not match
    sendSocketOnlineNotification(testRuntime, 0);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSocketOfflineNotification works correctly**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Mock testApp.getProviderId() to repeatedly return a reference to providerId.
///     #. Mock testApp.isProvider() to repeatedly return false.
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::SocketOfflineNotification\>(static_cast\<ProcSocketId\>(0U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveSocketOfflineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSocketOfflineNotification)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    sendSocketOnlineNotification(testRuntime, 0);

    EXPECT_CALL(testApp, getProviderId).WillRepeatedly(ReturnRef(providerId));
    EXPECT_CALL(testApp, isProvider).WillRepeatedly(Return(false));
    EXPECT_CALL(testApp, onSocketOffline(_));
    EXPECT_CALL(testRuntime.procConnectionsRegistry_.get(0)->socket, setTxDirtyFlag).Times(1);
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSocketOfflineNotification works correctly with unkown socket**
///
/// **Test Steps**
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::SocketOfflineNotification\>(static_cast\<ProcSocketId\>(0U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveSocketOfflineNotification works as expected.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSocketOfflineNotificationUnknownSocket)
{
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSocketOfflineNotification works correctly for unregistered users**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Call unregisterOnlyUser(testRuntime, testApp, providerId) helper function.
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::SocketOfflineNotification\>(static_cast\<ProcSocketId\>(0U)).
///     #. Call testRuntime.receiveSdMessage(testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveSocketOfflineNotification works as expected, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSocketOfflineNotificationUserNotRegistered)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk);
    sendSocketOnlineNotification(testRuntime, 0);
    unregisterOnlyUser(testRuntime, testApp, providerId);

    EXPECT_CALL(testRuntime.procConnectionsRegistry_.get(0)->socket, setTxDirtyFlag).Times(1);
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));

    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SocketOfflineNotification>(
        static_cast<ProcSocketId>(0U));

    testRuntime.receiveSdMessage(testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveSyncAcknowledge works correctly**
///
/// **Test Steps**
///     #. Expect call of testRuntime.transactionSignal\_.post().
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::SyncAcknowledge\>().
///     #. Call testRuntime.ReceiveSdMessage(testRuntime, testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. receiveSyncAcknowledge works as expected.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveSyncAcknowledge)
{
    EXPECT_CALL(testRuntime.transactionSignal_, post);
    auto serverMsg = sd::ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>();
    testRuntime.ReceiveSdMessage(testRuntime, testRuntime.sdSocket_, serverMsg);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receiveConnectionRefusedNotification works correctly**
///
/// **Test Steps**
///     #. Declare and initialize serverMsg = sd::ServerMsgs::CreateDatagram\<ServerMsgs::ConnectionRefusedNotification \>().
///     #. Call testRuntime.ReceiveSdMessage(testRuntime, testRuntime.sdSocket\_, serverMsg).
///
/// **Expected Result**
///     #. Call of Runtime::receiveConnectionRefusedNotification() produces a critical error.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, receiveConnectionRefusedNotification)
{
    utils::mock::Mock_ErrorHandler errorHandler;
    utils::mock::CallExitInCriticalError = false;
    utils::mock::ErrorHandler            = &errorHandler;
    auto serverMsg                       = sd::ServerMsgs::CreateDatagram<ServerMsgs::ConnectionRefusedNotification>();

    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kGeneral,
                              "Process violates the limit of connection threads",
                              ReturnCode::kGeneralError));
    testRuntime.ReceiveSdMessage(testRuntime, testRuntime.sdSocket_, serverMsg);
    utils::mock::CallExitInCriticalError = true;
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that UnregisterUserNotification is sent to unregister users**
///
/// **Test Steps**
///     #. Call registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk, testPort, 50) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Call unregisterOnlyUser(testRuntime, testApp, providerId, false, 50) helper function.
///
/// **Expected Result**
///     #. Notification was sent, please see extended rationale for helper functions.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, UnregisterUserNotification_OneUserRegistered)
{
    registerUser(testRuntime, testApp, providerId, 0, ReturnCode::kOk, testPort, 50);
    sendSocketOnlineNotification(testRuntime, 0);
    unregisterOnlyUser(testRuntime, testApp, providerId, false, 50);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: unregister one user out of a total of 2, don't send StopFindProviderNotification**
///
/// **Test Steps**
///     #. Declare Mock_IApp user1 and user2.
///     #. Call registerUser(testRuntime, user1, providerId, 0, ReturnCode::kOk, testPort, 50) helper function.
///     #. Call registerUser(testRuntime, user2, providerId, 1, ReturnCode::kOk, testPort, 50) helper function.
///     #. Call sendSocketOnlineNotification(testRuntime, 0) helper function.
///     #. Mock user2.getProviderId() to return a reference to providerId.
///     #. Mock user2.isProvider() to return false.
///     #. Call unregisterOneOfManyUsers(testRuntime, user1, providerId, false, 50) helper function.
///
/// **Expected Result**
///     #. StopFindProviderNotification is not sent to the remaining registered user.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, UnregisterUserNotification_TwoUserRegistered)
{
    Mock_IApp user1;
    Mock_IApp user2;

    registerUser(testRuntime, user1, providerId, 0, ReturnCode::kOk, testPort, 50);
    registerUser(testRuntime, user2, providerId, 1, ReturnCode::kOk, testPort, 50);

    sendSocketOnlineNotification(testRuntime, 0);

    // calling unregisterUser() will loop the remaining users and compare their ProviderId (here user2)
    EXPECT_CALL(user2, getProviderId).WillOnce(ReturnRef(providerId));
    EXPECT_CALL(user2, isProvider).WillOnce(Return(false));
    unregisterOneOfManyUsers(testRuntime, user1, providerId, false, 50);
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of Runtime::send() with blank message**
///
/// **Test Steps**
///     #. Set AllowLeak for testRuntime.sdSocket\_.
///     #. Mock testRuntime.sdSocket\_.trySend\_() to return kGeneralError any number of times.
///     #. Declare transport::Datagram\<sd::ClientMsg\> clientMsg.
///     #. Call testRuntime.send(clientMsg), expect that the sending fails.
///
/// **Expected Result**
///     #. Sending fails and Runtime::send() produces a crash at runtime.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, send_Err)
{
    Mock::AllowLeak(&testRuntime.sdSocket_);
    EXPECT_CALL(testRuntime.sdSocket_, trySend_).Times(AnyNumber()).WillOnce(Return(ReturnCode::kGeneralError));

    transport::Datagram<sd::ClientMsg> clientMsg;
    EXPECT_DEATH(testRuntime.send(clientMsg), "");
}

// clang-format off
/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setConnectionThreadPoolSize works correctly**
///
/// **Test Steps**
///     #. Call testRuntime.setConnectionThreadPoolSize(0).
///     #. Expect setPoolSize(10) and startThreads() to be called on the threadpool from the procConnectionRegistry.
///     #. Expect testRuntime.sdSocket\_.trySend\_() to be called once.
///     #. Call testRuntime.setConnectionThreadPoolSize(10).
///
/// **Expected Result**
///     #. When threadPoolsize is bigger than 0, the value provided is forwarded to the procConnectionRegistry and to the daemon.
///
/// @endverbatim
// clang-format on
TEST_F(Runtime_UT, setConnectionThreadPoolSize)
{
    testRuntime.setConnectionThreadPoolSize(0U);

    EXPECT_CALL(testRuntime.sdSocket_, trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testRuntime.procConnectionsRegistry_.threadPool_, setPoolSize(10U)).Times(1);
    EXPECT_CALL(testRuntime.procConnectionsRegistry_.threadPool_, startThreads).Times(1);
    testRuntime.setConnectionThreadPoolSize(10U);
}

} // namespace sd_ut
} // namespace test
