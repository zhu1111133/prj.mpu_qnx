#ifndef SLEEPMODESTATE_H_INCLUDED
#define SLEEPMODESTATE_H_INCLUDED
#include "NmMessage.h"
#include <State.h>

namespace nm
{
extern uint32_t Called_CSleepModeState_initialize;  // Number of times called
extern uint32_t Called_CSleepModeState_terminate;   // Number of times called
extern uint32_t Called_CSleepModeState_onEntry;     // Number of times called
extern uint32_t Called_CSleepModeState_process;     // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
class CSleepModeState : public CState
{
public:
    CSleepModeState(){}
    ENetworkMode onEntry(const bool){
        ++Called_CSleepModeState_onEntry;
        return ENetworkMode::busSleep;
    }
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears){
        Called_CSleepModeState_process |= 1 
            + (static_cast<uint32_t>(f_networkRequested) << 2)
            + (static_cast<uint32_t>(f_messageAppears) << 1);
        if (f_networkRequested || f_messageAppears){
            return ENetworkMode::network;
        }
        return ENetworkMode::busSleep;
    }
    void initialize(){
        ++Called_CSleepModeState_initialize;
    }
    void terminate(){
        ++Called_CSleepModeState_terminate;
    }
    MOCK_METHOD0(onNmMessageSent, void());
    MOCK_METHOD1(onNmPnRequestedStateUpdate, void(const bool));
};

} // namespace nm

#endif
