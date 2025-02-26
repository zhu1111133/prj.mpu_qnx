#ifndef PREPARESLEEPMODESTATE_H_INCLUDED
#define PREPARESLEEPMODESTATE_H_INCLUDED
#include "NmMessage.h"
#include <State.h>

namespace nm
{
extern uint32_t Called_CPrepareSleepModeState_initialize;   // Number of times called
extern uint32_t Called_CPrepareSleepModeState_terminate;    // Number of times called
extern uint32_t Called_CPrepareSleepModeState_onEntry;      // Number of times called
extern uint32_t Called_CPrepareSleepModeState_process;      // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
class CPrepareSleepModeState : public CState
{
public:
    CPrepareSleepModeState(const double){}
    ENetworkMode onEntry(const bool){
        ++Called_CPrepareSleepModeState_onEntry;
        if(Called_CPrepareSleepModeState_onEntry == 1)
        {
            return ENetworkMode::prepareBusSleep;
        }
        return ENetworkMode::busSleep;
    }
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears){
        Called_CPrepareSleepModeState_process |= 1 
                    + (static_cast<uint32_t>(f_networkRequested << 2))
                    + (static_cast<uint32_t>(f_messageAppears << 1));
        if (f_networkRequested || f_messageAppears){
            return ENetworkMode::network;
        }
        return ENetworkMode::busSleep;
    }
    void initialize(){
        ++Called_CPrepareSleepModeState_initialize;
    }
    void terminate(){
        ++Called_CPrepareSleepModeState_terminate;
    }
    MOCK_METHOD0(onNmMessageSent, void());
    MOCK_METHOD1(onNmPnRequestedStateUpdate, void(const bool));
};

} // namespace nm

#endif
