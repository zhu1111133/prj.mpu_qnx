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

    bool initialize(const CNmChannelConfig&) { return initFlg; };
    void startReceivingThread() { m_isRunning = true; };
    void stopReceivingThread() { m_isRunning = false; };
    void receivingThread(){};
public:
    bool m_isRunning;
    static bool initFlg;
};
} // namespace nm

#endif // UDPSERVER_H