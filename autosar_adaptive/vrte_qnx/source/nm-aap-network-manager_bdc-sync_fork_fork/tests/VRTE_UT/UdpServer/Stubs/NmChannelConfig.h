#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace nm
{
struct CNmChannelConfig
{
    ara::core::String m_nmLocalAddress;
    ara::core::String m_nmRemoteAddress;
    uint16_t m_nmRemotePort;
    int32_t m_nmNodeId;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
