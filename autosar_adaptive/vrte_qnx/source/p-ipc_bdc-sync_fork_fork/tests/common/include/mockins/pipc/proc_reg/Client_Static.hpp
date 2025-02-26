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

#ifndef PIPC_PROC_REG_CLIENT_HPP
#define PIPC_PROC_REG_CLIENT_HPP

#include "mocks/pipc/proc_reg/Mock_Client.hpp"

/**
 * @brief Stubbed Client class with a redirection to a static mock object.
 *
 * @remark
 * This is a PoC to check how we can mock objects, which are created
 * internally in other objects we want to test.
 */

namespace pipc
{
namespace proc_reg
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_Client* MockClient;

} // namespace mock

/** @brief Wrapper to call the static object's functions. */
class Client
{
public:
    /** @brief Method redirection. */
    ReturnCode sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
    {
        return mock::MockClient->sendRequest(reqMsg, repMsg);
    }
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_CLIENT_HPP
