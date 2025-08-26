//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/sm/src/bosch/vrte/stm/sm/startupmanager.cpp
/// @brief     Implementation of CStartupManager
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SM
#include "bosch/vrte/stm/logging.hpp"

#include <iomanip>
#include <iostream>

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/sm/startupmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <string.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sm
{

///@brief SM constructor
CStartupManager::CStartupManager(eh::CIEventHandler&       f_eh,
                                 const std::string&        f_subsystemName,
                                 std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_events(std::bind(&CStartupManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::STM_LOG_CONTEXT,
               "SM",
               f_eventLoopPushTimeout)
    , m_startupFinished(false)
    , m_isMachineStateStartupReached(false)
    , m_eh(f_eh)
    , m_subsystemName(f_subsystemName)
{
}

CStartupManager::~CStartupManager()
{
    // Stop handling events.
    m_events.stop();
}

void CStartupManager::run()
{
    m_eh.acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);

    m_events.start();
}

void CStartupManager::onStartupFinishedReached()
{
    if (!m_startupFinished)
    {
        LOG_INFO() << "StartupFinished Reached. Sending notification (" << m_eh.getEventInfo(SM_STARTUP_FINISHED)
                   << ") to clients now";

        m_eh.acceptEvent(SM_STARTUP_FINISHED);

        m_startupFinished = true;
    }
}

bool CStartupManager::addToFGDatabase(const FGStartupConfiguration& f_fgInfo)
{
    auto success{true};

    if (inDatabase(f_fgInfo.name))
    {
        LOG_ERROR() << "Could not add function group " << quote(f_fgInfo.name)
                    << " to database, because it already exists.";
        success = false;
    }
    else
    {
        m_listOfFGRemainingToStart.push_back(f_fgInfo.name);

        static_cast<void>(m_databaseFG.insert(std::make_pair(f_fgInfo.name, f_fgInfo)));

        static_cast<void>(std::copy(std::begin(f_fgInfo.fgDependencies), std::end(f_fgInfo.fgDependencies),
                                    std::inserter(m_setUnresolvedFGSyncPoints, std::end(m_setUnresolvedFGSyncPoints))));
    }

    return success;
}

void CStartupManager::activateNextFGs()
{
    static_cast<void>(LOG_DEBUG());

    m_listOfFGRemainingToStart.remove_if([this](const std::string& fg) {
        bool activated{false};

        if (inDatabase(fg))
        {
            auto& fgInfo = m_databaseFG.at(fg);

            if (!hasUnresolvedDependencies(fgInfo))
            {
                activateFG(fgInfo);

                activated = true;
            }
        }
        else
        {
            LOG_WARN() << "Function group " << quote(fg) << " does not exist";
        }
        return activated;
    });

    if (m_listOfFGRemainingToStart.empty())
    {
        // Nothing left to activate
        onStartupFinishedReached();
    }
}

void CStartupManager::activateFG(const FGStartupConfiguration& f_fgInfo)
{
    std::vector<std::string> tmp{f_fgInfo.name};
    std::string              data = CreateFGRequestData(std::move(tmp), f_fgInfo.activation.eventData);
    LOG_DEBUG() << "Sending event " << m_eh.getEventInfo(f_fgInfo.activation.event, data)
                << " to FGM in order to activate function group " << quote(f_fgInfo.name);

    m_eh.acceptEvent(f_fgInfo.activation.event, data);
}

bool CStartupManager::inDatabase(std::string f_fgName) const
{
    return (0 < m_databaseFG.count(f_fgName));
}

bool CStartupManager::hasUnresolvedDependencies(const FGStartupConfiguration& f_fgInfo) const
{
    const auto fgName{f_fgInfo.name};

    // Check any Function Group dependency is unresolved
    return std::any_of(std::cbegin(f_fgInfo.fgDependencies), std::cend(f_fgInfo.fgDependencies),
                       [this, &fgName](const FGSyncPoint& syncPoint) {
                           bool hasDependency = m_setUnresolvedFGSyncPoints.count(syncPoint);
                           if (hasDependency)
                           {
                               LOG_DEBUG() << "Function group " << quote(fgName) << "is waiting for sync point {"
                                           << quote(syncPoint.fgName) << ";"
                                           << static_cast<uint32_t>(syncPoint.syncType) << "}";
                           }

                           return hasDependency;
                       });
}

void CStartupManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CStartupManager::machineStateStartupReached()
{
    if (!m_isMachineStateStartupReached)
    {
        static_cast<void>(LOG_VERBOSE());

        m_isMachineStateStartupReached = true;
        processRemainingFGs();  // activate FGs having no dependency
    }
}

bool CStartupManager::isMachineStateStartupReached() const
{
    return m_isMachineStateStartupReached;
}

void CStartupManager::processRemainingFGs()
{
    if (!m_startupFinished)
    {
        if (m_isMachineStateStartupReached)
        {
            activateNextFGs();
        }
        else
        {
            LOG_VERBOSE() << "Waiting for MachineFG startup.";
        }
    }
}

void CStartupManager::resolveFGSyncPoint(const FGSyncPoint& f_syncPoint)
{
    if (m_setUnresolvedFGSyncPoints.erase(f_syncPoint) > 0)
    {
        LOG_DEBUG() << "Sync point function group " << quote(f_syncPoint.fgName) << " reached successfully.";
    }
}

void CStartupManager::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        machineStateStartupReached();
        break;
    }
    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        const auto data = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (data.size() > 1U)
        {
            const auto& fgName    = data[0];
            const auto& eventData = data[1];
            if (inDatabase(fgName) && (eventData == m_databaseFG.at(fgName).activation.eventData))
            {
                resolveFGSyncPoint(FGSyncPoint{fgName, FGSyncPoint::SyncPointType::kFGActivated});
                processRemainingFGs();  // activate FGs waiting for this sync point
            }
        }

        break;
    }
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
        break;
    }
    default:
        // no op
        break;
    }
}

}  // namespace sm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
