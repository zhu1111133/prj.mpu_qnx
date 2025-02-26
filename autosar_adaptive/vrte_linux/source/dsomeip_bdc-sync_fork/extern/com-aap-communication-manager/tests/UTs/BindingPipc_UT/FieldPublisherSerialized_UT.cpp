/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM Mockins
#include "mockins/com/binding/MethodQueue.hpp"
#include "stubs/binding/SomeipHeaderGen.hpp"
#include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"
#include "stubs/com/binding_pipc/MethodServerSerialized.hpp"

// COM fakes
#include "fakes/com/someip/logger/someip_log.hpp"

// Unit under test
#define private public
#define protected public
#include "binding_pipc/FieldPublisherSerialized.hpp"
#undef private
#undef protected

// Other includes
#include "Configs.hpp"
#include "ara/com/types.h"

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

class FieldPublisherSerialized_UT : public ::testing::Test
{
public:
    using SampleType         = uint8_t;
    using TestFieldPublisher = FieldPublisherSerialized<SampleType>;

    /** @brief Test provider base id. */
    config::ipc::DeploymentContext contextIpc{"TestServiceName", 123, 123};
    config::someip::DeploymentContext contextSomeip{"TestServiceName", 234, 234, 1};
    /** @brief Mocked(-in) method queue. */
    MethodQueue methodQueue{MethodCallProcessingMode::kEvent};
};

/**
 * @test Construction of a FieldPublisher with a fully configured field.
 */
TEST_F(FieldPublisherSerialized_UT, Constructor_AllConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{contextIpc,
                                          FieldCfgIpcAllConfigured,
                                          {}, // event serializer
                                          {}, // event protector
                                          {}, // getter output serializer
                                          {}, // setter output serializer
                                          {}, // setter adc
                                          {}, // getter checker
                                          {}, // getter protector
                                          {}, // setter checker
                                          {}, // setter protector
                                          methodQueue};
        ASSERT_TRUE(fieldPublisher.notifier_);
        ASSERT_TRUE(fieldPublisher.getter_);
        ASSERT_TRUE(fieldPublisher.setter_);
    }

    // Some/Ip deployment
    {
        TestFieldPublisher fieldPublisher{contextSomeip,
                                          FieldCfgSomeIpAllConfigured,
                                          {}, // event serializer
                                          {}, // event protector
                                          {}, // getter output serializer
                                          {}, // setter output serializer
                                          {}, // setter adc
                                          {}, // getter checker
                                          {}, // getter protector
                                          {}, // setter checker
                                          {}, // setter protector
                                          methodQueue};
        ASSERT_TRUE(fieldPublisher.notifier_);
        ASSERT_TRUE(fieldPublisher.getter_);
        ASSERT_TRUE(fieldPublisher.setter_);
    }
}

/**
 * @test Construction of a FieldPublisher with no configured elements.
 */
TEST_F(FieldPublisherSerialized_UT, Constructor_NoneConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{contextIpc,
                                          FieldCfgIpcNoneConfigured,
                                          {}, // event serializer
                                          {}, // event protector
                                          {}, // getter output serializer
                                          {}, // setter output serializer
                                          {}, // setter adc
                                          {}, // getter checker
                                          {}, // getter protector
                                          {}, // setter checker
                                          {}, // setter protector
                                          methodQueue};
        ASSERT_FALSE(fieldPublisher.notifier_);
        ASSERT_FALSE(fieldPublisher.getter_);
        ASSERT_FALSE(fieldPublisher.setter_);
    }

    // Some/Ip deployment
    {
        TestFieldPublisher fieldPublisher{contextSomeip,
                                          FieldCfgSomeIpNoneConfigured,
                                          {}, // event serializer
                                          {}, // event protector
                                          {}, // getter output serializer
                                          {}, // setter output serializer
                                          {}, // setter adc
                                          {}, // getter checker
                                          {}, // getter protector
                                          {}, // setter checker
                                          {}, // setter protector
                                          methodQueue};
        ASSERT_FALSE(fieldPublisher.notifier_);
        ASSERT_FALSE(fieldPublisher.getter_);
        ASSERT_FALSE(fieldPublisher.setter_);
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
