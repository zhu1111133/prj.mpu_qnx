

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseupdating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEUPDATING_HPP
#define CAMPAIGNPHASEUPDATING_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
class CampaignPhaseUpdating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseUpdating>;

    /// Explicit parameterized constructor
    CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseUpdating(const CampaignPhaseUpdating&) = delete;
    /// Move Semantics
    CampaignPhaseUpdating(CampaignPhaseUpdating&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseUpdating& operator=(const CampaignPhaseUpdating& that) = delete;
    /// Move Semantics
    CampaignPhaseUpdating& operator=(CampaignPhaseUpdating&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseUpdating() = default;

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kUpdating = 1U,
        kCancelling = 2U,
        kDone = 3U,
    };
    friend inline std::ostringstream& operator<<(std::ostringstream& out, const StsId& stsId)
    {
        static Map<StsId, String> stsMapStr =
            {
                {StsId::kIdle, "kIdle"},
                {StsId::kUpdating, "kUpdating"},
                {StsId::kCancelling, "kCancelling"},
                {StsId::kDone, "kDone"},
            };
        out << "StsId::" << stsMapStr[stsId];
        return out;
    }

    PhaseId changeSts(const StsId stsId);
    PhaseId startUpdating(Message& msg);

    PhaseId updateFailed(Message& msg);
    PhaseId updateFinish(Message& msg);
    PhaseId cancelAsRevert(Message& msg);

    inline const Char* logComponentName() const { return "PhaseUpdating"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kFuncStartUpdating, [this](Message& m) -> PhaseId { return startUpdating(m); }},
    };

    PhaseMap m_updatingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kUcmmCancellingUpdate, [this](Message& m) -> PhaseId { return updateFailed(m); }},
        {MsgId::kUcmmUpdateFinish, [this](Message& m) -> PhaseId { return updateFinish(m); }},
        {MsgId::kUcmmCancelAsRevert, [this](Message& m) -> PhaseId { return cancelAsRevert(m); }},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kUpdating, m_updatingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEUPDATING_HPP
