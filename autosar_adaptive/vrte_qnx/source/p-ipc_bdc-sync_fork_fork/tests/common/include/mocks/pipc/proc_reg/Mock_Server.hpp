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

#ifndef PIPC_PROC_REG_MOCK_SERVER_HPP
#define PIPC_PROC_REG_MOCK_SERVER_HPP

#include "pipc/proc_reg/ClientInfo.hpp"
#include "pipc/proc_reg/ClientMsg.hpp"
#include "pipc/proc_reg/ServerMsg.hpp"
#include "pipc/utils/Command.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace proc_reg
{

namespace mock
{
class Mock_Server
{
public:
    using ConnectionRequestCmd      = utils::Command<void(utils::Placeholder&, ClientInfo, ServerMsg&)>;
    using DisconnectNotificationCmd = utils::Command<void(utils::Placeholder&, pid_t)>;

    Mock_Server()
    {
        EXPECT_CALL(*this, registerConnectionRequestCmd).Times(testing::AnyNumber());
        EXPECT_CALL(*this, registerDisconnectNotificationCmd).Times(testing::AnyNumber());
    }

    MOCK_METHOD1(registerConnectionRequestCmd, void(const ConnectionRequestCmd&));
    MOCK_METHOD1(registerDisconnectNotificationCmd, void(const DisconnectNotificationCmd&));
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
};

} // namespace mock
} // namespace proc_reg
} // namespace pipc

#endif
