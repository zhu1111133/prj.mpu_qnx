#include "statemachineinoutproxy.hpp"
//PRQA S 2427,4678,4101,3080,3902,5228,3124,4623,4053 EOF
// PRQA S 5188 ++ # Required for QNX printf / vprintf logging
#include <cstdio>
#include <cstdarg>
// PRQA S 5188 --

#include <string>

namespace
{
// Helper constants (TU-local)
constexpr const char* kTrueString  = "true";
constexpr const char* kFalseString = "false";

// Helper: Safe StringView to std::string conversion
std::string StringViewToString(const ara::core::StringView sv)
{
    if ((sv.data() == nullptr) || (sv.size() == 0U))
    {
        return std::string("<EMPTY>");
    }
    return std::string(sv.data(), sv.size());
}

// PRQA S 3160,5148,4919,3080,3902,3124,5228,4632 EOF
// PRQA S 2012 ++ # Variadic logging required for formatted diagnostics output
void LogInfo(const std::string& name, const char* fmt, ...)
{
    va_list args{};
    va_start(args, fmt);
    (void)printf("[INFO] %s: ", name.c_str());
    (void)vprintf(fmt, args);
    (void)printf("\n");
    va_end(args);
}

void LogError(const std::string& name, const char* fmt, ...)
{
    va_list args{};
    va_start(args, fmt);
    (void)fprintf(stderr, "[ERROR] %s: ", name.c_str());
    (void)vfprintf(stderr, fmt, args);
    (void)fprintf(stderr, "\n");
    va_end(args);
}

void LogWarn(const std::string& name, const char* fmt, ...)
{
    va_list args{};
    va_start(args, fmt);
    (void)fprintf(stderr, "[WARN] %s: ", name.c_str());
    (void)vfprintf(stderr, fmt, args);
    (void)fprintf(stderr, "\n");
    va_end(args);
}
// PRQA S 2012 --
} // anonymous namespace
// =======================
// StateMachineInOutProxy
// =======================

StateMachineInOutProxy::StateMachineInOutProxy(const std::string& f_name,
                                               const std::string& f_smsID,
                                               const std::string& f_toID)
    : m_smsProxy{nullptr}
    , m_toProxy{nullptr}
    , m_name(f_name)
    , m_isConnected{false}
    , m_stateChangeCallback{}
{
    LogInfo(m_name, "Initializing STM Proxy...");

    const auto smsSpec = ara::core::InstanceSpecifier::Create(f_smsID);
    if (!smsSpec.HasValue())
    {
        LogError(m_name,
                 "Failed to create SMS InstanceSpecifier: %s",
                 StringViewToString(smsSpec.Error().Message()).c_str());
        return;
    }

    LogInfo(m_name, "Connecting to SMS (%s)...", f_smsID.c_str());

    m_smsProxy = ConnectSync_WithRetries<smsProxy_t>(*smsSpec);
    if (!m_smsProxy)
    {
        LogError(m_name, "Failed to connect to SMS after retries.");
        return;
    }

    const auto toSpec = ara::core::InstanceSpecifier::Create(f_toID);
    if (!toSpec.HasValue())
    {
        LogError(m_name,
                 "Failed to create TO InstanceSpecifier: %s",
                 StringViewToString(toSpec.Error().Message()).c_str());
        return;
    }

    LogInfo(m_name, "Connecting to TriggerOut (%s)...", f_toID.c_str());

    m_toProxy = ConnectSync_WithRetries<tOutProxy_t>(*toSpec);
    if (!m_toProxy)
    {
        LogError(m_name, "Failed to connect to TriggerOut after retries.");
        return;
    }

    try
    {
        Subscribe<ara::sm::proxy::fields::Notifier,
                  ara::sm::StateMachineStateType>(
            m_toProxy->Notifier,
            [this](const ara::sm::StateMachineStateType& value)
            {
                const std::string currentState =
                    StringViewToString(value.StateMachineStateResult);

                const bool inTransition =
                    (value.SMError ==
                     ara::sm::StateMachineStateErrorSet::kInTransition);

                (void)printf("[INFO] %s: <NOTIFIER> State: %s | InTransition: %s\n",
                             m_name.c_str(),
                             currentState.c_str(),
                             inTransition ? kTrueString : kFalseString);

                // Invoke the registered state-change callback (event-driven).
                // This fires exactly once per state change from the middleware
                // notification thread - no polling required.
                if (m_stateChangeCallback)
                {
                    m_stateChangeCallback(currentState, inTransition);
                }
            });

        m_isConnected = true;
        LogInfo(m_name, "Initialization Complete.");
    }
    catch (const std::exception& e)
    {
        LogError(m_name,
                 "Exception during subscription: %s",
                 e.what());
    }
}

StateMachineInOutProxy::~StateMachineInOutProxy()
{
    LogInfo(m_name, "Destroying...");
    if (m_toProxy)
    {
        try
        {
            m_toProxy->Notifier.Unsubscribe();
        }
        catch (...)
        {
            // Destructor must not throw
        }
    }
}

bool StateMachineInOutProxy::setState(uint32_t f_targetState,
                                      std::chrono::milliseconds timeout) const
{
    if (!m_isConnected || !m_smsProxy)
    {
        LogError(m_name, "Cannot setState: Not connected.");
        return false;
    }

    LogInfo(m_name, "Requesting State Index: %u", f_targetState);

    auto futureResult = m_smsProxy->RequestState(f_targetState);
    const auto status = futureResult.wait_for(timeout);

    if (status == ara::core::future_status::ready)
    {
        try
        {
            const auto result = futureResult.get();
            const uint32_t errorCode =
                static_cast<uint32_t>(result.stmerror);

            if (errorCode == 0U)
            {
                LogInfo(m_name,
                        "RequestState(%u) SUCCESS.",
                        f_targetState);
                return true;
            }

            LogWarn(m_name,
                    "RequestState(%u) returned Error Code: %u",
                    f_targetState,
                    errorCode);
        }
        catch (const std::exception& e)
        {
            LogError(m_name,
                     "Exception getting result: %s",
                     e.what());
        }
    }
    else
    {
        LogError(m_name,
                 "RequestState(%u) TIMEOUT after %lld ms",
                 f_targetState,
                 static_cast<long long>(timeout.count()));
    }

    return false;
}

void StateMachineInOutProxy::SetStateChangeCallback(
    const std::function<void(const std::string&, bool)>& callback)
{
    m_stateChangeCallback = callback;
}

//PRQA S 4287, 3242, 1041 ++
bool StateMachineInOutProxy::getState(std::string& out_state,
                                      bool& out_inTransition)
{
    /* Read to satisfy QAC */
    (void)out_state;
    (void)out_inTransition;

    if (!m_isConnected || !m_toProxy)
    {
        LogError(m_name, "Cannot getState: Not connected.");
        return false;
    }

    ara::sm::StateMachineStateType currentState{};
    if (NotifierGet(m_toProxy, currentState))
    {
        out_state =
            StringViewToString(currentState.StateMachineStateResult);

        out_inTransition =
            (currentState.SMError ==
             ara::sm::StateMachineStateErrorSet::kInTransition);

        return true;
    }

    LogError(m_name, "Failed to retrieve state from Notifier.");
    return false;
}
//PRQA S 4287, 3242, 1041 --