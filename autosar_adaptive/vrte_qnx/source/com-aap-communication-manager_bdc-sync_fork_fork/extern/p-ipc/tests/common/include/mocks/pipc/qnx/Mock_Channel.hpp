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
