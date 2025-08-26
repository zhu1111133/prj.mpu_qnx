/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef CONTROL_MESSAGES_HPP
#define CONTROL_MESSAGES_HPP

#include <cstdint>

enum RequestType : uint8_t
{
    EVENT_OK  = 1,
    EVENT_NOK = 2
};

struct ControlMessage
{
    RequestType type;
    uint8_t extraInfo;
};

#endif
