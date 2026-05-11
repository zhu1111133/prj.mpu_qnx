// PRQA S 1800,2203,2313,2322,2323,2328,2336,2400,2427,2528,3080,3143,3168,3242,3516,3700,3702,4117,4126,4144,4151,4400,4656 EOF # Bulk suppress from qacli-view-analysis.csv iteration 1
#ifndef SMMANAGER_HPP_INCLUDED
#define SMMANAGER_HPP_INCLUDED

#include "statemachineinoutproxy.hpp"
#include <memory>
#include <mutex>
#include <atomic>
#include <thread>
#include <chrono>
#include <string>
//#include <cstdio>
//PRQA S 2313,2400,2328,3363,4117,4126,2400,2203,2323,3080,3242,2427,2336,3516,1800 EOF
namespace SMConfig {
    // Trigger
    constexpr uint32_t STATE_IDX_ON_OFF    = 3000; 
    constexpr uint32_t STATE_IDX_ON_OTA    = 3001;
    constexpr uint32_t STATE_IDX_OTA_OFF   = 3002;
    constexpr uint32_t STATE_IDX_OFF_ON    = 3003;
    
    // InstanceSpecifier 
    static constexpr const char* SMS_ID = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_SMM/RP_SMS_Agent_02";
    static constexpr const char* TO_ID  = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_TOSM/RP_TriggerOut_Agent_02_StateMachine";
}

// Event trigger state change
class SMManager {
public:

    static SMManager& Instance() {
        static SMManager instance;
        return instance;
    }

    void Initialize() { 
    if (m_initialized.load())
    {
        return;
    }
        
    const std::lock_guard<std::mutex> lock(m_mutex);
        
    // [SM-MGR] Initializing State Machine Proxy...
     m_proxy = std::make_unique<StateMachineInOutProxy>(
            "DiagApp_SM_Mgr", 
            SMConfig::SMS_ID, 
            SMConfig::TO_ID
        );
        
        using RetryCount = std::uint32_t;
        RetryCount retries = 20U;

        
    while ((retries > 0U) && (!m_proxy || !m_proxy->isConnected()))
    {
        --retries;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

        if (m_proxy && m_proxy->isConnected()) {
            m_initialized.store(true);
            //[SM-MGR] Connected successfully. Ready for DID requests.
        } else {
            //[SM-MGR] ERROR: Failed to connect to State Machine.
        }
    }

    bool IsReady() const { 
        return m_initialized.load(); 
    }

    bool GetCurrentState(std::string& outState, bool& outInTransition) {
        const std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_initialized.load() || !m_proxy) {
            return false;
        }
        return m_proxy->getState(outState, outInTransition);
    }

    // Trigger S_On -> S_Ota
    std:: string TriggerOnToOta() {
        const std::lock_guard<std::mutex> lock(m_mutex);
        
        if (!m_initialized.load() || !m_proxy) {
            return "ERR_NOT_READY";
        }

        //[SM-MGR] [DID 0x0458] Triggering transition: ON -> OTA
        
        bool success = m_proxy->setState(SMConfig::STATE_IDX_ON_OTA, std::chrono::seconds(5));
        
        if (!success) {
            //[SM-MGR] [DID 0x0458] Transition request FAILED.
            return "ERR_TRANSITION_FAILED";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        std::string currentState;
        bool inTransition{false};
        if (m_proxy->getState(currentState, inTransition)) {
            //[SM-MGR] [DID 0x0458] Current State: %s\n", currentState.c_str()
            return currentState;
        }
        
        return "ERR_READ_STATE_FAILED";
    }

private:
    SMManager() 
    : m_proxy{nullptr}
    , m_mutex{}
    , m_initialized{false}
    {}

    ~SMManager() = default;
    SMManager(const SMManager&) = delete;
    SMManager& operator=(const SMManager&) = delete;

    std::unique_ptr<StateMachineInOutProxy> m_proxy;
    std::mutex m_mutex;
    std::atomic<bool> m_initialized{false};
};

// for testing
class StateMachineTester {
public:
    StateMachineTester(StateMachineInOutProxy& proxy) : m_proxy(proxy) {}

    void RunCycle() {
        if (!m_proxy.isConnected()) {
            return;
        }

        auto now = std::chrono::steady_clock::now();

        if (m_start_time == std::chrono::steady_clock::time_point{}) {
            m_start_time = now;
            //[SM-TEST] Logic Started. Timeline begins.
        }

        auto elapsed_sec = std::chrono::duration_cast<std::chrono::seconds>(now - m_start_time).count();

        // Read current state each 5s
        if (elapsed_sec > 0 && elapsed_sec % 5 == 0 && m_last_print_sec != elapsed_sec) {
            m_last_print_sec = elapsed_sec;
            PollState(elapsed_sec);
        }

        
        if (elapsed_sec >= 10 && !m_step_1_done) {
            // do noting
            //[SM-TEST] T=%lds: Requesting transition to ON (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_ON_OFF
                m_step_1_done = true;

        }
        else if (elapsed_sec >= 30 && m_step_1_done && !m_step_2_done) {
            // T=30s (10s + 20s): change to S_Ota
            //[SM-TEST] T=%lds: Requesting transition to OTA (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_ON_OTA
            if (m_proxy.setState(SMConfig::STATE_IDX_ON_OTA, std::chrono::seconds(5))) {
                m_step_2_done = true;
                //[SM-TEST] Transition to OTA requested successfully.
            } else {
                //[SM-TEST] FAILED to request OTA.
            }
        }
        else if (elapsed_sec >= 50 && m_step_2_done && !m_step_3_done) {
            // T=50s (30s + 20s): S_Ota to S_Off
            //"[SM-TEST] T=%lds: Requesting transition to OFF (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_OTA_OFF
            if (m_proxy.setState(SMConfig::STATE_IDX_OTA_OFF, std::chrono::seconds(5))) {
                m_step_3_done = true;
                //[SM-TEST] Transition to OFF requested successfully
                //[SM-TEST] Full cycle completed. Monitoring.
            } else {
                //[SM-TEST] FAILED to request OFF
            }
        }else{
            //QAC Warning fix
        }
    }

private:
    void PollState(long elapsed) { //PRQA S 2427 #fundamental type unavoidable
        (void)elapsed;   // suppress unused parameter warning
        std::string stateStr;
        bool inTransition = false;
        if (m_proxy.getState(stateStr, inTransition)) {
            //[SM-POLL] T=%lds | State='%s' | InTransition=%s\n", 
                  // elapsed, stateStr.c_str(), inTransition ? "Yes" : "No");
        } else {
            //[SM-POLL] T=%lds | Failed to get state.\n", elapsed
        }
    }

    StateMachineInOutProxy& m_proxy;
    std::chrono::steady_clock::time_point m_start_time{};
    long m_last_print_sec{-1};
    bool m_step_1_done{false};
    bool m_step_2_done{false};
    bool m_step_3_done{false};
};
#endif // SMMANAGER_HPP_INCLUDED
