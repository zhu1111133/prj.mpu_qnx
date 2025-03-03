/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryFunctionManager/inc/campaignphaseswp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASESWP_HPP
#define CAMPAIGNPHASESWP_HPP

#include "campaignphasebase.hpp"
#include "swpkgmgr.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
class CampaignPhaseSwp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseSwp>;
    ///  constructor
    CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, SwPkgMgr::Ptr& swPkgMgr);

    /// Copy Semantics
    CampaignPhaseSwp(const CampaignPhaseSwp&) = delete;
    /// Move Semantics
    CampaignPhaseSwp(CampaignPhaseSwp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseSwp& operator=(const CampaignPhaseSwp& that) = delete;
    /// Move Semantics
    CampaignPhaseSwp& operator=(CampaignPhaseSwp&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseSwp();

    PhaseId proc(Message& msg) override;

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
                {StsId::kCancelling, "kCancelling"},
                {StsId::kDone, "kDone"},
            };
        out << "StsId::" << stsMapStr[stsId];
        return out;
    }

    PhaseId changeSts(const StsId stsId);
    PhaseId ucmProcessSwPackage(Message& msg);
    PhaseId dupProcessSwPackageRes(Message& msg);

    PhaseId updateFailed(Message& msg);
    Bool getSocArtifact(Artifact& artifact) const;

    inline const Char* logComponentName() const
    {
        return "PhaseSwp";
    }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kIdle}};

    PhaseMap m_idleMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kPmProcessSwPackage, [this](Message& m) -> PhaseId { return ucmProcessSwPackage(m); }},

    };

    PhaseMap m_workingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kPmProcessSwPackage, [this](Message& m) -> PhaseId { return ucmProcessSwPackage(m); }},
        {MsgId::kFuncStartUpdating, [this](Message& m) -> PhaseId { return dupProcessSwPackageRes(m); }},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    SwPkgMgr::Ptr m_swPkgMgr;  /// package manager object
    Bool m_endPercent;
    std::thread m_percentThread;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASESWP_HPP
