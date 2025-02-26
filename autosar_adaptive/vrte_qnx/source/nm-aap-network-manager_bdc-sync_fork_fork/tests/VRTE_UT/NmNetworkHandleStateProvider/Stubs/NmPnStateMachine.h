#ifndef NMPNSTATEMACHINE_H_INCLUDED
#define NMPNSTATEMACHINE_H_INCLUDED

#include <gmock/gmock.h>
#include "NmMessage.h"
#include "NmPartialStateMachineConfig.h"
#include <NmStateMachine.h>
#include <ara/core/vector.h>
#include <memory>

namespace nm
{
class CNmPnStateMachine : public CNmStateMachine
{
public:
    CNmPnStateMachine(const CNmPartialStateMachineConfig& f_pnConfig, ara::core::Vector<std::shared_ptr<CNmMessage>>)
        :  m_getLocalNodeIdentifierIsCalled(false), m_pnConfig(f_pnConfig)
    {
    }
    ~CNmPnStateMachine()
    {
    }

    void getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers) override
    {
        for (const auto& referenceChanncelInfo : m_pnConfig.m_referenceChannelInfoList)
        {
            if (referenceChanncelInfo.m_hasNmNodeId)
            {
                f_identifiers.push_back(static_cast<uint8_t>(referenceChanncelInfo.m_nmNodeId));
            }
        }
        m_getLocalNodeIdentifierIsCalled = true;
        std::cout << "getLocalNodeIdentifier is called on PN" << std::endl;
    }
public:
    bool m_getLocalNodeIdentifierIsCalled;


private:
    CNmPartialStateMachineConfig m_pnConfig;
};
} // namespace nm

#endif // NMPNSTATEMACHINEACTION_H_INCLUDED