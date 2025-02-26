#ifndef SERVICE1SKELETON_INCLUDED
#define SERVICE1SKELETON_INCLUDED
#include "IEventSender.hpp"
#include "impl_type_Bar.hpp"
#include "EventFactory.hpp"
#include <cstdint>

//generated code (application developer side)

namespace service1{


class Service1Skeleton
{
public:
explicit Service1Skeleton(uint32_t instanceSpecifier);

using BarEvent = IEventSender<Bar>*;

BarEvent myBarEvent;

};

} //ns
#endif
