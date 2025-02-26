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
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Note: Loan_UT intends to use Stub_atomic instead of std::atomic.
// But there are the cases in which the other UT uses std::atomic
// activates std::atomic in Loan.hpp through Loan_UT.
// The size of std::atomic and of Stub_atomic is different, so it causes
// Loan_UT fail by the address gap defined variable after the atomic value.
// Therefore, the UTs using Loan.hpp needs to use Stub_atomic
// intead of std::atomic to avoid the fail.
#include "stubs/Stub_atomic.hpp"
#define atomic Stub_atomic
#define private public
#include "pipc/loan/Creditor.hpp"
#undef private
#undef atomic
#include "pipc/utils/Command.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace loan;
using namespace ::testing;
using namespace utils;

/// @defgroup Creditor_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Creditor_UT
///     :id: TS_UT_Creditor
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Creditor.
///
///     **Test Design**
///
///         Construct a new Creditor instance, call its methods, and check the results.
///
///     .. doxygengroup:: Creditor_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Creditor_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::SamplePtr<uint32_t>;

    /** @brief Deleter as static function with one argument. */
    using Deleter = SamplePtr::deleter_type;

    /** @brief Wrapper to call the mocked deleter. */
    static ReturnCode MockedDeleterWrapper(Creditor_UT& obj, SampleId sampleId)
    {
        return obj.mockedDeleter.Call(sampleId);
    }

    /** @brief Unit under Test. */
    Creditor<16U> creditor;

    /** @brief Mocked function, which the deleter calls. */
    MockFunction<ReturnCode(SampleId)> mockedDeleter;
};

/**
 * @test Check restitute function for Loan class.
 */
TEST_F(Creditor_UT, LoanRestitute)
{
    // Create a loan for a SamplePtr with sampleId 0 with two debitors at pos. 0
    // and pos. 1
    {
        uint32_t obj{123}; // an arbitrary uint32_t
        SamplePtr ptr{&obj,
                      Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                       &Creditor_UT::MockedDeleterWrapper>(
                                  *static_cast<Creditor_UT*>(this)),
                              0U}};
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
        SamplePtr ptr{nullptr,
                      Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                       &Creditor_UT::MockedDeleterWrapper>(
                                  *static_cast<Creditor_UT*>(this)),
                              5U}};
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
TEST_F(Creditor_UT, LoanReclaim)
{
    // Create a loan for a SamplePtr with sampleId 0 with two debitors at pos. 5
    // and pos. 5.
    uint32_t obj{123}; // an arbitrary uint32_t
    SamplePtr ptr{&obj,
                  Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                   &Creditor_UT::MockedDeleterWrapper>(*static_cast<Creditor_UT*>(this)),
                          0U}};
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
TEST_F(Creditor_UT, getActiveLoans)
{
    // Create two loans
    SamplePtr ptr{nullptr,
                  Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                   &Creditor_UT::MockedDeleterWrapper>(*static_cast<Creditor_UT*>(this)),
                          5U}};
    SamplePtr ptr2{nullptr,
                   Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                    &Creditor_UT::MockedDeleterWrapper>(
                               *static_cast<Creditor_UT*>(this)),
                           6U}};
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
TEST_F(Creditor_UT, restituteCounterMismatch)
{
    // Create a loan for a SamplePtr with sampleId 5 with one debitor at pos. 1
    SamplePtr ptr{nullptr,
                  Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                   &Creditor_UT::MockedDeleterWrapper>(*static_cast<Creditor_UT*>(this)),
                          5U}};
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
TEST_F(Creditor_UT, addDebitors)
{
    // Create a loanId
    LoanId loanId(30, 0);

    // good case.
    SamplePtr ptr1{nullptr,
                   Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                    &Creditor_UT::MockedDeleterWrapper>(
                               *static_cast<Creditor_UT*>(this)),
                           5U}};
    uint64_t debitorStates = (1 << 1U);
    creditor.loan(ptr1, debitorStates);
    creditor.addDebitors(creditor.nextLoanId(5), 1UL);

    // loan already paid.
    SamplePtr ptr2{nullptr,
                   Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                    &Creditor_UT::MockedDeleterWrapper>(
                               *static_cast<Creditor_UT*>(this)),
                           6U}};
    creditor.loan(ptr2, 0UL);
    creditor.addDebitors(loanId, 1UL);

    // // sample Id out of range.
    Creditor<16U> creditor;
    creditor.init(0U);
    creditor.addDebitors(loanId, 1UL);
}

/// @addtogroup Creditor_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call loan method with same sampleId twice.**
///
/// **Test Steps**
///  1. Call loan with correct sample ID.
///  2. Call loan again with same sample ID.
///
/// **Expected Result**
///  1. It completes without error.
///  2. It occurs CriticalError.
///
/// @endverbatim
TEST_F(Creditor_UT, LoanSameSampleId)
{
    // mock
    utils::mock::Mock_ErrorHandler errorHandler;
    utils::mock::CallExitInCriticalError = false;
    utils::mock::ErrorHandler            = &errorHandler;

    // good case.
    SamplePtr ptr1{nullptr,
                   Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                    &Creditor_UT::MockedDeleterWrapper>(
                               *static_cast<Creditor_UT*>(this)),
                           5U}};
    uint64_t debitorStates = (1 << 1U);
    creditor.loan(ptr1, debitorStates);

    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kGeneral,
                              "Internal error, trying to reset loan which wasn't restituted yet.",
                              ReturnCode::kGeneralError))
        .Times(1);
    // loan again.
    SamplePtr ptr2{nullptr,
                   Deleter{Deleter::Command::create<decltype(&Creditor_UT::MockedDeleterWrapper),
                                                    &Creditor_UT::MockedDeleterWrapper>(
                               *static_cast<Creditor_UT*>(this)),
                           5U}};
    creditor.loan(ptr2, debitorStates);
}

/// @addtogroup Creditor_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call nextLoanId method with LoanId size over.**
///
/// **Test Steps**
///  1. Call nextLoanId till max id size.
///  2. Call nextLoanId again.
///
/// **Expected Result**
///  1. It completes without error.
///  2. It returns LoanId seqCnt equal 0.
///
/// @endverbatim
TEST_F(Creditor_UT, setOverflowLoanId)
{
    for (uint32_t i = 0; i <= std::numeric_limits<SeqCnt>::max(); i++)
    {
        creditor.nextLoanId(0);
    }
    // when nextLoanId is sizeover, LoanId seqCnt equal 0.
    LoanId checkId = LoanId{0, 0};
    EXPECT_EQ(creditor.nextLoanId(0), checkId);
}
