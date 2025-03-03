#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "MsgHandlerDummy.hpp"

namespace stm
{
namespace ipc
{

MsgHandlerDummy::MsgHandlerDummy(MessageRouter &router)
: Handler(0xFF)
{
    LOG_DEBUG;
}

MsgHandlerDummy::~MsgHandlerDummy()
{
    LOG_DEBUG;
}

void MsgHandlerDummy::SendMessage(IOutMessage &msg)
{
}

}  // namespace inc
}  // namespace stm


