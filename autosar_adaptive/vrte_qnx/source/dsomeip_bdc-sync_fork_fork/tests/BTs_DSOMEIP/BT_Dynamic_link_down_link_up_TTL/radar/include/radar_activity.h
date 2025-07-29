//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <memory>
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

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START                         = 'S',
    SEND_OFFER                    = '1',
    SEND_UPDATE_RATE              = '2',
    SEND_BRAKE_EVENT              = '3',
    SEND_PARKING_BRAKE_EVENT      = '4',
    WAIT_SEND_PARKING_BRAKE_EVENT = '5',
    WAIT_ADJUST_RESPONSE          = '6',
    WAIT_ADJUST_RESPONSE_TTL      = '7',
    EXIT                          = 'E'
};

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton
{
public:
    radarImp(const ara::com::InstanceIdentifier& f_instance)
        : aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance)
    {
    }
    ~radarImp()
    {
        m_finished = true;
        if (m_worker.joinable())
        {
            m_worker.join();
        }
    }
    void FireAndForget(const aubist::com_app::types::Position target_position);
    ara::core::Future<aubist::com_app::OutputAdjust> Adjust(const aubist::com_app::types::Position target_position);
    ara::core::Future<aubist::com_app::OutputCalibrate> Calibrate(const aubist::com_app::types::calibConfig configuration,
                                                                  const aubist::com_app::types::FusionVariant variant);
    ara::core::Future<aubist::com_app::OutputSegment> Segment(const aubist::com_app::types::RadarObjects target_object);
    ara::core::Future<aubist::com_app::OutputAdjust2> Adjust2(const aubist::com_app::types::Position target_position);

    void setSleepAdjustMethod(std::chrono::seconds sec)
    {
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str() << std::string("setSleepAdjustMethod(") << std::to_string(sec.count())
                      << std::string(")"));
        m_sleepAdjustMethod = sec;
    }

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

    template<typename X>
    void AdjustSub(X& output, const aubist::com_app::types::Position target_position, const int message_length)
    {
        // Increment the counter.
        m_adjust_count++;

        // Show the target position.
        if ((m_adjust_count % 7) == 0)
        {
            // Adjusting position took too long, set success to false & deviate the effective position.
            output.effective_position.x = target_position.x + m_ud_0_100(m_rand_eng);
            output.effective_position.y = target_position.y + m_ud_0_100(m_rand_eng);
            output.effective_position.z = target_position.z + m_ud_0_100(m_rand_eng);

            output.success = false;
        }
        else
        {
            // Adjusting position was successful, set success to true and show the effective position.
            output.effective_position.x = target_position.x;
            output.effective_position.y = target_position.y;
            output.effective_position.z = target_position.z;

            output.success = true;
        }

        // SOMEIP Test Method
        for (auto j = 0; j < message_length; j++)
        {
            output.effective_position.objectVectorMethod.push_back(static_cast<uint8_t>(j % 0x100));
        }
    }

private:
    void ProcessRequests();
    bool checkConfigString(const std::string&);
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
    std::uint32_t m_adjust_count    = 0;
    std::uint32_t m_calibrate_count = 0;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;

    std::chrono::seconds m_sleepAdjustMethod{0};
};

class RadarActivity
{
public:
    RadarActivity(ara::core::String logPrefix);
    ~RadarActivity();

    /*!
     *  \brief Initializes radar activity.
     *
     *  Initializes radar activity. This is called during initialization of the runtime.
     */
    void init();

    /*!
     *  \brief deInitializes radar activity.
     *
     *  deInitializes radar activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs radar activity.
     *
     *  Executable unit triggered to perform radar activity.
     */
    void act();
    void send_event();

    inline bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;

    /*!
     * Override the field Update Rate Getter, to be registered by RegisterGet.
     */
    ara::core::Future<std::uint32_t> getUpdateRate();

    /*!
     * Override the field RearObjectDistance Getter, to be registered by RegisterGet.
     */
    ara::core::Future<std::uint16_t> getRearObjectDistance();

    /*!
     * Override the field Update Rate Setter, to be registered by RegisterSet.
     */
    ara::core::Future<std::uint32_t> setUpdateRate(std::uint32_t field);

    /*!
     * Override the field RearObjectDistance Setter, to be registered by RegisterSet.
     */
    ara::core::Future<std::uint16_t> setObjectDetectionLimit(std::uint16_t field);

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
    std::uint32_t m_update_rate;
    std::uint16_t m_object_limit;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_50;
    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
};
} // namespace radar
