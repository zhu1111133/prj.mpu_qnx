#ifndef TESTING_BT_UTILS_HPP
#define TESTING_BT_UTILS_HPP

#include "ara/com/types.h"
#include "impl_type_subscriptionstate.h"
#include "impl_type_testtype.h"
#include "pipc/utils/Semaphore.hpp"

#include "gtest/gtest.h"
#include <string>

using namespace std::chrono_literals;

/**
 * @brief Convert a subscription state to a string.
 *
 * @param subscriptionState The state as enum.
 * @return const char* The state as string.
 */
const char* ToString(SubscriptionState subscriptionState)
{
    static const char* strings[] = {"kSubscribed", "kNotSubscribed", "kSubscriptionPending", "UNKNOWN"};
    size_t idx                   = static_cast<size_t>(subscriptionState);
    idx                          = (idx < 3U) ? idx : 3U;
    return strings[idx];
}

template<typename OutputGetSubscriptionState>
ara::core::Future<OutputGetSubscriptionState> GetClientSubscriptionState(ara::com::SubscriptionState state)
{
    INFO_PRINTF("---------------------Method-GetSubscriptionState-------------------- \n");
    ara::core::Promise<OutputGetSubscriptionState> promise;
    OutputGetSubscriptionState result;
    result.state = static_cast<SubscriptionState>(state);
    promise.set_value(result);

    return promise.get_future();
}

