#ifndef NMCHANNEL_H_INCLUDED
#define NMCHANNEL_H_INCLUDED

#include "gmock/gmock.h"
#include <NmChannelConfig.h>
#include <NmMessage.h>
#include <NmStateMachine.h>

namespace nm
{
class CNmChannel : public CNmStateMachine
{
public:
    CNmChannel(const CNmChannelConfig& f_cnConfig, CNmMessage&)
        : m_getLocalNodeIdentifierIsCalled(false), m_cnConfig(f_cnConfig)
    {
    }
    CNmChannel(CNmChannel&&)
    {
    }

    void getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers) override
    {
        if (m_cnConfig.m_hasNmNodeId)
        {
            f_identifiers.push_back(static_cast<uint8_t>(m_cnConfig.m_nmNodeId));
        }
        m_getLocalNodeIdentifierIsCalled = true;
        std::cout << "getLocalNodeIdentifier is called on Channel" << std::endl;
    }
public:
    bool m_getLocalNodeIdentifierIsCalled;

private:
    CNmChannelConfig m_cnConfig;
};

} // namespace nm

#endif // NMCHANNEL_H_INCLUDED
