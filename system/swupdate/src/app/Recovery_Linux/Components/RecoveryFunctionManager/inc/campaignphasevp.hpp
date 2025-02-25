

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasevp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEVP_HPP
#define CAMPAIGNPHASEVP_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
class CampaignPhaseVp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseVp>;
    CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseVp(const CampaignPhaseVp&) = delete;
    /// Move Semantics
    CampaignPhaseVp(CampaignPhaseVp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseVp& operator=(const CampaignPhaseVp& that) = delete;
    /// Move Semantics
    CampaignPhaseVp& operator=(CampaignPhaseVp&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseVp();

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kChecking = 1U,
        kWorking = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };

    friend inline std::ostringstream& operator<<(std::ostringstream& out, const StsId& stsId)
    {
        static Map<StsId, String> stsMapStr =
            {
                {StsId::kIdle, "kIdle"},
                {StsId::kChecking, "kChecking"},
                {StsId::kWorking, "kWorking"},
                {StsId::kCancelling, "kCancelling"},
                {StsId::kDone, "kDone"},
            };
        out << "StsId::" << stsMapStr[stsId];
        return out;
    }

    PhaseId changeSts(const StsId stsId);
    PhaseId startVehiclePackageReq(Message& msg);

private:
    inline const Char* logComponentName() const { return "PhaseVp"; }

    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kSwp},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kFuncStartVehiclePackage, [this](Message& m) -> PhaseId { return startVehiclePackageReq(m); }},
    };

    PhaseMap m_checkingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
    };

    PhaseMap m_workingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},

    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    Bool m_endPercent;
    std::thread m_percentThread;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEVP_HPP
