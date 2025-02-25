#include <algorithm> 

#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

namespace stm
{
namespace ipc
{

MessageRouter* MessageRouter::instance = nullptr;

bool MessageRouter::RegisterHandler(Handler &handler)
{
    const uint8_t id = handler.getHandlerId();
    if (_handlers.count(id) != 0U) {
        LOG_WARN << "handler id: " << id << " already registered";
        return true;
    }
    _handlers[id] = &handler;
    return true;
}

MessageRouter::MessageRouter()
: _handlers()
, _event_loop{"msg_router"}
{
}

bool MessageRouter::EnqueueMsg(uint8_t id, IFdbMsgParser &parser)
{
    if (_msg_struct_map.count(id) == 0U) {
        //LOG_ERROR << "id: " <<  static_cast<int32_t>(id) << " not recognized, pls check";
        return false;
    }

    // create msg
    auto msg = _msg_struct_map[id]();
    msg->deserialize(parser);

#ifdef ECU_MODE_HAS_SLAVE
    if (id == static_cast<uint8_t>(g_forward_2_soc_sub_id)) {
        auto& forward = static_cast<ForwardFromMMcuMsg&>(*msg.get());    /*PRQA S 3076*/
        // LOG_DEBUG << "sub id: " << static_cast<int32_t>(forward.GetSubId());
        if (_submsg_struct_map.count(forward.GetSubId()) == 0U) {
            LOG_ERROR << "sub id: " << toString(forward.GetSubId())  << " not registered, pls check";
            return false;
        }
        auto sub_msg = _submsg_struct_map[forward.GetSubId()]();
        sub_msg->deserialize(parser);
        _event_loop.PostTask(std::bind(&MessageRouter::handleIPCMsg, this, sub_msg));
        return true;
    }
#endif

    _event_loop.PostTask(std::bind(&MessageRouter::handleIPCMsg, this, msg));
    return true;
}

void MessageRouter::handleIPCMsg(std::shared_ptr<IInMessage> ipc_msg)   /*PRQA S 2009*/
{
    if (_func_map.count(ipc_msg->getMessageId()) != 0U) {
        _func_map[ipc_msg->getMessageId()](*ipc_msg.get());
    }    
}

void MessageRouter::Run() const
{
    _event_loop.Start();
}

void MessageRouter::Stop() const
{
    _event_loop.Stop();
}

void MessageRouter::RegisterMsgCbk(MessageId f_msgId, std::function<void(IInMessage&)>&& f_func)
{
    if (_func_map.count(f_msgId) > 0) {
        LOG_ERROR << "msg id: " << static_cast<int32_t>(f_msgId) << " already registered, pls check";  
        std::ignore = _func_map.erase(f_msgId);
    }
    std::ignore = _func_map.emplace(f_msgId, f_func);  /*PRQA S 4126*/
}

Handler* MessageRouter::getHandler(uint8_t id)
{
    if (_handlers.count(id) != 0U) {
        return _handlers[id];
    }
    return nullptr;
}

void MessageRouter::SendMessage(IOutMessage &msg)
{
    const auto handler = getHandler(static_cast<uint8_t>(msg.getMsgHandler()));

    if (handler == nullptr) {
        LOG_ERROR
            << "Failed to send "
            << toString(msg.getMessageId())
            << ". No handler specified for destination ["
            << EMsgHandler_Enum_To_String(msg.getMsgHandler())
            << "]";
        return;
    }

    handler->SendMessage(msg);
}

}  // namespace inc
}  // namespace stm
