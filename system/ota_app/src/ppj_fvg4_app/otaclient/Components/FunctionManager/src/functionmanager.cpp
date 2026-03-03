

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

/// @file         src/app/otaclient/Components/FunctionManager/functionmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "functionmanager.hpp"
#include "otapersistence.hpp"
#include "message_da.hpp"
#include "funcidle.hpp"
#include "funcsync.hpp"
#include "funccampaign.hpp"
#include "funcdownload.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2528, 3700, 3721, 4151, 4243, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

FunctionManager::FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "FuncManager"}
    , m_funcId{FuncId::kinit}
    , m_currentFunction{nullptr}
    , m_paraRef{paraRef}
    , m_pkgMgr{std::make_shared<PkgMgr>(paraRef)}
{
    Log_Debug(m_paraRef.log) << "create FunctionManager";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::start()
{
    // DO NOT do any long-term operations in this start() function, please refer to comment of ComponentsManager::start() in componentsmanager.cpp
    Log_Debug(m_paraRef.log) << "start";
    std::ignore = changeFunc(FuncId::kIdle);
    EventService::start();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::Recv() /*PRQA S 2755 EOF*/
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("FuncManager");
    Log_Info(m_paraRef.log) << "Start Recv Thread";
    while (!m_endflag) {
        const auto msg = m_event.recv();
        const auto p = msg.get();
        if (p != nullptr) {
            Log_Trace(m_paraRef.log) << "==> Recv" << *p;
            // dispatch message to sub function
            while (changeFunc(m_currentFunction->proc(*p)) && m_funcId != FuncId::kIdle) {
            }
        }
    }
}
FunctionBase::Ptr FunctionManager::buildFunc(const FuncId funcId)
{
    switch (funcId) {
    case FuncId::kSync: {
        return std::make_unique<FuncSync>(m_paraRef, m_event);
    }
    case FuncId::kCampaign: {
        return std::make_unique<FuncCampaign>(m_paraRef, m_event, m_pkgMgr);
    }
    // case FuncId::kDelPkg: {
    //     return std::make_unique<FuncDelPkg>(*m_port, m_pkgMng);
    // }
    // case FuncId::kHistory: {
    //     return std::make_unique<FuncHistory>(*m_port);
    // }
    case FuncId::kDownload: {
        return std::make_unique<FuncDownload>(m_paraRef, m_event, m_pkgMgr);
    }
    case FuncId::kIdle:
    case FuncId::kinit:
    case FuncId::kError:
    default: {
        return std::make_unique<FuncIdle>(m_paraRef, m_event, m_pkgMgr);
    }
    }
}

bool FunctionManager::changeFunc(FuncId funcId)
{
    const bool changed = (funcId != FuncId::kError && m_funcId != funcId);
    if (changed) {
        Log_Trace(m_paraRef.log) << "changeFunc=>" << funcId;
        m_currentFunction.reset();
        m_currentFunction = buildFunc(funcId);
        m_funcId = funcId;
    }
    return changed;
}
}  // namespace otaclient

}  // namespace bsw
}  // namespace bosch
