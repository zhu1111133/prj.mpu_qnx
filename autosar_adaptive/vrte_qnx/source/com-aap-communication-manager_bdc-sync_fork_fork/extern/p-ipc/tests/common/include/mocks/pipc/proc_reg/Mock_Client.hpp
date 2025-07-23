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

#ifndef PIPC_PROC_REG_MOCK_MOCK_CLIENT_HPP
#define PIPC_PROC_REG_MOCK_MOCK_CLIENT_HPP

#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/proc_reg/ServerMsg.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace proc_reg
{
namespace mock
{
class Mock_Client
{
public:
    MOCK_METHOD2(sendRequest, ReturnCode(const ClientMsg&, ServerMsg&));
};

} // namespace mock
} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_MOCK_MOCK_CLIENT_HPP
