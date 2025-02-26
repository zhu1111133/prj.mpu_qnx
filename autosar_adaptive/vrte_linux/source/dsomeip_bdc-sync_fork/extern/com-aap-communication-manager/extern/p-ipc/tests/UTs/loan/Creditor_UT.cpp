/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/loan/Creditor.hpp"
#undef private
#include "pipc/utils/Command.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace loan;
using namespace ::testing;
using namespace utils;

/**
 * @brief Basic function test.
 */
class T_Creditor_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::SamplePtr<uint32_t>;

    /** @brief Deleter as static function with one argument. */
    using Deleter = SamplePtr::deleter_type;

    /** @brief Wrapper to call the mocked deleter. */
    static ReturnCode MockedDeleterWrapper(T_Creditor_UT* obj, SampleId sampleId)
    {
        return obj->mockedDeleter.Call(sampleId);
    }

    /** @brief Unit under Test. */
    Creditor<16U> creditor;

    /** @brief Mocked function, which the deleter calls. */
    MockFunction<ReturnCode(SampleId)> mockedDeleter;
};

/**
 * @test Check restitute function for Loan class.
 */
TEST_F(T_Creditor_UT, LoanRestitute)
{
    // Create a loan for a SamplePtr with sampleId 0 with two debitors at pos. 0
    // and pos. 1
    {
        SamplePtr ptr{reinterpret_cast<uint32_t*>(123), Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 0U}};
        uint64_t debitorStates = (1 << 0U) | (1 << 1U);

        auto baseLoanId = creditor.loan(ptr, debitorStates);
        // Assert the ptr has become invalid
        ASSERT_FALSE(ptr);
        auto loanId0 = baseLoanId.get(0);
        auto loanId1 = baseLoanId.get(1);

        // Deleter must be called exactly once
        EXPECT_CALL(mockedDeleter, Call(ptr.getSampleId()));

        // Restituting a debitor's loan once shall be fine, twice shall return false

        ASSERT_EQ(creditor.restitute(loanId0), ReturnCode::kOk);
        ASSERT_EQ(creditor.restitute(loanId0), ReturnCode::kLoanAlreadyReclaimed);
        ASSERT_EQ(creditor.restitute(loanId1), ReturnCode::kOk);
        ASSERT_EQ(creditor.restitute(loanId1), ReturnCode::kLoanAlreadyReclaimed);

        // Restituting a paid loan should still return false
        ASSERT_EQ(creditor.restitute(loanId0), ReturnCode::kLoanAlreadyReclaimed);
    }

    // Create a loan for a SamplePtr with sampleId 5 with one debitor at pos. 1
    {
        SamplePtr ptr{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 5U}};
        uint64_t debitorStates = (1 << 1U);

        auto baseLoanId = creditor.loan(ptr, debitorStates);
        // Assert the ptr has become invalid
        ASSERT_FALSE(ptr);
        auto loanId0 = baseLoanId.get(0);
        auto loanId1 = baseLoanId.get(1);

        // Deleter must be called exactly once
        EXPECT_CALL(mockedDeleter, Call(ptr.getSampleId()));

        // Restituting for an invalid debitor shall return false
        ASSERT_EQ(creditor.restitute(loanId0), ReturnCode::kLoanAlreadyReclaimed);

        // Restituting once shall return true, twice shall return false
        ASSERT_EQ(creditor.restitute(loanId1), ReturnCode::kOk);
        ASSERT_EQ(creditor.restitute(loanId1), ReturnCode::kLoanAlreadyReclaimed);
    }
}

/**
 * @test Reclaiming loans.
 */
TEST_F(T_Creditor_UT, LoanReclaim)
{
    // Create a loan for a SamplePtr with sampleId 0 with two debitors at pos. 5
    // and pos. 5.
    SamplePtr ptr{reinterpret_cast<uint32_t*>(123), Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 0U}};
    DebitorId debitorId5   = 5;
    DebitorId debitorId6   = 6;
    uint64_t debitorStates = (1 << debitorId5) | (1 << debitorId6);
    auto baseLoanId        = creditor.loan(ptr, debitorStates);
    auto loanId5           = baseLoanId.get(debitorId5);
    auto loanId6           = baseLoanId.get(debitorId6);

    // Deleter must be called exactly once
    EXPECT_CALL(mockedDeleter, Call(ptr.getSampleId()));

    // Reclaim the loan for debitor 5 and assert it worked
    creditor.reclaim(debitorId5);
    ASSERT_EQ(creditor.restitute(loanId5), ReturnCode::kLoanAlreadyReclaimed);
    // Reclaim the loan for debitor 6 and assert it worked
    creditor.reclaim(debitorId6);
    ASSERT_EQ(creditor.restitute(loanId6), ReturnCode::kLoanAlreadyReclaimed);
}

/**
 * @test Check active loans.
 */
TEST_F(T_Creditor_UT, getActiveLoans)
{
    // Create two loans
    SamplePtr ptr{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 5U}};
    SamplePtr ptr2{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 6U}};
    uint64_t debitorStates = (1 << 1U);

    // Add a loan in creditor
    creditor.loan(ptr, debitorStates);
    // Check if it's only one active loan
    ASSERT_EQ(creditor.getActiveLoans(), 1);

    creditor.loan(ptr2, debitorStates);
    // Check if there are two active loans
    ASSERT_EQ(creditor.getActiveLoans(), 2);
}

/**
 * @test Check restitute function counter mismatch case.
 */
TEST_F(T_Creditor_UT, restituteCounterMismatch)
{
    // Create a loan for a SamplePtr with sampleId 5 with one debitor at pos. 1
    SamplePtr ptr{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 5U}};
    uint64_t debitorStates = (1 << 1U);
    creditor.loan(ptr, debitorStates);

    // Create a loanId
    LoanId loanId(30, 0);

    // Check if the restitute returns kSequenceCounterMismatch
    ASSERT_EQ(creditor.restitute(loanId), ReturnCode::kSequenceCounterMismatch);
}

/**
 * @test Check addDebitors.
 */
TEST_F(T_Creditor_UT, addDebitors)
{
    // Create a loanId
    LoanId loanId(30, 0);

    // good case.
    SamplePtr ptr1{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 5U}};
    uint64_t debitorStates = (1 << 1U);
    creditor.loan(ptr1, debitorStates);
    creditor.addDebitors(creditor.nextLoanId(5), 1UL);

    // loan already paid.
    SamplePtr ptr2{nullptr, Deleter{&T_Creditor_UT::MockedDeleterWrapper, this, 6U}};
    creditor.loan(ptr2, 0UL);
    creditor.addDebitors(loanId, 1UL);

    // // sample Id out of range.
    Creditor<0> creditor;
    creditor.addDebitors(loanId, 1UL);
}
