#include "Service2Skeleton.hpp"
#include "service2factory.hpp"
//generated code (application developer side)

namespace service2{

Service2Skeleton::Service2Skeleton(uint32_t instanceSpecifier) {
    //hardcoded configuration (example)
    service2::service2factory s2f;
    hardcodedconfig* hccp = new hardcodedconfig;
    hccp->serviceid = 2;
    hccp->eventids = {1};
    hccp->eventbindings = {2};
    hccp->eventnames = {"event1"};
    s2f.init(hccp);
    
    myBarEvent = s2f.get_event1sender<Bar>();
}

} //ns
