//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// PIPC mockins
#include "mockins/com/iam/Iam.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/queue/MpScQueue.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Log-related mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "mockins/com/someip/FlatCfgReader_Static.hpp"
#include "mockins/com/someip/Runtime_Static.hpp"
#include "mockins/com/someip/gateway/SkeletonDelegate.hpp"
#include "mockins/secoc/SecOCAuthenticate.hpp"
#include "mockins/secoc/SecOCVerify.hpp"

// Mockin of the base class to facilitate testing
#include "mockins/com/sd/Server.hpp"

// Unit Under Test
#define private public
#define protected public
#include "Gateway.cpp"
#undef private
#undef protected

// Other includes
#include "Config.cpp"
#include "pipc/utils/Optional.hpp"
#include "sd/Config.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using pipc::network::Socket;

using namespace ara::com;
using namespace ara::com::secoc;
using namespace com::someip;
using namespace ::testing;
static constexpr ServiceId serviceId0       = 0;
static constexpr InstanceId instanceId0     = 0;
static constexpr InstanceId instanceId1     = 1;
static constexpr InstanceId instanceId2     = 2;
static constexpr MajorVersion majorVer0     = 1;
static constexpr MinorVersion minorVer0     = 0;
static constexpr pipc::transport::Port port = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));
static pipc::session::ProviderId ProviderIdSomeIp{
    pipc::session::ProviderId{static_cast<uint64_t>(2U), static_cast<uint64_t>(0U), static_cast<uint8_t>(0U)}};

