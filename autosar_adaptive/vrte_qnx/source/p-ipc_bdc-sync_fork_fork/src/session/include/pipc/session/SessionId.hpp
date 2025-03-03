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

#ifndef PIPC_SESSION_SESSIONID_HPP
#define PIPC_SESSION_SESSIONID_HPP

#include <cstdint>

namespace pipc
{
namespace session
{
/**
 * @brief Definition of a Session Id.
 *
 * The Session Id is a unique identifier in the scope of a provider for an established session to a user.
 * It gets assigned upon a successful connection request and becomes invalid after disconnecting the associated user.
 */
using SessionId                               = uint8_t;
/**
 * @brief Special identifier for no assigned session id.
 */
static constexpr SessionId NO_SESSION_ID = 255U;

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_SESSIONID_HPP
