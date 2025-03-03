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

#include "mockins/com/ErrorHandler.hpp"

// PIPC mockins
#include "mockins/com/iam/Iam.hpp"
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
#include "utils/Helpers.hpp"
#include "utils/Matchers.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;
namespace test_helpers = com::utils::helpers;

static constexpr InstanceId instanceId0 = 0;
static constexpr InstanceId instanceId1 = 1;
static constexpr InstanceId instanceId2 = 2;
static constexpr InstanceId instanceId3 = 3;
static constexpr InstanceId instanceId4 = 4;
static constexpr MinorVersion minor0    = 0;
static constexpr VersionedServiceId versionedServiceId0{0, 1};
static constexpr VersionedServiceId versionedServiceId1{1, 1};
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
static RequiredVersionedInstanceId requiredVersionedInstanceIdAll{ALL_INSTANCE_IDS, 0, false};

static FindServiceId findServiceId0 = 0;
static FindServiceId findServiceId1 = 1;
static FindServiceId findServiceId2 = 2;

static constexpr pipc::transport::Port serverPort = SdPortExplicitIpc;
static constexpr pipc::transport::Port port       = pipc::transport::MakePort(SdPortExplicitIpc);

static constexpr pipc::session::ProviderId providerId{1337, 227, 228};

using pipc::network::Socket;

namespace test
{
namespace sd_ut
{
/// @defgroup Server_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Server_UT
///     :id: TS_UT_SERVER
///     :status: accepted
///     :tests: SC_COM_SD
///     :tags: test_interface, test_equi_class
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the Server
///          class.
///
///      **Test Design**
///
///          Create an instance with a mocked PIPC runtime where
///          registerProvider() and the dispatcher's registerCbk_() return kOk,
///          call doRegistration() and execute the various member functions.
///
///          .. doxygengroup:: Server_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
class ServerSub : public Server
{
public:
    ServerSub(pipc::transport::Port port,
              const ProviderId& id,
              std::shared_ptr<iam::Iam> iamChecker,
              NetworkBindingEnum binding,
              pipc::rte::IRuntime& runtime)
        : Server(port, id, iamChecker, binding, runtime)
    {
    }

