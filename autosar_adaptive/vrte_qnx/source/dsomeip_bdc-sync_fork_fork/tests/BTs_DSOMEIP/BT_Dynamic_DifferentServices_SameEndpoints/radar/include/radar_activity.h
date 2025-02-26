//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface3_common.h"
#include "aubist/com_app/radarswcinterface3_skeleton.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <random>
#include <string>

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

enum class TestCommand : char
{
    START            = 'S',
    SEND_OFFER_19    = '1',
    SEND_OFFER_18    = '2',
    SEND_UPDATE_RATE = '3',
    EXIT             = 'E'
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

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

private:
    void ProcessRequests();
    bool checkConfigString(const std::string&);
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
    std::uint32_t m_adjust_count    = 0;
    std::uint32_t m_calibrate_count = 0;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
};

class radarImp2 : public aubist::com_app::skeleton::RadarSwcInterface3Skeleton
{
public:
    radarImp2(const ara::com::InstanceIdentifier& f_instance)
        : aubist::com_app::skeleton::RadarSwcInterface3Skeleton(f_instance)
    {
    }
    ~radarImp2()
    {
        m_finished = true;
        if (m_worker.joinable())
        {
            m_worker.join();
        }
    }
    ara::core::Future<aubist::com_app::OutputAdjust2> Adjust2(const aubist::com_app::types::Position target_position);

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

private:
    void ProcessRequests();
    bool checkConfigString(const std::string&);
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
    std::uint32_t m_adjust_count    = 0;
    std::uint32_t m_calibrate_count = 0;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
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

    inline bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose));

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
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterface3Skeleton> m_skeleton2;
    std::uint32_t m_update_rate;
    std::uint16_t m_object_limit;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_50;

    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
};
} // namespace radar
