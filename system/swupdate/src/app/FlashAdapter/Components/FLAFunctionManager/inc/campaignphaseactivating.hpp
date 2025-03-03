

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphaseactivating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEACTIVING_HPP
#define CAMPAIGNPHASEACTIVING_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;
class CampaignPhaseActivating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseActivating>;

    /// Explicit parameterized constructor
    CampaignPhaseActivating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseActivating(const CampaignPhaseActivating&) = delete;
    /// Move Semantics
    CampaignPhaseActivating(CampaignPhaseActivating&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseActivating& operator=(const CampaignPhaseActivating& that) = delete;
    /// Move Semantics
    CampaignPhaseActivating& operator=(CampaignPhaseActivating&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseActivating() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kActivating = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };

    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseActiving"; }

    PhaseId ucmGetUpgradeResult(const Message& msg) const;
    PhaseId ucmActivate(const Message& msg);

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseActivating::ucmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmActivate, std::bind(&CampaignPhaseActivating::ucmActivate, this, std::placeholders::_1)},
    };

    PhaseMap m_activatingMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kActivating, m_activatingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::ofstream m_stream{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEACTIVING_HPP
