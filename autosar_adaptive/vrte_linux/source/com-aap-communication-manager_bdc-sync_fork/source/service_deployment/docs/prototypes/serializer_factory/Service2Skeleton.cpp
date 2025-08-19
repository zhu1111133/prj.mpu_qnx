#include "Service2Skeleton.hpp"

//generated code (application developer side)

namespace service2{

Service2Skeleton::Service2Skeleton(uint32_t instanceSpecifier) {
    //hardcoded configuration (example)
    hardcodedconfig* hccp = new hardcodedconfig;
    hccp->serviceid = 2;
    hccp->eventids = {1};
    hccp->eventbindings = {2};
    hccp->eventnames = {"event1"};
    
    myBarEvent = getEventSenderImpl<Bar>("service2", "event1");
}

} //ns
