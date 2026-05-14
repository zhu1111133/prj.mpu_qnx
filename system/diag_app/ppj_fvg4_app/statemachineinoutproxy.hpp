#ifndef STATEMACHINEINOUTPROXY_HPP_INCLUDED
#define STATEMACHINEINOUTPROXY_HPP_INCLUDED

#include <string>
#include <memory>
#include <cstdint>
#include <chrono>
#include <functional>

// ARA COM Generated Headers
#include "ara/sm/triggerout_statemachine_proxy.h"
#include "ara/sm/statemachineservice_proxy.h"

// Utility functions
#include "aracomutils.hpp"
//PRQA S 2400 ++
class StateMachineInOutProxy
{
    using smsProxy_t = ara::sm::proxy::StateMachineServiceProxy;
    using tOutProxy_t = ara::sm::proxy::TriggerOut_StateMachineProxy;

    std::unique_ptr<smsProxy_t> m_smsProxy;
    std::unique_ptr<tOutProxy_t> m_toProxy;
    std::string m_name;
    bool m_isConnected;
    // Optional callback invoked by the TriggerOut Notifier when state changes.
    // Signature: void(const std::string& state, bool in_transition)
    std::function<void(const std::string&, bool)> m_stateChangeCallback;

public:   
    StateMachineInOutProxy(const std::string& f_name, 
                           const std::string& f_smsID, 
                           const std::string& f_toID);
    
    ~StateMachineInOutProxy();

    // Disable copy
    StateMachineInOutProxy(const StateMachineInOutProxy&) = delete;
    StateMachineInOutProxy& operator=(const StateMachineInOutProxy&) = delete;

    // Core API
    bool setState(uint32_t f_targetState, std::chrono::milliseconds timeout = std::chrono::seconds(5)) const;
    bool getState(std::string& out_state, bool& out_inTransition);

    // Register a callback that is invoked directly from the TriggerOut Notifier
    // subscription when the state machine state changes (event-driven, not polled).
    // The callback receives the new state string and the in-transition flag.
    // Must be called before or after Initialize(); thread-safe w.r.t. proxy init.
    void SetStateChangeCallback(const std::function<void(const std::string&, bool)>& callback);

    bool isConnected() const { return m_isConnected; }
};
//PRQA S 2400 --

#endif // STATEMACHINEINOUTPROXY_HPP_INCLUDED

