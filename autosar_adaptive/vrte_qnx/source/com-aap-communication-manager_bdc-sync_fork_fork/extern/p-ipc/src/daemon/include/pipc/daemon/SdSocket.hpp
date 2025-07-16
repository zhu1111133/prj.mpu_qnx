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

#ifndef PIPC_DAEMON_SDSOCKET_HPP
#define PIPC_DAEMON_SDSOCKET_HPP

#include "pipc/sd/SdSocket.hpp"

namespace pipc
{
namespace daemon
{
/** @brief Forward declaration of ProcEntry. */
struct ProcEntry;
/** @brief Forward declaration of ProcRegistry. */
class ProcRegistry;

/**
 * @brief Socket used for connections between daemon and procs.
 *
 * The daemon's SD socket contains additional information to map messages coming
 * from the socket directly to its related ProcEntry.
 */
class SdSocket : public sd::SdSocket
{    
public:
    /** @brief Get the related ProcEntry. */
    const ProcEntry& getProcEntry() const
    {
        return *procEntry_;
    }

    /** @brief Set the related ProcEntry. */
    void setProcEntry(const ProcEntry& procEntry)
    {
        procEntry_ = &procEntry;
    }

private:
    /** @brief The related ProcEntry. */
    const ProcEntry* procEntry_{};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDSOCKET_HPP