    MOCK_METHOD2(handleRegistration, bool(VersionedServiceId&, VersionedInstanceId));
};

class Server_UT : public Test
{
public:
    Server_UT()
    {
        iamMock                 = std::make_shared<iam::Iam>();
        com::mock::ErrorHandler = &errorHandler;
        EXPECT_CALL(pipcRuntime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(dispatcher, registerCbk_).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipcRuntime, registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(dispatcher, unregisterCbk).WillRepeatedly(Return());
        EXPECT_CALL(pipcRuntime, unregisterProvider).WillRepeatedly(Return());
        testServerOptional.emplace(serverPort, providerId, iamMock, NetworkBindingEnum::IPC, pipcRuntime);
        testServer.doRegistration();
    }

    // Helper method to fill registry
    template<typename Key, typename Value, size_t Size>
    void fillFirstRegistry(FirstLevelRegistry<Key, Value, Size>& registry)
    {
        for (size_t idx = 0UL; idx < Size; ++idx)
        {
            registry.entries_[idx].occupied = true;
        }
    }

    // Helper method to fill registry
    template<typename Key, typename Value, size_t Size>
    void fillSecondRegistry(SecondLevelRegistry<Key, Value, Size>& registry)
    {
        for (size_t idx = 0UL; idx < Size; ++idx)
        {
            registry.entries_[idx].occupied = true;
        }
    }

    size_t countSomeInstanceRequesterInstanceIds(const Server::SomeInstanceRequester& someRequester)
    {
        if (!someRequester.firstInstance.occupied)
        {
            return 0UL;
        }

        size_t size   = 1UL;
        auto entryPtr = someRequester.firstInstance.next;
        while (entryPtr)
        {
            ++size;
            entryPtr = entryPtr->next;
        }

        return size;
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
    pipc::network::Socket socket1;

    /** @brief The second mocked(-in) PIMP Socket. */
    pipc::network::Socket socket2;

    /** @brief The third mocked(-in) PIMP Socket. */
    pipc::network::Socket socket3;

    /** @brief The 4th mocked(-in) PIMP Socket. */
    pipc::network::Socket socket4;

    /** @brief The 5th mocked(-in) PIMP Socket. */
    pipc::network::Socket socket5;

    /** @brief Mocked error handler. */
    com::mock::Mock_ErrorHandler errorHandler;

    /** @brief Mock Iam checker */
    std::shared_ptr<iam::Iam> iamMock;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Server> testServerOptional;
    Server& testServer = *testServerOptional;
};

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to doRegistration()**
///
/// **Test Steps**
///
///  1. Mock registerCbk_() of the dispatcher to return kGeneralError.
///  2. Mock CriticalError().
///  3. Call doRegistration().
///  4. Mock registerCbk_() of the dispatcher to return kOk.
///  5. Mock registerProvider() of the dispatcher to return kGeneralError.
///  6. Mock CriticalError().
///  7. Call doRegistration().
///
/// **Expected Result**
///
///  1. CriticalError() of the error handler was called.
///
/// @endverbatim
TEST_F(Server_UT, doRegistration)
{
    // The dispatcher's registerCbk fails
    EXPECT_CALL(dispatcher, registerCbk_).Times(AnyNumber()).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    testServer.doRegistration();

    // The runtime's registerProvider fails
    EXPECT_CALL(dispatcher, registerCbk_).Times(AnyNumber()).WillOnce(Return(pipc::ReturnCode::kOk));
    EXPECT_CALL(pipcRuntime, registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    testServer.doRegistration();
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getProviderId()**
///
/// **Test Steps**
///
///  1. Call getProviderId().
///
/// **Expected Result**
///
///  1. The returned value is equal to providerId.
///
/// @endverbatim
TEST_F(Server_UT, getProviderId)
{
    ASSERT_EQ(testServer.getProviderId(), providerId);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getPort()**
///
/// **Test Steps**
///
///  1. Call getPort().
///
/// **Expected Result**
///
///  1. The returned value is equal to sd::SdPortExplicitIpc.
///
/// @endverbatim
TEST_F(Server_UT, getPort)
{
    ASSERT_EQ(testServer.getPort(), sd::SdPortExplicitIpc);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to getSegmentSize()**
///
/// **Test Steps**
///
///  1. Call getSegmentSize().
///
/// **Expected Result**
///
///  1. The returned value is equal to 0UL.
///
/// @endverbatim
TEST_F(Server_UT, getSegmentSize)
{
    ASSERT_EQ(testServer.getSegmentSize(), 0UL);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to isProvider()**
///
/// **Test Steps**
///
///  1. Call isProvider().
///
/// **Expected Result**
///
///  1. The returned value equals true.
///
/// @endverbatim
TEST_F(Server_UT, isProvider)
{
    ASSERT_TRUE(testServer.isProvider());
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to init()**
///
/// **Test Steps**
///
///  1. Call init().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Server_UT, init)
{
    testServer.init();
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onProviderOnline()**
///
/// **Test Steps**
///
///  1. Call onProviderOnline().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Server_UT, onProviderOnline)
{
    testServer.onProviderOnline(socket1, {});
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onProviderOffline()**
///
/// **Test Steps**
///
///  1. Call onProviderOffline().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Server_UT, onProviderOffline)
{
    testServer.onProviderOffline();
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to onSocketOffline()**
///
/// **Test Steps**
///
///  1. Add three service info instances with two different sockets.
///  2. Call onSocketOffline().
///
/// **Expected Result**
///
///  1. The call removed all service instances connected to the socket1 that was
///     passed to onSocketOffline().
///
/// @endverbatim
TEST_F(Server_UT, onSocketOffline)
{
    pipc::network::Socket notAffectedSocket;

    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    testServer.instances_.addMember(serviceInfo, {&notAffectedSocket, versionedInstanceId0, false});
    testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId1, false});
    testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId2, true});

    testServer.onSocketOffline(socket1);

    EXPECT_NE(testServer.findInstanceFromService(serviceInfo, instanceId0), testServer.instances_.getInvalidIterator());
    EXPECT_EQ(testServer.findInstanceFromService(serviceInfo, instanceId1), testServer.instances_.getInvalidIterator());
    EXPECT_EQ(testServer.findInstanceFromService(serviceInfo, instanceId2), testServer.instances_.getInvalidIterator());
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to fillAvailableInstanceIds()**
///
/// **Test Steps**
///
///  1. Add two service instances where the first is not offered and the second
///     one is offered.
///  2. Call fillAvailableInstanceIds() with the id of the first instance.
///  3. Call fillAvailableInstanceIds() with the id of the second instance.
///  4. Call fillAvailableInstanceIds() to get all instance ids.
///  5. Call fillAvailableInstanceIds() with the id of the first instance but from different service.
///
/// **Expected Result**
///
///  1. The first call fills the list with 1 item holding NO_INSTANCE_IDS
///     and NO_MINOR_VERSION.
///  2. The second call fills the list with 1 item holding the instance id and
///     minor version of the second instance.
///  3. The third call fills the list with 1 item holding the instance id and
///     minor version of the second instance.
///  3. The fourth call fills the list with 1 item holding NO_INSTANCE_IDS
///     and NO_MINOR_VERSION.
///
/// @endverbatim
TEST_F(Server_UT, fillAvailableInstanceIds)
{
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, false});
    testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId1, true});

    VersionedInstanceIdArray availableInstanceIds{};

    // Ask for instanceId0
    {
        Server::PendingRequestInstances::EntryInfo instanceEntry{requiredVersionedInstanceId0};
        auto requiredInstancesIdsIt     = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
        size_t availableInstanceIdsSize = testServer.fillAvailableInstanceIds(availableInstanceIds,
                                                                              versionedServiceId0,
                                                                              requiredInstancesIdsIt);
        ASSERT_EQ(availableInstanceIdsSize, 1UL);
        ASSERT_EQ(static_cast<InstanceId>(availableInstanceIds[0].instanceId), NO_INSTANCE_IDS);
        ASSERT_EQ(availableInstanceIds[0].minorVersion, NO_MINOR_VERSION);
    }

    // Ask for instanceId1
    {
        Server::PendingRequestInstances::EntryInfo instanceEntry{requiredVersionedInstanceId1};
        auto requiredInstancesIdsIt     = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
        size_t availableInstanceIdsSize = testServer.fillAvailableInstanceIds(availableInstanceIds,
                                                                              versionedServiceId0,
                                                                              requiredInstancesIdsIt);
        ASSERT_EQ(availableInstanceIdsSize, 1UL);
        ASSERT_EQ(static_cast<InstanceId>(availableInstanceIds[0].instanceId), versionedInstanceId1.instanceId);
        ASSERT_EQ(availableInstanceIds[0].minorVersion, versionedInstanceId1.minorVersion);
    }

    // Ask for all instanceIds
    {
        Server::PendingRequestInstances::EntryInfo instanceEntry{
            RequiredVersionedInstanceId{ALL_INSTANCE_IDS, 3, false}};
        auto requiredInstancesIdsIt     = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
        size_t availableInstanceIdsSize = testServer.fillAvailableInstanceIds(availableInstanceIds,
                                                                              versionedServiceId0,
                                                                              requiredInstancesIdsIt);
        ASSERT_EQ(availableInstanceIdsSize, 1UL);
        ASSERT_EQ(static_cast<InstanceId>(availableInstanceIds[0].instanceId), versionedInstanceId1.instanceId);
        ASSERT_EQ(availableInstanceIds[0].minorVersion, versionedInstanceId1.minorVersion);
    }

    // Ask for instanceId0 from not registered service
    {
        Server::PendingRequestInstances::EntryInfo instanceEntry{requiredVersionedInstanceId0};
        auto requiredInstancesIdsIt     = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
        size_t availableInstanceIdsSize = testServer.fillAvailableInstanceIds(availableInstanceIds,
                                                                              versionedServiceId0,
                                                                              requiredInstancesIdsIt);
        ASSERT_EQ(availableInstanceIdsSize, 1UL);
        ASSERT_EQ(static_cast<InstanceId>(availableInstanceIds[0].instanceId), NO_INSTANCE_IDS);
        ASSERT_EQ(availableInstanceIds[0].minorVersion, NO_MINOR_VERSION);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Wrapper to receive a message**
///
/// **Test Steps**
///
///  1. Call Receive() with a message where the index is set to 0xFF.
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Server_UT, Receive)
{
    // Sending an invalid message
    pipc::transport::Datagram<ClientMsg> msg{};
    msg.payload().idx_ = 0xFFU;
    Server::Receive(testServer, socket1, msg);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a RegisterServiceRequest**
///
/// **Test Steps**
///
///  #. Call receive() with a register service request message where OfferService
///     is not granted.
///  #. Call receive() with a register service request message containing an
///     invalid instance id.
///  #. Call receive() with a register service request message containing a
///     valid instance id but services registry is full.
///  #. Call receive() with a register service request message containing a
///     valid instance id but instances registry is full.
///  #. Call receive() with a register service request message containing a
///     valid instance id.
///  #. Call receive() with a register service request message containing the
///     same id as before.
///
/// **Expected Result**
///
///  #. The first call executed trySend_() of the socket1 with a reply indicating
///     kGrantEnforcementError.
///  #. The second call executed trySend_() of the socket1 with a reply indicating
///     kNetworkBindingFailure.
///  #. The third call executed trySend_() of the socket1 with a reply
///     indicating kNetworkBindingFailure.
///  #. The fourth call executed trySend_() of the socket1 with a reply indicating
///     kNetworkBindingFailure.
///  #. The fifth call executed trySend_() of the socket1 with a reply
///     indicating success.
///  #. The sixth call executed trySend_() of the socket1 with a reply indicating
///     kNetworkBindingFailure.
///
/// @endverbatim
TEST_F(Server_UT, receive_RegisterServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::RegisterServiceRequest>(port,
                                                                              versionedServiceId0,
                                                                              versionedInstanceIdAll);
    auto& msgContent = msg.payload().get<ClientMsgs::RegisterServiceRequest>();

    Socket socket1;

    // Registering without OfferService granted shall send an error
    {
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(false));
        EXPECT_CALL(socket1,
                    trySend_(ContainsMsg(
                        ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                     ComErrc::kGrantEnforcementError))));
        testServer.receive(socket1, msg);
    }

    // Registering with invalid instanceId shall not work
    {
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(ContainsMsg(
                        ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                     ComErrc::kNetworkBindingFailure))));
        testServer.receive(socket1, msg);
    }

    msgContent.instanceId = instanceId0;

    // Registering with valid instanceId when services registry is full shall not work
    {
        fillFirstRegistry(testServer.services_);
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(ContainsMsg(
                        ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                     ComErrc::kNetworkBindingFailure))));
        testServer.receive(socket1, msg);
        testServer.services_.entries_[0UL].occupied = false;
    }

