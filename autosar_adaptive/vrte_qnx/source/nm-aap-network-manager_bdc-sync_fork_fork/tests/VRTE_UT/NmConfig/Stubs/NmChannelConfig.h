#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <ara/core/string.h>

namespace nm
{
/// @brief: Settings for Physical Network channel
struct CNmChannelConfig
{
    ara::core::String m_nmLocalAddress;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
