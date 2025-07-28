//========================================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=========================================================================================================

// PIPC mockins
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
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
using namespace ara::com::secoc;
using namespace com::someip;
using namespace ::testing;

/// @defgroup SkeletonDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonDelegate_UT
///     :id: TS_UT_SkeletonDelegate
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SkeletonDelegate.
///
///     **Test Design**
///
///         Construct a new SkeletonDelegate instance and call the various member functions.
///
///     .. doxygengroup:: SkeletonDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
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

    /** @brief verificationStatusSkeleton. */
    VerificationStatus verificationStatusSkeleton;

    /** @brief Unit Under Test. */
    SkeletonDelegate testDelegate;
};

/// @addtogroup SkeletonDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test createDelegates.**
///
/// **Test Steps**
///  1. Create a ServiceDefinition and add the following
///
///     1. En event
///     2. A method that is not fire-and-forget
///     3. A method that is fire-and-forget with serializationSize > 0
///     4. A method that is fire-and-forget with serializationSize > 0
///     5. A method that is fire-and-forget with serializationSize == 0
///     6. A field with notifier only
///     7. A field with getter only
///     8. A field with setter only
///     9. A field with notifier, getter and setter
///
///  2. Call createDelegates
///  3. Start offering
///  4. Stop offering
///
/// **Expected Result**
///  1. Expect that ``eventPublisherDelegates_`` has 1 elements
///  2. Expect that ``methodServerDelegates_`` has 5 elements (1 non fire-and-forget method + 2 getters and 2 setters for
///     fields)
///  3. Expect that ``methodServerFireAndForgetDelegates_`` has 2 elements
///  4. Expect that ``methodServerFireForgetVoidDelegates_`` has 1 elements
///  5. Expect that ``fieldPublisherDelegates_`` has 2 elements (fields with notifier are counted)
///  6. After step 3: expect call to runtime sdSync
///  7. After step 4: expect call to runtime sdSync
///
/// @endverbatim
TEST_F(SkeletonDelegate_UT, createDelegates)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition.getMethodDefinitions().push_back({"method1", 2, 10240, 10240, false, 20});
    serviceDefinition.getMethodDefinitions().push_back({"method2", 3, 10240, 10240, true, 20});
    serviceDefinition.getMethodDefinitions().push_back({"method3", 4, 10240, 10240, true, 20});
    serviceDefinition.getMethodDefinitions().push_back({"method4", 4, 0, 0, true, 20});
    serviceDefinition.getFieldDefinitions().push_back({"field1", 5, 0, 0, 1, 10240, 20, 20, 20});  // Only notify
    serviceDefinition.getFieldDefinitions().push_back({"field2", 0, 6, 0, 2, 10240, 20, 20, 20});  // Only getter
    serviceDefinition.getFieldDefinitions().push_back({"field3", 0, 0, 7, 4, 10240, 20, 20, 20});  // Only setter
    serviceDefinition.getFieldDefinitions().push_back({"field4", 8, 9, 10, 7, 10240, 20, 20, 20}); // All

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, verificationStatusSkeleton);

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

/// @addtogroup SkeletonDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test createDelegates with SecOC config.**
///
/// **Test Steps**
///  1. Create a ServiceDefinition and add the following
///
///     1. An event without secOcConfig
///     2. An event with secOcConfig with SecOCState kSomeipOk
///     3. A signal based event with secOcConfig with SecOCState kS2SOk
///
///  2. Call createDelegates
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(SkeletonDelegate_UT, createDelegates_WithEventSecOCConfig)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition.getEventDefinitions().push_back({"event2",
                                                       2,
                                                       10240,
                                                       20,
                                                       20,
                                                       false,
                                                       COMFlatBuffer::TransportLayerProtocolEnum::Udp,
                                                       1392,
                                                       {ara::core::InstanceSpecifier{ara::core::StringView{"unused"}},
                                                        "",
                                                        1,
                                                        1,
                                                        16,
                                                        16,
                                                        16,
                                                        1,
                                                        1,
                                                        static_cast<uint8_t>(SecOCState::kSomeipOk)}});
    serviceDefinition.getEventDefinitions().push_back({"event3",
                                                       3,
                                                       10240,
                                                       20,
                                                       20,
                                                       true,
                                                       COMFlatBuffer::TransportLayerProtocolEnum::Udp,
                                                       1392,
                                                       {ara::core::InstanceSpecifier{ara::core::StringView{"unused"}},
                                                        "",
                                                        1,
                                                        1,
                                                        16,
                                                        16,
                                                        16,
                                                        1,
                                                        1,
                                                        static_cast<uint8_t>(SecOCState::kS2SOk)}});
    testDelegate.createDelegates(serviceDefinition, someIpRuntime, verificationStatusSkeleton);
}

/// @addtogroup SkeletonDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test overrideByDataId.**
///
/// **Test Steps**
///  1. Create a ServiceDefinition and add 2 events
///  2. Create the delegates
///  3. Verify that the ``eventPublisherDelegates_`` contains 2 elements
///  4. Call overrideByDataId on event 2 and set kSecOcOverrideDropUntilLimit to 3
///
/// **Expected Result**
///  1. Expect call to overrideStatus of event 2 with parameters kSecOcOverrideDropUntilLimit and 3.
///
/// @endverbatim
TEST_F(SkeletonDelegate_UT, overrideByDataId)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});

    serviceDefinition.getEventDefinitions().push_back(
        {"event2", 2, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, verificationStatusSkeleton);

    ASSERT_EQ(testDelegate.eventPublisherDelegates_.size(), 2);

    auto event1 = testDelegate.eventPublisherDelegates_.begin();
    auto event2 = ++testDelegate.eventPublisherDelegates_.begin();

    EXPECT_CALL(*event1, getDataID).WillOnce(Return(1));
    EXPECT_CALL(*event2, getDataID).WillOnce(Return(2));
    EXPECT_CALL(*event2, overrideStatus(OverrideStatus::kSecOcOverrideDropUntilLimit, 3)).Times(1);

    testDelegate.overrideByDataId(2, OverrideStatus::kSecOcOverrideDropUntilLimit, 3);
}

/// @addtogroup SkeletonDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test overrideByFreshnessId.**
///
/// **Test Steps**
///  1. Create a ServiceDefinition and add 2 events
///  2. Create the delegates
///  3. Verify that the ``eventPublisherDelegates_`` contains 2 elements
///  4. Call overrideByFreshnessId on event 2 and set kSecOcOverridePassUntilNotice
///
/// **Expected Result**
///  1. Expect call to overrideStatus of event 2 with parameters kSecOcOverridePassUntilNotice and 0.
///
/// @endverbatim
TEST_F(SkeletonDelegate_UT, overrideByFreshnessId)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, false);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});

    serviceDefinition.getEventDefinitions().push_back(
        {"event2", 2, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, verificationStatusSkeleton);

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
