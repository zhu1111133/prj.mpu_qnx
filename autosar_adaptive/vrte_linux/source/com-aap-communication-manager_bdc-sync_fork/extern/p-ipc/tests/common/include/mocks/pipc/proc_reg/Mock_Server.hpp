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
    using ConnectionRequestCmd      = utils::Command<void*, void(void*, const ClientInfo&, ServerMsg&)>;
    using DisconnectNotificationCmd = utils::Command<void*, void(void*, pid_t)>;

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
