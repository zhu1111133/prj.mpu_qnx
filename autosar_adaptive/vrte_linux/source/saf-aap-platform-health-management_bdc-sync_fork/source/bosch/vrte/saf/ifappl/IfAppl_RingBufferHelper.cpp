//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_RingBufferHelper.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

RingBufferHelper::RingBufferHelper(RingBufferInfo& f_ringBufferInfo_r) :
    size(f_ringBufferInfo_r.size), readIndex(0U), sharedBufferInfo_r(f_ringBufferInfo_r)
{
    static_cast<void>(0U);
}

void RingBufferHelper::setSize(const uint16_t f_size)
{
    sharedBufferInfo_r.size = f_size;
    size = f_size;
}

uint16_t RingBufferHelper::getSize(void) const
{
    return size;
}

uint16_t RingBufferHelper::getReadIndex(void) const
{
    return readIndex;
}

uint16_t RingBufferHelper::getWriteIndex(void) const
{
    return sharedBufferInfo_r.writeIndex;
}

uint16_t RingBufferHelper::getIndexDecrement(const uint16_t f_index) const
{
    uint16_t decrementedIndex{0U};

    if (f_index == 0U)
    {
        decrementedIndex = static_cast<uint16_t>(size - 1U);
    }
    else
    {
        decrementedIndex = static_cast<uint16_t>(f_index - 1U);
    }

    return decrementedIndex;
}

uint16_t RingBufferHelper::getIndexIncrement(const uint16_t f_index) const
{
    uint16_t incrementedIndex{0U};

    if (f_index == (size - 1U))
    {
        incrementedIndex = 0U;
    }
    else
    {
        incrementedIndex = static_cast<uint16_t>(f_index + 1U);
    }

    return incrementedIndex;
}

uint16_t RingBufferHelper::getIndexDifference(const uint16_t f_startIndex, const uint16_t f_endIndex) const
{
    uint16_t indexDifference{0U};

    if (f_startIndex <= f_endIndex)
    {
        indexDifference = static_cast<uint16_t>(f_endIndex - f_startIndex);
    }
    else
    {
        indexDifference = static_cast<uint16_t>((size)-f_startIndex);
        indexDifference = static_cast<uint16_t>(indexDifference + f_endIndex);
    }

    return indexDifference;
}

void RingBufferHelper::incrementReadIndex(void)
{
    readIndex = getIndexIncrement(readIndex);
}

void RingBufferHelper::incrementWriteIndex(void) const
{
    sharedBufferInfo_r.writeIndex = getIndexIncrement(sharedBufferInfo_r.writeIndex);
}

void RingBufferHelper::setOverflowIndication(void) const
{
    sharedBufferInfo_r.overflow = true;
}

bool RingBufferHelper::getOverflowIndication(void) const
{
    return sharedBufferInfo_r.overflow;
}

void RingBufferHelper::initialize(void) const
{
    sharedBufferInfo_r.size = 0U;
    sharedBufferInfo_r.writeIndex = 0U;
    sharedBufferInfo_r.overflow = false;
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
