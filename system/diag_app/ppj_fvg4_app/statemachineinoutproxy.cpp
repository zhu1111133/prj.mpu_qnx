#include "statemachineinoutproxy.hpp"
#include <cstdio>
#include <cstring>

// Helper constants
static constexpr char c_trueString[] = "true";
static constexpr char c_falseString[] = "false";

// Helper: Safe StringView to std::string conversion
static inline std::string StringViewToString(ara::core::StringView sv) {
    if (sv.data() == nullptr || sv.size() == 0) {
        return std::string("<EMPTY>");
    }
    return std::string(sv.data(), sv.size());
}

// Internal Logging Helpers (to keep code clean)
static void LogInfo(const std::string& name, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[INFO] %s: ", name.c_str());
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

static void LogError(const std::string& name, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "[ERROR] %s: ", name.c_str());
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    va_end(args);
}

static void LogWarn(const std::string& name, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "[WARN] %s: ", name.c_str());
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    va_end(args);
}

StateMachineInOutProxy::StateMachineInOutProxy(const std::string& f_name, 
                                               const std::string& f_smsID, 
                                               const std::string& f_toID)
    : m_name(f_name), m_isConnected(false)
{
    LogInfo(m_name, "Initializing STM Proxy...");

    // 1. Create SMS InstanceSpecifier
    auto smsSpec = ara::core::InstanceSpecifier::Create(f_smsID);
    if (!smsSpec.HasValue()) {
        LogError(m_name, "Failed to create SMS InstanceSpecifier: %s", 
                 StringViewToString(smsSpec.Error().Message()).c_str());
        return;
    }
    LogInfo(m_name, "Connecting to SMS (%s)...", f_smsID.c_str());
    
    // 2. Connect to StateMachineService
    m_smsProxy = ConnectSync_WithRetries<smsProxy_t>(*smsSpec);
    if (!m_smsProxy) {
        LogError(m_name, "Failed to connect to SMS after retries.");
        return;
    }

    // 3. Create TriggerOut InstanceSpecifier
    auto toSpec = ara::core::InstanceSpecifier::Create(f_toID);
    if (!toSpec.HasValue()) {
        LogError(m_name, "Failed to create TO InstanceSpecifier: %s", 
                 StringViewToString(toSpec.Error().Message()).c_str());
        return;
    }
    LogInfo(m_name, "Connecting to TriggerOut (%s)...", f_toID.c_str());
    
    // 4. Connect to TriggerOut Service
    m_toProxy = ConnectSync_WithRetries<tOutProxy_t>(*toSpec);
    if (!m_toProxy) {
        LogError(m_name, "Failed to connect to TriggerOut after retries.");
        return;
    }

    // 5. Subscribe to Notifier
    try {
        Subscribe<ara::sm::proxy::fields::Notifier, ara::sm::StateMachineStateType>(
            m_toProxy->Notifier, 
            [this](const ara::sm::StateMachineStateType& value) {
                std::string currentState = StringViewToString(value.StateMachineStateResult);
                bool inTransition = (value.SMError == ara::sm::StateMachineStateErrorSet::kInTransition);
                
                printf("[INFO] %s: <NOTIFIER> State: %s | InTransition: %s\n", 
                       m_name.c_str(), 
                       currentState.c_str(), 
                       inTransition ? c_trueString : c_falseString);
            });
        
        m_isConnected = true;
        LogInfo(m_name, "Initialization Complete.");
    } catch (const std::exception& e) {
        LogError(m_name, "Exception during subscription: %s", e.what());
    }
}

StateMachineInOutProxy::~StateMachineInOutProxy() {
    LogInfo(m_name, "Destroying...");
    if (m_toProxy) {
        try { 
            m_toProxy->Notifier.Unsubscribe(); 
        } catch (...) {
            // Ignore unsubscribe errors in destructor
        }
    }
}

bool StateMachineInOutProxy::setState(uint32_t f_targetState, std::chrono::milliseconds timeout) {
    if (!m_isConnected || !m_smsProxy) {
        LogError(m_name, "Cannot setState: Not connected.");
        return false;
    }

    LogInfo(m_name, "Requesting State Index: %u", f_targetState);
    
    auto futureResult = m_smsProxy->RequestState(f_targetState);
    auto status = futureResult.wait_for(timeout);

    if (status == ara::core::future_status::ready) {
        try {
            auto result = futureResult.get();
            // Assuming 'stmerror' is the field name in the result struct
            uint32_t errorCode = static_cast<uint32_t>(result.stmerror); 
            
            if (errorCode == 0) {
                LogInfo(m_name, "RequestState(%u) SUCCESS.", f_targetState);
                return true;
            } else {
                LogWarn(m_name, "RequestState(%u) returned Error Code: %u", f_targetState, errorCode);
                return false;
            }
        } catch (const std::exception& e) {
            LogError(m_name, "Exception getting result: %s", e.what());
            return false;
        }
    } else {
        LogError(m_name, "RequestState(%u) TIMEOUT after %lld ms", 
                 f_targetState, static_cast<long long>(timeout.count()));
        return false;
    }
}

bool StateMachineInOutProxy::getState(std::string& out_state, bool& out_inTransition) {
    if (!m_isConnected || !m_toProxy) {
        LogError(m_name, "Cannot getState: Not connected.");
        return false;
    }

    ara::sm::StateMachineStateType currentState{};
    if (NotifierGet(m_toProxy, currentState)) {
        out_state = StringViewToString(currentState.StateMachineStateResult);
        out_inTransition = (currentState.SMError == ara::sm::StateMachineStateErrorSet::kInTransition);
        return true;
    }
    
    LogError(m_name, "Failed to retrieve state from Notifier.");
    return false;
}