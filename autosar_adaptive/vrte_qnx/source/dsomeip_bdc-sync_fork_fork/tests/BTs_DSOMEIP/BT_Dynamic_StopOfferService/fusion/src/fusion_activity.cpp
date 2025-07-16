//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "fusion_activity.h"

#include <cassert>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
using namespace std::chrono_literals;
#include <thread>
using std::this_thread::sleep_for;

#include "client_sock_utils.h"

#include <ara/log/sync.h>

#define FLUSH(log_obj, args) \
    {                        \
        log_obj args;        \
        log_obj.Flush();     \
        ara::log::Sync();    \
    }

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000; // loop interval

static std::unique_ptr<sock_utils::ClientSock> control_channel; // sync / control channel

enum class TestState : char
{
    SUBSCRIBING_TO_EVENTS         = '0',
    SUBSCRIBED_TO_EVENTS          = '1',
    RECEIVING_EVENTS              = '2',
    SEND_GET_SET_AFTER_STOPOFFER  = '3',
    SEND_GET_SET_AFTER_OFFER      = '4',
    WAIT_FOR_FINISHING            = '5',
    ERROR                         = 'x'
};

template<typename T>
constexpr auto to_char(T test_state) -> typename std::underlying_type_t<T>
{
    return static_cast<typename std::underlying_type_t<T>>(test_state);
}

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix), m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);

    // Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_proxy)
    {
        m_proxy->UpdateRate.Unsubscribe();
        m_proxy->FrontObjectDistance.Unsubscribe();
        m_proxy->brakeEvent.Unsubscribe();
        m_proxy->parkingBrakeEvent.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}

void FusionActivity::updateRateSubscription()
{
    if (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
    {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        // m_proxy->UpdateRate.SetReceiveHandler([this]() {
        //    FusionActivity::updateRateReceived();
        //});

        m_proxy->UpdateRate.Subscribe(1);
    }
}

void FusionActivity::frontObjectDistanceSubscription()
{
    if (m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
    {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        // m_proxy->FrontObjectDistance.SetReceiveHandler([this]() {
        //    FusionActivity::frontObjectDistanceReceived();
        //});

        // subscribe to event
        m_proxy->FrontObjectDistance.Subscribe(1);
    }
}

void FusionActivity::fieldGetter(bool errorExpected)
{
    // Use Getter to get the Field value.
    auto resultUpdateRate = m_proxy->UpdateRate.Get();
    auto futureStatus     = resultUpdateRate.wait_for(std::chrono::milliseconds(1000));
    if (futureStatus == ara::core::future_status::kReady)
    {
        auto result = resultUpdateRate.GetResult();
        if (result.HasValue()) {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate is ")
                                << result.Value();
            if (errorExpected) {
                std::string errorMessage{"Expected error in field getter but got value!"};
                m_pLogger->LogFatal() << errorMessage << " Terminating.";
                constexpr char msg = to_char(TestState::ERROR);
                control_channel->send_message(&msg, 1);
                throw std::logic_error(errorMessage);
            }
        } else {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate returned error: ")
                                 << result.Error().Message();
            if (!errorExpected) {
                m_pLogger->LogFatal() << "Unxpected error in field getter! Terminating.";
                constexpr char msg = to_char(TestState::ERROR);
                control_channel->send_message(&msg, 1);
                throw result.Error();
            }
        }
    }
    else
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultUpdateRate is not ready");
    }
}

void FusionActivity::fieldSetter(bool errorExpected)
{
    // Use Setter to reset the Field value.
    auto resultUpdateRate = m_proxy->UpdateRate.Set(0);
    auto futureStatus     = resultUpdateRate.wait_for(std::chrono::milliseconds(1000));
    if (futureStatus == ara::core::future_status::kReady)
    {
        auto result = resultUpdateRate.GetResult();
        if (result.HasValue()) {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" setter Current Update Rate is ")
                                << result.Value();
            if (errorExpected) {
                std::string errorMessage{"Expected error in field setter but got value!"};
                m_pLogger->LogFatal() << errorMessage << " Terminating.";
                constexpr char msg = to_char(TestState::ERROR);
                control_channel->send_message(&msg, 1);
                throw std::logic_error(errorMessage);
            }
        } else {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" setter Current Update Rate returned error: ")
                                 << result.Error().Message();
            if (!errorExpected) {
                m_pLogger->LogFatal() << "Unxpected error in field setter! Terminating.";
                constexpr char msg = to_char(TestState::ERROR);
                control_channel->send_message(&msg, 1);
                throw result.Error();
            }
        }
    }
    else
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("setter resultUpdateRate is not ready");
    }
}

