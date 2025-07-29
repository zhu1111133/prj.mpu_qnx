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

#ifndef PIPC_LOAN_CREDITOR_HPP
#define PIPC_LOAN_CREDITOR_HPP

#include "Loan.hpp"
#include "SamplePtr.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/Expect.hpp"

#include <array>
#include <iostream>
#include <limits>

namespace pipc
{
namespace loan
{
/**
 * @brief Creditor class for giving and restituting loans.
 *
 * The Creditor contains a list of loans and provides API functions, which
 * facilitate the management of those (giving out a loan, restitutions,
 * clean-up when all restitutes are received...).
 * Each loan has a unique loan ID, which is a mixture of a sequence counter and
 * an index. The sequence counter is used as a plausibilization mechanism for a
 * timely corelation, the index is used for O(1) mapping of the right loan
 * entry.
 *
 */
template<size_t MaxLoans>
class Creditor
{
public:
    /** @brief Deleter used to push indices back to the free list. */
    using Deleter = internal::SampleDeleterUntyped;

    constexpr Creditor() : nextSeqCnt_(0U), loanSlots_(MaxLoans)
    {
    }

    /**
     * @brief Get the no. of currently active loans.
     *
     * @remark
     * Used mainly for testing.
     */
    size_t getActiveLoans()
    {
        size_t ret = 0U;
        for (uint32_t i = 0U; i < loanSlots_; i++)
        {
            if (!loans_[i].isPaid())
            {
                ret++;
            }
        }
        return ret;
    }

    /**
     * @brief Loan a sample and return the associated loan ID.
     *
     * @return  ReturnCode
     * - kOk
     * - kLoanAlreadyReclaimed
     * - kSequenceCounterMismatch
     * (could occur if we receive a restitution of a sample
     *  which has already been forcefully taken).
     */
    template<typename T>
    inline LoanId loan(SamplePtr<T>& ptr, uint64_t debitorStates)
    {
        Loan& loan = loans_[static_cast<std::size_t>(ptr.getSampleId())];
        // Hint:
        // This can only happen if the restitution logic has a programming
        // error
        if (EXPECT_UNLIKELY(!loan.isPaid()))
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Internal error, trying to reset loan which wasn't restituted yet.");
        }
        // clang-format off
        // coverity[resource_leak] Variable ptr needs to call release function to prevent being released automatically because variable loan needs to store the deleter of variable ptr. The deleter is called later manually.
        static_cast<void>(ptr.release());
        // clang-format on
        auto loanId = nextLoanId(ptr.getSampleId());
        loan.reset(ptr.get_deleter(), loanId, debitorStates);

        return loanId;
    }

    /**
     * @brief Release a loan and retrieve the reclaimCmd.
     *
     * @return ReturnCode
     * - kOk
     * - kLoanAlreadyReclaimed
     * - kSequenceCounterMismatch
     * (could occur if we receive a restitution of a sample
     *  which has already been forcefully taken).
     *
     * @remark
     * Thread safety: Thread-safe through loan's restitute function.
     */
    inline ReturnCode release(LoanId loanId, Loan::Deleter& reclaimCmd)
    {
        size_t idx = loanId.getSampleId();
        if (EXPECT_UNLIKELY(idx > loanSlots_))
        {
            return ReturnCode::kSampleIdOutOfRange;
        }
        auto& loan = loans_[idx];
        return loan.release(loanId, reclaimCmd);
    }

    /**
     * @brief Process a restitution.
     *
     * @return  ReturnCode
     * - kOk
     * - kLoanAlreadyReclaimed
     * - kSampleIdOutOfRange
     * - kSequenceCounterMismatch
     * (could occur if we receive a restitution of a sample
     *  which has already been forcefully taken).
     *
     * @remark
     * Thread safety: Thread-safe through loan's restitute function.
     */
    inline ReturnCode restitute(LoanId loanId)
    {
        auto sampleId = loanId.getSampleId();
        if (EXPECT_UNLIKELY(sampleId >= loanSlots_))
        {
            return ReturnCode::kSampleIdOutOfRange;
        }
        auto& loan = loans_[static_cast<std::size_t>(sampleId)];
        return loan.restitute(loanId);
    }

    /**
     * @brief Reclaim all loans of a debitor.
     *
     * Invoked if a debitor has disconnected.
     */
    inline void reclaim(DebitorId debitorId)
    {
        for (std::size_t i = 0U; i < loanSlots_; i++)
        {
            loans_[i].reclaim(debitorId);
        }
    }

    /**
     * @brief Add Debitors to a loan with loanId.
     *
     * @return  ReturnCode
     * - kOk
     * - kSampleIdOutOfRange (Is just returned, if any internal failure occurs)
     * - kLoanAlreadyReclaimed (occurs if the loan is already paid)
     * - kSequenceCounterMismatch (occurs if the loanId and loanId's baseId are not equal).
     */
    inline ReturnCode addDebitors(LoanId loanId, uint64_t debitorStates)
    {
        auto sampleId = loanId.getSampleId();
        if (EXPECT_UNLIKELY(sampleId >= loanSlots_))
        {
            return ReturnCode::kSampleIdOutOfRange;
        }
        auto& loan = loans_[static_cast<std::size_t>(sampleId)];
        if (EXPECT_UNLIKELY(loan.isPaid()))
        {
            return ReturnCode::kLoanAlreadyReclaimed;
        }
        return loan.addDebitors(debitorStates);
    }

    /**
     * @brief Init the creditor with the no. of loans supported.
     */
    inline void init(size_t loanSlots)
    {
        loanSlots_ = loanSlots;
    }

private:
    /** @brief Calculate the next loan ID and return it. */
    // rational for the coverity comment below:
    // HINT: take a look, in the same file, over the pipc::loan::LoanId
    // pipc::loan::Creditor<MaxLoans>::loan(pipc::loan::SamplePtr<T> &ptr, uint64_t debitorStates) method.

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used when a loan is created.
    inline LoanId nextLoanId(SampleId sampleId)
    {
        SeqCnt seqCnt{nextSeqCnt_};
        if (std::numeric_limits<SeqCnt>::max() <= seqCnt)
        {
            nextSeqCnt_ = 0U;
        }
        else
        {
            nextSeqCnt_++;
        }
        return LoanId{seqCnt, sampleId};
    }

    /**
     * @brief The loans managed by the creditor.
     *
     * The indices of the loan array correspond to the Sample Ids of the loaned samples.
     */
    std::array<Loan, MaxLoans> loans_{};
    /** @brief The next sequence counter for constructing a loan ID. */
    SeqCnt nextSeqCnt_;
    /** @brief The number of loans. */
    size_t loanSlots_;
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_CREDITOR_HPP
