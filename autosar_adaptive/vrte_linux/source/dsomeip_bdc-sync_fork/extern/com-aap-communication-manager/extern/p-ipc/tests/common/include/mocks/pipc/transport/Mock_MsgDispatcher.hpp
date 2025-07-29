/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_TRANSPORT_TESTING_MOCK_MSG_DISPATCHER_HPP
#define PIPC_TRANSPORT_TESTING_MOCK_MSG_DISPATCHER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace transport
{
namespace mock
{
class Mock_MsgDispatcher
{
public:
    template<typename... Args>
    Port registerCbk(Args&&...)
    {
        return registerCbk();
    }
    MOCK_METHOD0(registerCbk, Port());

    template<typename... Args>
    ReturnCode registerCbk(Port, Args&&...)
    {
        return registerCbk_();
    }
    MOCK_METHOD0(registerCbk_, ReturnCode());

    MOCK_METHOD1(unregisterCbk, void(Port));

    template<typename TSocket>
    void receive(TSocket& socket, utils::Placeholder& msg)
    {
        receive(&socket, &msg);
    }
    MOCK_METHOD2(receive, void(void*, void*));

    static Mock_MsgDispatcher& GetDispatcher()
    {
        static Mock_MsgDispatcher instance;
        return instance;
    }
};

} // namespace mock
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_TESTING_MOCK_MSG_DISPATCHER_HPP
