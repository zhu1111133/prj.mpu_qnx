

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasecheck.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASECHECK_HPP
#define CAMPAIGNPHASECHECK_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
class CampaignPhaseCheck : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCheck>;
    /// constructor
    CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseCheck(const CampaignPhaseCheck&) = delete;
    /// Move Semantics
    CampaignPhaseCheck(CampaignPhaseCheck&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseCheck& operator=(const CampaignPhaseCheck& that) = delete;
    /// Move Semantics
    CampaignPhaseCheck& operator=(CampaignPhaseCheck&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseCheck() = default;

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kSecurityCheck = 1U,
        kChecking = 2U,
        kModeChange = 3U,
        kModeRestore = 4U,
        kDone = 5U,
        kCancelling = 6U,
        kReverting = 7U,
    };

    friend inline std::ostringstream& operator<<(std::ostringstream& out, const StsId& stsId)
    {
        static Map<StsId, String> stsMapStr =
            {
                {StsId::kIdle, "kIdle"},
                {StsId::kSecurityCheck, "kSecurityCheck"},
                {StsId::kChecking, "kChecking"},
                {StsId::kModeChange, "kModeChange"},
                {StsId::kModeRestore, "kModeRestore"},
                {StsId::kDone, "kDone"},
                {StsId::kCancelling, "kCancelling"},
                {StsId::kReverting, "kReverting"},
            };

        out << "StsId::" << stsMapStr[stsId];
        return out;
    }

    PhaseId changeSts(const StsId stsId);

    PhaseId verifyCheckReq(Message& msg);
    PhaseId verifyCheckRes(Message& msg);

    inline const Char* logComponentName() const { return "PhaseCheck"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kVp},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kDaUpgradeStart, [this](Message& m) -> PhaseId { return verifyCheckReq(m); }},
    };

    PhaseMap m_checkingMap = {
        {MsgId::kError, [this](Message& m) -> PhaseId { return Error(m); }},
        {MsgId::kSecurityCheck, [this](Message& m) -> PhaseId { return verifyCheckRes(m); }},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECHECK_HPP
