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

#ifndef PIPC_DAEMON_SDPROVIDERENTRY_HPP
#define PIPC_DAEMON_SDPROVIDERENTRY_HPP

#include "ProcEntry.hpp"
#include "Segment.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Struct that contains Provider information.
 */
struct SdProviderEntry
{
    /** @brief The process of the provider. */
    const ProcEntry* proc{};

    /** @brief The index of the segment in the container of segments. */
    uint16_t segmentIdx{InvalidSegmentIdx};

    /** @brief Port required for communication. */
    transport::Port port{};

    /**
     * @brief Offering status.
     */
    bool isOffering{false};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDPROVIDERENTRY_HPP