    // Registering with valid instanceId when instances registry is full shall not work
    {
        fillSecondRegistry(testServer.instances_);
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(ContainsMsg(
                        ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                     ComErrc::kNetworkBindingFailure))));
        testServer.receive(socket1, msg);
        testServer.instances_.entries_[0UL].occupied = false;
    }

    // First registration with valid instanceId shall work
    {
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(
                        ContainsMsg(ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port, ComErrc::kOk))));
        testServer.receive(socket1, msg);
    }

    // Second registration with same serviceId/instanceId shall fail
    {
        EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(ContainsMsg(
                        ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port,
                                                                                     ComErrc::kNetworkBindingFailure))));
        testServer.receive(socket1, msg);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a RegisterServiceRequest when handleRegistration returns false**
///
/// **Test Steps**
///
///  1. Call receive().
///
/// **Expected Result**
///
///  1. instances is empty.
///
/// @endverbatim
TEST_F(Server_UT, receive_RegisterServiceRequest_handleRegistration_false)
{
    ServerSub testServerSub(serverPort, providerId, iamMock, NetworkBindingEnum::IPC, pipcRuntime);
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterServiceRequest>(port,
                                                                              versionedServiceId0,
                                                                              versionedInstanceId0);
    EXPECT_CALL(*iamMock, isOfferGranted).WillOnce(Return(true));
    EXPECT_CALL(testServerSub, handleRegistration).WillOnce(Return(false));
    testServerSub.receive(socket1, msg);

    EXPECT_EQ(testServer.instances_.size(), 0UL);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive an UnregisterServiceNotification**
///
/// **Test Steps**
///
///  #. Call receive() with a unregister service notification message
///     referencing a non existing service.
///  #. Register a service.
///  #. Call receive() with a unregister service notification message
///     referencing a non existing instance.
///  #. Register an instance that is not offered.
///  #. Call receive() with a unregister service notification message
///     referencing the registered instance and an invalid socket1.
///  #. Call receive() with a unregister service notification message
///     referencing the registered instance.
///  #. Register an instance that is offered.
///  #. Call receive() with a unregister service notification message
///     referencing the registered instance.
///
/// **Expected Result**
///
///  1. The 3rd call did not remove the instance.
///  2. The 4th call removed the instance.
///  3. The 5th call removed the instance.
///
/// @endverbatim
TEST_F(Server_UT, receive_UnregisterServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterServiceNotification>(port,
                                                                                     versionedServiceId0,
                                                                                     versionedInstanceId0);

    Socket invalidSocket;

    // Unregister without a matching service
    testServer.receive(socket1, msg);

    // versionedServiceId0 is registered now
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    // Unregister without a matching instance
    testServer.receive(socket1, msg);

    // instanceId0 is registered now
    auto instanceInfoIt = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, false});
    ASSERT_NE(instanceInfoIt, testServer.instances_.getInvalidIterator());

    // Unregister from invalid socket1
    testServer.receive(invalidSocket, msg);
    ASSERT_NE(testServer.findInstanceFromService(serviceInfo, instanceId0), testServer.instances_.getInvalidIterator());

    // Unregister from valid socket1 while not offering
    testServer.receive(socket1, msg);
    ASSERT_EQ(testServer.findInstanceFromService(serviceInfo, instanceId0), testServer.instances_.getInvalidIterator());

    // Unregister from valid socket1 while offering
    testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, true});
    testServer.receive(socket1, msg);
    ASSERT_EQ(testServer.findInstanceFromService(serviceInfo, instanceId0), testServer.instances_.getInvalidIterator());
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a StartOfferServiceNotification**
///
/// **Test Steps**
///
///  #. Call receive() with a start offer service notification message
///     referencing a non existing service.
///  #. Register a service.
///  #. Call receive() with a start offer service notification message
///     referencing a non existing instance.
///  #. Register an instance that is not offered.
///  #. Call receive() with a start offer service notification message
///     referencing the registered instance and an invalid socket1.
///  #. Call receive() with a start offer service notification message
///     referencing the registered instance.
///  #. Call receive() with a start offer service notification message
///     referencing the registered instance.
///
/// **Expected Result**
///
///  1. After the second call the registered instance is not marked as offered.
///  2. After the third call the registered instance is marked as offered.
///  3. After the fourth call the registered instance is marked as offered.
///
/// @endverbatim
TEST_F(Server_UT, receive_StartOfferServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferServiceNotification>(port,
                                                                                     versionedServiceId0,
                                                                                     versionedInstanceId0);

    Socket invalidSocket;

    // Receive without a matching service
    testServer.receive(socket1, msg);

    // versionedServiceId0 is registered now
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    // Receive without a matching instance
    testServer.receive(socket1, msg);

    // instanceId0 is registered now
    auto instanceIt = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, false});
    ASSERT_NE(instanceIt, testServer.instances_.getInvalidIterator());
    auto& instanceInfo = instanceIt->value;

    // Receive from invalid socket1
    testServer.receive(invalidSocket, msg);
    ASSERT_FALSE(instanceInfo.isOffered);

    // Receive from valid socket1 while not offering
    testServer.receive(socket1, msg);
    ASSERT_TRUE(instanceInfo.isOffered);

    // Receive from valid socket1 while offering
    testServer.receive(socket1, msg);
    ASSERT_TRUE(instanceInfo.isOffered);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a StopOfferServiceNotification**
///
/// **Test Steps**
///
///  #. Call receive() with a stop offer service notification message
///     referencing a non existing service.
///  #. Register a service.
///  #. Call receive() with a stop offer service notification message
///     referencing a non existing instance.
///  #. Register an instance that is offered.
///  #. Call receive() with a stop offer service notification message
///     referencing the registered instance and an invalid socket1.
///  #. Call receive() with a stop offer service notification message
///     referencing the registered instance.
///  #. Call receive() with a stop offer service notification message
///     referencing the registered instance.
///
/// **Expected Result**
///
///  1. After the second call the registered instance is still marked as
///     offered.
///  2. After the third call the registered instance is not marked as offered.
///  3. After the fourth call the registered instance is not marked as offered.
///
/// @endverbatim
TEST_F(Server_UT, receive_StopOfferServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopOfferServiceNotification>(port,
                                                                                    versionedServiceId0,
                                                                                    versionedInstanceId0);

    Socket invalidSocket;

    // Receive without a matching service
    testServer.receive(socket1, msg);

    // versionedServiceId0 is registered and offering now
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    // Receive without a matching instance
    testServer.receive(socket1, msg);

    // instanceId0 is registered and offering now
    auto instanceIt = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, false});
    ASSERT_NE(instanceIt, testServer.instances_.getInvalidIterator());
    auto& instanceInfo     = instanceIt->value;
    instanceInfo.isOffered = true;

    // Receive from invalid socket1
    testServer.receive(invalidSocket, msg);
    ASSERT_TRUE(instanceInfo.isOffered);

    // Receive from valid socket1 while offering
    testServer.receive(socket1, msg);
    ASSERT_FALSE(instanceInfo.isOffered);

    // Receive from valid socket1 while not offering
    testServer.receive(socket1, msg);
    ASSERT_FALSE(instanceInfo.isOffered);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a FindServiceRequest**
