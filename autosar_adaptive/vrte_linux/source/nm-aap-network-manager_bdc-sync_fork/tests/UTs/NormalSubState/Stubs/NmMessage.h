#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED

#include <NmChannelConfig.h>
#include <gmock/gmock.h>

namespace nm
{
class CNmMessage
{
public:
    MOCK_METHOD1(setNewMessageToSendInfo, void(bool));
    MOCK_CONST_METHOD0(requestSendNmMessage, void());
};
} // namespace nm

#endif
