#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <functional>
#include <stdint.h>
#include <stdint.h>
#include <ara/core/vector.h>

namespace nm
{
struct CNmChannelConfig
{
    int32_t m_nmUserDataLength;
    uint32_t m_nmUserDataOffset;
    int32_t m_nmNidPosition;
    int32_t m_nmCbvPosition;
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    bool m_nmPncParticipation;
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
    ara::core::Vector<uint32_t> m_pncIdentifiers;
};
} // namespace nm

#endif // NMCHANNELCONFIG_H_INCLUDED