/// @defgroup Gateway_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Gateway_UT
///     :id: TS_UT_Gateway
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of Gateway.
///
///     **Test Design**
///
///         Construct a new Gateway instance and call the various member functions.
///
///     .. doxygengroup:: Gateway_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Gateway_UT : public ::testing::Test
{
public:
    Gateway_UT()
    {
        testing::MockRuntime       = &someIpRuntime;
        testing::MockFlatCfgReader = &configReader;

        iamMock = std::make_shared<iam::Iam>();

        // Thread sync already tested in ProxyDelegate & SkeletonDelegate, so we ignore it here
        EXPECT_CALL(pipcRuntime, threadSync).Times(testing::AnyNumber());

        // Initialize with some valid config data
        std::vector<ServiceDefinition> serviceDefinitions;
        ServiceDefinition providedDefinition(validProvidedServiceDeployment.serviceId,
                                             validProvidedServiceDeployment.majorVer,
                                             validProvidedServiceDeployment.minorVer,
                                             static_cast<uint16_t>(validProvidedServiceDeployment.instanceId),
                                             true);
        serviceDefinitions.emplace_back(providedDefinition);

        ServiceDefinition requiredDefinition(validProvidedServiceDeployment.serviceId,
                                             validProvidedServiceDeployment.majorVer,
                                             validProvidedServiceDeployment.minorVer,
                                             static_cast<uint16_t>(validProvidedServiceDeployment.instanceId),
                                             false);
        serviceDefinitions.emplace_back(requiredDefinition);

        EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(true));
        EXPECT_CALL(configReader, getServiceInstances).WillOnce(ReturnRef(serviceDefinitions));

        // Initialize with a valid some/ip runtime
        EXPECT_CALL(someIpRuntime, isValid).WillOnce(Return(true));

        testGatewayOptional.emplace(iamMock);
    }

    // Helper method to fill registry
    template<typename Key, typename Value, size_t Size>
    void fillFirstRegistry(sd::FirstLevelRegistry<Key, Value, Size>& registry)
    {
        for (size_t idx = 0UL; idx < Size; ++idx)
        {
            registry.entries_[idx].occupied = true;
        }
    }

    // Helper method to fill registry
    template<typename Key, typename Value, size_t Size>
    void fillSecondRegistry(sd::SecondLevelRegistry<Key, Value, Size>& registry)
    {
        for (size_t idx = 0UL; idx < Size; ++idx)
        {
            registry.entries_[idx].occupied = true;
        }
    }

    static void TearDownTestSuite()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    /** @brief The mocked(-in) PIPC runtime. */
    pipc::sd::Runtime& pipcRuntime = pipc::sd::Runtime::GetInstance();

    /** @brief The mocked(-in) PIMP Socket. */
    pipc::network::Socket socket;

    /** @brief The mocked(-in) config reader. */
    Mock_FlatCfgReader configReader;

    /** @brief The mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Mock Iam. */
    std::shared_ptr<iam::Iam> iamMock;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Gateway> testGatewayOptional;
    Gateway& testGateway  = *testGatewayOptional;
    sd::Server& baseClass = *reinterpret_cast<sd::Server*>(&testGateway);

    /** @brief Some example configs. */
    ServiceDeployment validProvidedServiceDeployment{serviceId0, majorVer0, NO_MINOR_VERSION, instanceId0};
    ServiceDeployment invalidProvidedServiceDeployment{serviceId0, majorVer0, NO_MINOR_VERSION, instanceId1};
};

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct instances of EventSubscriberDelegate with different constructors.**
///
/// **Test Steps**
///  1. Mock configReader prepareServiceInstances to return false (failing)
///  2. Construct instance.
///  3. Mock configReader prepareServiceInstances to return true
///  4. Mock configReader getServiceInstances to return an empty vector of service definitions
///  5. Mock runtime isValid to return false.
///  6. Construct instance.
///
/// **Expected Result**
///  1. Expect that the construction of the instances fails
///
/// @endverbatim
TEST_F(Gateway_UT, Constructors)
{
    testing::Mock::AllowLeak(&configReader);
    testing::Mock::AllowLeak(&someIpRuntime);

    // ConfigReader fails
    testGatewayOptional.reset();
    EXPECT_CALL(configReader, prepareServiceInstances).Times(AnyNumber()).WillOnce(Return(false));
    EXPECT_DEATH(testGatewayOptional.emplace(iamMock), "");

    // Some/ip runtime initialization fails
    testGatewayOptional.reset();
    std::vector<ServiceDefinition> serviceDefinitions;
    EXPECT_CALL(configReader, prepareServiceInstances).Times(AnyNumber()).WillOnce(Return(true));
    EXPECT_CALL(configReader, getServiceInstances).Times(AnyNumber()).WillOnce(ReturnRef(serviceDefinitions));
    EXPECT_CALL(someIpRuntime, isValid).Times(AnyNumber()).WillOnce(Return(false));
    EXPECT_DEATH(testGatewayOptional.emplace(iamMock), "");
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to start and stop.**
///
/// **Test Steps**
///  1. Call start
///  2. Mock ``workerMsgs_.try_push`` to succeed
///  3. Mock ``workerMsgs_.try_pop`` to succeed and give a msgs::Exit message
///  4. Call stop
///
/// **Expected Result**
///  1. Expect that runtime startOffer is called when start is called
///  2. Expect that runtime stopOffer is called when stop is called
///
/// @endverbatim
TEST_F(Gateway_UT, start_stop)
{
    // Call start
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();

    // Call stop
    EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kOk));
    EXPECT_CALL(testGateway.workerMsgs_, try_pop).WillOnce([&](auto& v) {
        v = msgs::Exit{};
        return pipc::ReturnCode::kOk;
    });
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to start and stop and unable to send exit msg.**
///
/// **Test Steps**
///  1. Call start
///  2. Mock ``workerMsgs_.try_push`` to fail
///  3. Mock ``workerMsgs_.try_pop`` to fail with queue empty
///  4. Call stop
///
/// **Expected Result**
///  1. Expect that runtime startOffer is called when start is called
///  2. Expect that runtime stopOffer is called when stop is called
///
/// @endverbatim
TEST_F(Gateway_UT, start_stop_unable_to_send_exit)
{
    // Call start
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();

    // Call stop
    EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    EXPECT_CALL(testGateway.workerMsgs_, try_pop).WillOnce([&](auto&) { return pipc::ReturnCode::kQueueEmpty; });
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getProviderId.**
///
/// **Test Steps**
///  1. Call getProviderId
///
/// **Expected Result**
///  1. Expect that sd::ProviderIdSomeIp is returned
///
/// @endverbatim
TEST_F(Gateway_UT, getProviderId)
{
    ASSERT_EQ(testGateway.getProviderId(), ProviderIdSomeIp);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getPort.**
///
/// **Test Steps**
///  1. Call getPort
///
/// **Expected Result**
///  1. Expect that sd::SdPortSomeIp is returned
///
/// @endverbatim
TEST_F(Gateway_UT, getPort)
{
    ASSERT_EQ(testGateway.getPort(), sd::SdPortSomeIp);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getProvidedServiceDefinition.**
///
/// **Test Steps**
///  1. Fill ``serviceDefinitions_`` with multiple ServiceDefinitions
///  2. Call getProvidedServiceDefinition for a service version that has a provided service definition
///  3. Call getProvidedServiceDefinition for a service version that has 2 service definitions: one provided, one not
///  4. Call getProvidedServiceDefinition for a service version that has a not-provided service definition
///
/// **Expected Result**
///  1. For step 2: expect that the service with the correct service version is returned
///  2. For step 3: expect that the service with the correct service version that is provided is returned
///  3. For step 4: expect that nullptr is returned
///
/// @endverbatim
TEST_F(Gateway_UT, getProvidedServiceDefinition)
{
    ServiceDefinition service1(11, 1, 1, 12, false);
    ServiceDefinition service2(11, 1, 2, 12, true);
    ServiceDefinition service3(11, 2, 0, 12, false);
    ServiceDefinition service4(11, 2, 0, 12, true);
    testGateway.serviceDefinitions_.clear();
    testGateway.serviceDefinitions_.push_back(service1);
    testGateway.serviceDefinitions_.push_back(service2);
    testGateway.serviceDefinitions_.push_back(service3);
    testGateway.serviceDefinitions_.push_back(service4);
    auto serviceDefinition = testGateway.getProvidedServiceDefinition(11, 1, 2, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[1]);
    serviceDefinition = testGateway.getProvidedServiceDefinition(11, 2, 0, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[3]);
    serviceDefinition = testGateway.getProvidedServiceDefinition(11, 1, 1, 12);
    ASSERT_TRUE(serviceDefinition == nullptr);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getRequiredServiceDefinition.**
///
/// **Test Steps**
///  1. Fill ``serviceDefinitions_`` with multiple ServiceDefinitions
///  2. Call getProvidedServiceDefinition for a service version that has both provided and not provided services
///  3. Call getProvidedServiceDefinition for a service version that has multiple not provided services
///  4. Call getProvidedServiceDefinition for a service version that has only provided services
///
/// **Expected Result**
///  1. For step 2: expect that service which is not provided is returned
///  2. For step 3: expect that service with the higher minor version is returned
///  3. For step 4: expect that nullptr is returned
///
/// @endverbatim
TEST_F(Gateway_UT, getRequiredServiceDefinition)
{
    ServiceDefinition service1(11, 1, 1, 12, false);
    ServiceDefinition service2(11, 1, 2, 12, true);
    ServiceDefinition service3(11, 2, 0, 12, false);
    ServiceDefinition service4(11, 2, 2, 12, false);
    ServiceDefinition service5(11, 2, 1, 12, false);
    ServiceDefinition service6(11, 2, 0, 13, true);

    testGateway.serviceDefinitions_.clear();
    testGateway.serviceDefinitions_.push_back(service1);
    testGateway.serviceDefinitions_.push_back(service2);
    testGateway.serviceDefinitions_.push_back(service3);
    testGateway.serviceDefinitions_.push_back(service4);
    testGateway.serviceDefinitions_.push_back(service5);
    testGateway.serviceDefinitions_.push_back(service6);

    auto serviceDefinition = testGateway.getRequiredServiceDefinition(11, 1, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[0]);
    serviceDefinition = testGateway.getRequiredServiceDefinition(11, 2, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[3]);
    serviceDefinition = testGateway.getRequiredServiceDefinition(11, 2, 13);
    ASSERT_TRUE(serviceDefinition == nullptr);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to handleRegistration.**
///
/// **Test Steps**
///  1. Registering an invalid service
///  2. Registering a valid service for the first time
///  3. Registering a valid service a second time
///
/// **Expected Result**
///  1. For step 1: expect that the size of ``proxyDelegates_`` stays 0
///  2. For step 2: expect that the size of ``proxyDelegates_`` increases to 1
///  3. For step 3: expect that the size of ``proxyDelegates_`` stays 1
///
/// @endverbatim
TEST_F(Gateway_UT, handleRegistration)
{
    sd::VersionedServiceId validVersionedServiceId{validProvidedServiceDeployment.serviceId,
                                                   validProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId validVersionedInstanceId{validProvidedServiceDeployment.instanceId,
                                                     validProvidedServiceDeployment.minorVer};
    sd::VersionedServiceId invalidVersionedServiceId{invalidProvidedServiceDeployment.serviceId,
                                                     invalidProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId invalidVersionedInstanceId{invalidProvidedServiceDeployment.instanceId,
                                                       invalidProvidedServiceDeployment.minorVer};
    // Registering an invalid service
    {
        // Register it the first time
        ASSERT_FALSE(testGateway.handleRegistration(invalidVersionedServiceId, invalidVersionedInstanceId));
        ASSERT_EQ(testGateway.proxyDelegates_.size(), 0U);
    }

    // Registering a valid service
    {
        // Register it the first time
        ASSERT_TRUE(testGateway.handleRegistration(validVersionedServiceId, validVersionedInstanceId));
        ASSERT_EQ(testGateway.proxyDelegates_.size(), 1U);

        // Register it a second time to get the other branch
        ASSERT_TRUE(testGateway.handleRegistration(validVersionedServiceId, validVersionedInstanceId));
        ASSERT_EQ(testGateway.proxyDelegates_.size(), 1U);
    }
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Handling start offer & stop offer.**
///
/// **Test Steps**
///  1. Register a valid service and instance
///  2. Call handleStartOffer on the service and instance
///  3. Call handleStopOffer on the service and instance
///
/// **Expected Result**
///  1. For step 2: expect handleStartOffer of the base class is called and offerService from the runtime is called
///  2. For step 3: expect handleStopOffer of the base class is called and stopOfferService from the runtime is called
///
/// @endverbatim
TEST_F(Gateway_UT, handleStartOffer_handleStopOffer)
{
    sd::VersionedServiceId validVersionedServiceId{validProvidedServiceDeployment.serviceId,
                                                   validProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId validVersionedInstanceId{validProvidedServiceDeployment.instanceId,
                                                     validProvidedServiceDeployment.minorVer};

    testGateway.handleRegistration(validVersionedServiceId, validVersionedInstanceId);
    ASSERT_EQ(testGateway.proxyDelegates_.size(), 1U);

    Gateway::ServiceInfo service;

    EXPECT_CALL(baseClass, handleStartOffer);
    EXPECT_CALL(someIpRuntime, offerService).Times(1);
    testGateway.handleStartOffer(service, validVersionedServiceId, validVersionedInstanceId);

    EXPECT_CALL(baseClass, handleStopOffer);
    EXPECT_CALL(someIpRuntime, stopOfferService).Times(1);
    testGateway.handleStopOffer(service, validVersionedServiceId, validVersionedInstanceId);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to sendFindServiceReply (including addAvailabilityHandler).**
///
/// **Test Steps**
///  1. Mock ``workerMsgs_.try_push_`` to succeed
///  2. Call sendFindServiceReply
///  3. Call sendFindServiceReply again to make sure the handler is registered only once
///
/// **Expected Result**
///  1. Expect that registerAvailabilityHandler is called only once
///  2. Expect sendFindServiceReply of the base class is called once in step 2 and 3
///
/// @endverbatim
TEST_F(Gateway_UT, sendFindServiceReply)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::RequiredVersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                                    validProvidedServiceDeployment.minorVer,
                                                    false};

    // Register a new handler in the some/ip runtime
    {
        sd::Server::PendingRequestInstances::EntryInfo instanceEntry{validInstanceId};
        auto requestedInstanceIdsIt = testGateway.requiredInstances_.createIteratorFromEntry(instanceEntry);

        // Call the handler immediately to make sure we don't
        // lock any non-recursive mutexes twice
        auto callHandler = [](auto handler,
                              ServiceId serviceId,
                              MajorVersion majorVer,
                              MinorVersion minorVer,
                              InstanceId instanceId,
                              bool) { handler(serviceId, majorVer, minorVer, instanceId, true); };
        EXPECT_CALL(someIpRuntime, registerAvailabilityHandler).WillOnce(Invoke(callHandler));

        EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kOk));

        EXPECT_CALL(baseClass, sendFindServiceReply);
        testGateway.sendFindServiceReply(socket, validServiceId, requestedInstanceIdsIt);

        // Call it again to make sure the handler is registered only once
        EXPECT_CALL(baseClass, sendFindServiceReply);
        testGateway.sendFindServiceReply(socket, validServiceId, requestedInstanceIdsIt);
    }
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to sendFindServiceReply but cannot send message to worker thread.**
///
/// **Test Steps**
///  1. Mock ``workerMsgs_.try_push_`` to fail
///  2. Call sendFindServiceReply
///
/// **Expected Result**
///  1. Expect that registerAvailabilityHandler is called once
///
/// @endverbatim
TEST_F(Gateway_UT, sendFindServiceReply_cannot_send_msg_to_worker)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::RequiredVersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                                    validProvidedServiceDeployment.minorVer,
                                                    false};

    // Register a new handler in the some/ip runtime
    {
        sd::Server::PendingRequestInstances::EntryInfo instanceEntry{validInstanceId};
        auto requestedInstanceIdsIt = testGateway.requiredInstances_.createIteratorFromEntry(instanceEntry);

        // Call the handler immediately to make sure we don't
        // lock any non-recursive mutexes twice
        auto callHandler = [](auto handler,
                              ServiceId serviceId,
                              MajorVersion majorVer,
                              MinorVersion minorVer,
                              InstanceId instanceId,
                              bool) { handler(serviceId, majorVer, minorVer, instanceId, true); };
        EXPECT_CALL(someIpRuntime, registerAvailabilityHandler).WillOnce(Invoke(callHandler));

        EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kGeneralError));

        EXPECT_CALL(baseClass, sendFindServiceReply);
        testGateway.sendFindServiceReply(socket, validServiceId, requestedInstanceIdsIt);
    }
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to sendStartFindServiceReply.**
///
/// **Test Steps**
///  1. Call sendStartFindServiceReply
///
/// **Expected Result**
///  1. Expect that registerAvailabilityHandler from runtime is called
///  2. Expect that sendStartFindServiceReply from the base call is called
///
/// @endverbatim
TEST_F(Gateway_UT, sendStartFindServiceReply)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::RequiredVersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                                    validProvidedServiceDeployment.minorVer,
                                                    false};

    // Register a new handler in the some/ip runtime
    {
        sd::Server::PendingRequestInstances::EntryInfo instanceEntry{validInstanceId};
        auto requestedInstanceIdsIt = testGateway.requiredInstances_.createIteratorFromEntry(instanceEntry);
        EXPECT_CALL(someIpRuntime, registerAvailabilityHandler);
        EXPECT_CALL(baseClass, sendStartFindServiceReply);
        testGateway.sendStartFindServiceReply(socket, validServiceId, requestedInstanceIdsIt);
    }
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of setConfigData, error in prepareServiceInstances.**
///
/// **Test Steps**
///  1. Mock configReader prepareServiceInstances to fail
///  2. Call setConfigData
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Gateway_UT, setConfigData_Err_prepareServiceInstances)
{
    EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(false));
    EXPECT_FALSE(testGateway.setConfigData());
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Invocation of setConfigData, good case.**
///
/// **Test Steps**
///  1. Mock configReader prepareServiceInstances to succeed
///  2. Mock configReader getServiceInstances to return a vector of service definition
///  3. Call setConfigData
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Gateway_UT, setConfigData_Ok)
{
    std::vector<ServiceDefinition> serviceDefinitions = testGateway.serviceDefinitions_;
    EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(true));
    EXPECT_CALL(configReader, getServiceInstances).WillOnce(ReturnRef(serviceDefinitions));
    EXPECT_TRUE(testGateway.setConfigData());
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onSomeIpAvailabilityChange.**
///
/// **Test Steps**
///  1. Handling of a remote invalid service
///  2. Handling of a remote valid service without service updates
///  3. Handling of a remote valid service with service updates
///  4. Handling of a local service
///
/// **Expected Result**
///  1. Expect that a call to onSomeIpAvailabilityChange triggers a call to handleFindServiceNotifications only when
///     the service is valid and the offering state (offering/not-offering) has changed
///
/// @endverbatim
TEST_F(Gateway_UT, onSomeIpAvailabilityChange)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::VersionedServiceId invalidServiceId{invalidProvidedServiceDeployment.serviceId,
                                            invalidProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                            validProvidedServiceDeployment.minorVer};
    sd::VersionedInstanceId validInstanceIdAll{ara::com::someip::ANY_INSTANCE, validProvidedServiceDeployment.minorVer};
    sd::VersionedInstanceId invalidInstanceId{invalidProvidedServiceDeployment.instanceId,
                                              invalidProvidedServiceDeployment.minorVer};
    sd::VersionedInstanceId versionedInstanceId2{instanceId2, minorVer0};

    // Handling of a remote invalid service
    {
        // Start offering of ANY_INSTANCE
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceIdAll, true);

        // Start offering of service without config
        testGateway.onSomeIpAvailabilityChange(invalidServiceId, invalidInstanceId, true);
    }

    // Handling of a remote valid service without service updates
    {
        // New valid service stops offering
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false);

        // New valid service starts offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
        // Same service stops offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false);

        // Same service starts offering again
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);

        // Fire the same state twice
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
    }

    // Handling of a remote valid service with service updates
    {
        // testGateway.services_[validServiceDeployment.serviceId].instances.clear();
        auto serviceIt = testGateway.services_.find(validServiceId);
        ASSERT_NE(serviceIt, testGateway.services_.end());
        for (auto instanceIt = testGateway.instances_.getFirstMember(serviceIt->second);
             instanceIt != testGateway.instances_.getInvalidIterator();)
        {
            instanceIt = testGateway.instances_.erase(instanceIt);
        }

        // New valid service starts offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
        // Same service stops offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false);
    }

    // Handling of a local service
    {
        // Stop offering
        auto serviceIt = testGateway.services_.find(validServiceId);
        ASSERT_NE(serviceIt, testGateway.services_.end());
        auto instanceIt = testGateway.instances_.addMember(serviceIt->second, {&socket, versionedInstanceId2, true});
        EXPECT_NE(instanceIt, testGateway.instances_.getInvalidIterator());
        EXPECT_CALL(testGateway, handleFindServiceNotifications).Times(0);
        testGateway.onSomeIpAvailabilityChange(validServiceId, versionedInstanceId2, false);
    }
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onSomeIpAvailabilityChange when services/instances registries are full.**
///
/// **Test Steps**
///  #. Handling of a new remote valid service when service registry is full
///  #. Handling of a new remote valid service when instances registry is full
///  #. Handling of a new remote valid service when registries are not full
///
/// **Expected Result**
///  1. Expect that a call to onSomeIpAvailabilityChange triggers a call to handleFindServiceNotifications only when
///     the service and instance can be added to the registries
///
/// @endverbatim
TEST_F(Gateway_UT, onSomeIpAvailabilityChangeFullRegistry)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                            validProvidedServiceDeployment.minorVer};

    // Services registry full
    fillFirstRegistry(testGateway.services_);
    testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
    testGateway.services_.entries_[0UL].occupied = false;

    // Instances registry full
    fillSecondRegistry(testGateway.instances_);
    testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
    testGateway.instances_.entries_[0UL].occupied = false;

    // Registries are not full
    EXPECT_CALL(testGateway, handleFindServiceNotifications);
    testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test initSecOCServices callbacks.**
