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

#ifndef PIPC_LOAN_ADJUSTSAMPLESLOTS_HPP
#define PIPC_LOAN_ADJUSTSAMPLESLOTS_HPP

#include "pipc/logger/Logger.hpp"

namespace pipc
{
namespace loan
{
/**
 * @brief Check the number of slots.
 *
 * If number of slots exceeds the maximum supported, it will be capped to the maximum value.
 */
inline static size_t adjustSampleSlots(size_t sampleSlots, size_t maxSize)
{
    if (sampleSlots > maxSize)
    {
        PIPC_LOG_WARN() << "Number of sample slots exceeds the maximum supported, it will be set to: " << maxSize;
        return maxSize;
    }
    return sampleSlots;
}

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_ADJUSTSAMPLESLOTS_HPP
