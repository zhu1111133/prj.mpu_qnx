#include "fusion_activity.h"

#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>

static uint8_t primaryValue   = 1;
static uint8_t secondaryValue = 2;
std::atomic<std::uint32_t> m_judge_val{0};

enum class SequenceStep : uint8_t
{
    CALL_OFFERSERVICECONTROL_PRIMARY,   // Call OfferServiceControl
    CALL_FINDSERVICE_PRIMARY,           // Call FindService
    CALL_SUBSCRIBE_PRIMARY,             // Call Subscribe
    CALL_SENDEVENTCONTROL_PRIMARY,      // Call SendEventControl
    CHECK_RECEIVEDATA_PRIMARY,          // Check ReceivedData
    CALL_OFFERSERVICECONTROL_SECONDARY, // Call OfferServiceControl
    CALL_FINDSERVICE_SECONDARY,         // Call FindService
    CALL_SUBSCRIBE_SECONDARY,           // Call Subscribe
    CALL_SENDEVENTCONTROL_SECONDARY,    // Call SendEventControl
    CHECK_RECEIVEDATA_SECONDARY,        // Check ReceivedData
    END
};
std::atomic<SequenceStep> seq_step(SequenceStep::CALL_OFFERSERVICECONTROL_PRIMARY);

namespace fusion
{
ara::core::Future<aubist::com_app::OutputHelper> fusionImpl::Helper(const uint32_t)
{
    // m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("fusionImpl::methodExecuteHelper"); uncomment log for debugging
    struct aubist::com_app::OutputHelper output;

    auto judge_val = m_judge_val.load(std::memory_order_acquire);
    if (judge_val == 1)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Test Failed");
    }
    output.outParam = judge_val;

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputHelper> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;

    ara::com::InstanceIdentifier l_instance("20");
    m_skeleton.reset(new fusionImpl(l_instance));
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Enable StartFindService
    ara::com::InstanceIdentifier IServiceControllerPrimaryInstance("1");
    ara::com::InstanceIdentifier IServiceControllerSecondaryInstance("401");

    // ServiceControllerPrimaryProxy
    auto serviceHandlesResult = aubist::com_app::proxy::ServiceControlProxy::StartFindService(
        [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::ServiceControlProxy::HandleType> handles,
            ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles),
                                                        handle,
                                                        IServiceControllerPrimaryInstance,
                                                        m_ServiceControllerPrimaryProxy);
        },
        IServiceControllerPrimaryInstance);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
    }
    else
    {
        m_ServiceControllerPrimaryHandle = serviceHandlesResult.Value();
    }
    // ServiceControllerSecondaryProxy
    auto serviceHandlesResult2 = aubist::com_app::proxy::ServiceControlProxy::StartFindService(
        [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::ServiceControlProxy::HandleType> handles,
            ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles),
                                                        handle,
                                                        IServiceControllerSecondaryInstance,
                                                        m_ServiceControllerSecondaryProxy);
        },
        IServiceControllerSecondaryInstance);

    if (!serviceHandlesResult2.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult2.Error();
    }
    else
    {
        m_ServiceControllerSecondaryHandle = serviceHandlesResult2.Value();
    }
    // Send FusionHelperSkeleton of Offering Service.
    m_skeleton->OfferService();
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_TestMultiServiceInstancePrimaryProxy)
    {
        m_TestMultiServiceInstancePrimaryProxy->Event1.Unsubscribe();
    }
    if (nullptr != m_TestMultiServiceInstanceSecondaryProxy)
    {
        m_TestMultiServiceInstanceSecondaryProxy->Event1.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::ServiceControlProxy::StopFindService(this->m_ServiceControllerPrimaryHandle);
    aubist::com_app::proxy::ServiceControlProxy::StopFindService(this->m_ServiceControllerSecondaryHandle);
    aubist::com_app::proxy::TestMultiServiceInstanceProxy::StopFindService(
        this->m_TestMultiServiceInstancePrimaryHandle);
    aubist::com_app::proxy::TestMultiServiceInstanceProxy::StopFindService(
        this->m_TestMultiServiceInstanceSecondaryHandle);

    if (nullptr != m_skeleton)
    {
        m_skeleton.reset(nullptr);
    }
}

