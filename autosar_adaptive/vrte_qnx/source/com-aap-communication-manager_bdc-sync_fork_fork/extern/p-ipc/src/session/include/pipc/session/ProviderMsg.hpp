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

#ifndef PIPC_SESSION_PROVIDERMSG_HPP
#define PIPC_SESSION_PROVIDERMSG_HPP

#include "SessionId.hpp"
#include "pipc/utils/TrivialVariant.hpp"

namespace pipc
{
namespace session
{
/** @brief The types of messages a user can send. */
namespace ProviderMsgs
{
/** @brief Acknowledge a connection request. */
struct ConnectionAcknowledge
{
    /** @brief I heard rust doesn't need this boilerplate. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    ConnectionAcknowledge() = default;

    /** @brief I heard rust doesn't need this boilerplate. */
    ConnectionAcknowledge(SessionId sessionId) : sessionId(sessionId)
    {
    }

    SessionId sessionId;
};

/** @brief Deny a connection request. */
struct ConnectionDeny
{
};

enum class Type : uint8_t
{
    kConnectionAcknowledge,
    kConnectionDeny
};
using Container = utils::TrivialVariant<ConnectionAcknowledge, ConnectionDeny>;
} // namespace ProviderMsgs

using ProviderMsg = ProviderMsgs::Container;

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_PROVIDERMSG_HPP
