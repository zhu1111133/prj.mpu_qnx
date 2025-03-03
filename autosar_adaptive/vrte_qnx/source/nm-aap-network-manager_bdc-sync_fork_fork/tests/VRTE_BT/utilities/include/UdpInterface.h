#ifndef UDPINTERFACE_H
#define UDPINTERFACE_H

#include <NmChannelConfig.h>
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

namespace nm
{
/// @brief: UDP interface
class UdpInterface
{
public:
    UdpInterface(const NmChannelConfig& config);
    ~UdpInterface() = default;

    NmChannelConfig m_config;
    int32_t socketId;

protected:
    int32_t socketStatus;
};
} // namespace nm

#endif // UDPINTERFACE_H
