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

    bool                         isServideFound = false;
    std::unique_lock<std::mutex> lock(mut);
    auto                         handle = ProxyT::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename ProxyT::HandleType> f_container,
            ara::com::FindServiceHandle                                   f_handle) {
            // ignore not used f_handle parameter to avoid compiler warning
            std::ignore = f_handle;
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

                ret.reset(new (std::nothrow) ProxyT(f_container[0]));

                if (!ret)
                {
                    LOG_FATAL() << "out of memory";
                    std::exit(EXIT_FAILURE);
                }

                isServideFound = true;
                LOG_INFO() << "Connected to " << quote(f_container[0].ToString().data());
            }

            std::unique_lock<std::mutex> lock(mut);
            lock.unlock();
            condition.notify_all();
        },
        f_specifier);
    condition.wait(lock, [&] { return isServideFound; });

    return ret;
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
void Subscribe(T& f_obj, std::function<void(const DataT&)> f_callback, std::size_t f_maxSampleCount = 1)
{
    f_obj.Subscribe(f_maxSampleCount);

    // @todo: Check if this polling can be removed.
    while (ara::com::SubscriptionState::kSubscribed != f_obj.GetSubscriptionState())
    {
        std::this_thread::sleep_for(c_aracomPollInterval);
    }

    f_obj.SetReceiveHandler([f_callback, &f_obj]() {
        f_obj.GetNewSamples([f_callback](ara::com::SamplePtr<DataT const> f_sample) {
            if (f_sample && f_callback)
            {
                f_callback(*f_sample);
            }
        });
    });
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
