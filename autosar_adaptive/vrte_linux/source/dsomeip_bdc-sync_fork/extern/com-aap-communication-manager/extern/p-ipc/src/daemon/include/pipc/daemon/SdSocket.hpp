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
    /** @brief Make ProcRegistry a friend, so it can set the ProcEntry. */
    friend class ProcRegistry;

public:
    /** @brief Get the related ProcEntry. */
    const ProcEntry& getProcEntry()
    {
        return *procEntry_;
    }

private:
    /** @brief Set the related ProcEntry. */
    void setProcEntry(const ProcEntry& procEntry)
    {
        procEntry_ = &procEntry;
    }

    /** @brief The related ProcEntry. */
    const ProcEntry* procEntry_;
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDSOCKET_HPP
