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

#ifndef PIPC_DAEMON_SDUSERENTRY_HPP
#define PIPC_DAEMON_SDUSERENTRY_HPP

#include "ProcEntry.hpp"
#include "Segment.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief Struct that contains User information.
 */
struct SdUserEntry
{
    /**
     * @brief Gets the key of the User entry.
     */
    const ProcEntry* getKey() const
    {
        return proc;
    }

    /**
     * @brief Sets the key to the User entry.
     */
    void setKey(const ProcEntry* key)
    {
        proc = key;
    }

    /** @brief The process of the user. */
    const ProcEntry* proc{};

    /** @brief Flag used to determine if the User must have its registration resolved, if the Provider becomes available. */
    bool isPending{false};
    /** @brief Flag used to determine if the User is registered or not. */
    bool isRegistered{false};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDUSERENTRY_HPP
