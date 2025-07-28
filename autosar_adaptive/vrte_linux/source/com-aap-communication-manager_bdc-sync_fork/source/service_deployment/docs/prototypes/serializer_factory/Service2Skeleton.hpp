#ifndef SERVICE2SKELETON_INCLUDED
#define SERVICE2SKELETON_INCLUDED
#include "IEventSender.hpp"
#include "impl_type_Bar.hpp"
#include "EventFactory.hpp"
#include <cstdint>

//generated code (application developer side)

namespace service2{


class Service2Skeleton
{
public:
explicit Service2Skeleton(uint32_t instanceSpecifier);

using BarEvent = IEventSender<Bar>*;

BarEvent myBarEvent;

};

} //ns
#endif