///
/// **Test Steps**
///
///  #. Call receive() with a find service request message with existing grant.
///  #. Call receive() with a find service request message with non-existing grant.
///  #. Increase the remainingInstanceIds.
///  #. Call receive() with a find service request message.
///  #. Call receive() with a find service request message.
///  #. Fill pendingRequests registry.
///  #. Call receive() with a find service request message.
///
/// **Expected Result**
///
///  #. Only the first and 5th call executes trySend_() of the socket1.
///  #. The list of pending requests contains one item after the second call.
///
/// @endverbatim
TEST_F(Server_UT, receive_FindServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::FindServiceRequest>(port,
                                                                          versionedServiceId0,
                                                                          requiredVersionedInstanceId0);
    auto& msgContent = msg.payload().get<ClientMsgs::FindServiceRequest>();

    { // Receive a request with only one message with existing grant
        EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));

        EXPECT_CALL(socket1,
                    trySend_(
                        AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kOk);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
    }

    { // Receive a request with only one message with non-existing grant
        EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(false));

        EXPECT_CALL(socket1,
                    trySend_(
                        AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kGrantEnforcementError);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
    }

    { // Receive a multi-part message
        msgContent.remainingInstanceIds++;
        EXPECT_CALL(socket1, trySend_).Times(0);
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
    }

    { // Receive a multi-part message, while the old one is not fully received yet
        EXPECT_CALL(socket1, trySend_).Times(0);
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
    }

    { // Receive a multi-part message but pendingRequest is full
        testServer.pendingRequests_.find(&socket1)->first = nullptr;
        fillFirstRegistry(testServer.pendingRequests_);
        EXPECT_CALL(socket1,
                    trySend_(
                        AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kNetworkBindingFailure);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a StartFindServiceRequest**
///
/// **Test Steps**
///
///  #. Call receive() with a start find service request message with existing grant.
///  #. Call receive() with a start find service request message with non-existing grant.
///  #. Increase the remainingInstanceIds.
///  #. Call receive() with a start find service request message.
///  #. Call receive() with a start find service request message.
///  #. Fill requiredInstances registry.
///  #. Call receive() with a start find service request message.
///
/// **Expected Result**
///
///  #. Only the first and 5th call executes trySend_() of the socket1.
///  #. The list of pending requests contains one item after the second call.
///
/// @endverbatim
TEST_F(Server_UT, receive_StartFindServiceRequest)
{
    auto msg         = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                               versionedServiceId0,
                                                                               requiredVersionedInstanceId0);
    auto& msgContent = msg.payload().get<ClientMsgs::StartFindServiceRequest>();

    { // Receive a request with only one message with existing grant
        EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kStartFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::StartFindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kOk);
                return pipc::ReturnCode::kOk;
            });
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceNotification))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceNotification>(arg);
                EXPECT_EQ(serverMsg.serviceId, versionedServiceId0.serviceId);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
    }

    { // Receive a request with only one message with non-existing grant
        EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(false));

        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kStartFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::StartFindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kGrantEnforcementError);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
    }

    { // Receive a multi-part message
        msgContent.remainingInstanceIds++;
        EXPECT_CALL(socket1, trySend_).Times(0);
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
    }

    { // Receive a multi-part message, while the old one is not fully received yet
        EXPECT_CALL(socket1, trySend_).Times(0);
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
    }

    { // Receive a multi-part message but requiredInstances is full
        testServer.pendingRequests_.erase(testServer.pendingRequests_.find(&socket1));
        fillSecondRegistry(testServer.requiredInstances_);
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kStartFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::StartFindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kNetworkBindingFailure);
                return pipc::ReturnCode::kOk;
            });
        testServer.receive(socket1, msg);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a StopFindServiceNotification**
