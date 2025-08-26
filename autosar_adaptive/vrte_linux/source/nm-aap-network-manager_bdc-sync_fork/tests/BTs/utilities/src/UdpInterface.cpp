#include <UdpInterface.h>
#include <string>

namespace nm
{
UdpInterface::UdpInterface(const NmChannelConfig& config) : m_config(config), socketId(0)
{
    socketId = socket(AF_INET, SOCK_DGRAM, 0);
    if (socketId < 0)
    {
        std::cout << "UdpInterface: Could not create socket for Network management instance "
                  << config.nmChannelInstanceID << " errno: " << errno << std::endl;
    }
    else
    {
        std::cout << "UdpInterface: create socket for Network management instance " << config.nmChannelInstanceID
                  << std::endl;
    }
}
} // namespace nm
