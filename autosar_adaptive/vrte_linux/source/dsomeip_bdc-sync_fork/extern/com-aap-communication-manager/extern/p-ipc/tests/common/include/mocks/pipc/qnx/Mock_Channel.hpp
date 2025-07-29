/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_QNX_MOCK_MOCK_CHANNEL_HPP
#define PIPC_QNX_MOCK_MOCK_CHANNEL_HPP

#include "pipc/qnx/Message.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace qnx
{
namespace mock
{
class Mock_Channel
{
public:
    using ReplyToken = int;

    template<typename... TArgs>
    Mock_Channel(TArgs&&...)
    {
    }

    MOCK_METHOD0(create, void());
    MOCK_METHOD0(close, void());

    MOCK_METHOD4(receive, bool(Message<void>&, size_t, struct _msg_info&, ReplyToken&));
    template<typename T>
    bool receive(Message<T>& msg, struct _msg_info& info, ReplyToken& replyToken)
    {
        return receive(*reinterpret_cast<Message<void>*>(&msg), sizeof(Message<T>), info, replyToken);
    }
    template<typename T>
    bool receive(Message<T>& msg, struct _msg_info& info)
    {
        ReplyToken replyToken;
        return receive(*reinterpret_cast<Message<void>*>(&msg), sizeof(Message<T>), info, replyToken);
    }

    MOCK_METHOD1(reply, void(void*));
    template<typename T>
    void reply(const T& msg, ReplyToken)
    {
        void* tmp = &const_cast<T&>(msg);
        reply(tmp);
    }
};

} // namespace mock
} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_MOCK_MOCK_CHANNEL_HPP
