// PRQA S 2400 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef STATEMACHINEINOUTPROXY_HPP_INCLUDED
#define STATEMACHINEINOUTPROXY_HPP_INCLUDED

#include <string>
#include <memory>
#include <cstdint>
#include <chrono>

// ARA COM Generated Headers
#include "ara/sm/triggerout_statemachine_proxy.h"
#include "ara/sm/statemachineservice_proxy.h"

// Utility functions
#include "aracomutils.hpp"
//PRQA S 2400,1041 EOF
class StateMachineInOutProxy
{
    using smsProxy_t = ara::sm::proxy::StateMachineServiceProxy;
    using tOutProxy_t = ara::sm::proxy::TriggerOut_StateMachineProxy;

    std::unique_ptr<smsProxy_t> m_smsProxy;
    std::unique_ptr<tOutProxy_t> m_toProxy;
    std::string m_name;
    bool m_isConnected;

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
    
    bool isConnected() const { return m_isConnected; }
};

#endif // STATEMACHINEINOUTPROXY_HPP_INCLUDED