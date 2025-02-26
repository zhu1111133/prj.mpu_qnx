//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      aracomutils.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef ARACOMUTILS_HPP_INCLUDED
#define ARACOMUTILS_HPP_INCLUDED

#include "constants.hpp"
#include "logging.hpp"

#include <ara/com/types.h>

#include <memory>
#include <thread>

/// @brief Synchronously connect to a service and return the proxy object.
///
/// Will call FindService() until the connection was established.
///
/// @tparam ProxyT              Proxy type
/// @tparam SpecifierT          Specifier|Identifier type
///
/// @param f_specifier          Instance specifier or instance identifier
/// @return                     Proxy object
template <class ProxyT, class SpecifierT = ara::com::InstanceIdentifier>
std::unique_ptr<ProxyT> ConnectSync(SpecifierT f_specifier)
{
    std::condition_variable condition;
    std::unique_ptr<ProxyT> ret;
    std::mutex              mut;
    bool                    isServiceFound = false;

    auto handle = ProxyT::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename ProxyT::HandleType> f_container, ara::com::FindServiceHandle) {
            if (f_container.empty())
            {
                LOG_ERROR() << "Expected to get one instance. Got " << f_container.size();
            }
            else
            {
                if (f_container.size() > 1)
                {
                    LOG_WARN() << "Expected to get one instance. Got " << f_container.size();
                }

                std::unique_lock<std::mutex> lock(mut);
                if (false == isServiceFound)
                {
                    ret.reset(new (std::nothrow) ProxyT(f_container[0]));

                    if (!ret)
                    {
                        LOG_FATAL() << "out of memory";
                        std::exit(EXIT_FAILURE);
                    }

                    LOG_INFO() << "Connected to " << quote(f_container[0].ToString().data());

                    isServiceFound = true;
                    lock.unlock();
                    condition.notify_all();
                }
            }
        },
        f_specifier);

    // wait for service
    std::unique_lock<std::mutex> lock(mut);
    condition.wait_for(lock, std::chrono::milliseconds(500) ,[&] { return isServiceFound; });
    if (handle.HasValue())
    {
        ProxyT::StopFindService(handle.Value());
    }

    return ret;
}


/// @brief Synchronously connect to a service and return the proxy object.
///
/// Try to call ConnectSync() with given retries until the connection was established.
///
/// @tparam ProxyT              Proxy type
/// @tparam SpecifierT          Specifier|Identifier type
///
/// @param f_specifier          Instance specifier or instance identifier
/// @param f_noOfRetry          Maximum number of retries given by user.
/// @return                     Proxy object
template <class ProxyT, class SpecifierT = ara::com::InstanceIdentifier>
std::unique_ptr<ProxyT> ConnectSync_WithRetries(SpecifierT f_specifier, uint f_noOfRetry = 10)
{
    LOG_DEBUG();
    std::unique_ptr<ProxyT> proxy;
    while (nullptr == (proxy = ConnectSync<ProxyT, SpecifierT>(f_specifier)) && (f_noOfRetry > 0))
    {
        f_noOfRetry--;
    }

    return proxy;
}

/// @brief Subscribe to an aracom object.
///
/// Provided objects have to implement Subscribe(), SetReceiveHandler(), and GetNewSamples().
/// eg. ara::com::ProxyField
///     ara::com::ProxyEvent
///
/// @tparam T                   Object type
/// @tparam DataT               Type of the data provided in the subscribable object.
///
/// @param f_proxy              Proxy object
/// @param f_callback           Callback to be called whenever the service updates the "Notifier" field.
/// @param f_maxSampleCount     Max sample count
template <class T, typename DataT>
void Subscribe(T& f_obj, std::function<void(const DataT&)> f_callback, std::size_t f_maxSampleCount = 10)
{
    size_t noOfSubscriptionChecks {c_aracomSubcribeRetries};
    auto subscribeResult = f_obj.Subscribe(f_maxSampleCount);

    if (false == subscribeResult.HasValue())
    {
        ara::core::ErrorCode ec = subscribeResult.Error();
        LOG_ERROR() << "Subscribe() error: " << ec.Message() << "[" << ec.SupportData() << "]";
    }

    // @todo: Check if this polling can be removed.
    while ((ara::com::SubscriptionState::kSubscribed != f_obj.GetSubscriptionState()) && (noOfSubscriptionChecks > 0U))
    {
        std::this_thread::sleep_for(c_aracomPollInterval);
        noOfSubscriptionChecks--;
    }

    if (0U == noOfSubscriptionChecks)
    {
        LOG_ERROR() << "Current subscription state is not kSubscribed, but " << static_cast<uint8_t>(f_obj.GetSubscriptionState());
    }

    auto setHandlerResult = f_obj.SetReceiveHandler([f_callback, &f_obj]() {
        f_obj.GetNewSamples([f_callback](ara::com::SamplePtr<DataT const> f_sample) {
            if (f_sample && f_callback)
            {
                f_callback(*f_sample);
            }
        });
    });

    if (false == setHandlerResult.HasValue())
    {
        ara::core::ErrorCode ec = setHandlerResult.Error();
        LOG_ERROR() << "SetReceiveHandler() error: " << ec.Message() << "[" << ec.SupportData() << "]";
    }
}

/// @brief Synchronously request the content of the "Notifier" field of a TriggerOut interface.
///
/// @tparam T                   Proxy type
/// @tparam NotifierT           TriggerOut field "Notifier" type
///
/// @param f_proxy              Proxy object
/// @param f_value              Output parameter containing the current output of the "Notifier" field.
///                             Undefined, when this function returns false.
/// @return                     true on success
template <class T, typename NotifierT> bool NotifierGet(std::unique_ptr<T>& f_proxy, NotifierT& f_value)
{
    bool ret{false};

    if (f_proxy)
    {
        auto future = f_proxy->Notifier.Get();
        // Have to check valid before calling wait to avoid exception
        if (!future.valid())
        {
            LOG_ERROR() << "Invalid future response";
            return ret;
        }

        future.wait();
        auto result = future.GetResult();
        if (result.HasValue())
        {
            f_value = result.Value();
            ret     = true;
        }
        else
        {
            LOG_ERROR() << "Failed to get notifier state: " << result.Error().Message();
        }
    }
    else
    {
        LOG_ERROR() << "Invalid nullptr proxy.";
    }

    return ret;
}

#endif  // ARACOMUTILS_HPP_INCLUDED
