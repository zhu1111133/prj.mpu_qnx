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
#include "pipc/loan/Loan.hpp"
#undef private
#undef atomic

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
/// @defgroup Loan_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Loan_UT
///     :id: TS_UT_Loan
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Loan.
///
///     **Test Design**
///
///         Construct a new Loan instance, call its methods, and check the results.
///
///     .. doxygengroup:: Loan_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Loan_UT : public ::testing::Test
{
public:
    /** @brief Deleter as static function with one argument. */
    using Deleter = loan::internal::SampleDeleterUntyped;

    /** @brief Unit under Test. */
    Loan loan;

    /** @brief Wrapper to call the mocked deleter. */
    static ReturnCode MockedDeleterWrapper(Loan_UT& obj, SampleId sampleId)
    {
        return obj.mockedDeleter.Call(sampleId);
    }

    /** @brief Mocked function, which the deleter calls. */
    MockFunction<ReturnCode(SampleId)> mockedDeleter;
};

/**
 * @test Some basic function tests.
 */
TEST_F(Loan_UT, BasicTest)
{
    // check getDebitorBitmask
    DebitorId debitorId      = 31U;
    uint64_t expectedBitmask = (1UL << debitorId);
    ASSERT_EQ(loan.getDebitorBitmask(debitorId), expectedBitmask);

    // check reset loan
    LoanId loanId{123, 45};
    uint64_t debitorStates = (1UL << 0U) | (1UL << 1U);
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);
    ASSERT_EQ(loan.baseId_, loanId);
    ASSERT_EQ(loan.debitorStates_, debitorStates);
    EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId()));
    loan.reclaimCmd_();
}

/**
 * @test Checking if the loan is paid.
 */
TEST_F(Loan_UT, isPaid)
{
    // one debitor has an active loan
    loan.debitorStates_ = 1UL;
    ASSERT_FALSE(loan.isPaid());

    // all debitors returned the loan
    loan.debitorStates_ = 0UL;
    ASSERT_TRUE(loan.isPaid());
}

/// @addtogroup Loan_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call reclaim method twice with one debitor.**
///
/// **Test Steps**
///  1. Call reclaim.
///  2. Call reclaim with same DebitorId.
///
/// **Expected Result**
///  1. Deleter is called once.
///  2. debitorStates\_ is 0.
///
/// @endverbatim
TEST_F(Loan_UT, reclaim)
{
    // concurrent restitutions
    loan.debitorStates_.testCompareExchangeWeak = false;

    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = (1UL << debitorId);
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);

    // reclaim twice the loan for debitor 31 , the deleter should be called only once
    EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId())).Times(1);
    loan.reclaim(debitorId);
    loan.reclaim(debitorId);
    // check new debitor state
    ASSERT_EQ(loan.debitorStates_, 0UL);
}

/// @addtogroup Loan_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call restitute method.**
///
/// **Test Steps**
///  1. Call restitute with mismatched sequence counter.
///  2. Call restitute with a LoanId with a base Id different from the Loan instance.
///  3. Call restitute with wrong debitor ID.
///  4. Set 1 debitor in Loan instance and call restitute with same good loan ID twice.
///  5. Set 3 debitors in Loan instance and call restitute with each correct loan ID 3 times.
///
/// **Expected Result**
///  1. restitute returns ReturnCode::kSequenceCounterMismatch.
///  2. restitute returns ReturnCode::kLoanAlreadyReclaimed.
///  3. restitute returns ReturnCode::kLoanAlreadyReclaimed.
///  4. Deleter is called once, and restitute returns ReturnCode::kOk and ReturnCode::kLoanAlreadyReclaimed.
///  5. Deleter is called once, and restitute returns ReturnCode::kOk all 3 times.
///
/// @endverbatim
TEST_F(Loan_UT, restitute)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = (1UL << debitorId);
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);

    // sequence counter missmatch
    {
        LoanId restituteLoanId{321, 45};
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
        // concurrent restitutions
        loan.debitorStates_.testCompareExchangeWeak = false;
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
        loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper),
                                                    &Loan_UT::MockedDeleterWrapper>(static_cast<Loan_UT&>(*this)),
                           45U},
                   loanId,
                   debitorStates);
        LoanId restituteLoanId0  = loanId.get(0U);
        LoanId restituteLoanId32 = loanId.get(32U);
        LoanId restituteLoanId63 = loanId.get(63U);
        EXPECT_CALL(mockedDeleter, Call(loanId.getSampleId())).Times(1);
        ASSERT_EQ(loan.restitute(restituteLoanId0), ReturnCode::kOk);
        ASSERT_EQ(loan.restitute(restituteLoanId32), ReturnCode::kOk);
        ASSERT_EQ(loan.restitute(restituteLoanId63), ReturnCode::kOk);
    }
}

TEST_F(Loan_UT, addDebitors)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = ((1UL << 1U) | (1UL << debitorId) | (1UL << (debitorId + 1U)) | (1UL << 63U));
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);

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

/// @addtogroup Loan_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call release method returns kLoanAlreadyReclaimed.**
///
/// **Test Steps**
///  1. Call restitute.
///  2. Call release with same LoanId.
///
/// **Expected Result**
///  1. restitute returns ReturnCode::kOk.
///  2. Deleter is called once, and release returns ReturnCode::kLoanAlreadyReclaimed.
///
/// @endverbatim
TEST_F(Loan_UT, releaseAlreadyReclaimed)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 31U;
    uint64_t debitorStates = (1UL << debitorId);
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);
    Deleter refDeleter;

    // restitute and release
    LoanId restituteLoanId = loanId.get(debitorId);
    EXPECT_CALL(mockedDeleter, Call(restituteLoanId.getSampleId())).Times(1);
    ASSERT_EQ(loan.restitute(restituteLoanId), ReturnCode::kOk);
    ASSERT_EQ(loan.release(restituteLoanId, refDeleter), ReturnCode::kLoanAlreadyReclaimed);
}

/// @addtogroup Loan_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call release method returns kLoanStillHasDebitors.**
///
/// **Test Steps**
///  1. Call reset with two debitors.
///  2. Call release.
///
/// **Expected Result**
///  1. release returns ReturnCode::kLoanStillHasDebitors.
///
/// @endverbatim
TEST_F(Loan_UT, releaseStillHasDebitors)
{
    LoanId loanId{123, 45};
    DebitorId debitorId    = 1U;
    uint64_t debitorStates = (1UL << 0U) | (1UL << 1U);
    loan.reset(Deleter{Deleter::Command::create<decltype(&Loan_UT::MockedDeleterWrapper), &Loan_UT::MockedDeleterWrapper>(
                           static_cast<Loan_UT&>(*this)),
                       45U},
               loanId,
               debitorStates);
    Deleter refDeleter;

    // release when there is one more than debitor
    LoanId restituteLoanId = loanId.get(debitorId);
    ASSERT_EQ(loan.release(restituteLoanId, refDeleter), ReturnCode::kLoanStillHasDebitors);
}

} // namespace loan_ut
} // namespace test
