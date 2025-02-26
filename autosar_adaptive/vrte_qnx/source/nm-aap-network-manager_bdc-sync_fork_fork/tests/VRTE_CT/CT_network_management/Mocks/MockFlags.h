#ifndef MOCKFLAGS_H_INCLUDED
#define MOCKFLAGS_H_INCLUDED
namespace nm
{
std::atomic<bool> s_killSwitch;
CNmTimer s_nmTimer;
// for CNmMessage
uint32_t Called_CNmMessage_addNmMessageReceivedHandler{0};  // Number of times called
uint32_t Called_CNmMessage_removeNmMessageReceivedHandler{0};// Number of times called
uint32_t Called_CNmMessage_addNmMessageSentHandler{0};      // Number of times called
uint32_t Called_CNmMessage_removeNmMessageSentHandler{0};   // Number of times called
uint32_t Call_CNmMessage_onMessageReceived{0};              // Number of call request
// for NetworkRequestedState
uint32_t Call_NetworkRequestedState_kFullCom{0};            // 0x00000001 << InstanceId
uint32_t Call_NetworkRequestedState_kNoCom{0};              // 0x00000001 << InstanceId
uint32_t Called_NetworkRequestedState_RegisterSetHandler{0};// Number of times called
uint32_t Called_NetworkRequestedState_RegisterGetHandler{0};// Number of times called
uint32_t Called_NetworkRequestedState_Update{0};            // kFullCom:0x03, kNoCom:0x01
// for NetworkCurrentState
uint32_t Called_NetworkCurrentState_RegisterGetHandler{0};  // Number of times called
uint32_t Called_NetworkCurrentState_Update{0};              // kFullCom:0x03, kNoCom:0x01
// for CNetworkModeState
uint32_t Called_CNetworkModeState_initialize{0};            // Number of times called
uint32_t Called_CNetworkModeState_terminate{0};             // Number of times called
uint32_t Called_CNetworkModeState_onEntry{0};               // True:0x03, False:0x01
uint32_t Called_CNetworkModeState_process{0};               // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
// for CPrepareSleepModeState
uint32_t Called_CPrepareSleepModeState_initialize{0};       // Number of times called
uint32_t Called_CPrepareSleepModeState_terminate{0};        // Number of times called
uint32_t Called_CPrepareSleepModeState_onEntry{0};          // Number of times called
uint32_t Called_CPrepareSleepModeState_process{0};          // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
// for CSleepModeState
uint32_t Called_CSleepModeState_initialize{0};              // Number of times called
uint32_t Called_CSleepModeState_terminate{0};               // Number of times called
uint32_t Called_CSleepModeState_onEntry{0};                 // Number of times called
uint32_t Called_CSleepModeState_process{0};                 // True+True:0x07, True+False:0x05, False+True:0x03, False+False:0x01
// for CUdpServer
uint32_t Called_CUdpServer_startReceivingThread{0};         // Number of times called
uint32_t Called_CUdpServer_stopReceivingThread{0};          // Number of times called
uint32_t Called_CUdpServer_initialize{0};                   // Number of times called
// for CUdpClient
uint32_t Called_CUdpClient_startSendingThread{0};           // Number of times called
uint32_t Called_CUdpClient_stopSendingThread{0};            // Number of times called
uint32_t Called_CUdpClient_initialize{0};                   // Number of times called

void clearMocks()
{
    s_killSwitch = false;
    // for CNmMessage
    Called_CNmMessage_addNmMessageReceivedHandler = 0;
    Called_CNmMessage_removeNmMessageReceivedHandler = 0;
    Called_CNmMessage_addNmMessageSentHandler = 0;
    Called_CNmMessage_removeNmMessageSentHandler = 0;
    Call_CNmMessage_onMessageReceived = 0;
    // for NetworkRequestedState
    Call_NetworkRequestedState_kFullCom = 0;
    Call_NetworkRequestedState_kNoCom = 0;
    Called_NetworkRequestedState_RegisterSetHandler = 0;
    Called_NetworkRequestedState_RegisterGetHandler = 0;
    Called_NetworkRequestedState_Update = 0;
    // for NetworkCurrentState
    Called_NetworkCurrentState_RegisterGetHandler = 0;
    Called_NetworkCurrentState_Update = 0;
    // for CNetworkModeState
    Called_CNetworkModeState_initialize = 0;
    Called_CNetworkModeState_terminate = 0;
    Called_CNetworkModeState_onEntry = 0;
    Called_CNetworkModeState_process = 0;
    // for CPrepareSleepModeState
    Called_CPrepareSleepModeState_initialize = 0;
    Called_CPrepareSleepModeState_terminate = 0;
    Called_CPrepareSleepModeState_onEntry = 0;
    Called_CPrepareSleepModeState_process = 0;
    // for CSleepModeState
    Called_CSleepModeState_initialize = 0;
    Called_CSleepModeState_terminate = 0;
    Called_CSleepModeState_onEntry = 0;
    Called_CSleepModeState_process = 0;
    // for CUdpServer
    Called_CUdpServer_startReceivingThread = 0;
    Called_CUdpServer_stopReceivingThread = 0;
    Called_CUdpServer_initialize = 0;
    // for CUdpClient
    Called_CUdpClient_startSendingThread = 0;
    Called_CUdpClient_stopSendingThread = 0;
    Called_CUdpClient_initialize = 0;
}

} // namespace nm
#endif // MOCKFLAGS_H_INCLUDED
