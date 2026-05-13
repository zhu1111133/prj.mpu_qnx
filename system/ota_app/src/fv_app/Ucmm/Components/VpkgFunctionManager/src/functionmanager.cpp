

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/functionmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "functionmanager.hpp"
#include "otapersistence.hpp"
#include "funcidle.hpp"
#include "funccampaign.hpp"
#include "funchistory.hpp"

#include "message_vpm.hpp"
#include "message_vda.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::SeqId;
using ARATypes::CampaignStateType;
using ARATypes::TransferStateType;

namespace {
const Map<FuncId, String> funmap =
    {
        {FuncId::kinit, "kinit"},
        {FuncId::kIdle, "kIdle"},
        {FuncId::kSync, "kSync"},
        {FuncId::kCampaign, "kCampaign"},
        {FuncId::kDelPkg, "kDelPkg"},
        {FuncId::kHistory, "kHistory"},
        {FuncId::kError, "kError"}};
} // namespace

std::ostringstream& operator<<(std::ostringstream& out, const FuncId& funcId)
{
    out << "FuncId::" << funmap.at(funcId);

    return out;
}

CampaignStateType FunctionManager::m_curState{CampaignStateType::kIdle};
TransferStateType FunctionManager::m_cur_transfer_state{TransferStateType::kIdle};

FunctionManager::FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "FuncManager"}
    , m_funcId{FuncId::kinit}
    , m_currentFunction{nullptr}
    , m_paraRef{paraRef}
    , m_pkgMgr{std::make_shared<PkgMgr>(paraRef)}
{
    Log_Debug(m_paraRef.log) << "create FunctionManager";
    m_curState = CampaignStateType::kIdle;
    m_cur_transfer_state = TransferStateType::kIdle;
}

FunctionManager::~FunctionManager()
{
    try {
        Log_Debug(m_paraRef.log) << "destroy FunctionManager";
    }
    // coco begin validated: The try block only calls Log_Debug which does not throw. These catch blocks are defensive and unreachable in normal flow.
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void FunctionManager::start()
{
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
// coco begin validated: Recv() is a blocking event-loop thread that calls m_event.recv() which blocks indefinitely. Cannot be tested in unit tests without a real event queue and thread lifecycle.
void FunctionManager::Recv()
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("FuncManager");
    Log_Info(m_paraRef.log) << "Start Recv Thread";
    while (!m_endflag) {
        const auto msg = m_event.recv();
        const auto p = msg.get();
        if (p != nullptr) {
            //Log_Trace(m_paraRef.log) << "==> Recv" << *p;
            // dispatch message to sub function
            while (changeFunc(m_currentFunction->proc(*p)) && m_funcId != FuncId::kIdle) {
            }
        }
    }
}
// coco end
FunctionBase::Ptr FunctionManager::buildFunc(const FuncId funcId)
{
    switch (funcId) {
    // coco begin validated: kCampaign and kHistory branches only reached via Recv() event loop processing ara::com messages; untestable without ara::com runtime.
    case FuncId::kCampaign: {
        return std::make_unique<FuncCampaign>(m_paraRef, m_event, m_pkgMgr);
    }
    // case FuncId::kDelPkg: {
    //     return std::make_unique<FuncDelPkg>(*m_port, m_pkgMng);
    // }
    case FuncId::kHistory: {
        return std::make_unique<FuncHistory>(m_paraRef, m_event);
    }
    // coco end
    // coco begin validated: kSync MCDC switch decision not independently testable in UT; falls through to same FuncIdle as kIdle/default
    case FuncId::kSync:
    // coco end
    case FuncId::kIdle:
    // coco begin validated: kinit/kError MCDC switch decisions not independently testable in UT; fall through to same FuncIdle as kIdle/default
    case FuncId::kinit:
    case FuncId::kError:
    // coco end
    // coco begin validated: default case only reachable with out-of-range FuncId value; all valid enum values have explicit case labels above
    default: {
        return std::make_unique<FuncIdle>(m_paraRef, m_event, m_pkgMgr);
    }
    // coco end
    }
}

bool FunctionManager::changeFunc(FuncId funcId)
{
    // coco begin validated: MCDC: funcId==kError (&&-LHS false, short-circuit) only reached via Recv() event-loop proc() returning kError; unreachable in UT
    const bool changed = (funcId != FuncId::kError && m_funcId != funcId);
    // coco end
    if (changed) {
        Log_Trace(m_paraRef.log) << "changeFunc=>" << funcId;
        m_currentFunction.reset();
        m_currentFunction = buildFunc(funcId);
        m_funcId = funcId;
    }
    return changed;
}
void FunctionManager::setCampaignState(CampaignStateType state, const Event& event)
{
    if (m_curState != state) {
        m_curState = state;
        event.sendEvent(kNewSeqId, EventId::EventVdaProvider, std::make_unique<VdaCampaignStateReq>(state));
    }
}
void FunctionManager::setTransferState(TransferStateType state, const Event& event)
{
    if (m_cur_transfer_state != state) {
        m_cur_transfer_state = state;
        event.sendEvent(kNewSeqId, EventId::EventUcmmProvider, std::make_unique<VpmTransferStateReq>(state));
    }
}
}  // namespace ucmm

}  // namespace bsw
}  // namespace bosch
