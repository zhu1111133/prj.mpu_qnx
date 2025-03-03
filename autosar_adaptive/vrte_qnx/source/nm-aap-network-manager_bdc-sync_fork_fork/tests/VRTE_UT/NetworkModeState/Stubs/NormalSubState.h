#ifndef NORMALSUBSTATE_H_INCLUDED
#define NORMALSUBSTATE_H_INCLUDED
#include "NmMessage.h"

#include <SubState.h>
#include <gmock/gmock.h>

namespace nm
{
class CNormalSubState
{
public:
    CNormalSubState(const double, CNmMessage&)
    {
    }
    MOCK_METHOD0(onEntry, void());
    MOCK_METHOD1(process, bool(const bool));
    MOCK_METHOD0(onTimeOutExpiry, void());
    MOCK_METHOD0(startMsgCycleTimer, void());
    MOCK_METHOD0(stopMsgCycleTimer, void());
    MOCK_CONST_METHOD0(isMessageCycleTimerStarted, bool());
    bool m_requestedState;
    bool m_receivedNewMessage;
    bool m_timerExpired;
    bool m_timerInitialized;
};
} // namespace nm

#endif
