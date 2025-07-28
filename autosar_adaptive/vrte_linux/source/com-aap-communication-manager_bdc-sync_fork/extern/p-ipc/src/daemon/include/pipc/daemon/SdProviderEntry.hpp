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
    const ProcEntry* proc;

    /**
     * @brief The ShMem segment associated with the provider, if present.
     *
     * If the provider requires a ShMem segment (e.g. Pub/Sub with zero-copy messaging),
     * it will be stored here to manage its access permissions.
     */
    Segment segment;

    /** @brief Port required for communication. */
    transport::Port port;

    /**
     * @brief Offering status.
     */
    bool isOffering{false};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDPROVIDERENTRY_HPP