///
/// **Test Steps**
///
///  #. Add one requester referencing a single instance and one requester
///     referencing all instances.
///  #. Call receive() with a stop find service notification containing a
///     non-existing handle.
///  #. Call receive() with a stop find service notification containing a
///     too big handle index.
///  #. Call receive() with a stop find service notification containing a
///     valid handle on an invalid socket1.
///  #. Call receive() with a stop find service notification containing a
///     valid handle.
///  #. Call receive() with a stop find service notification containing a
///     too big handle index.
///  #. Call receive() with a stop find service notification containing a
///     valid handle on an invalid socket1.
///  #. Call receive() with a stop find service notification containing a
///     valid handle.
///
/// **Expected Result**
///
///  #. Only the valid handles and socket1 remove the corresponding requesters
///
/// @endverbatim
TEST_F(Server_UT, receive_StopFindServiceNotification)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindServiceNotification>(port, findServiceId2);
    auto& stopFindServiceNotification = msg.payload().get<ClientMsgs::StopFindServiceNotification>();
    // This is needed because of weird behaviour when -O2 optimization with code coverage is used.
    stopFindServiceNotification.findServiceId = static_cast<uint16_t>(findServiceId2);
    auto serviceInfoIt                        = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;
    Socket invalidSocket;

    // Fill the requester list with some data
    Server::PendingRequestInstances::EntryInfo instanceEntry{
        RequiredVersionedInstanceId{InstanceId{instanceId0}, 0, false}};
    auto requiredInstancesIdsIt0 = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
    findServiceId0               = testServer.addServiceRequester(serviceInfo, socket1, requiredInstancesIdsIt0);
    ASSERT_NE(findServiceId0, INVALID_FINDSERVICE_ID);
    Server::PendingRequestInstances::EntryInfo allInstanceEntry{
        RequiredVersionedInstanceId{InstanceId{ALL_INSTANCE_IDS}, 0, false}};
    auto requestedInstanceIdsAllIt = testServer.requiredInstances_.createIteratorFromEntry(allInstanceEntry);
    findServiceId1                 = testServer.addServiceRequester(serviceInfo, socket1, requestedInstanceIdsAllIt);
    ASSERT_NE(findServiceId1, INVALID_FINDSERVICE_ID);

    // Receive a stop notification with not existing handle
    testServer.receive(socket1, msg);
    ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
    ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 1UL);

    // Receive a stop notification for a request of some instanceId ...
    {
        stopFindServiceNotification.findServiceId.fullId                      = std::numeric_limits<uint16_t>::max();
        stopFindServiceNotification.findServiceId.fields.allInstanceRequester = 0U;

        // ... handle too big
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 1UL);

        stopFindServiceNotification.findServiceId.fullId                      = static_cast<uint16_t>(findServiceId0);
        stopFindServiceNotification.findServiceId.fields.allInstanceRequester = 0U;

        // ... from an invalid socket1
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 1UL);

        // ... from a valid socket1
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 0UL);
    }

    // Receive a stop notification for a request of all instanceIds ...
    {
        stopFindServiceNotification.findServiceId.fullId                      = std::numeric_limits<uint16_t>::max();
        stopFindServiceNotification.findServiceId.fields.allInstanceRequester = 1U;

        // ... handle too big
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 0UL);

        stopFindServiceNotification.findServiceId.fullId                      = static_cast<uint16_t>(findServiceId1);
        stopFindServiceNotification.findServiceId.fields.allInstanceRequester = 1U;

        // ... from an invalid socket1
        testServer.receive(invalidSocket, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 0UL);

        // ... from a valid socket1
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.allInstanceRequesters_.keySize(serviceInfo), 0UL);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 0UL);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a VersionedInstanceIdList**
///
/// **Test Steps**
///
///  #. Call receive() with an invalid VersionedInstanceIdList.
///  #. Add a find service request to the list of pending requests with 5
///     remaining instance ids.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Add a start find service request to the list of pending requests with 6
///     remaining instance ids.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Add a find service request to the list of pending requests with 8
///     remaining instance ids.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Fill requiredInstances_ registry.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Add a start find service request to the list of pending requests with 9
///     remaining instance ids.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Fill requiredInstances_ registry.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///  #. Call receive() with a valid VersionedInstanceIdList with existing grant.
///
/// **Expected Result**
///
///  #. The third call executed trySend_() of the socket1 and cleared the list of
///     pending requests.
///  #. The fourth call extended the list of requested instance ids of the
///     existing pending request by 3 items.
///  #. The fifth call executed trySend_() of the socket1 twice, cleared the list
///     of pending requests and added a requester.
///  #. The 7th and 10th calls invalidate the request.
///  #. The 8th and 11th calls executed trySend_() of the socket1 only once.
///
/// @endverbatim
TEST_F(Server_UT, receive_VersionedInstanceIdList)
{
    size_t num = sizeof(ClientMsgs::VersionedInstanceIdList{}.instanceIds)
                 / sizeof(ClientMsgs::VersionedInstanceIdList{}.instanceIds[0]);
    auto msg           = ClientMsgs::CreateDatagram<ClientMsgs::VersionedInstanceIdList>(port);
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;

    // Receive an invalid msg
    testServer.receive(socket1, msg);

    // Receive a multi-part FindServiceRequest
    {
        ASSERT_TRUE(
            testServer.addOrReplacePendingRequest(socket1,
                                                  ClientMsgs::FindServiceRequest{versionedServiceId0,
                                                                                 requiredVersionedInstanceId0,
                                                                                 static_cast<uint8_t>(2U * num - 1U)}));
        auto requestIt = testServer.pendingRequests_.find(&socket1);
        ASSERT_NE(requestIt, testServer.pendingRequests_.end());
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
        ASSERT_EQ(testServer.requiredInstances_.keySize(requestIt->second), 1UL);

        // Intermediate list
        EXPECT_CALL(*iamMock, isFindGranted(_)).WillRepeatedly(Return(true));
        testServer.receive(socket1, msg);

        // Last list
        EXPECT_CALL(socket1,
                    trySend_(
                        AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kOk);
                EXPECT_EQ(serverMsg.serviceId, versionedServiceId0.serviceId);
                EXPECT_EQ(serverMsg.remainingInstanceIds, 0);
                return pipc::ReturnCode::kOk;
            })
            .RetiresOnSaturation();
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
        ASSERT_EQ(testServer.requiredInstances_.size(), 0UL);
    }

    // Receive a multi-part StartFindServiceRequest
    {
        ASSERT_TRUE(
            testServer.addOrReplacePendingRequest(socket1,
                                                  ClientMsgs::StartFindServiceRequest{versionedServiceId0,
                                                                                      requiredVersionedInstanceId0,
                                                                                      static_cast<uint8_t>(2 * num)}));
        auto requestIt = testServer.pendingRequests_.find(&socket1);
        ASSERT_NE(requestIt, testServer.pendingRequests_.end());
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
        ASSERT_EQ(testServer.requiredInstances_.keySize(requestIt->second), 1UL);

        // Intermediate list
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.requiredInstances_.keySize(requestIt->second), 1UL + num);

        // Last list
        EXPECT_CALL(*iamMock, isFindGranted).WillRepeatedly(Return(true));
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kStartFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::StartFindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kOk);
                return pipc::ReturnCode::kOk;
            })
            .RetiresOnSaturation();
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceNotification))))
            .WillOnce(Return(pipc::ReturnCode::kOk))
            .RetiresOnSaturation();
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.someInstanceRequesters_.keySize(serviceInfo), 1UL);
        ASSERT_EQ(countSomeInstanceRequesterInstanceIds(serviceInfo.someRequestersFirstEntry->value), 2 * num + 1);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
        ASSERT_EQ(testServer.requiredInstances_.size(), 0UL);
    }

    // Receive a multi-part FindServiceRequest but registry gets full
    {
        EXPECT_CALL(*iamMock, isFindGranted(_)).Times(0);
        ASSERT_TRUE(
            testServer.addOrReplacePendingRequest(socket1,
                                                  ClientMsgs::FindServiceRequest{versionedServiceId0,
                                                                                 requiredVersionedInstanceId0,
                                                                                 static_cast<uint8_t>(3U * num - 1U)}));
        auto requestIt = testServer.pendingRequests_.find(&socket1);
        ASSERT_NE(requestIt, testServer.pendingRequests_.end());
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
        ASSERT_EQ(testServer.requiredInstances_.keySize(requestIt->second), 1UL);

        // Intermediate list ok
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.requiredInstances_.size(), 4UL);
        EXPECT_FALSE(requestIt->second.error);

        // Fill registry so the request isn't ok
        fillSecondRegistry(testServer.requiredInstances_);
        testServer.receive(socket1, msg);
        EXPECT_TRUE(requestIt->second.error);

        // Clean some entries so there's space for the last list but the request is still invalid
        for (int i = COM_MAX_SD_REQUESTS - 1, j = 0; j < requestIt->second.remainingInstanceIds; ++j, --i)
        {
            testServer.requiredInstances_.entries_[i].occupied = false;
        }
        EXPECT_CALL(socket1,
                    trySend_(
                        AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::FindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kNetworkBindingFailure);
                return pipc::ReturnCode::kOk;
            })
            .RetiresOnSaturation();
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
        ASSERT_EQ(testServer.requiredInstances_.size(), 0UL);

        // Cleanup for next testcase
        for (auto i = 0UL; i < COM_MAX_SD_REQUESTS; ++i)
        {
            testServer.requiredInstances_.entries_[i].occupied = false;
        }
    }

    // Receive a multi-part StartFindServiceRequest but registry gets full
    {
        EXPECT_CALL(*iamMock, isFindGranted(_)).Times(0);
        ASSERT_TRUE(
            testServer.addOrReplacePendingRequest(socket1,
                                                  ClientMsgs::StartFindServiceRequest{versionedServiceId0,
                                                                                      requiredVersionedInstanceId0,
                                                                                      static_cast<uint8_t>(3U * num)}));
        auto requestIt = testServer.pendingRequests_.find(&socket1);
        ASSERT_NE(requestIt, testServer.pendingRequests_.end());
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 1UL);
        ASSERT_EQ(testServer.requiredInstances_.keySize(requestIt->second), 1UL);

        // Intermediate list ok
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.requiredInstances_.size(), 4UL);
        EXPECT_FALSE(requestIt->second.error);

        // Fill registry so the request isn't ok
        fillSecondRegistry(testServer.requiredInstances_);
        testServer.receive(socket1, msg);
        EXPECT_TRUE(requestIt->second.error);

        // Clean some entries so there's space for the last list but the request is still invalid
        for (int i = COM_MAX_SD_REQUESTS - 1, j = 0; j < requestIt->second.remainingInstanceIds; ++j, --i)
        {
            testServer.requiredInstances_.entries_[i].occupied = false;
        }
        EXPECT_CALL(socket1,
                    trySend_(AllOf(DatagramHasPort(port),
                                   DatagramServerMsgHasType(ServerMsgs::Type::kStartFindServiceReply))))
            .WillOnce([&](const void* arg) {
                auto& serverMsg = test_helpers::getServerMsgPayload<ServerMsgs::StartFindServiceReply>(arg);
                EXPECT_EQ(serverMsg.returnCode, ComErrc::kNetworkBindingFailure);
                return pipc::ReturnCode::kOk;
            })
            .RetiresOnSaturation();
        testServer.receive(socket1, msg);
        ASSERT_EQ(testServer.pendingRequests_.getUsedSize(), 0UL);
        ASSERT_EQ(testServer.requiredInstances_.size(), 0UL);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a SyncIndication**
