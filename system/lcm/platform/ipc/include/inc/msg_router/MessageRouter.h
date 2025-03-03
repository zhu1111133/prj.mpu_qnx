#ifndef MESSAGE_ROUTER_H_INCLUDED
#define MESSAGE_ROUTER_H_INCLUDED

#include <map>
#include <memory>

#include "inc/msg_handler/MsgHandlerBase.hpp"
#include "inc/IMessage.hpp"

#include "EventLoop.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace ipc
{

class MessageRouter
{
public:
    void Run() const;
    void Stop() const;
    bool EnqueueMsg(uint8_t id, IFdbMsgParser &parser);

    template<typename T>
    void RegisterMsgCreateFactory(EMsgID msg_id)
    {
        _msg_struct_map[static_cast<uint8_t>(msg_id)] = []() ->std::unique_ptr<T> { return std::make_unique<T>(); };    
    }

    template<typename T>
    void RegisterEincSubMsgCreateFactory(MessageId msg_id)
    {
        _submsg_struct_map[msg_id] = []() ->std::unique_ptr<T> { return std::make_unique<T>(); };
    }

    void RegisterMsgCbk(MessageId f_msgId, std::function<void(IInMessage&)>&& f_func);
    // Get the Singleton instance.
    static MessageRouter* getInstance();

    void SendMessage(IOutMessage &msg);

    bool RegisterHandler(Handler &handler);

private:
    MessageRouter();
    ~MessageRouter() = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(MessageRouter);

    Handler* getHandler(uint8_t id);

    void handleIPCMsg(std::shared_ptr<IInMessage> ipc_msg);

private:
    static MessageRouter* instance;
    std::map<uint8_t, Handler*> _handlers;

    std::map<MessageId, std::function<void(IInMessage&)>> _func_map{};
    std::map<uint8_t, std::function<std::shared_ptr<IInMessage>()>> _msg_struct_map{};
    std::map<MessageId, std::function<std::shared_ptr<IInMessage>()>> _submsg_struct_map{};
    msg_loop::EventLoop _event_loop;
};

inline MessageRouter* MessageRouter::getInstance()
{
   if (instance == nullptr) {
      instance = new MessageRouter();
   }

   return (instance);
}

}  // namespace inc
}  // namespace stm

#endif  // MESSAGEROUTER_H_INCLUDED
