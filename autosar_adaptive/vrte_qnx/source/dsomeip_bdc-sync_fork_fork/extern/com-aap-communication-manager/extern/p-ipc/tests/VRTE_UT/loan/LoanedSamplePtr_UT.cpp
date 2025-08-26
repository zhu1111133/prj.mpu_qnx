//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define private public
#define protected public
#include "pipc/loan/LoanedSamplePtr.hpp"
#undef private
#undef protected
#include "DataContainer.hpp"

// Other includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc::loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/// @defgroup LoanedSamplePtr_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanedSamplePtr_UT
///     :id: TS_UT_LoanedSamplePtr
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of LoanedSamplePtr.
///
///     **Test Design**
///
///         Construct a new LoanedSamplePtr instance, call its methods, and check the results.
///
///     .. doxygengroup:: LoanedSamplePtr_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanedSamplePtr_UT : public ::testing::Test
{
public:
    using MyLoanedPtr = LoanedSamplePtr<uint32_t>;

    /** @brief Wrapper to call the mocked function deleter. */
    static void CallDeleter(LoanedSamplePtr_UT* obj, LoanId loanId)
    {
        obj->deleter.Call(loanId);
    }

    /** @brief Some test data. */
    LoanId loanId = 42U;
    /** @brief Mocked function for the deleter. */
    MockFunction<void(LoanId)> deleter;
    /** @brief The deleter. */
    MyLoanedPtr::deleter_type del{&CallDeleter, this, loanId};
    /** @brief LoanedSamplePtr. */
    MyLoanedPtr samplePtr;
};

/** @test LoanedSampleDeleter class. */
TEST_F(LoanedSamplePtr_UT, LoanedSampleDeleter)
{
    EXPECT_EQ(del.getLoanId(), loanId);
    EXPECT_CALL(deleter, Call(loanId));
    del(nullptr);
}

/// @addtogroup LoanedSamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call getLoanId method.**
///
/// **Test Steps**
///  1. Call getLoanId with empty.
///
/// **Expected Result**
///  1. getLoanId returns 0.
///
/// @endverbatim
TEST_F(LoanedSamplePtr_UT, LoanedSamplePtr)
{
    EXPECT_EQ(samplePtr.getLoanId(), 0U);
}

} // namespace loan_ut
} // namespace test
