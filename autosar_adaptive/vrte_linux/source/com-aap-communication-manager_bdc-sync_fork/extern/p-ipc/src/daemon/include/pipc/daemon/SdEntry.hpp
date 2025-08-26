#ifndef PIPC_DAEMON_SDENTRY_HPP
#define PIPC_DAEMON_SDENTRY_HPP

#include "SdProviderEntry.hpp"
#include "SdUserEntry.hpp"
#include "SdUserSegmentEntry.hpp"
#include "pipc/session/ProviderId.hpp"

#include <vector>

namespace pipc
{
namespace daemon
{
/**
 * @brief A Service Discovery Entry.
 *
 * This struct contains all information the daemon requires to
 * manage offer and find requests for service discovery.
 *
 * @todo
 * Not clear yet how to best integrate ShMem segments:
 * Use a separate SegmentRegistry or embed the segments into the SdEntries?
 */
struct SdEntry
{
    using ProviderId = session::ProviderId;

    /** @brief State definition. */
    enum class State : uint8_t
    {
        /** @brief ProviderId is still free. */
        kFree,
        /** @brief ProviderId is reserved, but not registered. */
        kReserved,
        /** @brief ProviderId is registered. */
        kRegistered
    };

    /** @brief Method to get the key for the registry. */
    const ProviderId& getKey() const
    {
        return providerId;
    }

    /** @brief Method to set the key for the registry. */
    void setKey(const ProviderId& key)
    {
        providerId = key;
    }

    /**
     * @brief The provider.
     */
    SdProviderEntry provider;

    /**
     * @brief List of users.
     */
    utils::Registry<const ProcEntry*, SdUserEntry, PIPC_MAX_USERS_PER_PROVIDER> users;

    /**
     * @brief List user segments
     */
    utils::Registry<const utils::String&, SdUserSegmentEntry, PIPC_MAX_USERS_PER_PROVIDER> userSegments;

    /** @brief ProviderId to identify the service component. */
    ProviderId providerId;
    /** @brief State that describes whether the sd entry is free or taken. */
    State state{State::kFree};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDENTRY_HPP
