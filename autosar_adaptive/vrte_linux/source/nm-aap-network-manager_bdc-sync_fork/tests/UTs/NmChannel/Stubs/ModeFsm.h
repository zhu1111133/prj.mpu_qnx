#ifndef MODEFSM_H_INCLUDED
#define MODEFSM_H_INCLUDED
#include <NmChannelConfig.h>
#include <State.h>
#include <ara/core/array.h>
#include <gmock/gmock.h>
#include <stdint.h>

namespace nm
{
using FsmStatesArray = ara::core::Array<CState*, static_cast<int32_t>(ENetworkMode::size)>;

class CModeFsm
{
public:
    FsmStatesArray m_internalStates;
    CModeFsm(FsmStatesArray, ENetworkMode)
    {
    }
    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_CONST_METHOD0(getCurrentMode, ENetworkMode());
    MOCK_METHOD2(process, void(const bool, const bool));
    MOCK_METHOD0(changeState, ENetworkMode());
    MOCK_METHOD0(onNmMessageSent, void());
    MOCK_METHOD1(onNmPnRequestedStateUpdate, void(const bool));
};
} // namespace nm

#endif
