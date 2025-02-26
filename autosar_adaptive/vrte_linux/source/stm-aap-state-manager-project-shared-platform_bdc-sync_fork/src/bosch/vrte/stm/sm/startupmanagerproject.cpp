//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/sm/startupmanagerproject.cpp
/// @brief     Implementation of class CStartupManagerProject
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SM

#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sm
{

CStartupManagerProject::CStartupManagerProject(eh::CIEventHandler&                f_eh,
                                               persistency::CIPersistencyHandler& f_persistency,
                                               const std::string&                 f_subsystemName,
                                               std::chrono::milliseconds          f_eventLoopPushTimeout)
    : CStartupManager(f_eh, f_subsystemName, f_eventLoopPushTimeout)
    , m_persistency(f_persistency)
{
    static_cast<void>(LOG_DEBUG());
    configureStartupFG();
}

CStartupManagerProject::~CStartupManagerProject()
{
    m_events.stop();  // to avoid virtual method call exception, stop event processing here rather than in base class
}

void CStartupManagerProject::configureStartupFG()
{
    std::string receivedPerData;

    static_cast<void>(m_persistency.readFromFile(PER_KEY_UPDATE_SESSION, receivedPerData));

    // Platform FG shall be started before DefaultFG
    // Add PlatformFG to Function Group database before DefaultFG
    static_cast<void>(addToFGDatabase(FGStartupConfiguration{"PlatformFG", EV_EH_SET_FG_STATE, "On"}));

    // When UCM calls the StartUpdateSession, if the call is allowed, then the PER_KEY_UPDATE_SESSION is set to "true"
    // Only Platform FG is started when we restarted during SOTA
    if (PER_VALUE_UPDATE_SESSION_ACTIVE != receivedPerData)
    {
        // Add DefaultFG to Function Group database
        // Start DefaultFG once PlatformFG is up
        static_cast<void>(addToFGDatabase(
            FGStartupConfiguration{"DefaultFG",
                                   EV_EH_SET_FG_STATE,
                                   "On",
                                   {FGSyncPoint{"PlatformFG", FGSyncPoint::SyncPointType::kFGActivated}}}));
    }
}

void CStartupManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    CStartupManager::handleEvent(f_event, f_data);
}

}  // namespace sm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