void FusionActivity::updateJudgeVal()
{
    if (m_judge_val_sub == 2)
    {
        m_judge_val.store(2, std::memory_order_release); // Success
    }
    else if (m_judge_val_sub == 1)
    {
        m_judge_val.store(1, std::memory_order_release); // Fail
    }
    else
    {
        m_judge_val.store(0, std::memory_order_release); // Not end of Test
    }
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act ") << m_act_count;

    switch (seq_step)
    {
    case SequenceStep::CALL_OFFERSERVICECONTROL_PRIMARY:
        if ((m_ServiceControllerPrimaryProxy == nullptr) && (m_act_count < 5))
        {
            // Wait for creating proxy in serviceAvailabilityCallback()
            break;
        }
        // Call OfferServiceControl by ServiceControllerPrimaryProxy
        CallOfferServiceControl(m_ServiceControllerPrimaryProxy, "ServiceControllerPrimaryProxy");

        seq_step = SequenceStep::CALL_FINDSERVICE_PRIMARY;
        break;

    case SequenceStep::CALL_FINDSERVICE_PRIMARY:
    {
        // Call FindService by TestMultiServiceInstancePrimaryInstance
        ara::com::InstanceIdentifier ITestMultiServiceInstancePrimaryInstance("2");
        auto serviceHandlesResult = aubist::com_app::proxy::TestMultiServiceInstanceProxy::StartFindService(
            [&](ara::com::ServiceHandleContainer<aubist::com_app::proxy::TestMultiServiceInstanceProxy::HandleType>
                    handles,
                ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback2(std::move(handles),
                                                             handle,
                                                             ITestMultiServiceInstancePrimaryInstance,
                                                             m_TestMultiServiceInstancePrimaryProxy);
            },
            ITestMultiServiceInstancePrimaryInstance);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
            m_judge_val_sub = 1;
        }
        else
        {
            m_TestMultiServiceInstancePrimaryHandle = serviceHandlesResult.Value();
        }
        seq_step = SequenceStep::CALL_SUBSCRIBE_PRIMARY;
        break;
    }

    case SequenceStep::CALL_SUBSCRIBE_PRIMARY:
        // Call Subscribe by TestMultiServiceInstancePrimaryProxy
        Event1Subscription(m_TestMultiServiceInstancePrimaryProxy, "TestMultiServiceInstancePrimaryProxy");

        seq_step = SequenceStep::CALL_SENDEVENTCONTROL_PRIMARY;
        break;

    case SequenceStep::CALL_SENDEVENTCONTROL_PRIMARY:
        // Call SendEventControl by ServiceControllerPrimaryProxy
        CallSendEventControl(m_ServiceControllerPrimaryProxy, "ServiceControllerPrimaryProxy", primaryValue);

        seq_step = SequenceStep::CHECK_RECEIVEDATA_PRIMARY;
        break;

    case SequenceStep::CHECK_RECEIVEDATA_PRIMARY:
        // Check ReceivedData by TestMultiServiceInstancePrimaryProxy
        CheckReceivedData(m_TestMultiServiceInstancePrimaryProxy->Event1, "PrimaryProxy Event1", primaryValue);

        seq_step = SequenceStep::CALL_OFFERSERVICECONTROL_SECONDARY;
        break;

    case SequenceStep::CALL_OFFERSERVICECONTROL_SECONDARY:
        // Call OfferServiceControl by ServiceControllerSecondaryProxy
        CallOfferServiceControl(m_ServiceControllerSecondaryProxy, "ServiceControllerSecondaryProxy");

        seq_step = SequenceStep::CALL_FINDSERVICE_SECONDARY;
        break;

    case SequenceStep::CALL_FINDSERVICE_SECONDARY:
    {
        // Call FindService by TestMultiServiceInstanceSecondaryInstance
        ara::com::InstanceIdentifier ITestMultiServiceInstanceSecondaryInstance("402");
        auto serviceHandlesResult = aubist::com_app::proxy::TestMultiServiceInstanceProxy::StartFindService(
            [&](ara::com::ServiceHandleContainer<aubist::com_app::proxy::TestMultiServiceInstanceProxy::HandleType>
                    handles,
                ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback2(std::move(handles),
                                                             handle,
                                                             ITestMultiServiceInstanceSecondaryInstance,
                                                             m_TestMultiServiceInstanceSecondaryProxy);
            },
            ITestMultiServiceInstanceSecondaryInstance);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
            m_judge_val_sub = 1;
        }
        else
        {
            m_TestMultiServiceInstanceSecondaryHandle = serviceHandlesResult.Value();
        }
        seq_step = SequenceStep::CALL_SUBSCRIBE_SECONDARY;
        break;
    }

    case SequenceStep::CALL_SUBSCRIBE_SECONDARY:
        // Call Subscribe by TestMultiServiceInstanceSecondaryProxy
        Event1Subscription(m_TestMultiServiceInstanceSecondaryProxy, "TestMultiServiceInstanceSecondaryProxy");

        seq_step = SequenceStep::CALL_SENDEVENTCONTROL_SECONDARY;
        break;

    case SequenceStep::CALL_SENDEVENTCONTROL_SECONDARY:
        // Call SendEventControl by ServiceControllerSecondaryProxy
        CallSendEventControl(m_ServiceControllerSecondaryProxy, "ServiceControllerSecondaryProxy", secondaryValue);

        seq_step = SequenceStep::CHECK_RECEIVEDATA_SECONDARY;
        break;

    case SequenceStep::CHECK_RECEIVEDATA_SECONDARY:
        // Check ReceivedData by TestMultiServiceInstanceSecondaryProxy
        CheckReceivedData(m_TestMultiServiceInstanceSecondaryProxy->Event1, "SecondaryProxy Event1", secondaryValue);

        seq_step = SequenceStep::END;
        break;

    case SequenceStep::END:
    default:
        // End of Test
        if (m_judge_val_sub == 0)
        {
            m_judge_val_sub = 2;
        }
        break;
    }

    updateJudgeVal();

    m_act_count++;
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace fusion
