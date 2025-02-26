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

#ifndef PIPC_TRANSPORT_TESTING_MOCK_MSG_DISPATCHER_HPP
#define PIPC_TRANSPORT_TESTING_MOCK_MSG_DISPATCHER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/transport/DispatchEntry.hpp"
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
    using CallbackType = pipc::transport::DispatchEntry::CallbackType;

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
