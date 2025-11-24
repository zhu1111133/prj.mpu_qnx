#pragma once
#include "mock_core_base.hpp"
#include "message.hpp"
#include <functional>
#include <map>
#include <memory>

namespace bosch { namespace bsw {
class Placeholder {
public:
    using Ptr = std::shared_ptr<Placeholder>;
    Placeholder() = default;
    void init() {}
    int state() const { return 0; }
};
}} // namespaces

namespace bosch { namespace bsw { namespace swupdate { namespace com {

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    using Callback = std::function<void(Message&)>;

    Event() = default;
    Event(EventId const& /*eid*/) {} // ~~ make_unique<EventId>

    void registerCallback(MsgId id, Callback cb){ callbacks_[id]=std::move(cb); }

    template<typename T>
    void sendEvent(UInt32 /*seq*/, EventId /*eid*/, std::unique_ptr<T> /*payload*/) {}

    template<typename T>
    void sendEvent(EventId /*eid*/, std::unique_ptr<T> /*payload*/) {}

    void trigger(MsgId id, Message& msg){
        auto it=callbacks_.find(id);
        if(it!=callbacks_.end()) it->second(msg);
    }
private:
    std::map<MsgId, Callback> callbacks_;
};

}}}} // namespaces