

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaserevert.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEREVERT_HPP
#define CAMPAIGNPHASEREVERT_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class CampaignPhaseRevert : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseRevert>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kWorking = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };

    /// Explicit parameterized constructor
    CampaignPhaseRevert(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseRevert(const CampaignPhaseRevert&) = delete;
    /// Move Semantics
    CampaignPhaseRevert(CampaignPhaseRevert&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseRevert& operator=(const CampaignPhaseRevert& that) = delete;
    /// Move Semantics
    CampaignPhaseRevert& operator=(CampaignPhaseRevert&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseRevert() noexcept override = default;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId startRollbacking(const Message& msg);
    PhaseId startReverting(const Message& msg);
    PhaseId cancelAsRollbackRes(Message& msg);
    PhaseId cancelAsRevertRes(Message& msg);
    PhaseId getActiveBootChainRes(Message& msg);
    PhaseId updateFinish(Message& msg);
    StsId finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseRevert"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseRevert::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartRollbacking, std::bind(&CampaignPhaseRevert::startRollbacking, this, std::placeholders::_1)},
        {MsgId::kFuncStartReverting, std::bind(&CampaignPhaseRevert::startReverting, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseRevert::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmUpdateFinish, std::bind(&CampaignPhaseRevert::updateFinish, this, std::placeholders::_1)},
        //{MsgId::kFuncStartReverting, std::bind(&CampaignPhaseRevert::startReverting, this, std::placeholders::_1)},
        {MsgId::kFuncCancelAsRollback, std::bind(&CampaignPhaseRevert::cancelAsRollbackRes, this, std::placeholders::_1)},
        {MsgId::kFuncCancelAsRevert, std::bind(&CampaignPhaseRevert::cancelAsRevertRes, this, std::placeholders::_1)},
        {MsgId::kFuncGetCampaignHistory, std::bind(&CampaignPhaseRevert::getCampaignHistoryRes, this, std::placeholders::_1)},
        {MsgId::kFuncGetActiveBootChain, std::bind(&CampaignPhaseRevert::getActiveBootChainRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    String m_activeBootChain{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseRevert::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    out << "StsId::";
    switch (stsId) {
    case CampaignPhaseRevert::StsId::kIdle: {
        out << "kIdle";
        break;
    }
    case CampaignPhaseRevert::StsId::kWorking: {
        out << "kWorking";
        break;
    }
    case CampaignPhaseRevert::StsId::kDone: {
        out << "kDone";
        break;
    }
    case CampaignPhaseRevert::StsId::kCancelling: {
        out << "kCancelling";
        break;
    }
    default: {
        out << "Unknown";
        break;
    }
    }
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEREVERT_HPP
