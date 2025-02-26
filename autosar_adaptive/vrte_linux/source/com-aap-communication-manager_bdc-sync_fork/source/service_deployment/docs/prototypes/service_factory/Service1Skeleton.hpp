#ifndef SERVICE1SKELETON_INCLUDED
#define SERVICE1SKELETON_INCLUDED
#include <cstdint>
#include "generic-factory.hpp"
#include "impl_type_Bar.hpp"

//generated code (application developer side)

namespace service1{


class Service1Skeleton
{
public:
explicit Service1Skeleton(uint32_t instanceSpecifier);

using BarEvent = eventsender<Bar>*;

BarEvent myBarEvent;

};

} //ns
#endif
