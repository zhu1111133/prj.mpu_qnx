#pragma once
#include "mock_core_base.hpp"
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
    using Callback = std::function<void(const MessageInfo&)>;
    void registerCallback(MsgId id, Callback cb) { cbs_[id] = std::move(cb); }
    void sendEvent(MsgId id) {
        auto it = cbs_.find(id);
        if(it!=cbs_.end()) it->second(MessageInfo(MsgType::kEvtInd, id));
    }
private:
    std::map<MsgId, Callback> cbs_;
};

}}}} // namespaces