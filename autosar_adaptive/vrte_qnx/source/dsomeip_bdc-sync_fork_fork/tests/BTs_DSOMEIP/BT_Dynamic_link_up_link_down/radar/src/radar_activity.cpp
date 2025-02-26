//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"
#include "ara/log/sync.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using namespace std::chrono_literals;
using std::this_thread::sleep_for;

namespace radar
{

RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
}

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    control_channel->send_message(TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

    char msg;
    control_channel->get_message(&msg, sizeof msg);

    switch (static_cast<radar::TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        quit = true;
        break;
    }
    case TestCommand::SEND_OFFER:
    {
        control_channel->send_message(TestCommand::SEND_OFFER);
        m_skeleton->OfferService();
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix << "Invalid command";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }

    flushLogger();
}
} // namespace radar
