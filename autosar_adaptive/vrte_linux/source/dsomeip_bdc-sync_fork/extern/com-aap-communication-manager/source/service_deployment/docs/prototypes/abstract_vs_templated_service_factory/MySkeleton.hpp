#ifndef MY_SKELETON_HPP
#define MY_SKELETON_HPP

#include <stdint.h>
#include "Common.hpp"
class MySkeleton
{
public:
    MySkeleton(uint32_t _instanceId);

    uint32_t instanceId;
    Event<uint32_t> event1;
    Event<uint8_t> event2;
};

#endif