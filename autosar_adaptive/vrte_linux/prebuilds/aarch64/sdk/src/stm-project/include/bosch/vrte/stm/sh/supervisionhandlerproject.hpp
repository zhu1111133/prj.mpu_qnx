//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/sh/supervisionhandlerproject.hpp
/// @brief     Project specific implementation for the state management
///            subcomponent of the "Supervision Handler".
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED

#include "ara/phm/supervised_entities/se0_stm_main.h"
#include "ara/phm/supervised_entity.h"

#include "bosch/vrte/stm/sh/supervisionhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class CSupervisionHandlerProject : public CSupervisionHandler
{
public:
    /// @brief Constructor
    /// @param f_eh                        : Reference to the event handler
    /// @param f_heartbeatPeriod           : Heartbeat period for the alive supervision
    /// @param f_supervisedEntity          : Reference to supervised entity to be used for checkpoint reporting to PHM
    /// @param f_eventLoopMaxQueueElements : Maximum number of events in the queue of the eventloop
    /// @param f_eventLoopPushTimeout      : Maximum amount of time to wait for an event queue of the eventloop
    CSupervisionHandlerProject(
        eh::CIEventHandler&             f_eh,
        const std::chrono::milliseconds f_heartbeatPeriod,
        uint32_t                        f_eventLoopMaxQueueElements,
        ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& f_supervisedEntity,
        std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));
    /// @brief Destructor
    ~CSupervisionHandlerProject() override;

    /// @brief Callback of the alive supervision to report a
    ///        heartbeat to the health management system.
    void reportAliveSupervisionHeartbeat() override;

protected:
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& m_supervisedEntityStm;
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED
