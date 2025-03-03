#ifndef IMMEDIATENMMESSAGESENDER_H_INCLUDED
#define IMMEDIATENMMESSAGESENDER_H_INCLUDED

#include <NmMessage.h>
#include <gmock/gmock.h>

namespace nm
{
class CImmediateNmMessageSender
{
public:
    CImmediateNmMessageSender(double,      // f_nmImmediateNmCycleTime
                              uint32_t,    // f_nmImmediateNmTransmissions
                              CNmMessage&) // f_nmMessage
    {
    }
    ~CImmediateNmMessageSender()
    {
    }
    MOCK_METHOD0(startWaitingThread, void());
    MOCK_METHOD0(stopWaitingThread, void());
    MOCK_METHOD0(executeSendingMessage, void());
    MOCK_METHOD0(abortSendingMessage, void());
    MOCK_METHOD0(isSending, bool());
    MOCK_CONST_METHOD0(getSendCounts, uint32_t());
};
} // namespace nm

#endif
