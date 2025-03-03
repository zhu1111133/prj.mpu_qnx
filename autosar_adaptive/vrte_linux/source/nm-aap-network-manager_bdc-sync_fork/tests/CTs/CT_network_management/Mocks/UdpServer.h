#ifndef UDPSERVER_H_INCLUDED
#define UDPSERVER_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>

#define RECV_TIMEOUT_SECONDS 1
namespace nm
{
extern uint32_t Called_CUdpServer_receivingThread;   // Number of times called
/// @brief: UDP listener
class CUdpServer
{
public:
    CUdpServer(const CNmChannelConfig&, CNmMessage&){}
    ~CUdpServer(){}

    void receivingThread(){ ++Called_CUdpServer_receivingThread; };
};
} // namespace nm

#endif // UDPSERVER_H