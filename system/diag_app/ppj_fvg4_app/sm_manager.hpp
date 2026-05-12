#ifndef SMMANAGER_HPP_INCLUDED
#define SMMANAGER_HPP_INCLUDED

#include "statemachineinoutproxy.hpp"
#include <memory>
#include <mutex>
#include <atomic>
#include <thread>
#include <chrono>
#include <string>
#include <utility>
#include <functional>
#include <exception>

//#include <cstdio>
//PRQA S 2313,2400,2328,3363,4117,4126,2400,2203,2323,3080,3242,2427,2336,3516,1800 EOF
namespace SMConfig {
    // Agent02 SM trigger IDs (UpdateFG / OTA state machine transitions)
    constexpr uint32_t STATE_IDX_ON_OFF    = 3000U;
    constexpr uint32_t STATE_IDX_ON_OTA    = 3001U;
    constexpr uint32_t STATE_IDX_OTA_OFF   = 3002U;
    constexpr uint32_t STATE_IDX_OFF_ON    = 3003U;

    // SM_CORE (Controller) trigger IDs from MachineManifest ARXML (Functionality_Type: Controller)
    // Trigger 1000: S_Startup -> S_Shutdown  (graceful shutdown)
    // Trigger 1001: S_Startup -> S_Restart   (system restart)
    // Trigger 1002: S_Startup -> S_ShutdownVrte (graceful Vrte termination)
    constexpr uint32_t CTRL_TRIG_STARTUP_TO_SHUTDOWN = 1000U;
    constexpr uint32_t CTRL_TRIG_STARTUP_TO_RESTART  = 1001U;
    constexpr uint32_t CTRL_TRIG_STARTUP_TO_OFF      = 1002U;

    // SM_CORE Controller state name strings as defined in MachineManifest ARXML.
    // Reading these states uses TriggerOut_Controller_StateMachine proxy (Notifier field).
    constexpr const char* CTRL_STATE_STARTUP         = "S_Startup";     // Controller active/running
    constexpr const char* CTRL_STATE_SHUTDOWN        = "S_Shutdown";    // Graceful shutdown
    constexpr const char* CTRL_STATE_OFF             = "S_Off";         // Powered off
    constexpr const char* CTRL_STATE_RESTART         = "S_Restart";     // Restart in progress
    constexpr const char* CTRL_STATE_RECOVERY        = "S_RecoveryMode";// Error recovery
    constexpr const char* CTRL_STATE_VERIFY          = "S_Verify";      // OTA verify
    constexpr const char* CTRL_STATE_SHUTDOWN_VRTE   = "S_ShutdownVrte";// Graceful Vrte Shutdown 

    // Agent02 / InstanceSpecifier paths (for SMS read/write and TriggerOut)
    constexpr const char* SMS_ID = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_SMM/RP_SMS_Agent_02";
    constexpr const char* TO_ID  = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_TOSM/RP_TriggerOut_Agent_02_StateMachine";
    // Controller InstanceSpecifier paths
    // RP_SMS_Controller           -> Controller proxy  (used for RequestState / writing transitions)
    // RP_TriggerOut_Controller_SM -> TriggerOut proxy  (used for Notifier field / reading current state)
    constexpr const char* CTRL_SMS_ID = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_SMM/RP_SMS_Controller";
    constexpr const char* CTRL_TO_ID  = "Exe_Diag_App/Exe_Diag_App_RootSwComponent/SwComponentPrototype_TOSM/RP_TriggerOut_Controller_StateMachine";
}

// ---------------------------------------------------------------------------
// AUTOSAR STM SM_CORE (Controller) state machine state enum.
// Maps the state string returned by the TriggerOut_Controller_StateMachine
// Notifier field to a typed enum for safe, readable comparisons.
// State names are sourced from MachineManifest ARXML (Functionality_Type: Controller).
// ---------------------------------------------------------------------------
/* PRQA S 2400 ++ */
enum class ControllerSmState : uint8_t {
    kUnknown        = 0U, // State not yet known (before first TriggerOut notification)
    kStartup        = 1U, // S_Startup: Controller is active and system is running
    kShutdown       = 2U, // S_Shutdown: Graceful shutdown in progress
    kOff            = 3U, // S_Off: Powered off
    kRestart        = 4U, // S_Restart: System restart in progress
    kRecovery       = 5U, // S_RecoveryMode: Error recovery active
    kVerify         = 6U, // S_Verify: OTA verification phase
    KShutdownVrte   = 7U, // S_ShutdownVrte: Graceful VRTE Termination in progress
};
/* PRQA S 2400 -- */

namespace SMConfig {
// Parse a TriggerOut state-result string into the typed ControllerSmState enum.
// Called after GetCurrentState() which reads via TriggerOut proxy (read path).
inline ControllerSmState ParseControllerSmState(const std::string& state_str)
{
    if (state_str.find(CTRL_STATE_STARTUP)        != std::string::npos) { return ControllerSmState::kStartup;      }
    if (state_str.find(CTRL_STATE_SHUTDOWN)       != std::string::npos) { return ControllerSmState::kShutdown;     }
    if (state_str.find(CTRL_STATE_OFF)            != std::string::npos) { return ControllerSmState::kOff;          }
    if (state_str.find(CTRL_STATE_RESTART)        != std::string::npos) { return ControllerSmState::kRestart;      }
    if (state_str.find(CTRL_STATE_RECOVERY)       != std::string::npos) { return ControllerSmState::kRecovery;     }
    if (state_str.find(CTRL_STATE_VERIFY)         != std::string::npos) { return ControllerSmState::kVerify;       }
    if (state_str.find(CTRL_STATE_SHUTDOWN_VRTE)  != std::string::npos) { return ControllerSmState::KShutdownVrte; }
    return ControllerSmState::kUnknown;
}
} // namespace SMConfig

