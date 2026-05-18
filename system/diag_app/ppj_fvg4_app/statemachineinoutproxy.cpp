#include "statemachineinoutproxy.hpp"
//PRQA S 2023,2427,3340,3803,3840,4101,4126,4211,4287,4623,4678,3080,4053 EOF

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

namespace
{
// Helper constants (TU-local)
constexpr const char* kTrueString  = "true";
constexpr const char* kFalseString = "false";
constexpr std::string_view kLogSeparator{"] "};
constexpr std::string_view kLogValueSeparator{": "};
using TimeoutCountType = long long;

inline void AppendToStream(std::ostringstream&)
{
}

template <std::size_t N>
void AppendOneToStream(std::ostringstream& stream, const char (&arg)[N])
{
    stream.write(arg, static_cast<std::streamsize>(N - 1U)); // PRQA S 3840 #Deviation Record MPC4_001.md
}

template <typename Arg>
void AppendOneToStream(std::ostringstream& stream, Arg&& arg)
{
    stream << std::forward<Arg>(arg);
}

template <typename... Args>
void AppendToStream(std::ostringstream& stream, Args&&... args)
{
    using StreamAppender = int[];
    static_cast<void>(StreamAppender{0, ((static_cast<void>(AppendOneToStream(stream, std::forward<Args>(args))), 0))...});
}

// Helper: Safe StringView to std::string conversion
std::string StringViewToString(const ara::core::StringView sv)
{
    if ((sv.data() == nullptr) || (sv.size() == 0U))
    {
        return std::string("<EMPTY>");
    }
    return std::string(sv.data(), sv.size());
}

template <typename... Args>
void LogStream(std::ostream& stream,
               std::string_view level,
               const std::string& name,
               Args&&... args)
{
    std::ostringstream message;
    AppendToStream(message, std::forward<Args>(args)...);
    stream.put('[');
    stream.write(level.data(), static_cast<std::streamsize>(level.size()));
    stream.write(kLogSeparator.data(), static_cast<std::streamsize>(kLogSeparator.size()));
    stream << name;
    stream.write(kLogValueSeparator.data(), static_cast<std::streamsize>(kLogValueSeparator.size()));
    stream << message.str() << '\n';
}

template <typename... Args>
void LogInfo(const std::string& name, Args&&... args)
{
    LogStream(std::cout, "INFO", name, std::forward<Args>(args)...);
}

template <typename... Args>
void LogError(const std::string& name, Args&&... args)
{
    LogStream(std::cerr, "ERROR", name, std::forward<Args>(args)...);
}

template <typename... Args>
void LogWarn(const std::string& name, Args&&... args)
{
    LogStream(std::cerr, "WARN", name, std::forward<Args>(args)...);
}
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
                 "Failed to create SMS InstanceSpecifier: ",
                 StringViewToString(smsSpec.Error().Message()));
        return;
    }

    LogInfo(m_name, "Connecting to SMS (", f_smsID, ")...");

    m_smsProxy = aracomutils::ConnectSync_WithRetries<smsProxy_t>(*smsSpec);
    if (!m_smsProxy)
    {
        LogError(m_name, "Failed to connect to SMS after retries.");
        return;
    }

    const auto toSpec = ara::core::InstanceSpecifier::Create(f_toID);
    if (!toSpec.HasValue())
    {
        LogError(m_name,
                 "Failed to create TO InstanceSpecifier: ",
                 StringViewToString(toSpec.Error().Message()));
        return;
    }

    LogInfo(m_name, "Connecting to TriggerOut (", f_toID, ")...");

    m_toProxy = aracomutils::ConnectSync_WithRetries<tOutProxy_t>(*toSpec);
    if (!m_toProxy)
    {
        LogError(m_name, "Failed to connect to TriggerOut after retries.");
        return;
    }

    try
    {
        aracomutils::Subscribe<ara::sm::proxy::fields::Notifier,
                         ara::sm::StateMachineStateType>(
            m_toProxy->Notifier,
            [this](const ara::sm::StateMachineStateType& value)
            {
                const std::string currentState =
                    StringViewToString(value.StateMachineStateResult);

                const bool inTransition =
                    (value.SMError ==
                     ara::sm::StateMachineStateErrorSet::kInTransition);

                LogInfo(m_name,
                        "<NOTIFIER> State: ",
                        currentState,
                        " | InTransition: ",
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
                 "Exception during subscription: ",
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

    LogInfo(m_name, "Requesting State Index: ", f_targetState);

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
                LogInfo(m_name, "RequestState(", f_targetState, ") SUCCESS.");
                return true;
            }

            LogWarn(m_name,
                    "RequestState(",
                    f_targetState,
                    ") returned Error Code: ",
                    errorCode);
        }
        catch (const std::exception& e)
        {
            LogError(m_name,
                     "Exception getting result: ",
                     e.what());
        }
    }
    else
    {
        LogError(m_name,
                 "RequestState(",
                 f_targetState,
                 ") TIMEOUT after ",
                 static_cast<TimeoutCountType>(timeout.count()),
                 " ms");
    }

    return false;
}

void StateMachineInOutProxy::SetStateChangeCallback(
    const std::function<void(const std::string&, bool)>& callback)
{
    m_stateChangeCallback = callback;
}

//PRQA S 4678, 4287, 3242, 1041 ++
bool StateMachineInOutProxy::getState(std::string& out_state,
                                      bool& out_inTransition)
{
    if (!m_isConnected || !m_toProxy)
    {
        LogError(m_name, "Cannot getState: Not connected.");
        return false;
    }

    ara::sm::StateMachineStateType currentState{};
    if (aracomutils::NotifierGet(m_toProxy, currentState))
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