template<typename proxyType, typename instanceType>
static proxyType* FindProxyInTime(instanceType instance, uint32_t secondsToWait = 50u)
{
    proxyType* res = nullptr;

    while (0 < secondsToWait)
    {
        auto serviceHandlesResult = proxyType::FindService(instance);
        if (!serviceHandlesResult.HasValue())
        {
            INFO_PRINTF("FindProxyInTime - Error for instance %s , error code: %d",
                        instance.ToString().data(),
                        serviceHandlesResult.Error());
            break;
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            // we found at least 1 service instance
            auto handle = serviceHandles.begin();
            INFO_PRINTF("FindProxyInTime - Found Instance %s from %lu items\n",
                        (*handle).GetInstanceId().ToString().data(),
                        serviceHandles.size());

            res = new proxyType(*handle);
            break;
        }
        else
        {
            // nothing found
            secondsToWait--;
            if (0 == secondsToWait)
            {
                // No counterpart discovered
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    }
    return res;
}

/**
 * @brief Find a service with the given instance id and return a proxy instance.
 *
 * If more than one service handle is available, returns a proxy instance with
 * the first handle.
 *
 * @tparam TProxy Type of the proxy.
 * @tparam TInstance Type of the instance id (do we need this?)
 * @param instance The instance id to look for.
 * @param secondsToWait How many seconds to wait until we time out.
 * @return std::unique_ptr<TProxy A pointer to the proxy, if found.
 */
template<typename TProxy, typename TInstance>
static std::unique_ptr<TProxy> GetProxy(TInstance instance, uint32_t secondsToWait = 50u)
{
    std::unique_ptr<TProxy> res;

    do
    {
        auto serviceHandlesResult = TProxy::FindService(instance);
        if (!serviceHandlesResult.HasValue())
        {
            EXPECT_TRUE(false) << "FindService call returned error " << serviceHandlesResult.Error();
            break;
        }
        auto serviceHandles = serviceHandlesResult.Value();
        // We found at least 1 service instance
        if (serviceHandles.size() > 0)
        {
            auto handle = serviceHandles.begin();
            INFO_PRINTF("FindProxyInTime - Found Instance %s from %lu items\n",
                        (*handle).GetInstanceId().ToString().data(),
                        serviceHandles.size());

            res.reset(new TProxy(*handle));
            break;
        }
        // Nothing found
        else
        {
            secondsToWait--;
            if (secondsToWait == 0)
            {
                // No counterpart discovered
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    } while (secondsToWait > 0);

    return res;
}

template<typename TProxy, typename TInstance>
static std::unique_ptr<TProxy> StartFindProxy(TInstance instance, uint32_t secondsToWait = 100u)
{
    std::unique_ptr<TProxy> res;
    pipc::utils::Semaphore sem{0, false};

    auto handle = TProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles, ara::com::FindServiceHandle) {
            INFO_PRINTF("StartFindProxy - Callback from StartFindService handles.size = %d \n", handles.size());
            if (handles.size() > 0)
            {
                res.reset(new TProxy(*handles.begin()));
                sem.post();
            }
        },
        instance);

    if (!handle.HasValue())
    {
        return nullptr;
    }
    sem.waitFor(std::chrono::seconds(secondsToWait));
    TProxy::StopFindService(handle.Value());
    return res;
}

template<typename proxyType, typename serviceController>
void OfferServiceLater(proxyType* serviceControllerProxyApp, serviceController svController, uint32_t secondsToWait)
{
    std::this_thread::sleep_for(std::chrono::seconds(secondsToWait));

    INFO_PRINTF("OfferServiceLater - OfferService\n");
    serviceControllerProxyApp->UpdateServiceDiscovery(svController);
}

template<typename eventType>
void waitForEventSubscription(eventType& event, size_t secondsToWait = 100u)
{
    size_t noOfSubscriptionChecks = 0u;
    size_t amountOfChecks         = secondsToWait * 10u;
    while ((noOfSubscriptionChecks < amountOfChecks)
           && (ara::com::SubscriptionState::kSubscribed != event.GetSubscriptionState()))
    {
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    ASSERT_LT(noOfSubscriptionChecks, amountOfChecks)
        << "Subscribtion failed, waited for " << secondsToWait << " seconds.";
}

template<typename eventType>
void waitForEventUnsubscription(eventType& event, size_t secondsToWait = 100u)
{
    size_t noOfSubscriptionChecks = 0u;
    size_t amountOfChecks         = secondsToWait * 10u;
    while ((noOfSubscriptionChecks < amountOfChecks)
           && (ara::com::SubscriptionState::kSubscribed == event.GetSubscriptionState()))
    {
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    ASSERT_LT(noOfSubscriptionChecks, amountOfChecks)
        << "Un-Subscribtion failed, waited for " << secondsToWait << " seconds.";
}

template<typename proxyType>
void waitForClientSubscription(proxyType* proxy_ref, std::string output)
{
    INFO_PRINTF("%s - Wait for successful subscription", output.c_str());
    uint32_t noOfSubscriptionChecks     = 0u;
    SubscriptionState subscriptionState = SubscriptionState::kNotSubscribed;
    do
    {
        auto future = proxy_ref->GetSubscriptionState();
        future.wait_for(std::chrono::seconds(10));
        ASSERT_TRUE(future.is_ready()) << "waitForClientSubscription: Method call GetSubscriptionState timed out.";
        auto result = future.GetResult();
        if (result.HasValue())
        {
            subscriptionState = result.Value().state;
            if (subscriptionState == SubscriptionState::kSubscribed)
            {
                break;
            }
        }
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    } while (noOfSubscriptionChecks < 50u);
    ASSERT_LT(noOfSubscriptionChecks, 50u)
        << "Expected to get kSubscribed, but client state is " << ToString(subscriptionState);
}

template<typename proxyType>
void waitForClientSubscriptionPending(proxyType* proxy_ref, std::string output)
{
    INFO_PRINTF("%s - Wait for successful subscription pending", output.c_str());
    uint32_t noOfSubscriptionChecks     = 0u;
    SubscriptionState subscriptionState = SubscriptionState::kNotSubscribed;
    do
    {
        auto future = proxy_ref->GetSubscriptionState();
        future.wait_for(std::chrono::seconds(10));
        ASSERT_TRUE(future.is_ready())
            << "waitForClientSubscriptionPending: Method call GetSubscriptionState timed out.";
        auto result = future.GetResult();
        if (result.HasValue())
        {
            subscriptionState = result.Value().state;
            if (subscriptionState == SubscriptionState::kSubscriptionPending)
            {
                break;
            }
        }
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    } while (noOfSubscriptionChecks < 50u);
    ASSERT_LT(noOfSubscriptionChecks, 50u)
        << "Expected to get kSubscriptionPending, but client state is " << ToString(subscriptionState);
}

template<typename proxyType>
void waitForClientSubscription(proxyType* proxy_ref, TestType type, std::string output)
{
    INFO_PRINTF("%s - Wait for successful subscription", output.c_str());
    SubscriptionState state         = SubscriptionState::kNotSubscribed;
    uint32_t noOfSubscriptionChecks = 0u;
    while (state != SubscriptionState::kSubscribed)
    {
        auto future = proxy_ref->GetSubscriptionState(type);
        future.wait_for(std::chrono::milliseconds(5000));
        if (future.is_ready())
        {
            auto result = future.get();
            state       = result.state;
        }
        else
        {
            ASSERT_TRUE(false);
        }
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 30u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

template<typename proxyType>
std::shared_ptr<proxyType> AsyncFindProxyInTime(ara::com::InstanceIdentifier instanceID,
                                                ara::com::FindServiceHandle& f_handle,
                                                uint32_t secondsToWait = 50u)
{
    std::shared_ptr<proxyType> res;
    std::condition_variable cond;

    auto f_handle_result = proxyType::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename proxyType::HandleType> handles, ara::com::FindServiceHandle) {
            INFO_PRINTF("AsyncFindProxyInTime - Callback from StartFindService handles.size = %d \n", handles.size());

            if (handles.size() > 0)
            {
                for (auto it = handles.begin(); it != handles.end(); ++it)
                {
                    ara::com::InstanceIdentifier id("65535");
                    if (it->GetInstanceId() == instanceID || id == instanceID)
                    {
                        if (!res)
                        {
                            res = std::make_shared<proxyType>(*it);
                        }
                        break;
                    }
                }

                if (!res)
                {
                    INFO_PRINTF("AsyncFindProxyInTime - Did not find Service with instance ID : %s \n",
                                instanceID.ToString().data());
                }
                else
                {
                    if (secondsToWait > 0)
                    {
                        cond.notify_one();
                    }
                }
            }
        },
        instanceID);

    if (f_handle_result.HasValue())
    {
        f_handle = f_handle_result.Value();
    }

    std::mutex mtx;
    std::unique_lock<std::mutex> guard(mtx);
    if (cond.wait_for(guard, std::chrono::seconds(secondsToWait)) == std::cv_status::timeout)
    {
        INFO_PRINTF("AsyncFindProxyInTime - Timeout(%d secs) on finding Service with instance ID : %s\n",
                    secondsToWait,
                    instanceID.ToString().data());
    }

    return res;
}

/**
 * \brief Generalized function, which fills iterable integer data sequentially.
 *
 * This function works with all types of unsigned & signed integers, the fill pattern starts from 0 and is in ascending
 * order.
 *
 * Example uint8: 0,1,2...255,0,1,2...
 * Example sint8: 0,1,2...,127,-128,-127,...
 * And so on.
 */
template<typename T>
void FillIterableIntegerData(T& data)
{
    size_t i = 0U;
    for (auto& element : data)
    {
        element = static_cast<typename std::remove_reference<decltype(element)>::type>(i);
        i++;
    }
}

template<typename eventType>
void fillEventData(eventType& data)
{
    for (size_t i = 0u, end = data->Data.size(); i < end; i++)
    {
        data->Data[i] = static_cast<uint8_t>(i % 255);
    }
}

/*

TODO: These functions write out of bounds and need to be replaced or removed!

template<typename eventType>
void fillEventData16(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<uint16_t>(i % 65535);
    }
    INFO_PRINTF("Send data size of: %d", sizeof(data->Data));
}

template<typename eventType>
void fillEventData32(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<uint32_t>(i % 4294967295);
    }
}

template<typename eventType>
void fillEventData64(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<uint64_t>(i % 18446744073709551615U);
    }
}

template<typename eventType>
void fillEventDataInt8(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<int8_t>(127);
    }
    INFO_PRINTF("Send data size of: %d", sizeof(data->Data));
}

template<typename eventType>
void fillEventDataInt16(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<int16_t>(1000);
    }
}

template<typename eventType>
void fillEventDataInt32(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<int32_t>(1000);
    }
}

template<typename eventType>
void fillEventDataInt64(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<int64_t>(1000);
    }
}

template<typename eventType>
void fillEventDataFloat(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<float>(3.14159265f);
    }
}

template<typename eventType>
void fillEventDataDouble(eventType& data)
{
    for (uint32_t i = 0u, end = sizeof(data->Data); i < end; i++)
    {
        data->Data[i] = static_cast<double>(3.14159265);
    }
}
*/

template<typename eventType>
void fillEventDataVector(eventType& data, std::string type)
{
    if (type.compare("Uint8"))
    {
        for (uint32_t i = 0u, end = data->Data.size(); i < end; i++)
        {
            data->Data.at(i) = static_cast<uint8_t>(100);
        }
    }
    else if (type.compare("Uint16"))
    {
        for (uint32_t i = 0u, end = data->Data.size(); i < end; i++)
        {
            data->Data.at(i) = static_cast<uint16_t>(100);
        }
    }
    else if (type.compare("Int8"))
    {
        for (uint32_t i = 0u, end = data->Data.size(); i < end; i++)
        {
            data->Data.at(i) = static_cast<int8_t>(100);
        }
    }
    else if (type.compare("Int16"))
    {
        for (uint32_t i = 0u, end = data->Data.size(); i < end; i++)
        {
            data->Data.at(i) = static_cast<int16_t>(100);
        }
    }
    INFO_PRINTF("Send data size of: %d", data->Data.size());
    for (uint32_t i = 0u; i < 10; i++)
    {
        INFO_PRINTF("%d", data->Data.at(i));
    }
}

template<typename eventType>
void checkEventPayloadVector(eventType& data, std::string type)
{
    auto tempSize = data.Data.size();

    if (type.compare("Uint8"))
    {
        uint8_t temp = 0;
        for (uint32_t i = 0; i < tempSize; i++)
        {
            temp              = data.Data.at(i);
            uint8_t testValue = static_cast<uint8_t>(100);
            EXPECT_EQ(temp, testValue);
        }
    }
    else if (type.compare("Uint16"))
    {
        uint16_t temp = 0;
        for (uint32_t i = 0; i < tempSize; i++)
        {
            temp               = data.Data.at(i);
            uint16_t testValue = static_cast<uint16_t>(100);
            EXPECT_EQ(temp, testValue);
        }
    }
    else if (type.compare("Int8"))
    {
        int8_t temp = 0;
        for (uint32_t i = 0; i < tempSize; i++)
        {
            temp             = data.Data.at(i);
            int8_t testValue = static_cast<int8_t>(100);
            EXPECT_EQ(temp, testValue);
        }
    }
    else if (type.compare("Int16"))
    {
        int16_t temp = 0;
        for (uint32_t i = 0; i < tempSize; i++)
        {
            temp              = data.Data.at(i);
            int16_t testValue = static_cast<int16_t>(100);
            EXPECT_EQ(temp, testValue);
        }
    }
}

template<typename eventType>
void checkEventPayload(eventType& data, bool isInverted)
{
    for (auto& sample : data)
    {
        INFO_PRINTF("Proxy - Event Received %d \n", sample->Data[0]);

        for (uint32_t i = 0u, end = sizeof(sample->Data); i < end; i++)
        {
            uint8_t tmp = 0;
            if (isInverted == true)
            {
                tmp = static_cast<uint8_t>(~(i % 255U));
            }
            else
            {
                tmp = static_cast<uint8_t>(255U);
            }
            ASSERT_EQ(tmp, sample->Data[i]);
        }
    }
}

template<typename fieldType>
void checkFieldPayload(fieldType& data, bool isInverted)
{
    for (auto& sample : data)
    {
        INFO_PRINTF("Proxy - Field Received %d \n", sample->m_value[0]);
        for (uint32_t i = 0u, end = sizeof(sample->m_value) / sizeof(sample->m_value[0]); i < end; i++)
        {
            uint32_t val = (i % 255U);
            uint8_t tmp  = (isInverted != false) ? static_cast<uint8_t>(~val) : static_cast<uint8_t>(val);
            ASSERT_EQ(tmp, sample->m_value[i]);
        }
    }
}

#endif
