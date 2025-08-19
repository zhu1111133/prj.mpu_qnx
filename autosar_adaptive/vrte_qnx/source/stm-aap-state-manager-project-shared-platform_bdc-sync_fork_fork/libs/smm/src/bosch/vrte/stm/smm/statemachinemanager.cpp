//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/smm/src/bosch/vrte/stm/smm/statemachinemanager.cpp
/// @brief     Class of Network Subcomponent Manager
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT SMM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/smm/statemachinemanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

CStateMachineManager::CStateMachineManager(eh::CIEventHandler& f_eh, const String& f_subsystemName)
    : CIStateMachineManager()
    , m_eh(f_eh)
    , m_events(std::bind(&CStateMachineManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::SMM,
               "SMM")
    , m_subsystemName(f_subsystemName)
{
    static_cast<void>(LOG_DEBUG());
}
CStateMachineManager::~CStateMachineManager()
{
    static_cast<void>(LOG_DEBUG());
    // Stop handling events.
    m_events.stop();
}

void CStateMachineManager::acceptEvent(const uint64_t f_event, const String& f_data)
{
    // Event received here will be handled on networkManagerProject side
    m_events.push(f_event, f_data);
}

void CStateMachineManager::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
