#ifndef UDPSERVER_CLIENT_H
#define UDPSERVER_CLIENT_H

#include "UdpClient.h"
#include "UdpServer.h"

#include <UdpInterface.h>
#include <mutex>
#include <vector>

namespace nm
{
/// @brief: UDP listen and send
class UdpServerClient : public UdpServer, public UdpClient
{
public:
    // If you set the address to config.nmNetworkAddress, it works as multicast.
    // If you donot add server Address, client doesnot work.
    UdpServerClient(const NmChannelConfig& config, eForward forward);
    // If you add serverAddress, client works as multicast.
    UdpServerClient(const NmChannelConfig& config, const char* serverAddress, eForward forward);
    // If you add serverAddress and port, client doesnot works as multicast.
    UdpServerClient(const NmChannelConfig& config, const char* serverAddress, uint16_t port, eForward forward);
    ~UdpServerClient();

    static void ReceivingThread(nm::UdpServerClient* pMe);
};
} // namespace nm

#endif // UDPSERVER_CLIENT_H
