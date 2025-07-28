//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/sh/supervisionhandlerproject.cpp
/// @brief     Project specific implementation for the state management
///            subcomponent of the "Supervision Handler".
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/sh/supervisionhandlerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{
/* RULECHECKER_comment(3, 1, check_max_parameters,
"Constructor initialization. Context is passed as separate parameters. Analysed in #48045",
true_no_defect);*/
CSupervisionHandlerProject::CSupervisionHandlerProject(
    eh::CIEventHandler&                                                                   f_eh,
    const std::chrono::milliseconds                                                       f_heartbeatPeriod,
    uint32_t                                                                              f_eventLoopMaxQueueElements,
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& f_supervisedEntity,
    std::chrono::milliseconds                                                             f_eventLoopPushTimeout)
    : CSupervisionHandler(f_eh, f_heartbeatPeriod, f_eventLoopMaxQueueElements, f_eventLoopPushTimeout)
    , m_supervisedEntityStm(f_supervisedEntity)
{
    LOG_INFO() << "Using heartbeat period of " << f_heartbeatPeriod.count() << "ms";
}

void CSupervisionHandlerProject::reportAliveSupervisionHeartbeat()
{
    m_supervisedEntityStm.ReportCheckpoint(ara::phm::supervised_entities::se0_stm_main::Checkpoints::alive);
}

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
