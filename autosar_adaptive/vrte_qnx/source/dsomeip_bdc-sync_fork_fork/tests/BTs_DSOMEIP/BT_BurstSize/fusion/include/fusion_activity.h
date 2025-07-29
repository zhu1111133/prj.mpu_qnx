//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <ara/log/sync.h>
#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

#define LOG_AND_FLUSH(log_obj, args) \
    {                                \
        log_obj args;                \
        log_obj.Flush();             \
        ara::log::Sync();            \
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

enum class TestCommand : char
{
    START_TEST                        = 'S',
    FIND_SERVICE                      = '0',
    SEND_METHOD_ADJUST_2              = '1',
    SEND_METHOD_ADJUST_2_BURST_SIZE_1 = '2',
    SEND_METHOD_ADJUST_2_BURST_SIZE_2 = '3',
    EXIT                              = 'E',
};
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
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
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
                    if (19 == static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId()))
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                            << it.GetInstanceId().ToString();
                        this->control_channel->send_message(TestCommand::FIND_SERVICE);
                    }
                }
            }
        }
    }

    bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_sync_count;
    std::uint32_t m_async_count;
    std::uint32_t m_act_count;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::int16_t> m_ud_min_500_500;
    std::uniform_int_distribution<std::uint16_t> m_ud_5_30;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;

    /*!
     * Asynchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00197}
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00193}
     */
    template<typename M>
    void asyncAdjust2MethodCallSub(M& method, const int message_length)
    {
        // Calling method asynchronously
        // Request method messages are segmented into three and send every four seconds.
        aubist::com_app::types::Position target_position;
        target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
        target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
        target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

        // SOMEIP Test TP Method
        for (auto j = 0; j < message_length; j++)
        {
            target_position.objectVectorMethod.push_back(static_cast<uint8_t>(j % 0x100));
        }

        // Increment the counter.
        m_async_count++;

        // Get future.
        auto adjust_future = method(target_position);

        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str() << METHODS_HEADER
                      << std::string("Radar is adjusting position, you will be notified when done ..."));

        adjust_future.then([=](auto l_result) {
            auto adjust_output = l_result.get();
            if (adjust_output.success)
            {
                LOG_AND_FLUSH(m_pLogger->LogInfo(),
                              << m_logPrefix.c_str() << METHODS_HEADER
                              << std::string("!poll_mode. Adjusting position was successful, effective position is (")
                              << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                              << adjust_output.effective_position.y << std::string(",")
                              << adjust_output.effective_position.z << std::string(") )"));
            }
            else
            {
                LOG_AND_FLUSH(
                    m_pLogger->LogWarn(),
                    << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                    << std::string(
                           "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                    << adjust_output.effective_position.x - target_position.x << std::string(",")
                    << adjust_output.effective_position.y - target_position.y << std::string(",")
                    << adjust_output.effective_position.z - target_position.z << std::string(")"));
            }
            LOG_AND_FLUSH(m_pLogger->LogInfo(),
                          << m_logPrefix.c_str() << METHODS_HEADER
                          << std::string("Notification! Adjusting position has finished"));
        });
    }
};
} // namespace fusion