///
/// **Test Steps**
///  1. Prepare ``serviceDefinitions_`` with 2 services and start offering them
///  2. Call ``verificationStatusConfigurationByDataId_.VerifyStatusOverride`` with kSecOcOverrideSkipUntilNotice
///  3. Call ``verificationStatusConfigurationByFreshnessId_.VerifyStatusOverride`` with kSecOcOverrideDropUntilNotice
///
/// **Expected Result**
///  1. For step 2: expect overrideByDataId is called on each delegate with kSecOcOverrideSkipUntilNotice
///  2. For step 3: expect overrideByFreshnessId is called on each delegate with kSecOcOverrideDropUntilNotice
///
/// @endverbatim
TEST_F(Gateway_UT, initSecOCServices_callbacks)
{
    sd::VersionedServiceId Service11{11, 1};
    sd::VersionedServiceId Service22{22, 1};

    ServiceDefinition service1(11, 1, 0, 12, false);
    ServiceDefinition service2(22, 1, 0, 23, false);

    testGateway.handleRemoteStartOffer(Service11, 12, service1);
    testGateway.handleRemoteStartOffer(Service22, 23, service2);

    ASSERT_EQ(testGateway.skeletonDelegates_.size(), 2);

    auto& delegate1 = testGateway.skeletonDelegates_[ServiceDeployment{11, 1, NO_MINOR_VERSION, 12}];
    auto& delegate2 = testGateway.skeletonDelegates_[ServiceDeployment{22, 1, NO_MINOR_VERSION, 23}];

    EXPECT_CALL(delegate1, overrideByDataId(1, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0)).Times(1);
    EXPECT_CALL(delegate2, overrideByDataId(1, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0)).Times(1);

    testGateway.verificationStatusConfigurationByDataId_
        .VerifyStatusOverride(1, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);

    EXPECT_CALL(delegate1, overrideByFreshnessId(2, OverrideStatus::kSecOcOverrideDropUntilNotice, 0)).Times(1);
    EXPECT_CALL(delegate2, overrideByFreshnessId(2, OverrideStatus::kSecOcOverrideDropUntilNotice, 0)).Times(1);

    testGateway.verificationStatusConfigurationByFreshnessId_
        .VerifyStatusOverride(2, OverrideStatus::kSecOcOverrideDropUntilNotice, 0);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSocketOffline.**
///
/// **Test Steps**
///  1. Mock ``workerMsgs_.try_push_`` to succeed
///  2. Call onSocketOffline
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Gateway_UT, onSocketOffline)
{
    EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kOk));
    testGateway.onSocketOffline(socket);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSocketOffline but cannot send message to worker.**
