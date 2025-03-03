#ifndef NETWORKMODESTATE_H_INCLUDED
#define NETWORKMODESTATE_H_INCLUDED

#include "NmMessage.h"
#include <State.h>

namespace nm
{
extern uint32_t Called_CNetworkModeState_initialize;// Number of times called
extern uint32_t Called_CNetworkModeState_terminate; // Number of times called
extern uint32_t Called_CNetworkModeState_onEntry;   // True:0x03, False:0x01
extern uint32_t Called_CNetworkModeState_process;   // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
class CNetworkModeState : public CState
{
public:
    CNetworkModeState(const CNmChannelConfig&, CNmMessage&){}
    ENetworkMode onEntry(const bool f_networkRequested){
        Called_CNetworkModeState_onEntry |= 1 
                + (static_cast<uint32_t>(f_networkRequested) << 1);
        // keep ENetworkMode::network for 500ms like RepeatMessageState
        // 500ms / MAIN_LOOP_PERIOD(20ms) = 25times
        repeatMessageCount = 25;
        return ENetworkMode::network;
    }
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears){
        Called_CNetworkModeState_process |= 1 
                + (static_cast<uint32_t>(f_networkRequested) << 2)
                + (static_cast<uint32_t>(f_messageAppears) << 1);
        if((repeatMessageCount--) > 0){
            return ENetworkMode::network;
        }
        if(f_networkRequested || f_messageAppears){
            return ENetworkMode::network;
        }else{
            return ENetworkMode::prepareBusSleep;
        }
    }
    void initialize(){
        ++Called_CNetworkModeState_initialize;
    }
    void terminate(){
        ++Called_CNetworkModeState_terminate;
    }
    MOCK_METHOD0(onNmMessageSent, void());
    MOCK_METHOD1(onNmPnRequestedStateUpdate, void(const bool));
private:
    uint32_t repeatMessageCount{0};
};

} // namespace nm

#endif
