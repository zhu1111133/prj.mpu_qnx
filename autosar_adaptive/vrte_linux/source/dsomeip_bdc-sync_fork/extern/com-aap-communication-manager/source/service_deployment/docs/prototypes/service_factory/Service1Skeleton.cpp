#include "Service1Skeleton.hpp"
#include "service1factory.hpp"
//generated code (application developer side)

namespace service1{

Service1Skeleton::Service1Skeleton(uint32_t instanceSpecifier) {
    service1factory s1f;
    myBarEvent = s1f.get_event1sender<Bar>();
}

} //ns
