#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED

#include <NmChannelConfig.h>
#include <gmock/gmock.h>

namespace nm
{
extern uint32_t Called_CNmMessage_requestSendNmMessage;
class CNmMessage
{
public:
    CNmMessage(){}
    void registerOnNmMessageSentCallback(std::function<void()> callback)
    {
        onNmMessageSentCallback = callback;
    }

    void unregisterOnNmMessageSentCallback()
    {
        onNmMessageSentCallback = nullptr;
    }

    void requestSendNmMessage(){
        ++Called_CNmMessage_requestSendNmMessage;
        onNmMessageSentCallback();
    }

private:
    std::function<void()> onNmMessageSentCallback;
};
} // namespace nm

#endif
