#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include <NmChannelConfig.h>

#include <gmock/gmock.h>

namespace nm
{
class CNmMessage
{
public:
    CNmMessage()
    {
    }

    MOCK_METHOD0(requestSendNmMessage, void());
};
} // namespace nm

#endif
