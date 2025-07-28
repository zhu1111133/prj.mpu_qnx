/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/loan/Loan.hpp"
#undef private

#include <gmock/gmock.h>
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
class T_Loan_UT : public ::testing::Test
{
public:
    /** @brief Deleter as static function with one argument. */
    using Deleter = loan::internal::SampleDeleterUntyped;

    /** @brief Unit under Test. */
    Loan loan;

    /** @brief Wrapper to call the mocked deleter. */
    static ReturnCode MockedDeleterWrapper(T_Loan_UT* obj, SampleId sampleId)
    {
        return obj->mockedDeleter.Call(sampleId);
    }

    /** @brief Mocked function, which the deleter calls. */
    MockFunction<ReturnCode(SampleId)> mockedDeleter;
};

/**
 * @test Some basic function tests.
 */
TEST_F(T_Loan_UT, BasicTest)
{
    // check getDebitorBitmask
    DebitorId debitorId      = 31U;
    uint64_t expectedBitmask = (1UL << debitorId);
    ASSERT_EQ(loan.getDebitorBitmask(debitorId), expectedBitmask);

    // check reset loan
    LoanId loanId{123, 45};
    uint64_t debitorStates = (1UL << 0U) | (1UL << 1U);
    loan.reset(Deleter{&T_Loan_UT::MockedDeleterWrapper, this, 45U}, loanId, debitorStates);
    ASSERT_EQ(loan.baseId_, loanId);
    ASSERT_EQ(loan.debitorStates_, debitorStates);
    EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId()));
    loan.reclaimCmd_();
}

/**
 * @test Checking if the loan is paid.
 */
TEST_F(T_Loan_UT, isPaid)
{
    // one debitor has an active loan
    loan.debitorStates_ = 1UL;
    ASSERT_FALSE(loan.isPaid());

    // all debitors returned the loan
    loan.debitorStates_ = 0UL;
    ASSERT_TRUE(loan.isPaid());
}

/**
 * @test Reclaiming a debitor's loan.
 */
TEST_F(T_Loan_UT, reclaim)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = (1UL << debitorId);
    loan.reset(Deleter{&T_Loan_UT::MockedDeleterWrapper, this, 45U}, loanId, debitorStates);

    // reclaim twice the loan for debitor 31 , the deleter should be called only once
    EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId())).Times(1);
    loan.reclaim(debitorId);
    loan.reclaim(debitorId);
    // check new debitor state
    ASSERT_EQ(loan.debitorStates_, 0UL);
}

/**
 * @test Check restitute.
 */
TEST_F(T_Loan_UT, restitute)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = (1UL << debitorId);
    loan.reset(Deleter{&T_Loan_UT::MockedDeleterWrapper, this, 45U}, loanId, debitorStates);

    // sequence counter missmatch
    {
        LoanId restituteLoanId{321,45};
        ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kSequenceCounterMismatch);
    }

    // entry base ID doesn't match
    {
        // create a LoanId with a base Id different from the Loan instance
        LoanId restituteLoanId = LoanId{123, 23}.get(debitorId);
        ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kLoanAlreadyReclaimed);
    }

    // wrong debitor ID
    {
        // Restituting shall return kLoanAlreadyReclaimed
        LoanId restituteLoanId = loanId.get(28U);
        ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kLoanAlreadyReclaimed);
    }

    // good case for restitute
    {
        // Restituting once shall return kOk, twice shall return kLoanAlreadyReclaimed
        // the deleter should be called only once
        LoanId restituteLoanId = loanId.get(debitorId);
        EXPECT_CALL(mockedDeleter, Call(restituteLoanId.getSampleId())).Times(1);
        ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kOk);
        ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kLoanAlreadyReclaimed);
    }

    // check for some additional debitor ids
    {
        uint64_t debitorStates = (1UL << 0U) | (1UL << 32U) | (1UL << 63U);
        loan.reset(Deleter{&T_Loan_UT::MockedDeleterWrapper, this, 45U}, loanId, debitorStates);
        LoanId restituteLoanId0  = loanId.get(0U);
        LoanId restituteLoanId32 = loanId.get(32U);
        LoanId restituteLoanId63 = loanId.get(63U);
        EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId())).Times(1);
        ASSERT_EQ(loan.restitute(restituteLoanId0), ReturnCode::kOk);
        ASSERT_EQ(loan.restitute(restituteLoanId32), ReturnCode::kOk);
        ASSERT_EQ(loan.restitute(restituteLoanId63), ReturnCode::kOk);
    }
}

TEST_F(T_Loan_UT, addDebitors)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = ((1UL << 1U) | (1UL << debitorId) | (1UL << (debitorId + 1U)) | (1UL << 63U));
    loan.reset(Deleter{&T_Loan_UT::MockedDeleterWrapper, this, 45U}, loanId, debitorStates);

    // good case for addDebitors
    {
        // adding the same debitors again does not change the debitorstates_
        ASSERT_EQ(loan.addDebitors(debitorStates), ReturnCode::kOk);
        EXPECT_EQ(loan.debitorStates_, debitorStates);

        // add another debitorstate, dont change existing states
        uint64_t otherDebitorStates = (1UL << 30U);
        ASSERT_EQ(loan.addDebitors(otherDebitorStates), ReturnCode::kOk);
        EXPECT_EQ(loan.debitorStates_, (debitorStates | otherDebitorStates));
    }
}

} // namespace loan_ut
} // namespace test