void FusionActivity::act()
{
    static TestState state{TestState::SUBSCRIBING_TO_EVENTS};

    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act ") << m_act_count;

    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        if (nullptr == m_proxy)
        {
            return;
        }

        switch (state)
        {
        case TestState::SUBSCRIBING_TO_EVENTS:
        {
            if (m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
            {
                constexpr char msg = to_char(TestState::SUBSCRIBED_TO_EVENTS);
                control_channel->send_message(&msg, 1);
                state = TestState::SUBSCRIBED_TO_EVENTS;
                return;
            }
            if (m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
            {
                // m_proxy got initialized via callback.

                // subscribe to event
                m_proxy->brakeEvent.Subscribe(3);
            }

            if (m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
            {
                // Register event receive callback
                m_proxy->parkingBrakeEvent.SetReceiveHandler([this]() { FusionActivity::parkingBrakeEventReceived(); });

                // subscribe to event
                m_proxy->parkingBrakeEvent.Subscribe(1);
            }
            // Subscribe to Update Rate Field.
            this->updateRateSubscription();

            // Subscribe to Front Object Distance Field.
            this->frontObjectDistanceSubscription();
        }
        break;
        case TestState::SUBSCRIBED_TO_EVENTS:
        {
            char reply[1];
            control_channel->get_message(&reply[0], 1);
            if (reply[0] != to_char(TestState::RECEIVING_EVENTS))
            {
                throw std::invalid_argument("Wrong test state received from peer");
            }
            state = TestState::RECEIVING_EVENTS;
        }
        break;
        case TestState::RECEIVING_EVENTS:
        {
            if (m_proxy->brakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kNotSubscribed)
            {
                ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

                ara::core::Result<std::size_t> freeSample = m_proxy->brakeEvent.GetFreeSampleCount();
                if (freeSample.HasValue())
                {
                    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("BrakeEvent: FreeSample: ")
                                         << freeSample.Value();
                }
                else
                {
                    m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("! HasValue()");
                }

                m_proxy->brakeEvent.GetNewSamples(
                    [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                        if (f.Get() != nullptr)
                        {
                            if (!f->active)
                            {
                                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                            }
                            else
                            {
                                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                            }
                            aubist::com_app::types::ByteArray l_dataVector = f->objectVector;
                            if (!l_dataVector.empty())
                            {
                                logMsg << m_logPrefix.c_str() << std::string("data: ");

                                for (auto b : l_dataVector)
                                {
                                    logMsg << +b << std::string(" ");
                                }
                                logMsg.Flush();
                            }
                        }
                    },
                    3);

                freeSample = m_proxy->brakeEvent.GetFreeSampleCount();
                if (freeSample.HasValue())
                {
                    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
                }
                else
                {
                    m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("! HasValue()");
                }

                constexpr char msg = to_char(TestState::RECEIVING_EVENTS);
                control_channel->send_message(&msg, 1);
                state = TestState::SEND_GET_SET_AFTER_STOPOFFER;
            }
        }
        break;
        case TestState::SEND_GET_SET_AFTER_STOPOFFER:
        {
            // Wait for StopOffer Service
            if (m_is_service_active)
            {
                return;
            }
            // true means expect errors instead of values.
            fieldGetter(true);
            fieldSetter(true);
            state = TestState::SEND_GET_SET_AFTER_OFFER;
            // A request is stored in the buffer of APP COM when a client calls Get or Set but it has not received
            // OfferService, and the request is sent when it has received OfferService. So, this prevents sending Get or
            // Set by clearing the buffer to delete proxy.
            m_proxy            = nullptr;
            constexpr char msg = to_char(TestState::SEND_GET_SET_AFTER_OFFER);
            control_channel->send_message(&msg, 1);
        }
        break;
        case TestState::SEND_GET_SET_AFTER_OFFER:
        {
            // Send requests
            if (!m_is_service_active)
            {
                return;
            }

            fieldGetter();
            fieldSetter();
            state = TestState::WAIT_FOR_FINISHING;
        }
        break;
        case TestState::WAIT_FOR_FINISHING:
        {
            // Wait for pytest to end
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Waiting for pytest...");
        }
        break;
        case TestState::ERROR:
        {
            auto errorMessage = std::string("Unexpected error state received from test_fusion.py!");
            m_pLogger->LogFatal() << m_logPrefix.c_str() << errorMessage;
            throw std::logic_error(errorMessage);
        }
        break;
        }
    }
    m_act_count++;
} // namespace fusion
} // namespace fusion
