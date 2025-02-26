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
#include "mockins/com/someip/Runtime.hpp"
#include "mockins/secoc/SecOCAuthenticate.hpp"
#include "stubs/com/someip/gateway/EventSubscriberDelegate.hpp"
#include "stubs/com/someip/gateway/MethodClientDelegate.hpp"
#include "stubs/com/someip/gateway/MethodClientFireForgetDelegate.hpp"
#include "stubs/com/someip/gateway/MethodClientFireForgetVoidDelegate.hpp"

// Includes not provided by the mockins & stubs
#include "ServiceDefinitionConfig.hpp"
#include "pipc/session/ProviderId.hpp"

// Unit Under Test
#define private public
#define protected public
#include "ProxyDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"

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

/// @defgroup ProxyDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyDelegate_UT
///     :id: TS_UT_ProxyDelegate
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of ProxyDelegate.
///
///     **Test Design**
///
///         Construct a new ProxyDelegate instance and call the various member functions.
///
///     .. doxygengroup:: ProxyDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class ProxyDelegate_UT : public ::testing::Test
{
public:
    ProxyDelegate_UT()
    {
        testDelegateOptional.emplace();
    }

    ~ProxyDelegate_UT()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync);
    }

    static void TearDownTestSuite()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    /** @brief Mocked(-in) some/ip runtime. */
    NiceMock<Mock_Runtime> someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<ProxyDelegate> testDelegateOptional;
    ProxyDelegate& testDelegate = *testDelegateOptional;
};

/// @addtogroup ProxyDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test createDelegates.**
///
/// **Test Steps**
///  1. Create a ServiceDefinition and add the following
///
///     1. En event
///     2. A method that is not fire-and-forget
///     3. A method that is fire-and-forget with serializationSize > 0
///     4. A method that is fire-and-forget with serializationSize == 0
///     5. A field with notifier only
///     6. A field with getter only
///     7. A field with setter only
///     8. A field with notifier, getter and setter
///
///  2. Call createDelegates
///
/// **Expected Result**
///  1. Expect that ``eventSubscriberDelegates_`` has 1 elements
///  2. Expect that ``methodClientDelegates_`` has 5 elements (1 non fire-and-forget method + 2 getters and 2 setters for
///     fields)
///  3. Expect that ``methodClientFFDelegates_`` has 1 elements
///  4. Expect that ``methodClientFFVoidDelegates_`` has 1 elements
///  5. Expect that ``fieldSubscriberDelegates_`` has 2 elements (fields with notifier are counted)
///
/// @endverbatim
TEST_F(ProxyDelegate_UT, createDelegates)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition.getMethodDefinitions().push_back({"method1", 2, 10240, 10240, false, 20});
    serviceDefinition.getMethodDefinitions().push_back({"method2", 3, 10240, 10240, true, 20});
    serviceDefinition.getMethodDefinitions().push_back({"method3", 3, 0, 0, true, 20});
    serviceDefinition.getFieldDefinitions().push_back({"field1", 4, 0, 0, 1, 10240, 20, 20, 20}); // Only notify
    serviceDefinition.getFieldDefinitions().push_back({"field2", 0, 5, 0, 2, 10240, 20, 20, 20}); // Only getter
    serviceDefinition.getFieldDefinitions().push_back({"field3", 0, 0, 6, 4, 10240, 20, 20, 20}); // Only setter
    serviceDefinition.getFieldDefinitions().push_back({"field4", 7, 8, 9, 7, 10240, 20, 20, 20}); // All

    testDelegate.createDelegates(serviceDefinition, someIpRuntime);

    EXPECT_EQ(testDelegate.eventSubscriberDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.methodClientDelegates_.size(), 5);
    EXPECT_EQ(testDelegate.methodClientFFDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.methodClientFFVoidDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.fieldSubscriberDelegates_.size(), 2);
}

/// @addtogroup ProxyDelegate_UT_Test_Cases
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
TEST_F(ProxyDelegate_UT, createDelegates_WithEventSecOCConfig)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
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
    testDelegate.createDelegates(serviceDefinition, someIpRuntime);
}

} // namespace testing
} // namespace someip
} // namespace com
