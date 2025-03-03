#ifndef UDPSERVER_H_INCLUDED
#define UDPSERVER_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>

#define RECV_TIMEOUT_SECONDS 1
namespace nm
{
extern uint32_t Called_CUdpServer_startReceivingThread; // Number of times called
extern uint32_t Called_CUdpServer_stopReceivingThread;  // Number of times called
extern uint32_t Called_CUdpServer_initialize;           // Number of times called
/// @brief: UDP listener
class CUdpServer
{
public:
    CUdpServer(const CNmChannelConfig&, CNmMessage&){}
    ~CUdpServer(){}

    void startReceivingThread(){ ++Called_CUdpServer_startReceivingThread; };
    void stopReceivingThread(){ ++Called_CUdpServer_stopReceivingThread; };
    bool initialize(const CNmChannelConfig&){ ++Called_CUdpServer_initialize; return true; };
};
} // namespace nm

#endif // UDPSERVER_H