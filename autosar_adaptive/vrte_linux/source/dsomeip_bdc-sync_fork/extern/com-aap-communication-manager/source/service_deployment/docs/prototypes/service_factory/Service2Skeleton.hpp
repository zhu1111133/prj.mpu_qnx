#ifndef SERVICE2SKELETON_INCLUDED
#define SERVICE2SKELETON_INCLUDED
#include <cstdint>
#include "generic-factory.hpp"
#include "impl_type_Bar.hpp"

//generated code (application developer side)

namespace service2{


class Service2Skeleton
{
public:
explicit Service2Skeleton(uint32_t instanceSpecifier);

using BarEvent = eventsender<Bar>*;

BarEvent myBarEvent;

};

} //ns
#endif
