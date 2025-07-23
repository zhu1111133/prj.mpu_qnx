/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_QNX_MOCK_MOCK_CONNECTION_HPP
#define PIPC_QNX_MOCK_MOCK_CONNECTION_HPP

#include "pipc/qnx/Message.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace qnx
{
namespace mock
{
class Mock_Connection
{
public:
    template<typename... TArgs>
    Mock_Connection(TArgs&&...)
    {
    }

    MOCK_METHOD0(connect, bool());
    MOCK_METHOD0(disconnect, bool());

    MOCK_METHOD4(send, bool(const void*, size_t, void*, size_t));
    template<typename T>
    bool send(const Message<T>& msg)
    {
        return send(reinterpret_cast<const void*>(&msg), sizeof(Message<T>), nullptr, 0);
    }
    template<typename T, typename U>
    bool send(const Message<T>& msg, U& reply)
    {
        return send(reinterpret_cast<const void*>(&msg),
                    sizeof(Message<T>),
                    reinterpret_cast<void*>(&reply),
                    sizeof(reply));
    }
};

} // namespace mock
} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_MOCK_MOCK_CONNECTION_HPP
