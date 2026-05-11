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
//PRQA S 5188,2300,3722,5024,5204,1213,1214,2008,3881,2000,2009,4117,3803,5228,3152,4117,1107,1041,4126,3242,5202 EOF
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

constexpr std::chrono::milliseconds c_aracomPollInterval{100}; // 100ms poll interval
constexpr size_t c_aracomSubcribeRetries{50};                  // Max retries for subscription (5s total)
constexpr std::chrono::milliseconds c_connectWait{500};
constexpr std::chrono::milliseconds c_notifierDefaultTimeout{1000};

namespace aracomutils
{
template <typename... Args>
void LogStream(std::ostream& stream, const char* level, Args&&... args)
{
    std::ostringstream message;
    (message << ... << std::forward<Args>(args));
    stream << '[' << level << "] AracomUtils: " << message.str() << std::endl;
}
} // namespace aracomutils

#define LOG_DEBUG(...) do { /* Debug disabled */ } while(0)
#define LOG_INFO(...)  aracomutils::LogStream(std::cout, "INFO", ##__VA_ARGS__)
#define LOG_WARN(...)  aracomutils::LogStream(std::cerr, "WARN", ##__VA_ARGS__)
#define LOG_ERROR(...) aracomutils::LogStream(std::cerr, "ERROR", ##__VA_ARGS__)
#define LOG_FATAL(...) aracomutils::LogStream(std::cerr, "FATAL", ##__VA_ARGS__)

/// @brief Synchronously connect to a service.
/// Blocks until the service is found or timeout occurs (500ms per attempt internally).
template <class ProxyT, class SpecifierT = ara::com::InstanceIdentifier>
std::unique_ptr<ProxyT> ConnectSync(SpecifierT f_specifier)
{
    std::condition_variable condition;
    std::unique_ptr<ProxyT> ret;
    std::mutex              mut;
    bool                    isServiceFound = false;

    const auto handle = ProxyT::StartFindService(
        [&condition, &isServiceFound, &mut, &ret](ara::com::ServiceHandleContainer<typename ProxyT::HandleType> f_container, ara::com::FindServiceHandle) {  //PRQA S 2442, 2888
            if (f_container.empty())
            {
                LOG_WARN("Expected to get one instance. Got 0.");
            }
            else
            {
                if (f_container.size() > 1)
                {
                    LOG_WARN("Expected to get one instance. Got ",
                             static_cast<unsigned long>(f_container.size()),
                             ". Using the first one.");
                }

                std::unique_lock<std::mutex> lock(mut);
                if (!isServiceFound)
                {
                    ret.reset(new (std::nothrow) ProxyT(f_container[0]));
                    if (!ret)
                    {
                        LOG_FATAL("Out of memory while creating proxy.");
                        /* PRQA S 2983 ++ */  // suppress exit warning
                        std::exit(EXIT_FAILURE);
                        /* PRQA S 2983 -- */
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
            condition.wait_for(lock, c_connectWait,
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
std::unique_ptr<ProxyT> ConnectSync_WithRetries(SpecifierT f_specifier, uint32_t f_noOfRetry = 10)
{
    //LOG_DEBUG("Attempting connection with %d retries...", f_noOfRetry);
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
void Subscribe(T& f_obj, std::function<void(const DataT&)> f_callback, std::size_t f_maxSampleCount = 10)
{
    size_t noOfSubscriptionChecks {c_aracomSubcribeRetries};
    
    const auto subscribeResult = f_obj.Subscribe(f_maxSampleCount);
    if (!subscribeResult.HasValue())
    {
        const ara::core::ErrorCode ec = subscribeResult.Error();
        //LOG_ERROR("Subscribe() error: %s [%lu]", ec.Message().data(), static_cast<unsigned long>(ec.SupportData()));
    }

    // Poll for subscription state
    while ((ara::com::SubscriptionState::kSubscribed != f_obj.GetSubscriptionState()) && (noOfSubscriptionChecks > 0U))
    {
        std::this_thread::sleep_for(c_aracomPollInterval);
        noOfSubscriptionChecks--;
    }

    if (0U == noOfSubscriptionChecks)
    {
        LOG_ERROR("Subscription timeout. Final state: ",
                  static_cast<uint8_t>(f_obj.GetSubscriptionState()));
        return; // Do not set handler if not subscribed
    }

    // Set Receive Handler
    const auto setHandlerResult = f_obj.SetReceiveHandler([f_callback, &f_obj]() {
        f_obj.GetNewSamples([f_callback](ara::com::SamplePtr<DataT const> f_sample) {
            if (f_sample && f_callback)
            {
                f_callback(*f_sample);
            }
        });
    });

    if (!setHandlerResult.HasValue())
    {
        const ara::core::ErrorCode ec = setHandlerResult.Error();
        //LOG_ERROR("SetReceiveHandler() error: %s [%lu]", ec.Message().data(), static_cast<unsigned long>(ec.SupportData()));
    }
}

//PRQA S 4678, 4283, 4287, 3080, 3224 ++
/// @brief Synchronously get Notifier value.
template <class T, typename NotifierT> 
bool NotifierGet(std::unique_ptr<T>& f_proxy, NotifierT& f_value)
{
    bool ret{false};
    if (!f_proxy)
    {
        LOG_ERROR("Invalid nullptr proxy.");
        return ret;
    }

    auto future = f_proxy->Notifier.Get();
    if (!future.valid())
    {
        LOG_ERROR("Invalid future response (not valid).");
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
        LOG_ERROR("Failed to get notifier state: ",
                  result.Error().Message().data());
    }

    return ret;
}
//PRQA S 4678, 4283, 4287, 3080, 3224 --
#endif // ARACOMUTILS_HPP_INCLUDED
