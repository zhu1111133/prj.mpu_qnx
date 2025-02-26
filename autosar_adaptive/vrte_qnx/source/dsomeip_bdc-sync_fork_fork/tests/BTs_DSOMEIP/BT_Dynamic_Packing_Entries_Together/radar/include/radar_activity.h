//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <memory>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START            = 'S',
    SEND_BRAKE_EVENT = '1',
    SEND_UPDATE_RATE = '2',
    SEND_OFFER       = '3',
    EXIT             = 'E'
};

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton
{
public:
    radarImp(const ara::com::InstanceIdentifier& f_instance)
        : aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance)
    {
    }
    ~radarImp();

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

private:
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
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
    bool quit{false};
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
    std::uint32_t m_update_rate;
    void flush();
};
} // namespace radar
