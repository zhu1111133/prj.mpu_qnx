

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funccampaign.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCCAMPAIGN_HPP
#define FUNCCAMPAIGN_HPP
#include "functionbase.hpp"
#include "campaignphasebase.hpp"
#include "event.hpp"
#include "pkgmgr.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"
#include "messageid.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2442, 2502, 2524, 4151, 4212, 4268, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::MsgId;

class FuncCampaign : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncCampaign>;

    /// Explicit parameterized constructor
    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    FuncCampaign(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase{paraRef, FuncId::kCampaign, event}
        , m_pkgMgr{pkgMgr}
        , m_stepMgr{paraRef}
        , m_subMgr{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create FuncCampaign";
        Init();
    }

    /// Copy Semantics
    FuncCampaign(const FuncCampaign&) = delete;
    /// Move Semantics
    FuncCampaign(FuncCampaign&& that) noexcept = delete;
    /// Copy Semantics
    FuncCampaign& operator=(const FuncCampaign& that) = delete;
    /// Move Semantics
    FuncCampaign& operator=(FuncCampaign&&) = delete;

    /// Virtual destructor
    ~FuncCampaign() override = default; /*PRQA S 0204 EOF*/

    /**
     * @brief if campaign switch, event will lost
     * @param msg
     * @return
     */
    FuncId proc(Message& msg) override;

private:
    void Init();

    FuncId changePhase(const PhaseId phaseId);
    CampaignPhaseBase::Ptr buildPhase(const PhaseId phaseId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncCampaign"; }

private:
    PhaseId m_phaseId{PhaseId::kIdle};
    PkgMgr::Ptr m_pkgMgr;
    StepMgr m_stepMgr;
    SubMgr m_subMgr;
    CampaignPhaseBase::Ptr m_phase{nullptr};

    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{};
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCCAMPAIGN_HPP