///
/// **Test Steps**
///
///  1. Call receive() with a sync indication message.
///
/// **Expected Result**
///
///  1. trySend_() of the socket1 was called.
///
/// @endverbatim
TEST_F(Server_UT, receive_SyncIndication)
{
    EXPECT_CALL(socket1,
                trySend_(AllOf(DatagramHasPort(port), DatagramServerMsgHasType(ServerMsgs::Type::kSyncAcknowledge))))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>(port);
    testServer.receive(socket1, msg);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to handleRegistration()**
///
/// **Test Steps**
///
///  1. Call handleRegistration().
///
/// **Expected Result**
///
///  1. ???
///
/// @endverbatim
// TODO: This test doesn't verify
TEST_F(Server_UT, handleRegistration)
{
    // Nothing to test
    VersionedServiceId versionedServiceId{0, 0};
    testServer.handleRegistration(versionedServiceId, {});
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to handleFindServiceNotifications()**
///
/// **Test Steps**
///
///  1. Add a new service instance and a new requester.
///  2. Call handleFindServiceNotifications() with the instance id referenced by
///     the requester.
///  3. Call handleFindServiceNotifications() with another instance id.
///  4. Call handleFindServiceNotifications() after service has too many elements.
///
/// **Expected Result**
///
///  1. The first call executed trySend_() of the socket1 twice.
///  2. The second call executed trySend_() of the socket1 once.
///  3. The third call did not execute trySend_() of the socket1.
///
/// @endverbatim
TEST_F(Server_UT, handleFindServiceNotifications)
{
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;
    auto instanceIt   = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, true});
    EXPECT_NE(instanceIt, testServer.instances_.getInvalidIterator());
    auto allIt = testServer.allInstanceRequesters_.addMember(serviceInfo,
                                                             Server::AllInstanceRequester{&socket1, minor0, false});
    ASSERT_NE(allIt, testServer.allInstanceRequesters_.getInvalidIterator());
    config::RequiredVersionedInstanceId requiredVersionedInstanceId = {instanceId0, 0, false};
    Server::PendingRequestInstances::EntryInfo instanceEntry{requiredVersionedInstanceId};
    auto requiredVersionedInstanceIdsIt = testServer.requiredInstances_.createIteratorFromEntry(instanceEntry);
    auto someIt                         = testServer.someInstanceRequesters_
                      .addMember(serviceInfo, Server::SomeInstanceRequester{&socket1, *requiredVersionedInstanceIdsIt});
    ASSERT_NE(someIt, testServer.someInstanceRequesters_.getInvalidIterator());

    // Handle an update of instanceId0
    EXPECT_CALL(socket1, trySend_).Times(2);
    testServer.handleFindServiceNotifications(serviceInfo, versionedServiceId0, instanceId0);

    // Handle an update of instanceId1
    EXPECT_CALL(socket1, trySend_).Times(1);
    testServer.handleFindServiceNotifications(serviceInfo, versionedServiceId0, instanceId1);

    auto* someInstanceEntry = &someIt->value.firstInstance;

    // Handle an error
    for (uint i = 0; i <= std::numeric_limits<uint8_t>::max(); i++)
    {
        instanceIt = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, true});
        EXPECT_NE(instanceIt, testServer.instances_.getInvalidIterator());
        someInstanceEntry->next     = new Server::Server::PendingRequestInstances::EntryInfo{};
        someInstanceEntry           = someInstanceEntry->next;
        someInstanceEntry->occupied = true;
        someInstanceEntry->value    = requiredVersionedInstanceId;
    }
    EXPECT_CALL(socket1, trySend_).Times(0);
    testServer.handleFindServiceNotifications(serviceInfo, versionedServiceId0, instanceId0);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to send()**
