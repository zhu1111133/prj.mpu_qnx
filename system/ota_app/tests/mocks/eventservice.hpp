#pragma once
#include "event.hpp"

namespace bosch { namespace bsw { namespace swupdate { namespace app {
class EventService {
public:
    explicit EventService(swupdate::com::Event::Ptr, const char*) {}
    swupdate::com::Event& getEventRef(swupdate::com::Event::Ptr ev){ return *ev; }
};
}}}}