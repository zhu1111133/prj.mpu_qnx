
#include "statemachineinoutproxy.hpp"
#include <memory>
#include <mutex>
#include <atomic>
#include <thread>
#include <chrono>
#include <string>
#include <cstdio>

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
        if (m_initialized.load()) return;
        
        std::lock_guard<std::mutex> lock(m_mutex);
        
        printf("[SM-MGR] Initializing State Machine Proxy...\n");
        m_proxy = std::make_unique<StateMachineInOutProxy>(
            "DiagApp_SM_Mgr", 
            SMConfig::SMS_ID, 
            SMConfig::TO_ID
        );
        
        int retries = 20; 
        while(retries-- > 0 && (!m_proxy || !m_proxy->isConnected())) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if (m_proxy && m_proxy->isConnected()) {
            m_initialized.store(true);
            printf("[SM-MGR] Connected successfully. Ready for DID requests.\n");
        } else {
            printf("[SM-MGR] ERROR: Failed to connect to State Machine.\n");
        }
    }

    bool IsReady() const { 
        return m_initialized.load(); 
    }

    bool GetCurrentState(std::string& outState, bool& outInTransition) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_initialized.load() || !m_proxy) {
            return false;
        }
        return m_proxy->getState(outState, outInTransition);
    }

    // Trigger S_On -> S_Ota
    std:: string TriggerOnToOta() {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (!m_initialized.load() || !m_proxy) {
            return "ERR_NOT_READY";
        }

        printf("[SM-MGR] [DID 0x0458] Triggering transition: ON -> OTA...\n");
        
        bool success = m_proxy->setState(SMConfig::STATE_IDX_ON_OTA, std::chrono::seconds(5));
        
        if (!success) {
            printf("[SM-MGR] [DID 0x0458] Transition request FAILED.\n");
            return "ERR_TRANSITION_FAILED";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        std::string currentState;
        bool inTransition;
        if (m_proxy->getState(currentState, inTransition)) {
            printf("[SM-MGR] [DID 0x0458] Current State: %s\n", currentState.c_str());
            return currentState;
        }
        
        return "ERR_READ_STATE_FAILED";
    }

private:
    SMManager() : m_initialized(false) {}
    ~SMManager() {}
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
            printf("[SM-TEST] Logic Started. Timeline begins.\n");
        }

        auto elapsed_sec = std::chrono::duration_cast<std::chrono::seconds>(now - m_start_time).count();

        // Read current state each 5s
        if (elapsed_sec > 0 && elapsed_sec % 5 == 0 && m_last_print_sec != elapsed_sec) {
            m_last_print_sec = elapsed_sec;
            PollState(elapsed_sec);
        }

        
        if (elapsed_sec >= 10 && !m_step_1_done) {
            // do noting
            printf("[SM-TEST] T=%lds: Requesting transition to ON (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_ON_OFF);
                m_step_1_done = true;

        }
        else if (elapsed_sec >= 30 && m_step_1_done && !m_step_2_done) {
            // T=30s (10s + 20s): change to S_Ota
            printf("[SM-TEST] T=%lds: Requesting transition to OTA (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_ON_OTA);
            if (m_proxy.setState(SMConfig::STATE_IDX_ON_OTA, std::chrono::seconds(5))) {
                m_step_2_done = true;
                printf("[SM-TEST] Transition to OTA requested successfully.\n");
            } else {
                printf("[SM-TEST] FAILED to request OTA.\n");
            }
        }
        else if (elapsed_sec >= 50 && m_step_2_done && !m_step_3_done) {
            // T=50s (30s + 20s): S_Ota to S_Off
            printf("[SM-TEST] T=%lds: Requesting transition to OFF (Idx=%u)\n", elapsed_sec, SMConfig::STATE_IDX_OTA_OFF);
            if (m_proxy.setState(SMConfig::STATE_IDX_OTA_OFF, std::chrono::seconds(5))) {
                m_step_3_done = true;
                printf("[SM-TEST] Transition to OFF requested successfully.\n");
                printf("[SM-TEST] Full cycle completed. Monitoring...\n");
            } else {
                printf("[SM-TEST] FAILED to request OFF.\n");
            }
        }
    }

private:
    void PollState(long elapsed) {
        std::string stateStr;
        bool inTransition = false;
        if (m_proxy.getState(stateStr, inTransition)) {
            printf("[SM-POLL] T=%lds | State='%s' | InTransition=%s\n", 
                   elapsed, stateStr.c_str(), inTransition ? "Yes" : "No");
        } else {
            printf("[SM-POLL] T=%lds | Failed to get state.\n", elapsed);
        }
    }

    StateMachineInOutProxy& m_proxy;
    std::chrono::steady_clock::time_point m_start_time{};
    long m_last_print_sec = -1;
    bool m_step_1_done = false;
    bool m_step_2_done = false;
    bool m_step_3_done = false;
};