#ifndef UDPSERVER_H_INCLUDED
#define UDPSERVER_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>

#define RECV_TIMEOUT_SECONDS 1
namespace nm
{
/// @brief: UDP listener
class CUdpServer
{
public:
    CUdpServer(const CNmChannelConfig&, CNmMessage&){}
    ~CUdpServer(){}

    void receivingThread(){};
};
} // namespace nm

#endif // UDPSERVER_H