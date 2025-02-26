#ifndef NMCHANNEL_H_INCLUDED
#define NMCHANNEL_H_INCLUDED

#include "gmock/gmock.h"
#include <NmChannelConfig.h>
#include <NmMessage.h>
#include <NmStateMachine.h>

namespace nm
{
class CNmChannel : public CNmStateMachine
{
public:
    CNmChannel(const CNmChannelConfig&, CNmMessage&)
        : m_requestedState(false)
    {
    }
    CNmChannel(CNmChannel&&)
    {
    }
    void requestedStateUpdateCallback(const bool f_requestedState)
    {
        m_requestedState = f_requestedState;
    }
public:
    bool m_requestedState;
};

} // namespace nm

#endif // NMCHANNEL_H_INCLUDED
