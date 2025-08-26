#ifndef PIPC_DAEMON_SDUSERSEGMENTENTRY_HPP
#define PIPC_DAEMON_SDUSERSEGMENTENTRY_HPP

#include "ProcEntry.hpp"
#include "Segment.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Struct that contains User segment information.
 */
struct SdUserSegmentEntry
{
    /**
     * @brief Gets the key of the User Segment entry.
     */
    const utils::String& getKey()
    {
        return segmentName;
    }

    /**
     * @brief Sets the key to the User Segment entry.
     */
    void setKey(const utils::String& key)
    {
        segmentName = key;
    }

    /** @brief Key of the User Segment entry. */
    utils::String segmentName;
    /** @brief Segment. */
    Segment segment;
    /** @brief The process of the user segment. */
    const ProcEntry* proc{nullptr};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDUSERSEGMENTENTRY_HPP
