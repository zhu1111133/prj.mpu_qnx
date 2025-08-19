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
/// @file      libs/fgm/src/bosch/vrte/stm/fgm/functiongroup.cpp
/// @brief     State Management subcomponent FunctionGroupManager
///            Implementation of class CFunctionGroup
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

// fgm
#include "bosch/vrte/stm/fgm/functiongroup.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

CFunctionGroup::CFunctionGroup(const String& f_name, eh::CIEventHandler& f_eh, CIFunctionGroupManager& f_fgm)
    : CIFunctionGroup()
    , m_name(f_name)
    , m_events([this](const uint64_t f_event, const String& f_data) { this->handleEvent(f_event, f_data); },
               CLogger::Context::STM_LOG_CONTEXT,
               "FG_" + f_name)
    , m_eh(f_eh)
    , m_fgm(f_fgm)
{
    LOG_DEBUG() << f_name;

    m_events.start();
}

CFunctionGroup::~CFunctionGroup()
{
    LOG_DEBUG() << m_name;

    m_events.stop();
}

const String& CFunctionGroup::getName() const
{
    return m_name;
}
void CFunctionGroup::acceptEvent(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CFunctionGroup::handleEvent(const uint64_t f_event, const String& f_data)
{
    std::ignore = f_event;
    std::ignore = f_data;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
