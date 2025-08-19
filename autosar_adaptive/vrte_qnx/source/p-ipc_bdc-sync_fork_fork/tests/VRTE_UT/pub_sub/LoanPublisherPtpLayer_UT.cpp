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

// Mockins

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisherPtpLayer.hpp"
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
/// @defgroup LoanPublisherPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisherPtpLayer_UT
///     :id: TS_UT_LoanPublisherPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanPublisherPtpLayer class, therefore resulting in the following test cases:
///
///         - incrementing and decrementing the current sample count
///         - setting the current sample count
///         - checking the max sample count data type
///
///     **Test techniques rationale**
///
///         - **equi class testing**: applicable. Only in one of the functions that are being tested, 3 different classes are identified. See extended rationale.
///         - **boundary testing**: applicable. There are involved, for one of the methods that are being tested, bigger values than maximum allowed. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///         - void pipc::pub_sub::LoanPublisherPtpLayer::decrementCurrentSampleCount()
///             - equi class testing: not applicable. method is decrementing the current sample count without any checks.
///             - boundary testing: not applicable. method is decrementing the current sample count without any checks.
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///         - void pipc::pub_sub::LoanPublisherPtpLayer::incrementCurrentSampleCount()
///             - equi class testing: not applicable. method is incrementing the current sample count without any checks.
///             - boundary testing: not applicable. method is incrementing the current sample count without any checks.
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///         - void pipc::pub_sub::MaxSampleCount::set(size_t maxSampleCount, size_t maxSlots = *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - maxSlots{valid}
///                     - maxSampleCount{\>=0 and \<=*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*} if this is the case, the value itself will be set.
///                     - maxSampleCount{\>*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*} if this is the case, the maximum allowed value (that is *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*) will be set.
///
///                 - maxSampleCount{invalid}, with the cases above.
///                 - maxSlots{invalid}, with the cases above.
///  
///               In this UT, only the first equi class (with both subclasses) is being tested.
///             - boundary testing: applicable, as the second subclass of the first equi class above is being tested (value for maxSlots bigger than maximum allowed).
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///
///     .. doxygengroup:: LoanPublisherPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanPublisherPtpLayer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
    }

    LoanPublisherPtpLayer testLayer;
};

/// @addtogroup LoanPublisherPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Decrement the current sample count on the current layer.**
///
/// **Test Steps**
///     #. Set the current sample count to 2.
///     #. Decrement the current sample count.
///     #. Check that the current sample count is set to 1, after decrementing it.
///     #. Decrement the current sample count.
///     #. Check that the current sample count is set to 0, after decrementing it.
///
/// **Expected Result:**
///     #. Expectation is that the function decrements the counter based on the counter value.
///
/// @endverbatim
TEST_F(LoanPublisherPtpLayer_UT, decrementCurrentSampleCount)
{
    testLayer.currentSampleCount_ = 2UL;
    testLayer.decrementCurrentSampleCount();
    EXPECT_EQ(testLayer.currentSampleCount_, 1UL);
    testLayer.decrementCurrentSampleCount();
    EXPECT_EQ(testLayer.currentSampleCount_, 0UL);
}

/// @addtogroup LoanPublisherPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Increment the current sample count on the current layer.**
///
/// **Test Steps**
///     #. Increment the current sample count.
///     #. Check that the current sample count is set to 1, after incrementing it.
///
/// **Expected Result:**
///     #. Expectation is that the function increments the counter without any respect to conditions.
///
/// @endverbatim
TEST_F(LoanPublisherPtpLayer_UT, incrementCurrentSampleCount)
{
    testLayer.incrementCurrentSampleCount();
    EXPECT_EQ(testLayer.currentSampleCount_, 1UL);
}

/// @addtogroup LoanPublisherPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Increment the current sample count on the current layer with some bigger values that are not supported.**
///
/// **Test Steps**
///     #. Set the current max sample count to 1.
///     #. Check that the corresponding underlying value is set to 1. (supported value)
///     #. Set the current max sample count to the maximum concurrent subscriber messages (that is 10).
///     #. Check that the corresponding underlying value is set to 10. (supported value)
///     #. Set the current max sample count to the maximum concurrent subscriber messages added by 45 (that is 10+45=55).
///     #. Check that the corresponding underlying value is still set to 10 (not to 45, that is an unsupported value).
///     #. Set the current max sample count to 5.
///     #. Check that the corresponding underlying value is set to 5. (supported value)
///
/// **Expected Result:**
///     #. Expectation is that the function increments the counter with respect to conditions.
///
/// @endverbatim
TEST_F(LoanPublisherPtpLayer_UT, set)
{
    testLayer.maxSampleCount().set(1UL);
    EXPECT_EQ(testLayer.maxSampleCount().maxSampleCount_, 1UL);

    testLayer.maxSampleCount().set(PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
    EXPECT_EQ(testLayer.maxSampleCount().maxSampleCount_, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);

    testLayer.maxSampleCount().set(PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS + 45UL);
    EXPECT_EQ(testLayer.maxSampleCount().maxSampleCount_, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);

    testLayer.maxSampleCount().set(PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS, 5U);
    EXPECT_EQ(testLayer.maxSampleCount().maxSampleCount_, 5U);
}

/// @addtogroup LoanPublisherPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check maxSampleCount**
///
/// **Test Steps**
///     #. Call maxSampleCount.
///
/// **Expected Result**
///     #. maxSampleCount returns MaxSampleCount\&.
///
/// @endverbatim
TEST_F(LoanPublisherPtpLayer_UT, maxSampleCount)
{
    EXPECT_TRUE((std::is_same<MaxSampleCount&, decltype(testLayer.maxSampleCount())>::value));
}

} // namespace pub_sub_ut
} // namespace test
