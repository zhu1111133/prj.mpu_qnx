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
