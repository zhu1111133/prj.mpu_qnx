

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphasecancel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASECANCEL_HPP
#define CAMPAIGNPHASECANCEL_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
class CampaignPhaseCancel : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCancel>;

    /// Explicit parameterized constructor
    CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseCancel(const CampaignPhaseCancel&) = delete;
    /// Move Semantics
    CampaignPhaseCancel(CampaignPhaseCancel&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseCancel& operator=(const CampaignPhaseCancel& that) = delete;
    /// Move Semantics
    CampaignPhaseCancel& operator=(CampaignPhaseCancel&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseCancel() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

    PhaseId updateFinish(Message& msg);

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kDone = 1U,
    };

    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseCancel"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseCancel::Error, this, std::placeholders::_1)},
        {MsgId::kFuncUpdateResult, std::bind(&CampaignPhaseCancel::updateFinish, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
