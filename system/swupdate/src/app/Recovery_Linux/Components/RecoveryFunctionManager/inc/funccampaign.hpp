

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funccampaign.hpp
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
#include "swpkgmgr.hpp"
#include "messageid.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::MsgId;

class FuncCampaign : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncCampaign>;

    /// Explicit parameterized constructor
    FuncCampaign(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, SwPkgMgr::Ptr& swPkgMgr)
        : FunctionBase(paraRef, FuncId::kCampaign, event)
        , m_pkgMgr{pkgMgr}
        , m_swPkgMgr{swPkgMgr}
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
    virtual ~FuncCampaign() = default;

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

    FuncId ucmmReset(Message& msg);

    inline const Char* logComponentName() const { return "FuncCampaign"; }

private:
    PhaseId m_phaseId{PhaseId::kIdle};        /// phase ID
    PkgMgr::Ptr m_pkgMgr;                     /// package manager object
    SwPkgMgr::Ptr m_swPkgMgr;                 /// software package manager object
    CampaignPhaseBase::Ptr m_phase{nullptr};  /// unique pointer object for CampaignPhaseBase

    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap = {
        {MsgId::kUcmmReset, [this](Message& m) -> FuncId { return ucmmReset(m); }},
    };
};
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCCAMPAIGN_HPP
