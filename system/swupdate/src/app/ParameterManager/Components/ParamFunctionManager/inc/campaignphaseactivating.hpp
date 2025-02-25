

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

/// @file         src/app/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEACTIVATING_HPP
#define CAMPAIGNPHASEACTIVATING_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::EventId;
class CampaignPhaseActivating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseActivating>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kVerify = 2U,
        kFailed = 3U,
        kDone = 4U
    };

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
    PhaseId startDecompress(Message& msg);
    PhaseId verifyFileList(Message& msg);
    PhaseId compareHash(Message& msg);

private:
    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseActivating"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kFailed, PhaseId::kCancelling},

    };

    PhaseMap m_idleMap = {
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
        {MsgId::kParameterFuncDecompress, std::bind(&CampaignPhaseActivating::startDecompress, this, std::placeholders::_1)},
    };

    PhaseMap m_verifyMap = {
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
        {MsgId::kParameterFuncListFileCheck, std::bind(&CampaignPhaseActivating::verifyFileList, this, std::placeholders::_1)},
        {MsgId::kSecurityHashCal, std::bind(&CampaignPhaseActivating::compareHash, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kVerify, m_verifyMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    Map<String, String> m_list_files{};
    Bool m_notifySTM{true};
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseActivating::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseActivating::StsId, String> stsMapStr =
        {
            {CampaignPhaseActivating::StsId::kIdle, "kIdle"},
            {CampaignPhaseActivating::StsId::kVerify, "kVerify"},
            {CampaignPhaseActivating::StsId::kFailed, "kFailed"},
            {CampaignPhaseActivating::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEACTIVING_HPP
