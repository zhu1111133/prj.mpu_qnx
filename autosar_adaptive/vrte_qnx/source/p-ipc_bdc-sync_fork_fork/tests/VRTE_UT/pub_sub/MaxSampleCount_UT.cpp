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

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/MaxSampleCount.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/// @defgroup MaxSampleCount_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MaxSampleCount_UT
///     :id: TS_UT_MaxSampleCount
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///         Scope of this test is to verify the behavior of the MaxSampleCount class to manage the maximum number 
///         of a sample count in different cases where different values are set below and above the allowed values.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different categories of input are identified in several methods that are being tested.
///         - **boundary testing** is applicable, different values that are either smaller than the inferior limit or bigger than the superior limit are involved.
///         - **requirement based testing** is not applicable, no requirements are present here, but they are tested in COM.
///         - **interface testing** is applicable, the return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///     - void pipc::pub_sub::MaxSampleCount::set(size_t maxSampleCount, size_t maxSlots = 10UL)
///         - equivalence classes testing:  applicable. Identified equi classes:
///             - Call set with 0UL that does not meet the minimum allowed value, maxSampleCount will be set to 1UL.
///             - Call set with a specific value, maxSampleCount is set to the specific value.
///             - Call set with maximum allowed value, maxSampleCount is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///             - Call set with a value that exceeds the maximum allowed limit, maxSampleCount is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///                 
///         - boundary testing: applicable, the set method is tested with values that don't meet the minimum allowed value and with values that exceed the maximum allowed value.
///         - interface testing: applicable, *set* is a public method of MaxSampleCount class and it is tested. The value that is being set by the setter is further asserted via the corresponding getter.
///
///     - size_t pipc::pub_sub::MaxSampleCount::get()
///         - equivalence classes testing: not applicable, method does not have parameters.
///         - boundary testing: not applicable, no superior nor inferior limit values are involved.
///         - interface testing: applicable, *get* is a public method of MaxSampleCount class and its return value is being tested.
///
///
///     .. doxygengroup:: MaxSampleCount_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

class MaxSampleCount_UT : public ::testing::Test
{
public:
    MaxSampleCount maxSampleCount;
};

/// @addtogroup MaxSampleCount_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test set method for different values**
///
/// **Test Steps**
///     #. Call set with 0UL being smaller than the minimum allowed value (1UL).
///     #. Verify that maxSampleCount value is set to 1UL.
///     #. Call set with 3UL.
///     #. Verify that maxSampleCount value is set to 3UL.
///     #. Call set with *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///     #. Verify that maxSampleCount value is *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///     #. Call set with a value that exceeds the maximum allowed value (that is *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*).
///     #. Verify that maxSampleCount value is set to maximum allowed value (*PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS*).
///     #. Verify that maxSampleCount value is set to maximum allowed value (*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*).
///
/// **Expected Result**
///     #. Call set with a value exceeds the minimum allowed limit, maxSampleCount is set to 1UL.
///     #. Call set with a specific value, maxSampleCount is set to the specific value.
///     #. Call set with maximum allowed value, maxSampleCount is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///     #. Call set with a value exceeds the maximum allowed limit, maxSampleCount is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///
/// @endverbatim
TEST_F(MaxSampleCount_UT, set)
{
    maxSampleCount.set(0UL);
    EXPECT_EQ(maxSampleCount.maxSampleCount_, 1UL);

    maxSampleCount.set(3UL);
    EXPECT_EQ(maxSampleCount.maxSampleCount_, 3UL);

    maxSampleCount.set(PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
    EXPECT_EQ(maxSampleCount.maxSampleCount_, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);

    maxSampleCount.set((PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS + 1UL));
    EXPECT_EQ(maxSampleCount.maxSampleCount_, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
}

/// @addtogroup MaxSampleCount_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test get method**
///
/// **Test Steps**
///     #. Set maxSampleCount to 128UL.
///     #. Call get and verify that the returned value is set to 128UL.
///
/// **Expected Result**
///     #. The get method returns the underlying value (that is set to 128UL).
///
/// @endverbatim
TEST_F(MaxSampleCount_UT, get)
{
    maxSampleCount.maxSampleCount_ = 128UL;
    EXPECT_EQ(maxSampleCount.get(), 128UL);
}

} // namespace pub_sub_ut
} // namespace test
