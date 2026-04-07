

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/FunctionManager/functionmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "functionmanager.hpp"
#include "otapersistence.hpp"
#include "funcidle.hpp"
#include "funccampaign.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

FunctionManager::FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "FuncManager"}
    , m_funcId{FuncId::kinit}
    , m_currentFunction{nullptr}
    , m_paraRef{paraRef}
    , m_pkgMgr{std::make_unique<PkgMgr>(paraRef)}
{
    Log_Debug(m_paraRef.log) << "create FunctionManager";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::start()
{
    Log_Debug(m_paraRef.log) << "start";
    const Bool autoDeploy = OtaPersistence::getAutoDeployTestFlag(m_paraRef.persistence, false);
    if (autoDeploy) {
        std::ignore = changeFunc(FuncId::kCampaign);
    }
    else {
        std::ignore = changeFunc(FuncId::kIdle);
    }
    EventService::start();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: Recv() is a blocking event-loop thread that calls m_event.recv() which blocks indefinitely. Cannot be tested in unit tests without a real event queue and thread lifecycle.
void FunctionManager::Recv()
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("FuncManager");
    Log_Info(m_paraRef.log) << "Start Recv Thread";
    while (!m_endflag) {
        const auto msg = m_event.recv();
        const auto p = msg.get();
        if (p != nullptr) {
            // Log_Trace(m_paraRef.log) << "==> Recv" << *p;
            // dispatch message to sub function
            while (changeFunc(m_currentFunction->proc(*p)) && m_funcId != FuncId::kIdle) {
            }
        }
    }
}
// coco end
FunctionBase::Ptr FunctionManager::buildFunc(const FuncId funcId)
{
    m_pkgMgr.reset();
    m_pkgMgr = std::make_unique<PkgMgr>(m_paraRef);
    if (funcId == FuncId::kCampaign) {
        return std::make_unique<FuncCampaign>(m_paraRef, m_event, m_pkgMgr);
    }
    else {
        // case FuncId::kIdle:
        // case FuncId::kinit:
        // case FuncId::kError:
        return std::make_unique<FuncIdle>(m_paraRef, m_event, m_pkgMgr);
    }
}

bool FunctionManager::changeFunc(FuncId funcId)
{
    // coco begin validated: funcId is never FuncId::kError in UT; the MCDC case 'funcId != FuncId::kError is FALSE' is unreachable.
    const bool changed = (funcId != FuncId::kError && m_funcId != funcId);
    if (changed) {
        Log_Trace(m_paraRef.log) << "changeFunc=>" << funcId;
        m_currentFunction.reset();
        m_currentFunction = buildFunc(funcId);
        m_funcId = funcId;
    }
    return changed;
    // coco end
}
}  // namespace ucm

}  // namespace bsw
}  // namespace bosch
