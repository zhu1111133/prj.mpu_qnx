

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
namespace otaclient
{
class CampaignPhaseVp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseVp>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kChecking = 1U,
        kWorking = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };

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
    ~CampaignPhaseVp() noexcept override;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId startVehiclePackageReq(const Message& msg);
    PhaseId transferVehiclePackageRes(const Message& msg);
    PhaseId transferVehiclePackageDataReq(const Message& msg);
    PhaseId transferVehiclePackageDataRes(const Message& msg);
    PhaseId updateFinish(Message& msg);

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseVp"; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kSwp},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartVehiclePackage, std::bind(&CampaignPhaseVp::startVehiclePackageReq, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kFuncTransferVehiclePackage, std::bind(&CampaignPhaseVp::transferVehiclePackageRes, this, std::placeholders::_1)},
        {MsgId::kUcmmVehiclePackageTransfer, std::bind(&CampaignPhaseVp::transferVehiclePackageDataReq, this, std::placeholders::_1)},
        {MsgId::kFuncTransferVehiclePackageData, std::bind(&CampaignPhaseVp::transferVehiclePackageDataRes, this, std::placeholders::_1)},
        {MsgId::kUcmmUpdateFinish, std::bind(&CampaignPhaseVp::updateFinish, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::atomic<Bool> m_endPercent;
    std::thread m_percentThread{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseVp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    out << "StsId::";
    switch (stsId) {
    case CampaignPhaseVp::StsId::kIdle: {
        out << "kIdle";
        break;
    }
    case CampaignPhaseVp::StsId::kChecking: {
        out << "kChecking";
        break;
    }
    case CampaignPhaseVp::StsId::kWorking: {
        out << "kWorking";
        break;
    }
    case CampaignPhaseVp::StsId::kCancelling: {
        out << "kCancelling";
        break;
    }
    case CampaignPhaseVp::StsId::kDone: {
        out << "kDone";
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

#endif  //CAMPAIGNPHASEVP_HPP