///
/// **Test Steps**
///
///  1. Mock trySend_() of the socket1 to return kGeneralError.
///  2. Call send().
///
/// **Expected Result**
///
///  1. trySend_() of the socket1 was called.
///
/// @endverbatim
TEST_F(Server_UT, send)
{
    // Sending to the socket1 fails
    auto msg = pipc::transport::Datagram<ServerMsg>{};
    EXPECT_CALL(socket1, trySend_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    testServer.send(socket1, msg);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to sendRemainingInstanceIds()**
///
/// **Test Steps**
///
///  1. Call sendRemainingInstanceIds() with a single instance id.
///  2. Mock trySend_() of the socket1 to return kOk once.
///  3. Call sendRemainingInstanceIds() with two instance ids.
///  4. Mock trySend_() of the socket1 to return kOk once.
///  5. Call sendRemainingInstanceIds() with four instance ids.
///  6. Mock trySend_() of the socket1 to return kOk twice.
///  7. Call sendRemainingInstanceIds() with five instance ids.
///
/// **Expected Result**
///
///  1. The first call did not execute trySend_() of the socket1.
///  2. The second call executed trySend_() of the socket1 once.
///  3. The third call executed trySend_() of the socket1 once.
///  4. The fourth call executed trySend_() of the socket1 twice.
///
/// @endverbatim
TEST_F(Server_UT, sendRemainingInstanceIds)
{
    // The number of remainingInstanceIds is 0.
    {
        VersionedInstanceIdArray instanceIds{versionedInstanceId0};
        EXPECT_CALL(socket1, trySend_).Times(0);
        testServer.sendRemainingInstanceIds(socket1, instanceIds, 1UL);
    }

    // The number of remainingInstanceIds is less than the number that can be sent in one message.
    {
        VersionedInstanceIdArray instanceIds{versionedInstanceId0, versionedInstanceId1};
        EXPECT_CALL(socket1, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket1, instanceIds, 2UL);
    }

    // The number of RemainingInstanceIds is the same as the number that can be sent in one message.
    {
        VersionedInstanceIdArray instanceIds{versionedInstanceId0,
                                             versionedInstanceId1,
                                             versionedInstanceId2,
                                             versionedInstanceId3};
        EXPECT_CALL(socket1, trySend_).Times(1).WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket1, instanceIds, 4UL);
    }

    // The number of RemainingInstanceIds is the greater than the number that can be sent in one message.
    {
        VersionedInstanceIdArray instanceIds{versionedInstanceId0,
                                             versionedInstanceId1,
                                             versionedInstanceId2,
                                             versionedInstanceId3,
                                             versionedInstanceId4};
        EXPECT_CALL(socket1, trySend_)
            .Times(2)
            .WillOnce(Return(pipc::ReturnCode::kOk))
            .WillOnce(Return(pipc::ReturnCode::kOk));
        testServer.sendRemainingInstanceIds(socket1, instanceIds, 5UL);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to checkFindGrants ()**
///
/// **Test Steps**
///
///  1. Call checkFindGrants () with an empty instance id list.
///  2. Mock isFindGranted() of the *iamMock is never called.
///  3. Call checkFindGrants () with a list of 5 instance ids.
///  4. Mock isFindGranted() of the *iamMock is 5 times called and to return repeatedly true.
///  5. Call checkFindGrants () with a list of 5 instance ids.
///  6. Mock isFindGranted() of the *iamMock is one times called and returned false.
///  7. Call checkFindGrants () with a list of 5 instance ids.
///  8. Mock isFindGranted() of the *iamMock is 5 times called and returns true for the first four calls and false for
///  the last.
///
/// **Expected Result**
///
///  1. The first call must not call isFindGranted and is returns ComErrc::kOk.
///  2. The second call must call isFindGranted 5 times and returned ComErrc::kOk.
///  3. The third call must call isFindGranted 1 times and returned ComErrc::kGrantEnforcementError.
///  4. The fourth call must call isFindGranted 5 times and returned ComErrc::kGrantEnforcementError.
///
/// @endverbatim
TEST_F(Server_UT, checkFindGrants)
{
    auto requestIt = testServer.pendingRequests_.addMember(&socket1);
    ASSERT_NE(requestIt, testServer.pendingRequests_.end());
    auto requiredInstanceIdsIt = testServer.requiredInstances_.getFirstMember(requestIt->second);

    // First call of checkFindGrants
    {
        EXPECT_CALL(*iamMock, isFindGranted).Times(0);
        ASSERT_EQ(testServer.checkFindGrants(socket1, versionedServiceId0, requiredInstanceIdsIt), true);
    }

    // Add some required instances
    {
        RequiredVersionedInstanceIdContainer requiredInstanceIds{requiredVersionedInstanceId0,
                                                                 requiredVersionedInstanceId1,
                                                                 requiredVersionedInstanceId2,
                                                                 requiredVersionedInstanceId3,
                                                                 requiredVersionedInstanceId4};
        for (auto requiredVersionedInstanceId : requiredInstanceIds)
        {
            auto instanceIt = testServer.requiredInstances_.addMember(requestIt->second, requiredVersionedInstanceId);
            ASSERT_NE(instanceIt, testServer.requiredInstances_.getInvalidIterator());
        }

        requiredInstanceIdsIt = testServer.requiredInstances_.getFirstMember(requestIt->second);
    }

    // Second call of checkFindGrants
    {
        EXPECT_CALL(*iamMock, isFindGranted).Times(5).WillRepeatedly(Return(true));
        ASSERT_EQ(testServer.checkFindGrants(socket1, versionedServiceId0, requiredInstanceIdsIt), true);
    }

    // Third call of checkFindGrants
    {
        EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(false));
        ASSERT_EQ(testServer.checkFindGrants(socket1, versionedServiceId0, requiredInstanceIdsIt), false);
    }

    // Fourth call of checkFindGrants
    {
        EXPECT_CALL(*iamMock, isFindGranted)
            .WillOnce(Return(true))
            .WillOnce(Return(true))
            .WillOnce(Return(true))
            .WillOnce(Return(true))
            .WillOnce(Return(false));
        ASSERT_EQ(testServer.checkFindGrants(socket1, versionedServiceId0, requiredInstanceIdsIt), false);
    }
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a CheckProxyGrant**
///
/// **Test Steps**
///
///  1. Call receive() with a CheckProxyGrant message.
///  2. Increase the remainingInstanceIds.
///  3. Call receive() with a find service request message.
///  4. Call receive() with a find service request message.
///
/// **Expected Result**
///
///  1. Only the first call executed trySend_() of the socket1.
///  2. The list of pending requests contains one item after the second call.
///
/// @endverbatim
TEST_F(Server_UT, receive_CheckProxyGrant)
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::CheckProxyGrant>(port,
                                                                       instanceId4,
                                                                       static_cast<com::InstanceId>(
                                                                           versionedServiceId0.serviceId));

    // Receive a CheckProxyGrant - isFindGranted() is true
    EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));
    EXPECT_CALL(socket1,
                trySend_(ContainsMsg(ServerMsgs::CreateDatagram<ServerMsgs::CheckProxyGrantReply>(port, ComErrc::kOk))));
    testServer.receive(socket1, msg);

    // Receive a CheckProxyGrant - isFindGranted() is false
    EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(false));
    EXPECT_CALL(socket1,
                trySend_(ContainsMsg(
                    ServerMsgs::CreateDatagram<ServerMsgs::CheckProxyGrantReply>(port,
                                                                                 ComErrc::kGrantEnforcementError))));
    testServer.receive(socket1, msg);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to sendFindServiceReply()**
///
/// **Test Steps**
///
///  1. Add a new service instance and a new requester.
///  2. Call sendFindServiceReply() after service has too many elements.
///
/// **Expected Result**
///
///  1. The first call executed trySend_() of the socket1 once.
///
/// @endverbatim
TEST_F(Server_UT, sendFindServiceReply)
{
    testServer.binding_ = NetworkBindingEnum::RESERVED;
    auto serviceInfoIt  = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;
    auto instanceIt   = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, true});
    ASSERT_NE(instanceIt, testServer.instances_.getInvalidIterator());

    auto requestIt = testServer.pendingRequests_.addMember(&socket1);
    ASSERT_NE(requestIt, testServer.pendingRequests_.end());
    config::RequiredVersionedInstanceId requiredVersionedInstanceId = {instanceId0, 0, false};
    // Handle an error
    for (uint i = 0; i <= std::numeric_limits<uint8_t>::max() + 1; i++)
    {
        auto requiredInstanceIt = testServer.requiredInstances_.addMember(requestIt->second,
                                                                          requiredVersionedInstanceId);
        ASSERT_NE(requiredInstanceIt, testServer.requiredInstances_.getInvalidIterator());
    }
    auto requiredInstanceIdsIt = testServer.requiredInstances_.getFirstMember(requestIt->second);

    EXPECT_CALL(socket1, trySend_).Times(1);
    EXPECT_CALL(*iamMock, isFindGranted).Times(std::numeric_limits<uint8_t>::max() + 2).WillRepeatedly(Return(true));
    testServer.sendFindServiceReply(socket1, versionedServiceId0, requiredInstanceIdsIt);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to sendStartFindServiceReply()**
