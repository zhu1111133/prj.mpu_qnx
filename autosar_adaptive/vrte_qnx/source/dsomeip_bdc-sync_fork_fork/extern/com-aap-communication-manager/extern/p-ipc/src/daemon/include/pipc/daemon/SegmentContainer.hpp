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

#ifndef PIPC_DAEMON_SEGMENT_CONTAINER_HPP
#define PIPC_DAEMON_SEGMENT_CONTAINER_HPP

#include "Segment.hpp"
#include "pipc/utils/StringView.hpp"

#include <array>

namespace pipc
{
namespace daemon
{
/** @brief Container that holds the user segment indexes. */
template<size_t Capacity>
class SegmentContainer
{
    static_assert(Capacity < InvalidSegmentIdx, "Capacity must be smaller than InvalidSegmentIdx");

public:
    /** @brief Allocates a segment. */
    uint16_t allocate(utils::StringView path, size_t size)
    {
        uint16_t counter = static_cast<uint16_t>(Capacity);
        do
        {
            if (currentIndex_ >= Capacity)
            {
                currentIndex_ = 0U;
            }
            if (!entries_[static_cast<std::size_t>(currentIndex_)].hasValue())
            {
                if (!entries_[static_cast<std::size_t>(currentIndex_)].create(path, size))
                {
                    return InvalidSegmentIdx;
                }
                currentIndex_++;
                return static_cast<uint16_t>(currentIndex_ - 1U);
            }
            currentIndex_++;
            counter--;
        } while (counter > 0U);
        return InvalidSegmentIdx;
    }

    /** @brief Frees a segment. */
    void free(uint16_t index)
    {
        entries_[static_cast<std::size_t>(index)].closeAndUnlink();
    }

    /** @brief Operator[]. */
    Segment& operator[](uint16_t index)
    {
        return entries_[static_cast<std::size_t>(index)];
    }

    /** @brief Operator[]. */
    const Segment& operator[](uint16_t index) const
    {
        return entries_[index];
    }

private:
    /** @brief Entries. */
    std::array<Segment, Capacity> entries_{};
    /** @brief Current index in the array of entries. */
    uint16_t currentIndex_{0U};
};

} // namespace daemon
} // namespace pipc

#endif
