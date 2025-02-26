#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include "NmChannelConfig.h"
#include <gmock/gmock.h>

namespace nm
{
class CNmMessage
{
public:
    explicit CNmMessage(const CNmChannelConfig&)
    {
    }
};
} // namespace nm

#endif
