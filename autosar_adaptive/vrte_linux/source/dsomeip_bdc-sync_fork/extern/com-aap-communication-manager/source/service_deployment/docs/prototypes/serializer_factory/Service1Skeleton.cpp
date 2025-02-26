#include "Service1Skeleton.hpp"

//generated code (application developer side)

namespace service1{

Service1Skeleton::Service1Skeleton(uint32_t instanceSpecifier) {
    myBarEvent = getEventSenderImpl<Bar>("service1", "event1");
}

} //ns
