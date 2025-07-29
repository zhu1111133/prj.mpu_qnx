//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/fgm/src/bosch/vrte/stm/fgm/functiongroupmanager.cpp
/// @brief     State Management subcomponent CFunctionGroupManager
///            Implementation of class CFunctionGroupManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/stringutils.hpp"

// fgm
#include "bosch/vrte/stm/fgm/functiongroup.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"

// eh
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

#include <algorithm>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

CFunctionGroupManager::CFunctionGroupManager(eh::CIEventHandler&       f_eh,
                                             const String&             f_subsystemName,
                                             std::chrono::milliseconds f_eventLoopPushTimeout)
    : CIFunctionGroupManager()
    , m_eh(f_eh)
    , m_events([this](uint64_t f_event, const String& f_data) { this->handleEvent(f_event, f_data); },
               CLogger::Context::STM_LOG_CONTEXT,
               "FGM",
               f_eventLoopPushTimeout)
    , m_subsystemName(f_subsystemName)
    , m_sendAliveTokenResponse(true)
{
    static_cast<void>(LOG_DEBUG());
}

CFunctionGroupManager::~CFunctionGroupManager()
{
    static_cast<void>(LOG_DEBUG());

    // Stop handling events.
    m_events.stop();
}

void CFunctionGroupManager::acceptEvent(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CFunctionGroupManager::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
}

void CFunctionGroupManager::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_SH_ALIVE_TOKEN:
    {
        if (m_sendAliveTokenResponse)
        {
            m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
        }
    }
    break;

    default:
    {
        for (auto& element : m_functionGroups)
        {
            element->acceptEvent(f_event, f_data);
        }
    }
    break;
    }
}

std::shared_ptr<CIFunctionGroup> CFunctionGroupManager::getFunctionGroup(const String& f_fgName) const
{
    std::shared_ptr<CIFunctionGroup> ret{};

    for (const auto& fg : m_functionGroups)
    {
        if (fg->getName() == f_fgName)
        {
            ret = fg;
            break;
        }
    }

    return ret;
}

void CFunctionGroupManager::stopSendingAliveTokenResponse()
{
    /** \note Log used for BT */
    LOG_ERROR() << "Stop sending event EV_SH_ALIVE_TOKEN_RESPONSE and thereby force a reset of the STM via the PHM";

    m_sendAliveTokenResponse = false;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
