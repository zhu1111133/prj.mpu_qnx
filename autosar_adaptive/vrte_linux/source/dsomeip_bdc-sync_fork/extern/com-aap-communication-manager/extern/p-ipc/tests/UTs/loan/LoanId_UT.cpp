/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

/**
 * @brief Basic function test.
 */
class T_LoanId_UT : public ::testing::Test
{
public:
    T_LoanId_UT()
    {
    }
};

/**
 * @test Some basic function tests.
 */
TEST_F(T_LoanId_UT, BasicTest)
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
}

} // namespace loan_ut
} // namespace test
