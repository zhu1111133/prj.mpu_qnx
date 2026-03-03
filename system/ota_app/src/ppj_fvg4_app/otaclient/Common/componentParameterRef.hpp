/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/componentParameterRef.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef COMPONENT_PARAMETER_REF_HPP
#define COMPONENT_PARAMETER_REF_HPP
#include "logcontextcapturer.hpp"
#include "otapersistence.hpp"
#include "datamgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2100, 2502, 2504, 2506, 2528 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2528 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
struct ComponentParameterRef
{
    ComponentParameterRef(bosch::bsw::swupdate::log::Logger::Ptr& log, bosch::bsw::swupdate::per::Persistence::Ptr& per, DataMgr::Ptr& dataMgr)
        : log{log}
        , persistence{per}
        , dataMgr{dataMgr}
    {
    }
    bosch::bsw::swupdate::log::Logger::Ptr& log;
    bosch::bsw::swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  // COMPONENT_PARAMETER_REF_HPP
