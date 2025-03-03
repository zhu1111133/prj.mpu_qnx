//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

enum class TestCommand : char
{
    START              = '1',
    SEND_CONFIGURATION = '2',
    SEND_OFFER         = '3',
    EXIT               = '5',
    SEND_TCP_SHORT     = 'B',
    SEND_TCP_LONG      = 'C',
    SEND_TCP_LARGE     = 'D',
    SEND_UDP_SHORT     = 'E',
    SEND_UDP_LONG      = 'F',
    SEND_UDP_LARGE     = 'G',
};

namespace radar
{
std::string getNow();
void logToTextInfo(std::string, std::ofstream&);
void logToTextError(std::string, std::ofstream&);
int m_shortInterval;
int m_longInterval;
int m_largeInterval;
int m_shortDuration;
int m_longDuration;
int m_smallSize;
int m_largeSize;
int m_timesOfShort;
int m_timesOfLong;
int m_timesOfLarge;
int m_current_data_size;

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton
{
public:
    radarImp(const ara::com::InstanceIdentifier& f_instance, std::ofstream* stream)
        : aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance)
    {
        m_radarLog = stream;
    }
    ~radarImp()
    {
        m_worker.join();
    }

    template<typename OutputMethod>
    ara::core::Future<OutputMethod> Method(OutputMethod, const aubist::com_app::types::Position, std::string);
    ara::core::Future<aubist::com_app::OutputTcpMethod1> TcpMethod1(
        const aubist::com_app::types::Position target_position);
    ara::core::Future<aubist::com_app::OutputTcpMethod2> TcpMethod2(
        const aubist::com_app::types::Position target_position);
    ara::core::Future<aubist::com_app::OutputUdpMethod1> UdpMethod1(
        const aubist::com_app::types::Position target_position);
    ara::core::Future<aubist::com_app::OutputUdpMethod2> UdpMethod2(
        const aubist::com_app::types::Position target_position);

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

private:
    void ProcessRequests();
    bool checkConfigString(const std::string&);

    std::thread m_worker;
    std::ofstream* m_radarLog;
};

class RadarActivity
{
public:
    RadarActivity(ara::core::String logPrefix, uint32_t instanceId);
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
    template<typename Event1, typename Event2>
    void sendEvent(Event1*, Event2*, std::string, int, int, int);
    bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    std::unique_ptr<ara::log::Logger> m_pLogger;

    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};

    int getConfiguration(std::string);

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
    uint32_t m_instanceId;
    std::ofstream m_radarLog;
};
} // namespace radar