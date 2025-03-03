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
    /** @brief The process of the user segment. */
    const ProcEntry* proc{nullptr};
    
    /** @brief The index of the segment in the container of segments. */
    uint16_t segmentIdx{InvalidSegmentIdx};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDUSERSEGMENTENTRY_HPP
