#ifndef NMCHANNELCONFIG_H
#define NMCHANNELCONFIG_H

#include <string>

namespace nm
{
struct NmChannelConfig
{
    std::string nmNetworkAddress;
    std::string nmRemoteAddress;
    uint16_t nmRemotePort;
    std::string nmChannelInstanceID;
    uint32_t nmMessageLength;
    time_t nmServerTimeout;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H
