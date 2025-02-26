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

#ifndef PIPC_DAEMON_SDENTRY_HPP
#define PIPC_DAEMON_SDENTRY_HPP

#include "SdProviderEntry.hpp"
#include "SdUserEntry.hpp"
#include "SdUserSegmentEntry.hpp"
#include "UserSegmentContainer.hpp"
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

    /** @brief List of users. */
    utils::Registry<const ProcEntry*, SdUserEntry, PIPC_MAX_USERS_PER_PROVIDER> userProcs{};

    /** @brief Container of user segments indexes. */
    UserSegmentContainer<PIPC_MAX_USERS_PER_PROVIDER> userSegments{};

    /** @brief ProviderId to identify the service component. */
    ProviderId providerId{};

    /** @brief The provider. */
    SdProviderEntry provider{};

    /** @brief State that describes whether the sd entry is free or taken. */
    State state{State::kFree};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_SDENTRY_HPP
