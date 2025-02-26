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

#ifndef PIPC_PUB_SUB_MAXSAMPLECOUNT_HPP
#define PIPC_PUB_SUB_MAXSAMPLECOUNT_HPP

#include "pipc/Config.hpp"
#include "pipc/logger/Logger.hpp"
namespace pipc
{
namespace pub_sub
{
/**
 * @brief MaxSampleCount class to handle the maximum of a sample count.
 *
 * The class provides an API for the publishers as well as the Subscribers to set and check the limit for their sample
 * count.
 */
class MaxSampleCount
{
public:
    /**
     * @brief Set the max Sample Count.
     *
     * The Maximum Sample Count is set based on the maxSlots Limit. If the requested Sample
     * Count is bigger than the limit, the max Sample Count is set to the limit.
     */
    void set(size_t maxSampleCount, size_t maxSlots = PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS)
    {
        if (maxSampleCount == 0UL)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "MaxSampleCount: Requested to set MaxSampleCount to a value of " << maxSampleCount
                             << ". Taking minimum valid value 1." ;
            // clang-format on
            maxSampleCount_ = 1UL;
        }
        else if (maxSampleCount > maxSlots)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "MaxSampleCount: Requested to set MaxSampleCount to a value of " << maxSampleCount
                             << ". Taking maximum valid value " << maxSlots << "." ;
            // clang-format on
            maxSampleCount_ = maxSlots;
        }
        else
        {
            maxSampleCount_ = maxSampleCount;
        }
    }

    /**
     * @brief Get the max Sample Count.
     */
    size_t get() const
    {
        return maxSampleCount_;
    }

private:
    /** @brief The maximum possible sample count. */
    size_t maxSampleCount_{0UL};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MAXSAMPLECOUNT_HPP
