#ifndef NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED
#define NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED

#include <NmStateMachine.h>
#include <ara/core/vector.h>
#include "ara/nm/networkstate_skeleton.h"
#include <functional> // needed for std::function
#include <memory>

namespace nm
{

class CNmNetworkHandleStateProvider
{
public:
    explicit CNmNetworkHandleStateProvider(ara::core::Vector<std::shared_ptr<CNmStateMachine>>){}
    ~CNmNetworkHandleStateProvider(){}

    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD0(getCurrentState, NetworkStateType());
    MOCK_METHOD0(getRequestedState, NetworkStateType());
    MOCK_METHOD1(setRequestedState, void(NetworkStateType));
    MOCK_METHOD0(updateState, NetworkStateType());
    void registerCurrentStateUpdateCallback(std::function<void(NetworkStateType)> f_callback)
    {
        m_currentStateUpdateCallback = f_callback;
    }
    void unregisterCurrentStateUpdateCallback()
    {
        m_currentStateUpdateCallback = nullptr;
    }
    void TriggerCallback()
    {
        if(m_currentStateUpdateCallback)
        {
            m_currentStateUpdateCallback(NetworkStateType::kFullCom);
        }
    }
    void TriggerCallbackNoCom()
    {
        if(m_currentStateUpdateCallback)
        {
            m_currentStateUpdateCallback(NetworkStateType::kNoCom);
        }
    }

private:
    std::function<void(NetworkStateType)> m_currentStateUpdateCallback;
};

} // namespace nm

#endif
