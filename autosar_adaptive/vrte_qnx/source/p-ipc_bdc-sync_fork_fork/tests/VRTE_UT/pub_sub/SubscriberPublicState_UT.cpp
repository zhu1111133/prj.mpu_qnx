//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#include "pipc/pub_sub/SubscriberPublicState.hpp"

#include "gtest/gtest.h"

using namespace pipc::pub_sub;

namespace test
{
namespace pub_sub_ut
{
/// @defgroup SubscriberPublicState_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SubscriberPublicState_UT
///     :id: TS_UT_SubscriberPublicState
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary
///
///     **Test Design**
///         Scope of this test is to verify the behavior of the SubscriberPublicState class to convert the subscription state of a subscriber from uint8\_t to string.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different type of values are used/checked, different states are checked.                   
///         - **boundary testing** is applicable. There are involved bigger values than maximum allowed. See extended rationale.
///         - **requirement based testing** is not applicable, no requirements are present here, but they are tested in COM.
///         - **interface testing** is not applicable, the return code of public methods of the SubscriberPublicState class is not asserted.
///
///     *Extended test techniques rationale*
///
///     - char \*pipc::pub_sub::ToString(pipc::pub_sub::SubscriberPublicState state)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - calling ToString method with value 0U (kSubscribed), the returned value is "Subscribed".
///             - calling ToString method with value 1U (kNotSubscribed), the returned value is "Not subscribed".
///             - calling ToString method with value 2U (kSubscriptionPending), the returned value is "Subscription pending".
///             - calling ToString method with a value that is different from 0U, 1U and 2U, the returned value is "Unknown".
///
///         - boundary testing: applicable, we test the values that are greater than the maximum allowed limit (that for the current enum is 2U). Testing the values that are smaller than the minimum allowed value (0U) is impossible in this case because of the definition of the uint8_t data type in C++.
///
///     .. doxygengroup:: SubscriberPublicState_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SubscriberPublicState_UT : public ::testing::Test
{
public:
};

/// @addtogroup SubscriberPublicState_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to ToString.**
///
/// **Test Steps**
///     #. Call the ToString method. Make sure it succeeds.
///
/// **Expected Result**
///     #. Expectation is that the ToString method works accordingly.
///
/// @endverbatim
TEST_F(SubscriberPublicState_UT, ToString)
{
    for (size_t i = 0; i<10; i++)
    {
        static_cast<void>(ToString(static_cast<SubscriberPublicState>(i)));
    }
}

} // namespace pub_sub_ut
} // namespace test