///
/// **Test Steps**
///
///  #. Call sendStartFindServiceReply() with a new service when the services registry is full.
///  #. Add a new service instance and a new requester.
///  #. Call sendStartFindServiceReply() but requester cannot be added due to someInstanceRequesters registry being full.
///  #. Call sendStartFindServiceReply() but requester cannot be added due to allInstanceRequesters registry being full.
///  #. Call sendStartFindServiceReply() after service has too many elements.
///
/// **Expected Result**
///
///  #. The 1st, 2nd, and 3rd calls execute trySend_() of the socket1 once with kNetworkBindingFailure.
///  #. The 4th call executes trySend_() of the socket1 once.
///
/// @endverbatim
TEST_F(Server_UT, sendStartFindServiceReply)
{
    testServer.binding_ = NetworkBindingEnum::RESERVED;

    auto requestIt = testServer.pendingRequests_.addMember(&socket1);
    ASSERT_NE(requestIt, testServer.pendingRequests_.end());
    config::RequiredVersionedInstanceId requiredVersionedInstanceId = {instanceId0, 0, false};
    auto requiredInstanceIt = testServer.requiredInstances_.addMember(requestIt->second, requiredVersionedInstanceId);
    ASSERT_NE(requiredInstanceIt, testServer.requiredInstances_.getInvalidIterator());
    auto requiredInstanceIdsIt = testServer.requiredInstances_.getFirstMember(requestIt->second);

    // Handle full services registry
    fillFirstRegistry(testServer.services_);
    EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));
    EXPECT_CALL(socket1,
                trySend_(ContainsMsg(
                    ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port,
                                                                                  ComErrc::kNetworkBindingFailure,
                                                                                  static_cast<uint16_t>(0U)))));
    testServer.sendStartFindServiceReply(socket1, versionedServiceId0, requiredInstanceIdsIt);
    testServer.services_.entries_[0UL].occupied = false;

    // Add a service
    auto serviceInfoIt = testServer.services_.addMember(versionedServiceId0);
    ASSERT_NE(serviceInfoIt, testServer.services_.end());
    auto& serviceInfo = serviceInfoIt->second;
    auto instanceIt   = testServer.instances_.addMember(serviceInfo, {&socket1, versionedInstanceId0, true});
    ASSERT_NE(instanceIt, testServer.instances_.getInvalidIterator());

    // Handle full someInstanceRequesters registry
    fillSecondRegistry(testServer.someInstanceRequesters_);
    EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));
    EXPECT_CALL(socket1,
                trySend_(ContainsMsg(
                    ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port,
                                                                                  ComErrc::kNetworkBindingFailure,
                                                                                  static_cast<uint16_t>(0U)))));
    testServer.sendStartFindServiceReply(socket1, versionedServiceId0, requiredInstanceIdsIt);
    testServer.someInstanceRequesters_.entries_[0U].occupied = false;

    // Handle full allInstanceRequesters registry
    requiredInstanceIdsIt->value.instanceId = ALL_INSTANCE_IDS;
    fillSecondRegistry(testServer.allInstanceRequesters_);
    EXPECT_CALL(*iamMock, isFindGranted).WillOnce(Return(true));
    EXPECT_CALL(socket1,
                trySend_(ContainsMsg(
                    ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port,
                                                                                  ComErrc::kNetworkBindingFailure,
                                                                                  static_cast<uint16_t>(0U)))));
    testServer.sendStartFindServiceReply(socket1, versionedServiceId0, requiredInstanceIdsIt);
    testServer.allInstanceRequesters_.entries_[0U].occupied = false;
    requiredInstanceIdsIt->value.instanceId                 = instanceId0;

    // Handle an error
    for (uint i = 0; i <= std::numeric_limits<uint8_t>::max(); i++)
    {
        auto requiredInstanceIt = testServer.requiredInstances_.addMember(requestIt->second,
                                                                          requiredVersionedInstanceId);
        ASSERT_NE(requiredInstanceIt, testServer.requiredInstances_.getInvalidIterator());
    }
    requiredInstanceIdsIt = testServer.requiredInstances_.getFirstMember(requestIt->second);
    EXPECT_CALL(socket1, trySend_).Times(1);
    EXPECT_CALL(*iamMock, isFindGranted).Times(std::numeric_limits<uint8_t>::max() + 2).WillRepeatedly(Return(true));
    testServer.sendStartFindServiceReply(socket1, versionedServiceId0, requiredInstanceIdsIt);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that isGrantDenied returns the value of grantDenied_**
///
/// **Test Steps**
///  Call isGrantDenied function.
///
/// **Expected Result**
///  The result will be the same as ``grantDenied_``.
///
/// @endverbatim
TEST_F(Server_UT, isGrantDenied)
{
    EXPECT_EQ(testServer.isGrantDenied(), testServer.grantDenied_);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that setGrantDenied set grantDenied_ true**
///
/// **Test Steps**
///  Call setGrantDenied function.
///
/// **Expected Result**
///  ``grantDenied_`` will be set to true.
///
/// @endverbatim
TEST_F(Server_UT, setGrantDenied)
{
    testServer.setGrantDenied();
    EXPECT_TRUE(testServer.grantDenied_);
}

/// @addtogroup Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that disconnected sockets are not notified about changes**
///
/// **Test Steps**
///
///  1. Receive a StartFindServiceRequest on socket2 for some instances
///  2. Receive a StartFindServiceRequest on socket3 for some instances
///  3. Receive a StartFindServiceRequest on socket4 for all instances
///  4. Receive a StartFindServiceRequest on socket5 for all instances
///  5. Receive a RegisterServiceRequest on socket1
///  6. Let socket2 go offline
///  7. Let socket4 go offline
///  8. Receive a StartOfferServiceNotification on socket1.
///  9. Let all sockets go offline
///
/// **Expected Result**
///
///  1. Step 1: Expect a reply on socket2
///  2. Step 2: Expect a reply on socket3
///  3. Step 3: Expect a reply on socket4
///  4. Step 4: Expect a reply on socket5
///  5. Step 5: Expect a reply on socket1
///  6. Step 8: No messages should be sent to socket2 nor socket4.
///  7. Step 8: A Notification should be sent to socket3 and socket5.
///
/// @endverbatim
TEST_F(Server_UT, cleanUpOnProcessDisconnect)
{
    EXPECT_CALL(*iamMock, isFindGranted(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*iamMock, isOfferGranted(_)).WillRepeatedly(Return(true));

    { // StartFindServiceRequest on socket2 for some instances
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                                   versionedServiceId0,
                                                                                   requiredVersionedInstanceId0);

        EXPECT_CALL(socket2, trySend_(_)).Times(2);
        testServer.receive(socket2, msg);
    }

    { // StartFindServiceRequest on socket3 for some instances
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                                   versionedServiceId0,
                                                                                   requiredVersionedInstanceId0);

        EXPECT_CALL(socket3, trySend_(_)).Times(2);
        testServer.receive(socket3, msg);
    }

    { // StartFindServiceRequest on socket4 for all instances
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                                   versionedServiceId0,
                                                                                   requiredVersionedInstanceIdAll);

        EXPECT_CALL(socket4, trySend_(_)).Times(2);
        testServer.receive(socket4, msg);
    }

    { // StartFindServiceRequest on socket5 for all instances
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port,
                                                                                   versionedServiceId0,
                                                                                   requiredVersionedInstanceIdAll);

        EXPECT_CALL(socket5, trySend_(_)).Times(2);
        testServer.receive(socket5, msg);
    }

    { // RegisterServiceRequest on socket1
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterServiceRequest>(port,
                                                                                  versionedServiceId0,
                                                                                  versionedInstanceId0);
        EXPECT_CALL(socket1, trySend_(_)).Times(1);
        testServer.receive(socket1, msg);
    }

    // socket2 goes offline
    testServer.onSocketOffline(socket2);

    // socket4 goes offline
    testServer.onSocketOffline(socket4);

    {
        // StartOfferServiceNotification on socket1.
        // No messages should be sent to socket2 nor socket4.
        // A Notification should be sent to socket3 and socket5.
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferServiceNotification>(port,
                                                                                         versionedServiceId0,
                                                                                         versionedInstanceId0);

        EXPECT_CALL(socket2, trySend_(_)).Times(0);
        EXPECT_CALL(socket3, trySend_(_)).Times(1);
        EXPECT_CALL(socket4, trySend_(_)).Times(0);
        EXPECT_CALL(socket5, trySend_(_)).Times(1);
        testServer.receive(socket1, msg);
    }

    {
        EXPECT_CALL(socket3, trySend_(_)).Times(1);
        EXPECT_CALL(socket5, trySend_(_)).Times(1);

        // all sockets go offline
        testServer.onSocketOffline(socket1);
        testServer.onSocketOffline(socket3);
        testServer.onSocketOffline(socket5);
    }
}

} // namespace sd_ut
} // namespace test
