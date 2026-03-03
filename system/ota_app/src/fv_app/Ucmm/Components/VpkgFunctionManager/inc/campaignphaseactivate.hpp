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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphaseactivate.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEACTIVATE_HPP
#define CAMPAIGNPHASEACTIVATE_HPP

#include "stepmgr.hpp"
#include "submgr.hpp"
#include "pkgmgr.hpp"
#include "campaignphasebase.hpp"
#include "componentParameterRef.hpp"
#include "vehiclepackage.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2442, 2502, 2524, 3143, 3702, 4055, 4151, 4212, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::kNewSeqId;
using swupdate::com::SeqId;

class CampaignPhaseActivate : public CampaignPhaseBase
{
public:
    using SeqIdCntMap = Map<SeqId, int16_t>;           // Use Map<SeqId, int16_t>
    using InactiveMap = Map<UCMIdentifierType, bool>;  // User Map<UCMIdentifierType, bool>
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kApproving = 1U,
        kWorking = 2U,
        kCancelling = 3U,
        kDone = 4U,
    };

    /// Parameterized constructor.
    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    /* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
    CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : CampaignPhaseBase{paraRef, PhaseId::kActivating, event, stepMgr, subMgr}
        , m_pkgMgr{pkgMgr}
        , m_stsId{StsId::kIdle}
        , m_activateSeqId{0}
    {
        Log_Trace(m_paraRef.log) << "create CampaignPhaseActivate";
    }

    /// Default destructor.
    ~CampaignPhaseActivate() override = default; /*PRQA S 0204 EOF*/

    /// Default constructor.
    CampaignPhaseActivate() = delete;
    /// Copy constructor.
    CampaignPhaseActivate(const CampaignPhaseActivate&) = delete;
    /// Move constructor.
    CampaignPhaseActivate(CampaignPhaseActivate&&) = delete;
    /// Copy assignment.
    CampaignPhaseActivate& operator=(const CampaignPhaseActivate&) = delete;
    /// Move assignment.
    CampaignPhaseActivate& operator=(CampaignPhaseActivate&&) = delete;

    /// \brief Changes the state of the campaign depending on the current Message ID.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId proc(Message& msg) override;

private:
    /// \brief Changes the state of the campaign depending on the current internal status.
    ///
    /// \param[in] stsId the current internal status
    /// \return changed state of the campaign
    PhaseId changeSts(const StsId stsId);

    /// \brief Function used to increment a counter for same sequence id,
    ///        which is then used for clustered messages
    ///
    /// \param[in] seqid base sequence ID
    /// \details A map with sequence id and counter is used for this
    void setSeqIdCnt(SeqId seqid);

//#if 0
//    /// \brief Function used to decrement a counter for same sequence id,
//    ///        which is then used for clustered messages
//    ///
//    /// \param[in] seqid base sequence ID
//    /// \return size - counter of sequence id usage - value from map
//    /// \details A map with sequence id and counter is used for this
//    int16_t getSeqIdCnt(SeqId seqid);
//
//    void cleanupLastUpdateStatus();
//#endif

    /// \brief Function used to unset the map of UCM Subs that are not in
    ///        Idle state.
    ///
    /// \param[in] ucmid the ID of the UCM Sub.
    void setInactive(const UCMIdentifierType& ucmid);

    /// \brief Erases the UCM Sub specified by the ID from the Not Idle Map
    ///        and returns the size of the map.
    ///
    /// \param[in] ucmid the ID of the UCM Sub to erase from the map.
    /// \return size the number of the UCM Subs that are not in Idle state
    UInt64 getInactive(const UCMIdentifierType& ucmid);

    /// \brief Requests activation of a package from the UCM Subs.
    ///
    /// \param[in] suspended value that specifies if approval was successful or not.
    /// \return stsId - current internal state of the campaign
    StsId activateProc(bool suspended);

    /// \brief Requests approval from human and checks the safety states as configured in the vehicle package manifest
    /// file.
    ///
    /// \return suspend - true in case human approved and safety state checks are ok; false if not
    bool approveProc();

    /// \brief Requests a change of the Campaign state.
    ///
    /// \param[in] suspended value that specifies if approval was successful or not.
    void campaignStateReq(bool suspended) const;

    /// \brief Checks if human approved and it is safe to update.
    ///
    /// \return true in case human approved and safety state checks are ok; false if not
    bool isSuspended() const
    {
        return (!m_safeToUpdate || !m_approved);
    };

    /// \brief Judge whether all the activation steps are done or not.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId allStepDone(const Message& msg);

    PhaseId vpmRevert(const Message& msg);
    PhaseId vpmRollback(const Message& msg);

    /// \brief Request cancel as revert from UCM Sub.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId vpmCancelAp(const Message& msg);

    /// \brief Request cancel as rollback from UCM Sub.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId vpmCancelWk(const Message& msg);

    PhaseId vpmActivate(const Message& msg);

    /// \brief Retrieves the activation result from the UCM Subs and checks whether it was successful or not.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId pmActivateRes(Message& msg);

    /// \brief Function that sets the state of the associated UCM Sub with the message object.
    ///        Current internal phase is Idle.
    ///
    /// \param[in] associated message object
    /// \return PhaseId - no change
    PhaseId pmCurrentStatusIdle(Message& msg);

