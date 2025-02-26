/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/qnx/Connection.hpp"

#include <errno.h>
#include <iostream>
#include <sys/dispatch.h>

namespace pipc
{
namespace qnx
{

Connection::~Connection()
{
    disconnect();
}

bool Connection::connect()
{
    if (nodeId_)
    {
        coId_ = name_open(nodeId_, 0);
    }
    else
    {
        coId_ = ConnectAttach_r(0U, pId_, chId_, static_cast<unsigned>(_NTO_SIDE_CHANNEL), 0);
    }
    if (coId_ == -1)
    {
        return false;
    }
    return true;
}

void Connection::disconnect()
{
    if (coId_ != -1)
    {
        static_cast<void>(name_close(coId_));
    }
}

bool Connection::send(const void* msg, size_t size, void* reply, size_t sizeReply)
{
    // Shall not block, as the receiver will immediately reply with an ACK
    auto result = MsgSend_r(coId_, msg, size, reply, sizeReply);
    if (result != EOK)
    {
        std::cout << "Error after send: " << result << std::endl;
    }
    return (result == EOK);
}

} // namespace qnx
} // namespace pipc
