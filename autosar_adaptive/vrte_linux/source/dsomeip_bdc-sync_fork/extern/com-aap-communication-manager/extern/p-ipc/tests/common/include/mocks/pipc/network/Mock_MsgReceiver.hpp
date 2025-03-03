/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_MOCK_MSGRECEIVER_HPP
#define PIPC_NETWORK_MOCK_MSGRECEIVER_HPP

#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace network
{
namespace mock
{
class Mock_MsgReceiver
{
public:
    template<typename... Args>
    Mock_MsgReceiver(Args&&...)
    {
    }

    template<typename TSocket>
    void receive(TSocket& socket, utils::Placeholder& msg)
    {
        receive(&socket, &msg);
    }
    MOCK_METHOD2(receive, void(void*, void*));

    template<typename TClass, typename TSocket, typename TMsg>
    inline void set(void (*fnc)(TClass*, TSocket&, TMsg&), TClass* obj)
    {
        set(fnc, obj);
    }
    MOCK_METHOD2(set, void(void*, void*));
};

} // namespace mock
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_MOCK_MSGRECEIVER_HPP
