#ifndef UDPINTERFACE_H_INCLUDED
#define UDPINTERFACE_H_INCLUDED

#include <NmChannelConfig.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

namespace nm
{
/// @brief: UDP interface
class CUdpInterface
{
public:
    CUdpInterface(const CNmChannelConfig&)
    {
        m_socketId = socket(AF_INET, SOCK_DGRAM, 0);
    }
    virtual ~CUdpInterface()
    {
    }

protected:
    int32_t m_socketId;
    int32_t m_socketStatus;
};
} // namespace nm

#endif // UDPINTERFACE_H_INCLUDED
