//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
#include <exception>

using namespace ::testing;
using namespace com;
using namespace com::sd;

static constexpr VersionedServiceId versionedServiceId{42, 1};
static InstanceId instanceId{43U};
static VersionedInstanceId versionedInstanceId{42U, 1U};
static const RequiredVersionedInstanceId requiredVersionedInstanceId{42U, 0U, false};
static constexpr FindServiceId findServiceId        = 44;
static const FindServiceHandle findServiceHandleIpc = {ara::com::DeploymentType::IPC,
                                                       static_cast<uint16_t>(findServiceId)};
static constexpr pipc::transport::Port port         = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));
static constexpr NetworkBindingEnum binding         = NetworkBindingEnum::IPC;

namespace test
{
namespace sd_ut
{
/// @defgroup Client_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Client_UT
///     :id: TS_UT_CLIENT
///     :status: accepted
///     :tests: SWS_CM_EXT_10382, SC_COM_SD
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the Client
///          class.
///
///      **Test Design**
///
///          Create a Client instance and call the various member functions.
///
///          .. doxygengroup:: Client_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

class Client_UT : public Test
{
public:
    Client_UT()
    {
        EXPECT_CALL(pipcRuntime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(dispatcher, unregisterCbk).WillRepeatedly(Return());
        testClientOptional.emplace(findServiceDispatcher, socket, binding, port);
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

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check doRegistration() handles dispatcher error**
///
/// **Test Steps**
///
///  1. Mock registerCbk() of the dispatcher to return kGeneralError.
///  2. Call doRegistration().
///
/// **Expected Result**
///
///  1. registerCbk() of the dispatcher was called.
///  2. CriticalError() of the error handler was called.
///
/// @endverbatim
TEST_F(Client_UT, doRegistration)
{
    // The dispatcher's registerCbk fails
    EXPECT_CALL(dispatcher, registerCbk_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.doRegistration();
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check registerSkeleton()**
///
/// **Test Steps**
///
///  1. Place a successful register service reply in the reply buffer.
///  2. Call registerSkeleton().
///  3. Place an erroneous register service reply in the reply buffer.
///  4. Call registerSkeleton().
///
/// **Expected Result**
///
///  1. The result of the first call has a value and the second doesn't.
///  2. trySend_() of the socket was called twice.
///  3. wait() of the reply received signal was called twice.
///
/// @endverbatim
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

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check unregisterSkeleton()**
///
/// **Test Steps**
///
///  1. Call unregisterSkeleton().
///
/// **Expected Result**
///
///  1. trySend_() of the socket was called.
///
/// @endverbatim
TEST_F(Client_UT, unregisterSkeleton)
{
    EXPECT_CALL(socket, trySend_);
    testClient.unregisterSkeleton(versionedServiceId, versionedInstanceId);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check registerProxy()**
///
/// **Test Steps**
///
///  1. Call registerProxy().
///
/// **Expected Result**
///
///  1. The result has a value.
///
/// @endverbatim
TEST_F(Client_UT, registerProxy)
{
    ASSERT_TRUE(testClient.registerProxy(versionedServiceId, versionedInstanceId).HasValue());
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check offerService()**
///
/// **Test Steps**
///
///  1. Call offerService().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Client_UT, offerService)
{
    testClient.offerService(versionedServiceId, versionedInstanceId);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check stopOfferService()**
///
/// **Test Steps**
///
///  1. Call stopOfferService().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Client_UT, stopOfferService)
{
    testClient.stopOfferService(versionedServiceId, versionedInstanceId);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check findService() with an InstanceIdContainer**
///
/// **Test Steps**
///
///  1. Place a successful find service reply in the reply buffer.
///  2. Call findService().
///  3. Place an erroneous find service reply in the reply buffer.
///  4. Call findService().
///  5. Place a successful find service reply in the reply buffer.
///  6. Call findService() with invalid instanceIds.
///
/// **Expected Result**
///
///  1. The result of the first call has a value and the second has kGrantEnforcementError
///     instead. The third has kNetworkBindingFailure.
///  2. trySend_() of the socket was called twice.
///  3. wait() of the reply received signal was called twice.
///
/// @endverbatim
TEST_F(Client_UT, findService_InstanceIdContainer)
{
    // Call returns some list of instances
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::FindServiceReply>(1,
                                                                          ComErrc::kOk,
                                                                          NO_INSTANCE_IDS,
                                                                          0,
                                                                          static_cast<uint8_t>(0U));
        auto result = testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_TRUE(result.HasValue());
    }

    // Call returns kGrantEnforcementError
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::FindServiceReply>(1,
                                                                          ComErrc::kGrantEnforcementError,
                                                                          NO_INSTANCE_IDS,
                                                                          0,
                                                                          static_cast<uint8_t>(0U));
        auto result = testClient.findService(versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kGrantEnforcementError);
    }

    // Call returns kNetworkBindingFailure
    {
        EXPECT_CALL(socket, trySend_).Times(0U);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::FindServiceReply>(1,
                                                                          ComErrc::kOk,
                                                                          NO_INSTANCE_IDS,
                                                                          0,
                                                                          static_cast<uint8_t>(0U));
        auto result = testClient.findService(versionedServiceId, {});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kNetworkBindingFailure);
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check startFindService() with an InstanceIdContainer**
///
/// **Test Steps**
///
///  1. Place a successful start find service reply in the reply buffer.
///  2. Call startFindService().
///  3. Place an erroneous start find service reply in the reply buffer.
///  4. Call startFindService().
///  5. Place a successful start find service reply in the reply buffer.
///  6. Call startFindService() with invalid instanceIds.
///
/// **Expected Result**
///
///  1. The result of the first call has a value and the second has kGrantEnforcementError
///     instead. The third has kNetworkBindingFailure.
///  2. trySend_() of the socket was called twice.
///  3. wait() of the reply received signal was called twice.
///
/// @endverbatim
TEST_F(Client_UT, startFindService_InstanceIdContainer)
{
    // Return OK
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::StartFindServiceReply>(ComErrc::kOk, findServiceId);
        auto result = testClient.startFindService({}, versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(*result, findServiceId);
    }

    // Return kGrantEnforcementError
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::StartFindServiceReply>(ComErrc::kGrantEnforcementError,
                                                                               findServiceId);
        auto result = testClient.startFindService({}, versionedServiceId, {requiredVersionedInstanceId});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kGrantEnforcementError);
    }

    // Return kNetworkBindingFailure
    {
        EXPECT_CALL(socket, trySend_).Times(0U);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::StartFindServiceReply>(ComErrc::kOk, findServiceId);
        auto result = testClient.startFindService({}, versionedServiceId, {});
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ComErrc::kNetworkBindingFailure);
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check stopFindService()**
///
/// **Test Steps**
///
///  1. Mock removeFindServiceHandler() of the find service dispatcher to return
///     true.
///  2. Call stopFindService().
///  3. Mock removeFindServiceHandler() of the find service dispatcher to return
///     false.
///  4. Call stopFindService().
///
/// **Expected Result**
///
///  1. trySend_() of the socket was called for the first stopFindService()
///     call.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10382]}
TEST_F(Client_UT, stopFindService)
{
    // Remove an existing FindServiceHandler
    EXPECT_CALL(socket, trySend_).Times(1U);
    EXPECT_CALL(testClient.findServiceDispatcher_, removeFindServiceHandler).WillOnce(Return(true));
    testClient.stopFindService(findServiceHandleIpc);

    // Remove a non-existing FindServiceHandler
    EXPECT_CALL(socket, trySend_).Times(0U);
    EXPECT_CALL(testClient.findServiceDispatcher_, removeFindServiceHandler).WillOnce(Return(false));
    testClient.stopFindService(findServiceHandleIpc);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check sdSync()**
///
/// **Test Steps**
///
///  1. Call sdSync().
///
/// **Expected Result**
///
///  1. trySend_() of the socket was called.
///  2. wait() of the reply received signal was called.
///
/// @endverbatim
TEST_F(Client_UT, sdSync)
{
    EXPECT_CALL(socket, trySend_);
    EXPECT_CALL(testClient.replyReceivedSignal_, wait);
    testClient.sdSync();
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call checkProxyGrant()**
///
/// **Test Steps**
///
///  1. Place a ComErrc::kOk CheckProxyGrantReply in the reply buffer.
///  2. Call checkProxyGrant().
///  3. Place ComErrc::kGrantEnforcementError reply in the CheckProxyGrantReply reply buffer.
///  4. Call checkProxyGrant().
///
/// **Expected Result**
///
///  1. The result of the first call has a value (ComErrc::kOk)
///  2. The result of the second call has an error (ComErrc::kGrantEnforcementError)
///
/// @endverbatim
TEST_F(Client_UT, checkProxyGrant)
{
    // Call returns ComErrc::kOk
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::CheckProxyGrantReply>(ComErrc::kOk);
        auto result = testClient.checkProxyGrant(versionedServiceId.serviceId, requiredVersionedInstanceId.instanceId);
        ASSERT_TRUE(result.HasValue());
    }

    // Call returns ComErrc::kGrantEnforcementError
    {
        EXPECT_CALL(socket, trySend_).Times(1U);
        EXPECT_CALL(testClient.replyReceivedSignal_, wait);
        testClient.replyBuffer_.msg.emplace<ServerMsgs::CheckProxyGrantReply>(ComErrc::kGrantEnforcementError);
        auto result = testClient.checkProxyGrant(versionedServiceId.serviceId, requiredVersionedInstanceId.instanceId);
        ASSERT_FALSE(result.HasValue());
        ASSERT_TRUE(result.CheckError(ComErrc::kGrantEnforcementError));
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check Receive() wrapper**
///
/// **Test Steps**
///
///  1. Call Receive().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Client_UT, Receive)
{
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
    Client::Receive(testClient, socket, msg);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check receive()**
///
/// **Test Steps**
///
///  1. Call receive() with invalid socket and invalid message.
///  2. Call receive() with valid socket and invalid message.
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Client_UT, receive)
{
    auto msg           = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port);
    msg.payload().idx_ = 0xFFU;

    // Receive an invalid message from an invalid sender
    pipc::network::Socket invalidSocket;
    testClient.receive(invalidSocket, msg);

    // Receive in invalid message from a valid sender
    testClient.receive(socket, msg);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a RegisterServiceReply**
///
/// **Test Steps**
///
///  1. Set the expected reply to kNone.
///  2. Call receive() with a register service reply message.
///  3. Set the expected reply to kRegisterServiceReply.
///  4. Call receive() with a register service reply message.
///
/// **Expected Result**
///
///  1. The first receive() call did not execute post() of the internal reply
///     received signal.
///  2. The second receive() call executed post() of the internal reply received
///     signal.
///
/// @endverbatim
TEST_F(Client_UT, receive_RegisterServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        EXPECT_CALL(testClient.replyReceivedSignal_, post).Times(0);
        testClient.receive(socket, msg);
        // TODO: Check log for error message
    }

    // Receive an expected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk);
        testClient.expectedReply_ = ServerMsgs::Type::kRegisterServiceReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a FindServiceReply**
///
/// **Test Steps**
///
///  1. Set the expected reply to kNone.
///  2. Call receive() with a find service reply message.
///  3. Set the expected reply to kFindServiceReply.
///  4. Call receive() with a find service reply message without instance ids.
///  5. Set the expected reply to kFindServiceReply.
///  6. Call receive() with a find service reply message with one instance id.
///  7. Clear the list of service handles.
///  8. Set the expected reply to kFindServiceReply.
///  9. Call receive() with a find service reply message with more than one
///     instance ids.
///
/// **Expected Result**
///
///  1. The first receive() call did not execute post() of the internal reply
///     received signal.
///  2. The second receive() call executed post() of the internal reply received
///     signal, set the ``expectedReply_`` to kNone and the list of service
///     handles remained empty.
///  3. The third receive() call executed post() of the internal reply received
///     signal, set the ``expectedReply_`` to kNone and the list of service
///     handles contained one item.
///  4. The fourth receive() call executed post() of the internal reply received
///     signal, set the ``expectedReply_`` to kNone and the list of service
///     handles contained one item.
///
/// @endverbatim
TEST_F(Client_UT, receive_FindServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            1,
                                                                            ComErrc::kOk,
                                                                            instanceId,
                                                                            0,
                                                                            static_cast<uint8_t>(0U));
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        EXPECT_CALL(testClient.replyReceivedSignal_, post).Times(0);
        testClient.receive(socket, msg);
    }

    // Receive an expected reply with no instanceId
    {
        // This is needed because of weird behaviour when -O2 optimization with code coverage is used.
        InstanceId noInstanceIds  = NO_INSTANCE_IDS;
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port,
                                                                            1,
                                                                            ComErrc::kOk,
                                                                            noInstanceIds,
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
                                                                            1,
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
                                                                            1,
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

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a StartFindServiceReply**
///
/// **Test Steps**
///
///  1. Set the expected reply to kNone.
///  2. Call receive() with a start find service reply message.
///  3. Register a last find service handler.
///  4. Set the expected reply to kStartFindServiceReply.
///  5. Call receive() with a start find service reply message with a valid find
///     service id.
///  6. Set the expected reply to kStartFindServiceReply.
///  7. Call receive() with a start find service reply message with an error.
///
/// **Expected Result**
///
///  1. The first receive() call did not execute post() of the internal reply
///     received signal.
///  2. The second receive() call executed post() of the internal reply received
///     signal, executed addFindServiceHandler() of the internal find service
///     dispatcher, set the ``expectedReply_`` to kNone and the list of service
///     handles remained empty.
///  3. The third receive() call executed post() of the internal reply received
///     signal, did not execute addFindServiceHandler() of the internal find
///     service dispatcher, set the ``expectedReply_`` to kNone and the list of
///     service handles remained empty.
///
/// @endverbatim
TEST_F(Client_UT, receive_StartFindServiceReply)
{
    // Receive an unexpected reply
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port, ComErrc::kOk, findServiceId);
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        EXPECT_CALL(testClient.replyReceivedSignal_, post).Times(0);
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

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a FindServiceNotification**
///
/// **Test Steps**
///
///  1. Call receive() with a find service notification message without instance
///     id.
///  2. Call receive() with a find service notification message with one
///     instance id.
///  3. Clear the list of service handles.
///  4. Call receive() with a find service notification message with more than
///     one instance id.
///
/// **Expected Result**
///
///  1. The first receive() call executed addFindServiceInvocation() of the
///     internal find service dispatcher.
///  2. The second receive() call executed addFindServiceInvocation() of the
///     internal find service dispatcher.
///  3. The third receive() call added a service handle in the list.
///
/// @endverbatim
TEST_F(Client_UT, receive_FindServiceNotification)
{
    // Receive a notification with no instanceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port,
                                                                                   1,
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
                                                                                   1,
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
                                                                                   1,
                                                                                   instanceId,
                                                                                   0,
                                                                                   findServiceId,
                                                                                   static_cast<uint8_t>(1U));
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.msgBuffer_.serviceHandles.size(), 1U);
        testClient.msgBuffer_.serviceHandles.clear();
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a InstanceIdList**
///
/// **Test Steps**
///
///  1. Set the ``remainingInstanceIds_`` to 0.
///  2. Call receive() with a versioned instance id list message.
///  3. Set the ``remainingInstanceIds_`` to 5.
///  4. Call receive() with a versioned instance id list message.
///  5. Set the ``remainingInstanceIds_`` to 1.
///  6. Add a find service reply message to the message buffer.
///  7. Call receive() with a versioned instance id list message.
///  8. Set the ``remainingInstanceIds_`` to 1.
///  9. Add a find service notification message to the message buffer.
///  10. Call receive() with a versioned instance id list message.
///
/// **Expected Result**
///
///  1. The first receive() call did not change the list of service handles.
///  2. The third receive() call executed post() of the internal reply received
///     signal.
///  3. The fourth receive() call executed addFindServiceInvocation() of the
///     internal find service dispatcher.
///
/// @endverbatim
TEST_F(Client_UT, receive_InstanceIdList)
{
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::VersionedInstanceIdList>(port);

    ServiceHandleContainer container{ServiceHandle{binding, instanceId, 1, 0}};
    testClient.activeServiceHandleBuffer_ = &container;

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
        testClient.msgBuffer_.msg.emplace<ServerMsgs::FindServiceNotification>(1,
                                                                               instanceId,
                                                                               0,
                                                                               findServiceId,
                                                                               static_cast<uint8_t>(0U));
        EXPECT_CALL(testClient.findServiceDispatcher_, addFindServiceInvocation);
        testClient.receive(socket, msg);
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a SyncAcknowledge**
///
/// **Test Steps**
///
///  1. Call receive() with a sync acknowledge message.
///
/// **Expected Result**
///
///  1. post() of the internal reply received signal was called.
///
/// @endverbatim
TEST_F(Client_UT, receive_SyncAcknowledge)
{
    EXPECT_CALL(testClient.replyReceivedSignal_, post);
    auto msg = ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>(port);
    testClient.receive(socket, msg);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a CheckProxyGrantReply**
///
/// **Test Steps**
///
///  1. Set the expected reply to kNone.
///  2. Call receive() with a CheckProxyGrantReply message.
///  3. Set the expected reply to kCheckProxyGrantReply.
///  4. Call receive() with a CheckProxyGrantReply message containing kGrantEnforcementError.
///
/// **Expected Result**
///
///  1. The first receive() call did not execute post() of the internal reply
///     received signal.
///  2. The second receive() call executed post() of the internal reply received
///     signal, set the ``expectedReply_`` to kNone and check that the
///     replyBuffer_.msg is containing the error kGrantEnforcementError
///
/// @endverbatim
TEST_F(Client_UT, receive_CheckProxyGrantReply)
{
    // Receive an unexpected reply
    {
        auto msg                  = ServerMsgs::CreateDatagram<ServerMsgs::CheckProxyGrantReply>(port, ComErrc::kOk);
        testClient.expectedReply_ = ServerMsgs::Type::kNone;
        EXPECT_CALL(testClient.replyReceivedSignal_, post).Times(0);
        testClient.receive(socket, msg);
    }

    // Receive an expected reply with one instanceId
    {
        auto msg = ServerMsgs::CreateDatagram<ServerMsgs::CheckProxyGrantReply>(port, ComErrc::kGrantEnforcementError);
        testClient.expectedReply_ = ServerMsgs::Type::kCheckProxyGrantReply;
        EXPECT_CALL(testClient.replyReceivedSignal_, post);
        testClient.receive(socket, msg);
        ASSERT_EQ(testClient.replyBuffer_.msg.get<ServerMsgs::CheckProxyGrantReply>().returnCode,
                  ComErrc::kGrantEnforcementError);
        ASSERT_EQ(testClient.expectedReply_, ServerMsgs::Type::kNone);
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive when type of ServerMsg is kNone**
///
/// **Test Steps**
///
///  1. Call receive() when type of ServerMsg is kNone.
///
/// **Expected Result**
///
///  1. No throw
///
/// @endverbatim
TEST_F(Client_UT, receive_None)
{
    auto msg           = pipc::transport::Datagram<ServerMsg>{};
    msg.payload().idx_ = static_cast<uint8_t>(ServerMsgs::Type::kNone);
    EXPECT_NO_THROW(testClient.receive(socket, msg));
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call send with internal error**
///
/// **Test Steps**
///
///  1. Mock trySend_() of the socket to return kGeneralError.
///  2. Call send() with a instance id list message.
///
/// **Expected Result**
///
///  1. trySend_() of the socket was called.
///  2. CriticalError() of the error handler was called.
///
/// @endverbatim
TEST_F(Client_UT, send)
{
    // Sending to the socket fails
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::VersionedInstanceIdList>(port);
    EXPECT_CALL(socket, trySend_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError);
    testClient.send(msg);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call send with invalid socket**
///
/// **Test Steps**
///
///  1. Call send() with a an invalid socket
///
/// **Expected Result**
///
///  2. CriticalError() of the error handler was called.
///
/// @endverbatim
TEST_F(Client_UT, send_invalid_socket)
{
    auto msg           = ClientMsgs::CreateDatagram<ClientMsgs::VersionedInstanceIdList>(port);
    testClient.socket_ = nullptr;

    EXPECT_CALL(errorHandler, CriticalError(StrEq("Socket was not assigned."))).Times(1).WillOnce(::testing::Invoke([]() {
        throw std::runtime_error("Socket was not assigned.");
    }));

    try
    {
        testClient.send(msg);
        FAIL() << "No critical error occured.";
    }
    catch (const std::runtime_error& errMsg)
    {
        EXPECT_STREQ("Socket was not assigned.", errMsg.what());
    }
    catch (...)
    {
        FAIL() << "Another critical error occured.";
    }
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to sendRemainingInstanceIds**
///
/// **Test Steps**
///
///  1. Call sendRemainingInstanceIds() with a list containing a single instance
///     id.
///  2. Mock trySend_() of the socket to return kOk once.
///  3. Call sendRemainingInstanceIds() with a list containing two instance ids.
///  4. Mock trySend_() of the socket to return kOk once.
///  5. Call sendRemainingInstanceIds() with a list containing four instance
///     ids.
///  6. Mock trySend_() of the socket to return kOk twice.
///  7. Call sendRemainingInstanceIds() with a list containing five instance
///     ids.
///
/// **Expected Result**
///
///  1. The first call of sendRemainingInstanceIds() did not execute trySend_().
///  2. The second call of sendRemainingInstanceIds() executed trySend_() once.
///  3. The third call of sendRemainingInstanceIds() executed trySend_() once.
///  4. The fourth call of sendRemainingInstanceIds() executed trySend_() twice.
///
/// @endverbatim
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
        EXPECT_CALL(socket, trySend_)
            .Times(2)
            .WillOnce(Return(pipc::ReturnCode::kOk))
            .WillOnce(Return(pipc::ReturnCode::kOk));
        testClient.sendRemainingInstanceIds(instanceIds);
    }
}

} // namespace sd_ut
} // namespace test
