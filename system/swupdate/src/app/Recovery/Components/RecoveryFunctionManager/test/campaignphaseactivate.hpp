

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseactivate.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEACTIVATE_HPP
#define CAMPAIGNPHASEACTIVATE_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
class CampaignPhaseActivate : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseActivate>;

    /// Explicit parameterized constructor
    CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseActivate(const CampaignPhaseActivate&) = delete;
    /// Move Semantics
    CampaignPhaseActivate(CampaignPhaseActivate&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseActivate& operator=(const CampaignPhaseActivate& that) = delete;
    /// Move Semantics
    CampaignPhaseActivate& operator=(CampaignPhaseActivate&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseActivate() = default;

    PhaseId proc(Message& msg) override;

    PhaseId updateFinish(Message& msg);

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kWorking = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };
    friend inline std::ostringstream& operator<<(std::ostringstream& out, const StsId& stsId)
    {
        static Map<StsId, String> stsMapStr =
            {
                {StsId::kIdle, "kIdle"},
                {StsId::kWorking, "kWorking"},
                {StsId::kDone, "kDone"},
                {StsId::kCancelling, "kCancelling"},
            };
        out << "StsId::" << stsMapStr[stsId];
        return out;
    }

    PhaseId changeSts(const StsId stsId);
    PhaseId startActivating(Message& msg);
    PhaseId cancelAsRollback(Message& msg);
    PhaseId cancelAsRevert(Message& msg);

    inline const Char* logComponentName() const { return "PhaseActivate"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kFuncStartActivating, [this](Message& m) -> PhaseId { return startActivating(m); }},
    };

    PhaseMap m_workingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kUcmmUpdateFinish, [this](Message& m) -> PhaseId { return updateFinish(m); }},
        {MsgId::kUcmmCancelAsRollback, [this](Message& m) -> PhaseId { return cancelAsRollback(m); }},
        {MsgId::kFuncCancelAsRevert, [this](Message& m) -> PhaseId { return cancelAsRevert(m); }},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
