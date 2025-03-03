#ifndef READYTOSLEEPSUBSTATE_H_INCLUDED
#define READYTOSLEEPSUBSTATE_H_INCLUDED
#include <SubState.h>
#include <gmock/gmock.h>

#define NM_NETWORK_TIMER_NAME "nmNetworkTimer"

namespace nm
{
class CReadyToSleepSubState : public CSubState
{
public:
    using CSubState::CSubState;
    MOCK_METHOD0(onEntry, void());
    MOCK_METHOD0(onTimeOutExpiry, void());
    MOCK_METHOD1(process, bool(const bool));
    MOCK_METHOD0(onMessageSent, void());
    bool m_requestedState;
    bool m_receivedNewMessage;
};
} // namespace nm

#endif
