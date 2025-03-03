//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// PIPC mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// Log-related mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM stubs
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatusresult.h"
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
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using pipc::network::Socket;

using namespace ara::com;
using namespace com::someip;
using namespace ::testing;
static constexpr ServiceId serviceId0       = 0;
static constexpr InstanceId instanceId0     = 0;
static constexpr InstanceId instanceId1     = 1;
static constexpr InstanceId instanceId2     = 2;
static constexpr MajorVersion majorVer0     = 1;
static constexpr MinorVersion minorVer0     = 0;
static constexpr pipc::transport::Port port = pipc::transport::MakePort(static_cast<pipc::transport::Port>(0U));
class Gateway_UT : public ::testing::Test
{
public:
    Gateway_UT()
    {
        testing::MockRuntime       = &someIpRuntime;
        testing::MockFlatCfgReader = &configReader;

        // Thread sync already tested in ProxyDelegate & SkeletonDelegate, so we ignore it here
        EXPECT_CALL(pipcRuntime, threadSync).Times(testing::AnyNumber());

        // Initialize with some valid config data
        std::vector<ServiceDefinition> serviceDefinitions;
        ServiceDefinition providedDefinition(validProvidedServiceDeployment.serviceId,
                                             validProvidedServiceDeployment.majorVer,
                                             validProvidedServiceDeployment.minorVer,
                                             validProvidedServiceDeployment.instanceId,
                                             true);
        serviceDefinitions.emplace_back(providedDefinition);

        ServiceDefinition requiredDefinition(validProvidedServiceDeployment.serviceId,
                                             validProvidedServiceDeployment.majorVer,
                                             validProvidedServiceDeployment.minorVer,
                                             validProvidedServiceDeployment.instanceId,
                                             false);
        serviceDefinitions.emplace_back(requiredDefinition);

        EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(true));
        EXPECT_CALL(configReader, getServiceInstances).WillOnce(ReturnRef(serviceDefinitions));

        // Initialize with a valid some/ip runtime
        EXPECT_CALL(someIpRuntime, isValid).WillOnce(Return(true));

        testGatewayOptional.emplace();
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

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Gateway> testGatewayOptional;
    Gateway& testGateway  = *testGatewayOptional;
    sd::Server& baseClass = *reinterpret_cast<sd::Server*>(&testGateway);

    /** @brief Some example configs. */
    ServiceDeployment validProvidedServiceDeployment{serviceId0, majorVer0, NO_MINOR_VERSION, instanceId0};
    ServiceDeployment invalidProvidedServiceDeployment{serviceId0, majorVer0, NO_MINOR_VERSION, instanceId1};
};

/** @test Branches in constructor. */
TEST_F(Gateway_UT, Constructors)
{
    testing::Mock::AllowLeak(&configReader);
    testing::Mock::AllowLeak(&someIpRuntime);

    // ConfigReader fails
    testGatewayOptional.reset();
    EXPECT_CALL(configReader, prepareServiceInstances).Times(AnyNumber()).WillOnce(Return(false));
    EXPECT_DEATH(testGatewayOptional.emplace(), "");

    // Some/ip runtime initialization fails
    testGatewayOptional.reset();
    std::vector<ServiceDefinition> serviceDefinitions;
    EXPECT_CALL(configReader, prepareServiceInstances).Times(AnyNumber()).WillOnce(Return(true));
    EXPECT_CALL(configReader, getServiceInstances).Times(AnyNumber()).WillOnce(ReturnRef(serviceDefinitions));
    EXPECT_CALL(someIpRuntime, isValid).Times(AnyNumber()).WillOnce(Return(false));
    EXPECT_DEATH(testGatewayOptional.emplace(), "");
}

/** @test Calls to start and stop. */
TEST_F(Gateway_UT, start_stop)
{
    // Call start twice, should only call startOffer once
    EXPECT_CALL(pipcRuntime, startOffer).Times(1);
    testGateway.start();
    testGateway.start();

    // Call stop twice, should only call stopOffer once
    EXPECT_CALL(pipcRuntime, stopOffer).Times(1);
    testGateway.stop();
    testGateway.stop();
}

/** @test Call to getProviderId. */
TEST_F(Gateway_UT, getProviderId)
{
    ASSERT_EQ(testGateway.getProviderId(), sd::ProviderIdSomeIp);
}

/** @test Call to getPort. */
TEST_F(Gateway_UT, getPort)
{
    ASSERT_EQ(testGateway.getPort(), sd::SdPortSomeIp);
}

/** @test Call to getProvidedServiceDefinition. */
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

/** @test Call to getRequiredServiceDefinition. */
TEST_F(Gateway_UT, getRequiredServiceDefinition)
{
    ServiceDefinition service1(11, 1, 1, 12, false);
    ServiceDefinition service2(11, 1, 2, 12, true);
    ServiceDefinition service3(11, 2, 0, 12, false);
    ServiceDefinition service4(11, 2, 1, 12, false);
    ServiceDefinition service5(11, 2, 0, 13, true);
    testGateway.serviceDefinitions_.clear();
    testGateway.serviceDefinitions_.push_back(service1);
    testGateway.serviceDefinitions_.push_back(service2);
    testGateway.serviceDefinitions_.push_back(service3);
    testGateway.serviceDefinitions_.push_back(service4);
    testGateway.serviceDefinitions_.push_back(service5);
    auto serviceDefinition = testGateway.getRequiredServiceDefinition(11, 1, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[0]);
    serviceDefinition = testGateway.getRequiredServiceDefinition(11, 2, 12);
    ASSERT_EQ(serviceDefinition, &testGateway.serviceDefinitions_[3]);
    serviceDefinition = testGateway.getRequiredServiceDefinition(11, 2, 13);
    ASSERT_TRUE(serviceDefinition == nullptr);
}

