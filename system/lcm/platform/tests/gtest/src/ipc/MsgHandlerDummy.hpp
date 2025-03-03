#ifndef TESTS_GTEST_SRC_IPC_MSG_HANDLER_DUMMY_HPP
#define TESTS_GTEST_SRC_IPC_MSG_HANDLER_DUMMY_HPP

#include <vector>

#include "inc/msg_handler/MsgHandlerBase.hpp"
#include "inc/IMessage.hpp"
#include "inc/msg_router/MessageRouter.h"

namespace stm
{
namespace ipc
{

class MsgHandlerDummy : public Handler
{
public:

    MsgHandlerDummy(MessageRouter &router);
    ~MsgHandlerDummy();
    MsgHandlerDummy(MsgHandlerDummy const &) = delete;
    MsgHandlerDummy &operator=(MsgHandlerDummy const &) & = delete;
    MsgHandlerDummy(MsgHandlerDummy &&) = delete;
    MsgHandlerDummy &operator=(MsgHandlerDummy &&) & = delete;
    void SendMessage(IOutMessage &msg) override;

};

}  // namespace inc
}  // namespace stm

#endif // TESTS_GTEST_SRC_IPC_MSG_HANDLER_DUMMY_HPP
