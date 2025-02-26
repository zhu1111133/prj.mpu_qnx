#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <stdint.h>

namespace nm
{
/// @brief: Settings for Physical Network channel
struct CNmChannelConfig
{
    bool m_hasNmNodeId;
    int32_t m_nmNodeId;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
