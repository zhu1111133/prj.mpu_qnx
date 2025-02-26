/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common config
#include "Configs.hpp"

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

/// @defgroup FieldPublisherSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FieldPublisherSerialized_UT
///     :id: TS_UT_FIELDPUBLISHERSERIALIZED
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FieldPublisherSerialized class.
///
///      **Test Design**
///
///          Create various instances via the constructors and check the correct
///          initialization of fields.
///
///     .. doxygengroup:: FieldPublisherSerialized_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class FieldPublisherSerialized_UT : public ::testing::Test
{
public:
    using SampleType         = uint8_t;

    using TestFieldPublisher = FieldPublisherSerialized<1U, SampleType>;

    FieldPublisherSerialized_UT()
    {
        commonExpects();
    }

    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};
    /** @brief Mocked(-in) method queue. */
    MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};
};

/// @addtogroup FieldPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldPublisher with a fully configured
/// field**
///
/// **Test Steps**
///
///  1. Construct a FieldPublisherSerialized instance with IPC context and a
///     configuration specifying that getter, setter and notifier shall be
///     present.
///  2. Construct a FieldPublisherSerialized instance with SomeIp context and a
///     configuration specifying that getter, setter and notifier shall be
///     present.
///
/// **Expected Result**
///
///  1. The ``notifier_``, ``getter_`` and ``setter_`` fields of both instances point to
///     valid values.
///
/// @endverbatim
TEST_F(FieldPublisherSerialized_UT, Full_Constructor_AllConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{contextIpc,
                                          fieldCfgIpcAllConfigured,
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

    // SomeIp deployment
    {
        TestFieldPublisher fieldPublisher{contextSomeIp,
                                          fieldCfgSomeIpAllConfigured,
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

/// @addtogroup FieldPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldPublisher with no configured elements**
///
/// **Test Steps**
///
///  1. Construct a FieldPublisherSerialized instance with IPC context and a
///     configuration specifying that getter, setter and notifier shall not be
///     present.
///  2. Construct a FieldPublisherSerialized instance with SomeIp context and a
///     configuration specifying that getter, setter and notifier shall not be
///     present.
///
/// **Expected Result**
///
///  1. The ``notifier_``, ``getter_`` and ``setter_`` fields of both instances hold empty
///     pointers.
///
/// @endverbatim
TEST_F(FieldPublisherSerialized_UT, Full_Constructor_NoneConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{contextIpc,
                                          fieldCfgIpcNoneConfigured,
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

    // SomeIp deployment
    {
        TestFieldPublisher fieldPublisher{contextSomeIp,
                                          fieldCfgSomeIpNoneConfigured,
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

/// @addtogroup FieldPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldPublisher with just a notifier for IPC &
/// SomeIp deployments, and fully configured field**
///
/// **Test Steps**
///
///  1. Construct a FieldPublisherSerialized instance with just an IPC context,
///     a configuration specifying that getter, setter and notifier shall be
///     present, a serializer and a protector.
///  2. Construct a FieldPublisherSerialized instance with just an IMPLICIT
///     context, a configuration specifying that getter, setter and notifier
///     shall be present, a serializer and a protector.
///  3. Construct a FieldPublisherSerialized instance with just a SomeIp
///     context, a configuration specifying that getter, setter and notifier
///     shall be present, a serializer and a protector.
///
/// **Expected Result**
///
///  1. The ``notifier_`` fields of both instances point to valid values.
///
/// @endverbatim
TEST_F(FieldPublisherSerialized_UT, Notifier_Constructor_AllConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{
            contextIpc,
            fieldCfgIpcAllConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_TRUE(fieldPublisher.notifier_);
    }

    // Implicit deployment
    {
        TestFieldPublisher fieldPublisher{
            contextImplicit,
            fieldCfgImplicitAllConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_TRUE(fieldPublisher.notifier_);
    }

    // SomeIp deployment
    {
        TestFieldPublisher fieldPublisher{
            contextSomeIp,
            fieldCfgSomeIpAllConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_TRUE(fieldPublisher.notifier_);
    }
}

/// @addtogroup FieldPublisherSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldPublisher with JUST a notifier for IPC &
/// SomeIp deployments, and no configured elements**
///
/// **Test Steps**
///
///  1. Construct a FieldPublisherSerialized instance with just an IPC context,
///     a configuration specifying that getter, setter and notifier shall not be
///     present, a serializer and a protector.
///  2. Construct a FieldPublisherSerialized instance with just an Implicit
///     context, a configuration specifying that getter, setter and notifier
///     shall be not present, a serializer and a protector.
///  3. Construct a FieldPublisherSerialized instance with just a SomeIp
///     context, a configuration specifying that getter, setter and notifier
///     shall be not present, a serializer and a protector.
///
/// **Expected Result**
///
///  1. The ``notifier_`` fields of both instances hold empty pointers.
///
/// @endverbatim
TEST_F(FieldPublisherSerialized_UT, Notifier_Constructor_NoneConfigured)
{
    // Ipc deployment
    {
        TestFieldPublisher fieldPublisher{
            contextIpc,
            fieldCfgIpcNoneConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_FALSE(fieldPublisher.notifier_);
    }

    // Implicit deployment
    {
        TestFieldPublisher fieldPublisher{
            contextImplicit,
            fieldCfgIpcNoneConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_FALSE(fieldPublisher.notifier_);
    }

    // SomeIp deployment
    {
        TestFieldPublisher fieldPublisher{
            contextSomeIp,
            fieldCfgSomeIpNoneConfigured,
            {}, // event serializer
            {}, // event protector
        };
        ASSERT_FALSE(fieldPublisher.notifier_);
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
