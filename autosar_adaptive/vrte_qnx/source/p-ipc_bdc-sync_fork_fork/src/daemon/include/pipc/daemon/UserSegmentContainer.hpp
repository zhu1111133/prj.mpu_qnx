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

#ifndef PIPC_DAEMON_USER_SEGMENT_CONTAINER_HPP
#define PIPC_DAEMON_USER_SEGMENT_CONTAINER_HPP

#include "SdUserSegmentEntry.hpp"

#include <array>

namespace pipc
{
namespace daemon
{
/** @brief Container that holds the user segment indexes. */
template<size_t Capacity>
class UserSegmentContainer
{
    static_assert(Capacity < InvalidSegmentIdx, "Capacity must be smaller than InvalidSegmentIdx");

public:
    /** @brief Allocates a segmentIdx. */
    SdUserSegmentEntry* allocate(uint16_t segmentIdx)
    {
        uint16_t counter = static_cast<uint16_t>(Capacity);
        do
        {
            if (currentIndex_ >= Capacity)
            {
                currentIndex_ = 0U;
            }
            if (entries_[static_cast<std::size_t>(currentIndex_)].segmentIdx == InvalidSegmentIdx)
            {
                entries_[static_cast<std::size_t>(currentIndex_)].segmentIdx = segmentIdx;
                currentIndex_++;
                return &entries_[static_cast<std::size_t>(currentIndex_) - 1U];
            }
            currentIndex_++;
            counter--;
        } while (counter > 0U);
        return nullptr;
    }

    /** @brief Iterator support for range-based loops. */
    SdUserSegmentEntry* begin()
    {
        return &entries_[0UL];
    }

    /** @brief Iterator support for range-based loops. */
    const SdUserSegmentEntry* begin() const
    {
        return &entries_[0UL];
    }

    /** @brief Iterator support for range-based loops. */
    SdUserSegmentEntry* end()
    {
        return entries_.end();
    }

    /** @brief Iterator support for range-based loops. */
    const SdUserSegmentEntry* end() const
    {
        return entries_.end();
    }

private:
    /** @brief Entries. */
    std::array<SdUserSegmentEntry, Capacity> entries_{};
    /** @brief Current index in the array of entries. */
    uint16_t currentIndex_{0U};
};

} // namespace daemon
} // namespace pipc

#endif
