/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common config
#include "Configs.hpp"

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

/// @defgroup FieldSubscriberSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FieldSubscriberSerialized_UT
///     :id: TS_UT_FIELDSUBSCRIBERSERIALIZED
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FieldSubscriberSerialized class.
///
///      **Test Design**
///
///          Create various instances via the constructors and check the correct
///          initialization of fields.
///
///     .. doxygengroup:: FieldSubscriberSerialized_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class FieldSubscriberSerialized_UT : public ::testing::Test
{
public:
    using SampleType          = uint8_t;
    using TestFieldSubscriber = FieldSubscriberSerialized<11, SampleType>;

    FieldSubscriberSerialized_UT()
    {
        commonExpects();
    }
};

/// @addtogroup FieldSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldSubscriberSerialized with a fully
/// configured field**
///
/// **Test Steps**
///
///  1. Construct a FieldSubscriberSerialized instance with IPC context and a
///     configuration specifying that getter, setter and notifier shall be
///     present.
///  2. Construct a FieldSubscriberSerialized instance with Implicit context and a
///     configuration specifying that getter, setter and notifier shall be
///     present.
///  3. Construct a FieldSubscriberSerialized instance with SomeIp context and a
///     configuration specifying that getter, setter and notifier shall be
///     present.
///
/// **Expected Result**
///
///  1. The ``notifier_``, ``getter_`` and ``setter_`` fields of both instances point to
///     valid values.
///
/// @endverbatim
TEST_F(FieldSubscriberSerialized_UT, Constructor_AllConfigured)
{
    // Ipc deployment
    {
        TestFieldSubscriber fieldSubscriber{contextIpc,
                                            fieldCfgIpcAllConfigured,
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

    // Implicit deployment
    {
        TestFieldSubscriber fieldSubscriber{contextImplicit,
                                            fieldCfgImplicitAllConfigured,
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
        TestFieldSubscriber fieldSubscriber{contextSomeIp,
                                            fieldCfgSomeIpAllConfigured,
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

/// @addtogroup FieldSubscriberSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction of a FieldSubscriberSerialized with no configured
/// elements**
///
/// **Test Steps**
///
///  1. Construct a FieldSubscriberSerialized instance with IPC context and a
///     configuration specifying that getter, setter and notifier shall not be
///     present.
///  2. Construct a FieldSubscriberSerialized instance with Implicit context and a
///     configuration specifying that getter, setter and notifier shall not be
///     present.
///  3. Construct a FieldSubscriberSerialized instance with SomeIp context and a
///     configuration specifying that getter, setter and notifier shall not be
///     present.
///
/// **Expected Result**
///
///  1. The ``notifier_``, ``getter_`` and ``setter_`` fields of both instances hold empty
///     pointers.
///
/// @endverbatim
TEST_F(FieldSubscriberSerialized_UT, Constructor_NoneConfigured)
{
    // Ipc deployment
    {
        TestFieldSubscriber fieldSubscriber{contextIpc,
                                            fieldCfgIpcNoneConfigured,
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

    // Implicit deployment
    {
        TestFieldSubscriber fieldSubscriber{contextImplicit,
                                            fieldCfgImplicitNoneConfigured,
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
        TestFieldSubscriber fieldSubscriber{contextSomeIp,
                                            fieldCfgSomeIpNoneConfigured,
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