/**
 * @test Calls to handleRegistration.
 */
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

/**
 * @test Handling start offer & stop offer.
 */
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

/**
 * @test Calls to sendFindServiceReply (including addAvailabilityHandler).
 */
TEST_F(Gateway_UT, sendFindServiceReply)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::RequiredVersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                                    validProvidedServiceDeployment.minorVer,
                                                    false};

    // Register a new handler in the some/ip runtime
    {
        sd::RequiredVersionedInstanceIdContainer requestedInstanceIds{validInstanceId};

        // Call the handler immediately to make sure we don't
        // lock any non-recursive mutexes twice
        auto callHandler = [](auto handler,
                              ServiceId serviceId,
                              MajorVersion majorVer,
                              MinorVersion minorVer,
                              InstanceId instanceId,
                              bool) { handler(serviceId, majorVer, minorVer, instanceId, true); };
        EXPECT_CALL(someIpRuntime, registerAvailabilityHandler).WillOnce(Invoke(callHandler));

        // Also make sure the available instance will be considered immediately
        auto checkInstanceAvailable = [&validServiceId, this]() {
            auto& service = testGateway.services_[validServiceId];
            auto instance = service.find(instanceId0);
            EXPECT_NE(instance, service.instances.end());
        };

        EXPECT_CALL(baseClass, sendFindServiceReply).WillOnce(InvokeWithoutArgs(checkInstanceAvailable));
        testGateway.sendFindServiceReply(socket, validServiceId, requestedInstanceIds);

        // Call it again to make sure the handler is registered only once
        EXPECT_CALL(baseClass, sendFindServiceReply);
        testGateway.sendFindServiceReply(socket, validServiceId, requestedInstanceIds);
    }
}

/**
 * @test Calls to sendStartFindServiceReply.
 */
TEST_F(Gateway_UT, sendStartFindServiceReply)
{
    sd::VersionedServiceId validServiceId{validProvidedServiceDeployment.serviceId,
                                          validProvidedServiceDeployment.majorVer};
    sd::RequiredVersionedInstanceId validInstanceId{validProvidedServiceDeployment.instanceId,
                                                    validProvidedServiceDeployment.minorVer,
                                                    false};

    // Register a new handler in the some/ip runtime
    {
        sd::RequiredVersionedInstanceIdContainer requestedInstanceIds{validInstanceId};
        EXPECT_CALL(someIpRuntime, registerAvailabilityHandler);
        EXPECT_CALL(baseClass, sendStartFindServiceReply);
        testGateway.sendStartFindServiceReply(socket, validServiceId, requestedInstanceIds);
    }
}

/** @test Invocation of setConfigData, error in prepareServiceInstances. */
TEST_F(Gateway_UT, setConfigData_Err_prepareServiceInstances)
{
    EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(false));
    EXPECT_FALSE(testGateway.setConfigData());
}

/** @test Invocation of setConfigData, good case. */
TEST_F(Gateway_UT, setConfigData_Ok)
{
    std::vector<ServiceDefinition> serviceDefinitions = testGateway.serviceDefinitions_;
    EXPECT_CALL(configReader, prepareServiceInstances).WillOnce(Return(true));
    EXPECT_CALL(configReader, getServiceInstances).WillOnce(ReturnRef(serviceDefinitions));
    EXPECT_TRUE(testGateway.setConfigData());
}

/**
 * @test Calls to onSomeIpAvailabilityChange.
 */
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
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceIdAll, true, false);

        // Start offering of service without config
        testGateway.onSomeIpAvailabilityChange(invalidServiceId, invalidInstanceId, true, false);
    }

    // Handling of a remote valid service without service updates
    {
        // New valid service stops offering
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false, false);

        // New valid service starts offering
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true, false);
        // Same service stops offering
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false, false);

        // Same service starts offering again
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true, false);

        // Fire the same state twice
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true, false);
    }

    // Handling of a remote valid service with service updates
    {
        // testGateway.services_[validServiceDeployment.serviceId].instances.clear();
        testGateway.services_[validServiceId].instances.clear();

        // New valid service starts offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, true, true);
        // Same service stops offering
        EXPECT_CALL(testGateway, handleFindServiceNotifications);
        testGateway.onSomeIpAvailabilityChange(validServiceId, validInstanceId, false, true);
    }

    // Handling of a local service
    {
        // Stop offering
        testGateway.services_[validServiceId].instances.emplace_back(&socket, versionedInstanceId2, true);
        EXPECT_CALL(testGateway, handleFindServiceNotifications).Times(0);
        testGateway.onSomeIpAvailabilityChange(validServiceId, versionedInstanceId2, false, true);
    }
}

/**
 * @test Test initSecOCServices callbacks.
 */
TEST_F(Gateway_UT, initSecOCServices_callbacks)
{
    sd::VersionedServiceId Service11{11, 1};
    sd::VersionedServiceId Service22{22, 1};

    ServiceDefinition service1(11, 1, 0, 12, false);
    ServiceDefinition service2(22, 1, 0, 23, false);

    testGateway.serviceDefinitions_.push_back(service1);
    testGateway.serviceDefinitions_.push_back(service2);

    testGateway.handleRemoteStartOffer(Service11, 12);
    testGateway.handleRemoteStartOffer(Service22, 23);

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

} // namespace testing
} // namespace someip
} // namespace com
