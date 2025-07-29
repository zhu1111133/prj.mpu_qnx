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

#ifndef PIPC_PUB_SUB_LOANPUBLISHERPTPLAYER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHERPTPLAYER_HPP

#include "MaxSampleCount.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief LoanPublisherPtpLayer for all publishers.
 */
class LoanPublisherPtpLayer : public protocol::DefaultLayer
{
public:
    /**
     * @brief Decrement the current SampleCount.
     *
     * Decrement the current sample count by one. Decrementing a value of 0 results in undefined behaviour.
     */
    void decrementCurrentSampleCount()
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Ensurance of performance depends on user side.
        currentSampleCount_--;
    }

    /**
     * @brief Increment the current SampleCount WITHOUT checking the limit.
     *
     * If you use this function, ensure that you check the current sample count against the limit with
     * isSampleCountLimitNotReached().
     */
    void incrementCurrentSampleCount()
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Ensurance of performance depends on user side.
        currentSampleCount_++;
    }

    /**
     * @brief Check whether at least on additional Sample can be incremented before the Sample Limit is reached.
     *
     * Check whether at least on additional Sample can be incremented before the Sample Limit is reached.
     * Return kOk if yes, kMaxSamplesReached if not.
     */
    bool isSampleCountLimitNotReached()
    {
        return currentSampleCount_ < maxSampleCount_.get();
    }

    /**
     * @brief Get the reference to maxSampleCount_.
     */
    MaxSampleCount& maxSampleCount()
    {
        return maxSampleCount_;
    }

private:
    /** @brief The current Sample Count which is incremented or decremented. */
    size_t currentSampleCount_{0UL};
    /** @brief The object of MaxSampleCount for calling common processing. */
    MaxSampleCount maxSampleCount_{};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANPUBLISHERPTPLAYER_HPP
