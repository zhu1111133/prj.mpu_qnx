/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins & co
#include "mockins/com/binding_pipc/MethodClientSerialized.hpp"
#include "stubs/com/binding_pipc/EventSubscriberSerialized.hpp"

// Unit under test
#define private public
#define protected public
#include "binding_pipc/FieldSubscriberSerialized.hpp"
#undef private
#undef protected

// Other includes
#include "Configs.hpp"

#include "gtest/gtest.h"
#include <memory>

namespace com
{
namespace binding_pipc
{
namespace testing
{
using namespace ::testing;
using namespace com::binding;
using namespace com::binding_pipc;
using namespace com::config;

class FieldSubscriberSerialized_UT : public ::testing::Test
{
public:
    using SampleType          = uint8_t;
    using TestFieldSubscriber = FieldSubscriberSerialized<11, SampleType>;

    /** @brief Test provider base id. */
    config::ipc::DeploymentContext contextIpc{"TestServiceName", 123, 123};
    config::someip::DeploymentContext contextSomeip{"TestServiceName", 234, 234, 1};
};

/**
 * @test Construction of a FieldPublisher with a fully configured field.
 */
TEST_F(FieldSubscriberSerialized_UT, Constructor_AllConfigured)
{
    // Ipc deployment
    {
        TestFieldSubscriber fieldSubscriber{contextIpc,
                                            FieldCfgIpcAllConfigured,
                                            {},  // eventDeserializer
                                            {},  // e2eChecker
                                            {},  // getterOutputDeserializer
                                            {},  // setterOutputDeserializer
                                            {},  // setterAsc
                                            {},  // getterProtector
                                            {},  // getterChecker
                                            {},  // setterProtector
                                            {}}; // setterChecker
        ASSERT_TRUE(fieldSubscriber.getter);
        ASSERT_TRUE(fieldSubscriber.setter);
        ASSERT_TRUE(fieldSubscriber.notifier);
    }

    // Some/Ip deployment
    {
        TestFieldSubscriber fieldSubscriber{contextSomeip,
                                            FieldCfgSomeIpAllConfigured,
                                            {},  // eventDeserializer
                                            {},  // e2eChecker
                                            {},  // getterOutputDeserializer
                                            {},  // setterOutputDeserializer
                                            {},  // setterAsc
                                            {},  // getterProtector
                                            {},  // getterChecker
                                            {},  // setterProtector
                                            {}}; // setterChecker
        ASSERT_TRUE(fieldSubscriber.getter);
        ASSERT_TRUE(fieldSubscriber.setter);
        ASSERT_TRUE(fieldSubscriber.notifier);
    }
}

/**
 * @test Construction of a FieldPublisher with no configured elements.
 */
TEST_F(FieldSubscriberSerialized_UT, Constructor_NoneConfigured)
{
    // Ipc deployment
    {
        TestFieldSubscriber fieldSubscriber{contextIpc,
                                            FieldCfgIpcNoneConfigured,
                                            {},  // eventDeserializer
                                            {},  // e2eChecker
                                            {},  // getterOutputDeserializer
                                            {},  // setterOutputDeserializer
                                            {},  // setterAsc
                                            {},  // getterProtector
                                            {},  // getterChecker
                                            {},  // setterProtector
                                            {}}; // setterChecker
        ASSERT_FALSE(fieldSubscriber.notifier);
        ASSERT_FALSE(fieldSubscriber.getter);
        ASSERT_FALSE(fieldSubscriber.setter);
    }

    // Some/Ip deployment
    {
        TestFieldSubscriber fieldSubscriber{contextSomeip,
                                            FieldCfgSomeIpNoneConfigured,
                                            {},  // eventDeserializer
                                            {},  // e2eChecker
                                            {},  // getterOutputDeserializer
                                            {},  // setterOutputDeserializer
                                            {},  // setterAsc
                                            {},  // getterProtector
                                            {},  // getterChecker
                                            {},  // setterProtector
                                            {}}; // setterChecker
        ASSERT_FALSE(fieldSubscriber.notifier);
        ASSERT_FALSE(fieldSubscriber.getter);
        ASSERT_FALSE(fieldSubscriber.setter);
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
