#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/servicecontrol_proxy.h"
#include "aubist/com_app/testmultiserviceinstance_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif
namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START_CLIENT = 'C',
    START_SERVER = 'S',
    SEND_OFFER_CONTROL = '1',
    SEND_FIND = '2',
    SEND_SUBSCRIBE = '3',
    SEND_EVENT = '4',
    RECEIVED_EVENT = '5',
    SEND_OFFER_CONTROL2 = '6',
    SEND_FIND2 = '7',
    SEND_SUBSCRIBE2 = '8',
    SEND_EVENT2 = '9',
    EXIT_CLIENT = 'X',
    EXIT_SERVER = 'E'
};


/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity
{
public:
    FusionActivity(ara::core::String logPrefix);

    /*!
     *  \brief Initializes fusion activity.
     *
     *  Initializes fusion activity. This is called during initialization of the runtime.
     */
    void init();

    /*!
     *  \brief deInitializes fusion activity.
     *
     *  deInitializes fusion activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs fusion activity.
     *
     *  Executable unit triggered to perform fusion activity.
     */
    void act();

    void updateJudgeVal();

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::ServiceControlProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        ara::com::InstanceIdentifier instanceId,
        std::shared_ptr<aubist::com_app::proxy::ServiceControlProxy>& m_proxy)
    {
        for (auto it : handles)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                                 << std::string(" is available");
        }
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (handles.empty())
        {
            if (m_proxy != nullptr)
            {
                m_proxy.reset();
                m_proxy = nullptr;
            }
        }
        else
        {
            if (nullptr == m_proxy)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    if (static_cast<std::uint32_t>(instanceId.getInstanceId()) ==  static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId()))
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::ServiceControlProxy>(it);
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance:")
                            << it.GetInstanceId().ToString();
                    }
                }
            }
        }
    }

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback2(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::TestMultiServiceInstanceProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        ara::com::InstanceIdentifier instanceId,
        std::shared_ptr<aubist::com_app::proxy::TestMultiServiceInstanceProxy>& m_proxy)
    {
        for (auto it : handles)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                                 << std::string(" is available");
        }
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (handles.empty())
        {
            if (m_proxy != nullptr)
            {
                m_proxy.reset();
                m_proxy = nullptr;
            }
        }
        else
        {
            if (nullptr == m_proxy)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    if (static_cast<std::uint32_t>(instanceId.getInstanceId()) ==  static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId()))
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::TestMultiServiceInstanceProxy>(it);
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance:")
                            << it.GetInstanceId().ToString();
                        if(m_proxy == m_TestMultiServiceInstancePrimaryProxy)
                            control_channel->send_message(TestCommand::SEND_FIND);
                        else
                            control_channel->send_message(TestCommand::SEND_FIND2);
                    }
                }
            }
        }
    }

    // Description : Function to call OfferServiceControl and to verify the future instance
    // Arguments :
    //     proxy : The pointer of ServiceControlProxy instance
    //     instance_name : The name of the instance
    // Return : void
    void CallOfferServiceControl(std::shared_ptr<aubist::com_app::proxy::ServiceControlProxy> proxy,
                                 std::string instance_name)
    {
        if (proxy == nullptr)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << instance_name.c_str() << std::string(" is invalid");
            return;
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("InstanceName:") << instance_name.c_str()
                             << std::string(" - OfferServiceControl");

        auto future = proxy->OfferServiceControl();
        future.wait_for(std::chrono::milliseconds(5000));
        if (!future.is_ready())
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("OfferServiceControl proxy error")
                                  << instance_name.c_str();
        }
    }

    // Description : Function to call SendEventControl and to verify the future instance
    // Arguments :
    //     proxy : The pointer of ServiceControlProxy instance
    //     instance_name : The name of the instance
    //     value : The value for SendEventControl
    // Return : void
    void CallSendEventControl(std::shared_ptr<aubist::com_app::proxy::ServiceControlProxy> proxy,
                              std::string instance_name,
                              uint8_t value)
    {
        if (proxy == nullptr)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << instance_name.c_str() << std::string(" is invalid");
            return;
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("InstanceName: ") << instance_name.c_str()
                             << std::string(" - SendEventControl value: ") << value;

        auto future = proxy->SendEventControl(value);
        future.wait_for(std::chrono::milliseconds(5000));
        if (!future.is_ready())
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("SendEventControl proxy error")
                                  << instance_name.c_str();
        }
    }

    /*!
     * Subscribe to Event1.
     */
    void Event1Subscription(std::shared_ptr<aubist::com_app::proxy::TestMultiServiceInstanceProxy> proxy,
                            std::string instance_name)
    {
        if (proxy == nullptr)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << instance_name.c_str() << std::string(" is invalid");
            return;
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("InstanceName: ") << instance_name.c_str()
                             << std::string(" - Event1Subscription");

        auto subscriptionState = proxy->Event1.GetSubscriptionState();
        if (subscriptionState != ara::com::SubscriptionState::kSubscribed)
        {
            // m_proxy got initialized via callback.
            ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
            proxy->Event1.Subscribe(1);

            WaitForEventSubscription(proxy->Event1);
        }
        else
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("proxy->Event1.GetSubscriptionState():")
                                  << (int)subscriptionState;
        }
    }

    template<typename eventType>
    void WaitForEventSubscription(eventType& event, size_t secondsToWait = 100u)
    {
        size_t noOfSubscriptionChecks = 0u;
        size_t amountOfChecks         = secondsToWait * 10u;
        while ((noOfSubscriptionChecks < amountOfChecks)
               && (ara::com::SubscriptionState::kSubscribed != event.GetSubscriptionState()))
        {
            noOfSubscriptionChecks++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("noOfSubscriptionChecks:")
                                 << noOfSubscriptionChecks;
        }
        if (noOfSubscriptionChecks == amountOfChecks)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Subscribtion failed, waited for ")
                                  << secondsToWait << " seconds.";
        }
    }

    // Description : Function to check that the received data are as expected for each event.
    // Arguments :
    //     event_ref : The reference to instance of event class to GetNewSamples
    //     event_name : The name of event class
    //     val : The value expected to be received via the event class
    // Return : void
    void CheckReceivedData(ara::com::ProxyEvent<uint8_t>& event_ref, std::string event_name, uint8_t val)
    {
        bool isDataReceived = false;
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("TestMultiServiceInstanceProxy ")
                             << event_name.c_str() << std::string(" - CheckReceivedData");

        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;
        auto result = event_ref.GetNewSamples([&](ara::com::SamplePtr<uint8_t const>
                                                      sample) { samples_data_msg.push_back(std::move(sample)); },
                                              1);

        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("result.HasValue") << result.HasValue()
                             << std::string(" : result.Value") << result.Value();

        if (((int)result.HasValue() > 0) && ((int)result.Value() > 0))
        {
            for (auto& l_sample : samples_data_msg)
            {
                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string(" - ReceivedData ") << *l_sample;
                if (val != *l_sample)
                {
                    m_pLogger->LogError() << m_logPrefix.c_str() << std::string("ReceiveData is unmatched");
                }
                else
                {
                    isDataReceived = true;
                }
            }
        }
        else
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Receive Fail");
        }
        samples_data_msg.clear();
        control_channel->send_message(isDataReceived ? TestCommand::RECEIVED_EVENT : TestCommand::EXIT_CLIENT);
    }
    bool shouldQuit() const {return this->quit;}

protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::ServiceControlProxy> m_ServiceControllerPrimaryProxy   = nullptr;
    std::shared_ptr<aubist::com_app::proxy::ServiceControlProxy> m_ServiceControllerSecondaryProxy = nullptr;
    std::shared_ptr<aubist::com_app::proxy::TestMultiServiceInstanceProxy> m_TestMultiServiceInstancePrimaryProxy
        = nullptr;
    std::shared_ptr<aubist::com_app::proxy::TestMultiServiceInstanceProxy> m_TestMultiServiceInstanceSecondaryProxy
        = nullptr;
    std::mutex m_proxy_mutex;
    std::uint32_t m_act_count;

    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_ServiceControllerPrimaryHandle;
    ara::com::FindServiceHandle m_ServiceControllerSecondaryHandle;
    ara::com::FindServiceHandle m_TestMultiServiceInstancePrimaryHandle;
    ara::com::FindServiceHandle m_TestMultiServiceInstanceSecondaryHandle;
};
} // namespace fusion
