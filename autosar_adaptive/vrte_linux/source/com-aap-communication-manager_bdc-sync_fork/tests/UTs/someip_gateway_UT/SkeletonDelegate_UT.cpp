/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatusresult.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "mockins/com/someip/Runtime.hpp"
#include "mockins/com/someip/gateway/EventPublisherDelegate.hpp"
#include "mockins/secoc/SecOCVerify.hpp"
#include "stubs/com/someip/gateway/MethodServerDelegate.hpp"
#include "stubs/com/someip/gateway/MethodServerFireForgetDelegate.hpp"
#include "stubs/com/someip/gateway/MethodServerFireForgetVoidDelegate.hpp"

// COM stubs
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// Includes not provided by the mockins & stubs
#include "ServiceDefinitionConfig.hpp"
#include "pipc/session/ProviderId.hpp"

// Unit Under Test
#define private public
#define protected public
#include "SkeletonDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace com::someip;
using namespace ::testing;

class SkeletonDelegate_UT : public ::testing::Test
{
public:
    SkeletonDelegate_UT()
    {
    }

    ~SkeletonDelegate_UT()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync);
    }

    static void TearDownTestSuite()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief SecOC Mutex. */
    std::mutex secOCMutex;

    /** @brief verificationStatusSkeleton. */
    VerificationStatus verificationStatusSkeleton;

    /** @brief Unit Under Test. */
    SkeletonDelegate testDelegate;
};

/** @test Test createDelegates. */
TEST_F(SkeletonDelegate_UT, createDelegates)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition.getMethodDefinitions().push_back({"method1", 2, 10240, false});
    serviceDefinition.getMethodDefinitions().push_back({"method2", 3, 10240, true});
    serviceDefinition.getMethodDefinitions().push_back({"method3", 4, 10240, true});
    serviceDefinition.getMethodDefinitions().push_back({"method4", 4, 0, true});
    serviceDefinition.getFieldDefinitions().push_back({"field1", 5, 0, 0, 1, 10240});  // Only notify
    serviceDefinition.getFieldDefinitions().push_back({"field2", 0, 6, 0, 2, 10240});  // Only getter
    serviceDefinition.getFieldDefinitions().push_back({"field3", 0, 0, 7, 4, 10240});  // Only setter
    serviceDefinition.getFieldDefinitions().push_back({"field4", 8, 9, 10, 7, 10240}); // All

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex, verificationStatusSkeleton);

    EXPECT_EQ(testDelegate.eventPublisherDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.methodServerDelegates_.size(), 5);
    EXPECT_EQ(testDelegate.methodServerFireAndForgetDelegates_.size(), 2);
    EXPECT_EQ(testDelegate.methodServerFireForgetVoidDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.fieldPublisherDelegates_.size(), 2);

    // test start and stop Offer
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), sdSync);
    testDelegate.startOffer();
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), sdSync);
    testDelegate.stopOffer();
}

/** @test Test createDelegates with SecOC config. */
TEST_F(SkeletonDelegate_UT, createDelegates_WithEventSecOCConfig)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition.getEventDefinitions().push_back({"event2",
                                                       2,
                                                       10240,
                                                       false,
                                                       COMFlatBuffer::TransportLayerProtocolEnum_Udp,
                                                       1392,
                                                       {"", "", "", 1, 1, 16, 16, 16, 1, 1, SecOCState::kSomeipOk}});
    serviceDefinition.getEventDefinitions().push_back({"event3",
                                                       3,
                                                       10240,
                                                       true,
                                                       COMFlatBuffer::TransportLayerProtocolEnum_Udp,
                                                       1392,
                                                       {"", "", "", 1, 1, 16, 16, 16, 1, 1, SecOCState::kS2SOk}});
    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex, verificationStatusSkeleton);
}

/** @test Test overrideByDataId. */
TEST_F(SkeletonDelegate_UT, overrideByDataId)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});

    serviceDefinition.getEventDefinitions().push_back(
        {"event2", 2, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex, verificationStatusSkeleton);

    ASSERT_EQ(testDelegate.eventPublisherDelegates_.size(), 2);

    auto event1 = testDelegate.eventPublisherDelegates_.begin();
    auto event2 = ++testDelegate.eventPublisherDelegates_.begin();

    EXPECT_CALL(*event1, getDataID).WillOnce(Return(1));
    EXPECT_CALL(*event2, getDataID).WillOnce(Return(2));
    EXPECT_CALL(*event2, overrideStatus(OverrideStatus::kSecOcOverrideDropUntilLimit, 3)).Times(1);

    testDelegate.overrideByDataId(2, OverrideStatus::kSecOcOverrideDropUntilLimit, 3);
}

/** @test Test overrideByFreshnessId. */
TEST_F(SkeletonDelegate_UT, overrideByFreshnessId)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});

    serviceDefinition.getEventDefinitions().push_back(
        {"event2", 2, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex, verificationStatusSkeleton);

    ASSERT_EQ(testDelegate.eventPublisherDelegates_.size(), 2);

    auto event1 = testDelegate.eventPublisherDelegates_.begin();
    auto event2 = ++testDelegate.eventPublisherDelegates_.begin();

    EXPECT_CALL(*event1, getFreshnessID).WillOnce(Return(10));
    EXPECT_CALL(*event2, getFreshnessID).WillOnce(Return(20));
    EXPECT_CALL(*event1, overrideStatus(OverrideStatus::kSecOcOverridePassUntilNotice, 0)).Times(1);

    testDelegate.overrideByFreshnessId(10, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
}

} // namespace testing
} // namespace someip
} // namespace com
