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

#define private public
#include "pipc/loan/LoanId.hpp"
#undef private

#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{

/// @defgroup LoanId_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanId_UT
///     :id: TS_UT_LoanId
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of LoanId.
///
///     **Test Design**
///
///         Construct a new LoanId instance, call its methods, and check the results.
///
///     .. doxygengroup:: LoanId_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanId_UT : public ::testing::Test
{
public:
    LoanId_UT()
    {
    }
};

/// @addtogroup LoanId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call LoanId methods.**
///
/// **Test Steps**
///  1. Call getSeqCnt.
///  2. Call getSampleId.
///  3. Call == operator.
///  4. Call getBaseId.
///  5. Call get with a debitor-specific loan ID and then call getDebitorId on return LoanId instance.
///  6. Call constructor with a debitor-specific loan ID and then call getDebitorId, getSeqCnt and getSampleId.
///  7. Call uint32_t() operator.
///
/// **Expected Result**
///  1. getSeqCnt returns correct sequence count.
///  2. getSampleId returns correct sample ID.
///  3. operator == retuns true.
///  4. getBaseId returns correct LoanID.
///  5. getDebitorId returns the debitor-specific loan ID.
///  6. getDebitorId, getSeqCnt and getSampleId each return a number of based on the debitor-specific loan ID.
///  7. operator uint32_t() retuns the same value as id\_.fullId.
///
/// @endverbatim
TEST_F(LoanId_UT, BasicTest)
{
    // Create a base loan ID
    LoanId loanId{123, 45};

    // Check get for sequence count and sample ID
    ASSERT_EQ(loanId.getSeqCnt(), 123);
    ASSERT_EQ(loanId.getSampleId(), 45);

    // Check comparison operator
    {
        LoanId loandId2{123, 45};
        ASSERT_TRUE(loanId == loandId2);
    }

    // Check getter for loan base ID
    {
        LoanId loanId2 = loanId.getBaseId();
        ASSERT_TRUE(loanId == loanId2);
    }

    // Get a debitor-specific loan ID and check the ID
    {
        LoanId loanId2 = loanId.get(0xDE);
        ASSERT_EQ(loanId2.getDebitorId(), 0xDE);
    }

    // Check the internal constructor for a debitor-specific loan ID
    {
        uint32_t id = 0xDEAAAABBU;
        LoanId loanId2(id);
        ASSERT_EQ(loanId2.getDebitorId(), 0xDE);
        ASSERT_EQ(loanId2.getSeqCnt(), 0xAAAA);
        ASSERT_EQ(loanId2.getSampleId(), 0xBB);
    }

    // Check use () operator
    {
        ASSERT_TRUE(static_cast<uint32_t>(loanId) == loanId.id_.fullId);
    }
}

} // namespace loan_ut
} // namespace test
