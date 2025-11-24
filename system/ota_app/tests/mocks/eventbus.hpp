#pragma once
#include "event.hpp"
namespace bosch { namespace bsw { namespace swupdate { namespace com {
struct EventBus {
    static Event::Ptr create(){ return std::make_shared<Event>(); }
};
}}}}