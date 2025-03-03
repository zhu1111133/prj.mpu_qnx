#ifndef UDPCLIENT_H_INCLUDED
#define UDPCLIENT_H_INCLUDED

#include <NmMessage.h>

#include "gmock/gmock.h"
#include <chrono>

#define CHECK_SENDING_MSG_FLAG_PERIOD 20

namespace nm
{
extern uint32_t Called_CUdpClient_startSendingThread;    // Number of times called
extern uint32_t Called_CUdpClient_stopSendingThread;     // Number of times called
extern uint32_t Called_CUdpClient_initialize;            // Number of times called
class CUdpClient
{
public:
    CUdpClient(const CNmChannelConfig&, CNmMessage&){}
    ~CUdpClient(){}

    void startSendingThread() { ++Called_CUdpClient_startSendingThread; };
    void stopSendingThread() { ++Called_CUdpClient_stopSendingThread; };
    bool initialize(const CNmChannelConfig&){ ++Called_CUdpClient_initialize; return true; };
};
} // namespace nm

#endif // UDPCLIENT_H