///
/// **Test Steps**
///  1. Mock ``workerMsgs_.try_push_`` to fail
///  2. Call onSocketOffline
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Gateway_UT, onSocketOffline_cannot_send_msg_to_worker)
{
    EXPECT_CALL(testGateway.workerMsgs_, try_push_).WillOnce(Return(pipc::ReturnCode::kGeneralError));
    testGateway.onSocketOffline(socket);
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test runWorkerThread.**
///
/// **Test Steps**
///  1. Start the gateway
///  2. Mock ``workerMsgs_.try_pop`` to return PipcSocketOffline, SomeipAvailabilityChanged and Exit
///  3. Call ``workerSemaphore_.post`` to unblock the thread and pop workerMsgs
///  4. Call ``workerSemaphore_.post`` to unblock the thread and pop workerMsgs
///  5. Stop the gateway
///  6. Start the gateway
///  7. Mock ``workerMsgs_.try_pop`` to return default
///  8. Stop the gateway
///
/// **Expected Result**
///  1. For step 1: expect startOffer of the runtime to be called
///  2. For step 3: expect onSocketOffline to be called
///  3. For step 4: expect handleFindServiceNotifications to be called
///  4. For step 5: expect stopOffer of the runtime to be called
///  5. For step 6: expect startOffer of the runtime to be called
///  6. For step 8: expect stopOffer of the runtime to be called
///
/// @endverbatim
TEST_F(Gateway_UT, runWorkerThread)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::VersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                            validProvidedServiceDeployment.minorVer};

    // Call start
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();

    EXPECT_CALL(testGateway.workerMsgs_, try_pop)
        .WillOnce([&](auto& v) {
            v = msgs::PipcSocketOffline{&socket};
            return pipc::ReturnCode::kOk;
        })
        .WillOnce([&](auto& v) {
            v = msgs::SomeipAvailabilityChanged{validServiceId, validInstanceId, true};
            return pipc::ReturnCode::kOk;
        })
        .WillOnce([&](auto& v) {
            v = msgs::Exit{};
            return pipc::ReturnCode::kOk;
        });
    // socket offline
    EXPECT_CALL(baseClass, onSocketOffline);
    testGateway.workerSemaphore_.post();
    // availability changed
    EXPECT_CALL(testGateway, handleFindServiceNotifications);
    testGateway.workerSemaphore_.post();

    EXPECT_CALL(testGateway.workerMsgs_, try_push_);
    // Call stop
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();

    // Execute msg(default)
    // Call start
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();

    EXPECT_CALL(testGateway.workerMsgs_, try_pop).WillOnce([&](auto&) { return pipc::ReturnCode::kOk; });
    EXPECT_CALL(testGateway.workerMsgs_, try_push_);

    // Call stop
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test runWorkerThread error case.**
///
/// **Test Steps**
///  1. Start the gateway
///  2. Mock ``workerMsgs_.try_pop`` to return PipcSocketOffline
///  3. Call ``workerSemaphore_.post`` to unblock the thread and pop workerMsgs
///  4. Stop the gateway
///
/// **Expected Result**
///  1. For step 3: expect onSocketOffline not to be called
///
/// @endverbatim
TEST_F(Gateway_UT, runWorkerThreadFail)
{
    // Call start
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();

    pipc::network::Socket* socket1 = nullptr;
    EXPECT_CALL(testGateway.workerMsgs_, try_pop).WillOnce([&](auto& v) {
        v = msgs::PipcSocketOffline{socket1};
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(baseClass, onSocketOffline).Times(0);
    testGateway.workerSemaphore_.post();

    // Call stop
    EXPECT_CALL(testGateway.workerMsgs_, try_push_);
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();
}

/// @addtogroup Gateway_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test handleRemoteStopOffer without start offering.**
///
/// **Test Steps**
///  1. Prepare ``serviceDefinitions_`` with 1 service
///  2. Call ``testGateway.handleRemoteStopOffer`` without start offering
///
/// **Expected Result**
///  1. For step 2: expect stopOffer of the runtime not to be called
///
/// @endverbatim
TEST_F(Gateway_UT, handleRemoteStopOffer_without_start_offering)
{
    sd::VersionedServiceId Service11{11, 1};
    ServiceDefinition service1(11, 1, 0, 12, false);

    testGateway.serviceDefinitions_.push_back(service1);
    EXPECT_CALL(pipcRuntime, stopOffer).Times(0);
    testGateway.handleRemoteStopOffer(Service11, 12);
}

} // namespace testing
} // namespace someip
} // namespace com
