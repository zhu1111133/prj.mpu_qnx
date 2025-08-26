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

#ifndef PIPC_SESSION_USERMSG_HPP
#define PIPC_SESSION_USERMSG_HPP

#include "ProviderId.hpp"
#include "pipc/utils/TrivialVariant.hpp"

namespace pipc
{
namespace session
{
/** @brief The types of messages a user can send. */
namespace UserMsgs
{
/** @brief Request a connection. */
struct ConnectionRequest
{
    /** @brief Boilerplate. */

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    ConnectionRequest() = default;

    /** @brief Boilerplate. */
    ConnectionRequest(ProviderId providerId) : providerId(providerId)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const ConnectionRequest& other) const
    {
        return providerId == other.providerId;
    }

    ProviderId providerId;
};

/** @brief Notify the provider we want to disconnect. */
struct DisconnectNotification
{
    /** @brief Equal operator. */
    inline bool operator==(DisconnectNotification) const
    {
        return true;
    }
};

enum class Type : uint8_t
{
    kConnectionRequest,
    kDisconnectNotification
};
using Container = utils::TrivialVariant<ConnectionRequest, DisconnectNotification>;
} // namespace UserMsgs

using UserMsg = UserMsgs::Container;

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_USERMSG_HPP