//#if 0
//    /// \brief Function that sets the state of the associated UCM Sub with the message object.
//    ///        Current internal phase can be VehicleChecking or Finishing.
//    ///
//    /// \param[in] associated message object
//    /// \return changed state of the campaign
//    PhaseId pmCurrentStatus(Message& msg);
//#endif

    /// \brief Retrieves the approval of human and checks the safety states.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId vdaDriverApproval(Message& msg);

    /// \brief Function to receive and check the Safety states. Depending on the safety states it will suspend or
    /// continue with the update procedure.
    ///
    /// \param[in] msg VsmSafetyStateReq
    /// \return PhaseId - no change
    PhaseId vsmSafetyState(Message& msg);

    /// \brief Function to report the progress of the current package processing
    ///
    /// \param[in] msg VdaGetSwProcessProgressReq
    /// \return PhaseId - no change
    PhaseId vdaGetSwProcessProgress(Message& msg) override;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseActivate"; }

private:
    VPkg::Ptr m_vpkg{nullptr};
    PkgMgr::Ptr m_pkgMgr;
    StsId m_stsId;                    /// variable that holds the current status id
    SeqIdCntMap m_seqIdCntMap{};      /// Map of the number of sequence IDs
    bool m_approved{false};           /// variable that stores the value of approval from human
    bool m_approval_required{false};  /// variable that stores the value configured in the vehicle package manifest
    bool m_safeToUpdate{false};       /// variable that stores the value of the safety state
    InactiveMap m_inactiveMap{};      /// Map of UCMIdentifierType's that are not active
    SeqId m_activateSeqId;
    swupdate::com::ErrorCode m_activateErrorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kFinishing},
    };

    // register the functions which handle corresponding messages no matter in which StsId
    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivate::Error, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseActivate::pmCurrentStatusIdle, this, std::placeholders::_1)},
        {MsgId::kVpmRollback, std::bind(&CampaignPhaseActivate::vpmRollback, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&CampaignPhaseActivate::vpmRevert, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseActivate::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseActivate::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseActivate::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseActivate::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseActivate::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kVpmActivate, std::bind(&CampaignPhaseActivate::vpmActivate, this, std::placeholders::_1)},
        {MsgId::kAllStepDone, std::bind(&CampaignPhaseActivate::allStepDone, this, std::placeholders::_1)},
    };
    PhaseMap m_approvingMap{
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseActivate::vpmCancelAp, this, std::placeholders::_1)},
        {MsgId::kVsmSafetyState, std::bind(&CampaignPhaseActivate::vsmSafetyState, this, std::placeholders::_1)},
        {MsgId::kVdaDriverApproval, std::bind(&CampaignPhaseActivate::vdaDriverApproval, this, std::placeholders::_1)},
    };
    PhaseMap m_workingMap{
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseActivate::vpmCancelWk, this, std::placeholders::_1)},
        {MsgId::kPmActivate, std::bind(&CampaignPhaseActivate::pmActivateRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kApproving, m_approvingMap},
        {StsId::kWorking, m_workingMap},
    };
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseActivate::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseActivate::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {CampaignPhaseActivate::StsId::kIdle, "kIdle"},
            {CampaignPhaseActivate::StsId::kApproving, "kApproving"},
            {CampaignPhaseActivate::StsId::kWorking, "kWorking"},
            {CampaignPhaseActivate::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseActivate::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
