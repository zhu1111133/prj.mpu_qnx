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
    CNmPnStateMachine(const CNmPartialStateMachineConfig&, ara::core::Vector<std::shared_ptr<CNmMessage>>)
        : m_requestedStateUpdateCallbackList()
    {
    }
    ~CNmPnStateMachine()
    {
    }

    void registerRequestedStateUpdateCallback(const std::function<void(bool)>& f_callback)
    {
        m_requestedStateUpdateCallbackList.push_back(f_callback);
    }

    void notifyRequestedStateUpdated(bool f_requestedState)
    {
        for (const auto& callback : m_requestedStateUpdateCallbackList)
        {
            callback(f_requestedState);
        }
    }

public:
    ara::core::Vector<std::function<void(bool)>> m_requestedStateUpdateCallbackList;
};
} // namespace nm

#endif // NMPNSTATEMACHINEACTION_H_INCLUDED