// Event trigger state change
/* PRQA S 2400 ++ */
class SMManager {
public:

    static SMManager& Instance() {
        return s_agent_instance;
    }

    static SMManager& ControllerInstance() {
        return s_controller_instance;
    }

    void Initialize(const std::string& sms_id = SMConfig::SMS_ID,
                    const std::string& to_id = SMConfig::TO_ID,
                    const std::string& proxy_name = "DiagApp_SM_Mgr") {
    try
    {
        if (m_initialized.load())
        {
            return;
        }

        const std::lock_guard<std::mutex> lock(m_mutex);

        // [SM-MGR] Initializing State Machine Proxy...
        m_proxy = std::make_unique<StateMachineInOutProxy>(
                proxy_name,
                sms_id,
                to_id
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
        } else {
            // Connection failure is reflected by m_initialized=false.
        }
    }
    catch (const std::exception&)
    {
        m_initialized.store(false);
        m_proxy.reset();
    }
    catch (...)
    {
        m_initialized.store(false);
        m_proxy.reset();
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
        
        const bool success = m_proxy->setState(SMConfig::STATE_IDX_ON_OTA, std::chrono::seconds(5));
        
        if (!success) {
            //[SM-MGR] [DID 0x0458] Transition request FAILED.
            return "ERR_TRANSITION_FAILED";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        std::string currentState;
        bool inTransition{false};
        if (m_proxy->getState(currentState, inTransition)) {
            std::ignore = inTransition;
            //[SM-MGR] [DID 0x0458] Current State: %s\n", currentState.c_str()
            return currentState;
        }
        
        return "ERR_READ_STATE_FAILED";
    }

    // Register an event-driven callback on the TriggerOut Notifier field.
    // The callback fires exactly once per state change from the middleware
    // notification thread -- no polling required.
    // Call after Initialize() to ensure m_proxy is valid.
    void SetStateChangeCallback(const std::function<void(const std::string&, bool)>& callback) {
        try
        {
            const std::lock_guard<std::mutex> lock(m_mutex);
            if (m_proxy)
            {
                m_proxy->SetStateChangeCallback(callback);

                // The first TriggerOut notification may be emitted before callback
                // registration during startup. Replay one current-state snapshot so
                // startup-only transitions (kUnknown -> kStartup) are not missed.
                std::string state_snapshot{};
                bool in_transition_snapshot{false};
                if (m_proxy->getState(state_snapshot, in_transition_snapshot))
                {
                    callback(state_snapshot, in_transition_snapshot);
                }
            }
        }
        catch (const std::exception&)
        {
        }
        catch (...)
        {
            // Intentionally ignored to prevent exception propagation.
        }
    }

    // Request SM_CORE Controller to transition to shutdown via Controller proxy (write path).
    // AUTOSAR standard: RequestState is sent via StateMachineService (SMS) proxy.
    // Trigger 1002 initiates S_Startup -> S_ShutdownVrte per MachineManifest ARXML.
    std::string TriggerToOff() {
        const std::lock_guard<std::mutex> lock(m_mutex);

        if (!m_initialized.load() || !m_proxy) {
            return "ERR_NOT_READY";
        }
        // Send RequestState via SMS (Controller) proxy - this is the write path per AUTOSAR standard.
        const bool success = m_proxy->setState(
            SMConfig::CTRL_TRIG_STARTUP_TO_OFF,
            std::chrono::seconds(5));

        if (!success) {
            return "ERR_TRANSITION_FAILED";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        // Read back result via TriggerOut Controller proxy - this is the read path per AUTOSAR standard.
        std::string currentState;
        bool inTransition{false};
        if (m_proxy->getState(currentState, inTransition)) {
            std::ignore = inTransition;
            return currentState;
        }

        return "ERR_READ_STATE_FAILED";
    }

private:
    static SMManager s_agent_instance;
    static SMManager s_controller_instance;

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
/* PRQA S 2400 -- */

// for testing
using ElapsedSeconds = std::chrono::seconds::rep;

/* PRQA S 2400 ++ */
class StateMachineTester {
public:
    explicit StateMachineTester(StateMachineInOutProxy& proxy) : m_proxy{proxy} {}

    void RunCycle() {
        if (!m_proxy.isConnected()) {
            return;
        }

        const auto now = std::chrono::steady_clock::now();

        if (m_start_time == std::chrono::steady_clock::time_point{}) {
            m_start_time = now;
            //[SM-TEST] Logic Started. Timeline begins.
        }

        const ElapsedSeconds elapsed_sec =
            std::chrono::duration_cast<std::chrono::seconds>(now - m_start_time).count();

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
        }
    }

private:
    void PollState(ElapsedSeconds /* elapsed */) {
        std::string stateStr;
        bool inTransition = false;
        if (m_proxy.getState(stateStr, inTransition)) {
            std::ignore = inTransition;
            //[SM-POLL] T=%lds | State='%s' | InTransition=%s\n", 
                  // elapsed, stateStr.c_str(), inTransition ? "Yes" : "No");
        } else {
            //[SM-POLL] T=%lds | Failed to get state.\n", elapsed
        }
    }

    StateMachineInOutProxy& m_proxy;
    std::chrono::steady_clock::time_point m_start_time{};
    ElapsedSeconds m_last_print_sec{-1};
    bool m_step_1_done{false};
    bool m_step_2_done{false};
    bool m_step_3_done{false};
};
/* PRQA S 2400 -- */

inline SMManager SMManager::s_agent_instance{};
inline SMManager SMManager::s_controller_instance{};
#endif // SMMANAGER_HPP_INCLUDED
