#pragma once
#include "event.hpp"

namespace bosch { namespace bsw { namespace swupdate { namespace app {

class EventService {
public:
    explicit EventService(swupdate::com::Event::Ptr ev, const char*) : event_(std::move(ev)) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() {}
    virtual void Recv() {}

// protected:
    swupdate::com::Event& getEvent(){ return *event_; }
    void registerEventCallback(swupdate::com::MsgId id,
                               swupdate::com::Event::Callback cb){
        event_->registerCallback(id, std::move(cb));
    }
    
private:
    swupdate::com::Event::Ptr event_;
};

}}}} // namespaces