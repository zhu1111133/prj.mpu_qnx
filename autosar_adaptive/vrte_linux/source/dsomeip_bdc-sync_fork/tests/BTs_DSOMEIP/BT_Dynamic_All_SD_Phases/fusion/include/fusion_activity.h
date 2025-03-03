/* //=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================*/

#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>
#include <thread>
using std::this_thread::sleep_for;
#include <chrono>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

enum class TestCommand : char
{
    START          = 'S',
    SEND_SUBSCRIBE = '1',
    SEND_ADJUST    = '2',
    START_FIND     = '3',
    SERVICE_FOUND  = '4',
    ADJUST_OK      = '5',
    EXIT           = 'E'
};

template<typename T>
constexpr auto to_char(T test_state) -> typename std::underlying_type_t<T>
{
    return static_cast<typename std::underlying_type_t<T>>(test_state);
}

namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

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

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle)
    {
        for (auto it : handles)
        {
            Logger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                              << std::string(" is available");
        }
        if (handles.size() > 0)
        {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            if (nullptr == m_proxy)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id is 19. If found, create proxy Object accordingly.
                    if (19 == static_cast<std::uint32_t>(it.GetInstanceId()))
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                        Logger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                            << it.GetInstanceId().ToString();
                        control_channel->send_message(TestCommand::SERVICE_FOUND);
                    }
                }
            }
        }
    }

    void parkingBrakeEventReceived()
    {
        ara::log::LogStream logMsg{Logger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: ParkingBrake: FreeSample: ")
                          << freeSample.Value();

        m_proxy->parkingBrakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> samplePtr) {
                if (samplePtr.Get() != nullptr)
                {
                    if (!samplePtr->active)
                    {
                        Logger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        Logger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                    }

                    auto l_dataVector = samplePtr->objectVector;
                    if (!l_dataVector.empty())
                    {
                        logMsg << m_logPrefix.c_str() << std::string("data: ") << +l_dataVector[0] << std::string(", ");
                        logMsg.Flush();
                    }
                }
            },
            1);

        freeSample = m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
    /*!
     * \brief Callback Received when the Field Update Rate is changed.
     *
     * Callback Received when the Field Update Rate is changed.
     */

    void updateRateReceived()
    {
        ara::log::LogStream logMsg{Logger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->UpdateRate.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: UpdateRate: FreeSample: ")
                          << freeSample.Value();

        m_proxy->UpdateRate.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<uint32_t const> f) {
                if (f.Get() != nullptr)
                {
                    logMsg << m_logPrefix.c_str() << std::string(FIELDS_HEADER) << std::string("Callback: Sample: ")
                           << static_cast<std::uint32_t>(*f);
                }
                else
                {
                    logMsg << m_logPrefix.c_str() << std::string("Callback: No Sample");
                }
                logMsg.Flush();
            },
            1);

        freeSample = m_proxy->UpdateRate.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }

    /*!
     * \brief Callback Received when the Front Object Distance is is changed.
     *
     * Callback Received when the Field Front Object Distance is changed.
     */

    void frontObjectDistanceReceived()
    {
        ara::log::LogStream logMsg{Logger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->FrontObjectDistance.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: FrontObjectDistance: FreeSample: ")
                          << freeSample.Value();

        m_proxy->FrontObjectDistance.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<uint16_t const> f) {
                if (f.Get() != nullptr)
                {
                    logMsg << m_logPrefix.c_str() << std::string(FIELDS_HEADER) << std::string("Callback: Sample: ")
                           << static_cast<std::uint16_t>(*f);
                }
                else
                {
                    logMsg << m_logPrefix.c_str() << std::string("Callback: No Sample");
                }
                logMsg.Flush();
            },
            1);

        freeSample = m_proxy->FrontObjectDistance.GetFreeSampleCount();
        Logger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }

    bool shouldQuit() const
    {
        return this->quit;
    }
    std::unique_ptr<sock_utils::ClientSock> control_channel;

protected:
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_sync_count;
    std::uint32_t m_async_count;
    std::uint32_t m_act_count{0};
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::int16_t> m_ud_min_500_500;
    std::uniform_int_distribution<std::uint16_t> m_ud_5_30;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* Logger = &(
        ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose));
    ara::com::FindServiceHandle m_handle;
    bool quit{false};
    /*!
     * Asynchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00197}
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00193}
     */
    void asyncMethodCall();

    /*!
     * Synchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00192}
     */
    void syncMethodCall();

    /*!
     * Subscribe to Update Rate Field.
     */
    void updateRateSubscription();

    /*!
     * Subscribe to Front Object Distance Field.
     */
    void frontObjectDistanceSubscription();

    /*!
     * Field Getter.
     */
    void fieldGetter();

    /*!
     * Field Setter.
     */
    void fieldSetter();
};
} // namespace fusion
