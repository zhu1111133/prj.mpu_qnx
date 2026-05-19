#ifndef ARACOMUTILS_HPP_INCLUDED
#define ARACOMUTILS_HPP_INCLUDED

#include <ara/com/types.h>
#include <ara/core/result.h>
#include <ara/core/instance_specifier.h>

#include <memory>
#include <thread>
#include <condition_variable>
#include <mutex>
#include <functional>
#include <chrono>
//PRQA S 2023,2300,2427,2662,3242,3340,3722,3803,3840,3881,4117,4126,4287,5024,5188,5202,5204,5228,1213,1214,1041,1107,2000,2008,2009,3152 EOF
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

namespace aracomutils
{
namespace detail
{
constexpr std::chrono::milliseconds kAracomPollInterval{100};
constexpr std::size_t kAracomSubscribeRetries{50};
constexpr std::chrono::milliseconds kConnectWait{500};
constexpr std::chrono::milliseconds kNotifierDefaultTimeout{1000};
constexpr std::string_view kAracomLogPrefix{" AracomUtils: "};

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

template <typename... Args>
void LogStream(std::ostream& stream, std::string_view level, Args&&... args)
{
    std::ostringstream message;
    AppendToStream(message, std::forward<Args>(args)...);
    stream.put('[');
    stream.write(level.data(), static_cast<std::streamsize>(level.size()));
    stream.put(']');
    stream.write(kAracomLogPrefix.data(), static_cast<std::streamsize>(kAracomLogPrefix.size()));
    stream << message.str() << std::endl;
}

template <typename... Args>
void LogDebug(Args&&...)
{
}

template <typename... Args>
void LogInfo(Args&&... args)
{
    LogStream(std::cout, "INFO", std::forward<Args>(args)...);
}

template <typename... Args>
void LogWarn(Args&&... args)
{
    LogStream(std::cerr, "WARN", std::forward<Args>(args)...);
}

template <typename... Args>
void LogError(Args&&... args)
{
    LogStream(std::cerr, "ERROR", std::forward<Args>(args)...);
}

template <typename... Args>
void LogFatal(Args&&... args)
{
    LogStream(std::cerr, "FATAL", std::forward<Args>(args)...);
}

[[noreturn]] inline void ExitFailure()
{
    /* PRQA S 5024,5202 ++ */
    std::exit(EXIT_FAILURE);
    /* PRQA S 5024,5202 -- */
}
} // namespace detail

/// @brief Synchronously connect to a service.
/// Blocks until the service is found or timeout occurs (500ms per attempt internally).
template <class ProxyT, class SpecifierT = ara::com::InstanceIdentifier>
std::unique_ptr<ProxyT> ConnectSync(const SpecifierT& f_specifier)
{
    std::condition_variable condition;
    std::unique_ptr<ProxyT> ret;
    std::mutex              mut;
    bool                    isServiceFound = false;

    const auto handle = ProxyT::StartFindService(
        [&condition, &isServiceFound, &mut, &ret](const ara::com::ServiceHandleContainer<typename ProxyT::HandleType>& f_container,
                                                  ara::com::FindServiceHandle f_findServiceHandle) {
            std::ignore = f_findServiceHandle;
            if (f_container.empty())
            {
                detail::LogWarn("Expected to get one instance. Got 0.");
            }
            else
            {
                if (f_container.size() > 1)
                {
                    detail::LogWarn("Expected to get one instance. Got ",
                                    static_cast<unsigned long>(f_container.size()),
                                    ". Using the first one.");
                }

                std::unique_lock<std::mutex> lock(mut);
                if (!isServiceFound)
                {
                    ret.reset(new (std::nothrow) ProxyT(f_container[0]));
                    if (!ret)
                    {
                        detail::LogFatal("Out of memory while creating proxy.");
                        detail::ExitFailure();
                    }

                    isServiceFound = true;
                    lock.unlock();
                    condition.notify_all();
                }
            }
        },
        f_specifier);
    // Wait for service (timeout 500ms)
    {
        std::unique_lock<std::mutex> lock(mut);
        const bool isNotified =
            condition.wait_for(lock, detail::kConnectWait,
                       [&isServiceFound]() -> bool { return isServiceFound; });
        
        if (isNotified == false)
        {
            //QAC fix
        }
    }

    if (handle.HasValue())
    {
        ProxyT::StopFindService(handle.Value());
    }

    return ret;
}

/// @brief Connect with retries.
/// Tries ConnectSync up to f_noOfRetry times with 1s delay between attempts.
template <class ProxyT, class SpecifierT = ara::com::InstanceIdentifier>
std::unique_ptr<ProxyT> ConnectSync_WithRetries(const SpecifierT& f_specifier, uint32_t f_noOfRetry = 10)
{
    //detail::LogDebug("Attempting connection with retries.", f_noOfRetry);
    std::unique_ptr<ProxyT> proxy;
    
    while (true)
    {
        proxy = ConnectSync<ProxyT, SpecifierT>(f_specifier);
        if ((nullptr != proxy) || (0U == f_noOfRetry))
        {
            break;
        }

        //printf("[INFO] AracomUtils: Retrying connection... (%d attempts left)\n", f_noOfRetry - 1);
        f_noOfRetry--;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return proxy;
}

/// @brief Subscribe to an aracom object (Field or Event).
/// Waits for subscription state to become kSubscribed.
template <class T, typename DataT>
void Subscribe(T& f_obj, const std::function<void(const DataT&)>& f_callback, std::size_t f_maxSampleCount = 10)
{
    std::size_t noOfSubscriptionChecks {detail::kAracomSubscribeRetries};
    
    const auto subscribeResult = f_obj.Subscribe(f_maxSampleCount);
    if (!subscribeResult.HasValue())
    {
        const ara::core::ErrorCode ec = subscribeResult.Error();
        std::ignore = ec;
        //LOG_ERROR("Subscribe() error: %s [%lu]", ec.Message().data(), static_cast<unsigned long>(ec.SupportData()));
    }

    // Poll for subscription state
    while ((ara::com::SubscriptionState::kSubscribed != f_obj.GetSubscriptionState()) && (noOfSubscriptionChecks > 0U))
    {
        std::this_thread::sleep_for(detail::kAracomPollInterval);
        noOfSubscriptionChecks--;
    }

    if (0U == noOfSubscriptionChecks)
    {
        detail::LogError("Subscription timeout. Final state: ",
                         static_cast<uint8_t>(f_obj.GetSubscriptionState()));
        return; // Do not set handler if not subscribed
    }

    const auto sampleHandler = [f_callback](const ara::com::SamplePtr<DataT const>& f_sample) {
        if (f_sample && f_callback)
        {
            f_callback(*f_sample);
        }
    };

    // Set Receive Handler
    const auto setHandlerResult = f_obj.SetReceiveHandler([&f_obj, sampleHandler]() {
        std::ignore = f_obj.GetNewSamples(sampleHandler);
    });

    if (!setHandlerResult.HasValue())
    {
        const ara::core::ErrorCode ec = setHandlerResult.Error();
        std::ignore = ec;
        //LOG_ERROR("SetReceiveHandler() error: %s [%lu]", ec.Message().data(), static_cast<unsigned long>(ec.SupportData()));
    }
}

/// @brief Synchronously get Notifier value.
template <class T, typename NotifierT> 
/* PRQA S 4678,4287 ++ */
bool NotifierGet(const std::unique_ptr<T>& f_proxy, NotifierT& f_value)
{
    bool ret{false};
    if (!f_proxy)
    {
        detail::LogError("Invalid nullptr proxy.");
        return ret;
    }

    auto future = f_proxy->Notifier.Get();
    if (!future.valid())
    {
        detail::LogError("Invalid future response (not valid).");
        return ret;
    }
    
    future.wait();
    
    const auto result = future.GetResult(); 
    
    if (result.HasValue())
    {
        f_value = result.Value();
        ret     = true;
    }
    else
    {
        detail::LogError("Failed to get notifier state: ",
                         result.Error().Message().data());
    }

    return ret;
}
/* PRQA S 4678,4287 -- */
} // namespace aracomutils

#endif // ARACOMUTILS_HPP_INCLUDED
