/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

    /** @brief SecOC Mutex. */
    std::mutex secOCMutex;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<ProxyDelegate> testDelegateOptional;
    ProxyDelegate& testDelegate = *testDelegateOptional;
};

/** @test Test createDelegates. */
TEST_F(ProxyDelegate_UT, createDelegates)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
    serviceDefinition.getEventDefinitions().push_back(
        {"event1", 1, 10240, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition.getMethodDefinitions().push_back({"method1", 2, 10240, false});
    serviceDefinition.getMethodDefinitions().push_back({"method2", 3, 10240, true});
    serviceDefinition.getMethodDefinitions().push_back({"method3", 3, 0, true});
    serviceDefinition.getFieldDefinitions().push_back({"field1", 4, 0, 0, 1, 10240}); // Only notify
    serviceDefinition.getFieldDefinitions().push_back({"field2", 0, 5, 0, 2, 10240}); // Only getter
    serviceDefinition.getFieldDefinitions().push_back({"field3", 0, 0, 6, 4, 10240}); // Only setter
    serviceDefinition.getFieldDefinitions().push_back({"field4", 7, 8, 9, 7, 10240}); // All

    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex);

    EXPECT_EQ(testDelegate.eventSubscriberDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.methodClientDelegates_.size(), 5);
    EXPECT_EQ(testDelegate.methodClientFFDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.methodClientFFVoidDelegates_.size(), 1);
    EXPECT_EQ(testDelegate.fieldSubscriberDelegates_.size(), 2);
}

/** @test Test createDelegates with SecOC config. */
TEST_F(ProxyDelegate_UT, createDelegates_WithEventSecOCConfig)
{
    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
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
    testDelegate.createDelegates(serviceDefinition, someIpRuntime, secOCMutex);
}

} // namespace testing
} // namespace someip
} // namespace com
