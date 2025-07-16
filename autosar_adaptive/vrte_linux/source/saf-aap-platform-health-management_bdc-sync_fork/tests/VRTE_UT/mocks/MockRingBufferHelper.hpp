//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKRINGBUFFERHELPER_HPP_INCLUDED
#define MOCKRINGBUFFERHELPER_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_RingBufferHelper.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @todo Use GMOCK instead of stubs for the following mocks and use EXPECT_CALL(...)
/// where we would expect certain calls to the mocked functions

RingBufferHelper::RingBufferHelper(RingBufferInfo& f_ringBufferInfo_r) :
    size(f_ringBufferInfo_r.size), readIndex(0u), sharedBufferInfo_r(f_ringBufferInfo_r)
{
}

void RingBufferHelper::setSize(const uint16_t f_size)
{
    (void)f_size;
}

uint16_t sizeOfRingBuffer;

uint16_t RingBufferHelper::getSize(void) const
{
    return sizeOfRingBuffer;
}

uint16_t readIndexOfRingBuffer;

uint16_t RingBufferHelper::getReadIndex(void) const
{
    return readIndexOfRingBuffer;
}

uint16_t writeIndexOfRingBuffer;

uint16_t RingBufferHelper::getWriteIndex(void) const
{
    return writeIndexOfRingBuffer;
}

uint16_t RingBufferHelper::getIndexDecrement(const uint16_t f_index) const
{
    return static_cast<uint16_t>(f_index - 1U);
}

uint16_t RingBufferHelper::getIndexIncrement(const uint16_t f_index) const
{
    return static_cast<uint16_t>(f_index + 1U);
}

uint16_t RingBufferHelper::getIndexDifference(const uint16_t f_startIndex, const uint16_t f_endIndex) const
{
    return static_cast<uint16_t>(f_endIndex - f_startIndex);
}

void RingBufferHelper::incrementReadIndex(void)
{
}

void RingBufferHelper::incrementWriteIndex(void) const
{
}

bool isRingBufferOverflowed;

void RingBufferHelper::setOverflowIndication(void) const
{
    isRingBufferOverflowed = true;
}

bool RingBufferHelper::getOverflowIndication(void) const
{
    return isRingBufferOverflowed;
}

void RingBufferHelper::initialize(void) const
{
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
