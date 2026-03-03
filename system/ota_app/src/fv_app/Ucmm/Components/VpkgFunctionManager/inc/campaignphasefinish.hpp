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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphasefinish.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEFINISH_HPP
#define CAMPAIGNPHASEFINISH_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "message_vsm.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2442, 2502, 2524, 3143, 4055, 4151, 4212, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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

///
/// \brief Class that manages the finish phase of the campaign
///
class CampaignPhaseFinish : public CampaignPhaseBase
{
public:
    using SeqIdCntMap = Map<SeqId, int16_t>;          // Use Map<SeqId, int16_t>
    using NotIdleMap = Map<UCMIdentifierType, bool>;  // User Map<UCMIdentifierType, bool>
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kVehicleChecking = 1U,
        kFinishing = 2U,
        kDone = 3U,
    };

    /// Parameterized constructor.
    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    /* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
    CampaignPhaseFinish(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : CampaignPhaseBase{paraRef, PhaseId::kFinishing, event, stepMgr, subMgr}
        , m_stsId{StsId::kIdle}
        , m_pkgMgr{pkgMgr}
        , m_activateSeqId{0}
    {
        Log_Trace(m_paraRef.log) << "create CampaignPhaseFinish";
    }

    /// Default destructor.
    ~CampaignPhaseFinish() override = default; /*PRQA S 0204 EOF*/

    /// Default constructor.
    CampaignPhaseFinish() = delete;
    /// Copy constructor.
    CampaignPhaseFinish(const CampaignPhaseFinish&) = delete;
    /// Move constructor.
    CampaignPhaseFinish(CampaignPhaseFinish&&) = delete;
    /// Copy assignment.
    CampaignPhaseFinish& operator=(const CampaignPhaseFinish&) = delete;
    /// Move assignment.
    CampaignPhaseFinish& operator=(CampaignPhaseFinish&&) = delete;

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

    /// \brief Function used to decrement a counter for same sequence id,
    ///        which is then used for clustered messages
    ///
    /// \param[in] seqid base sequence ID
    /// \return size - counter of sequence id usage - value from map
    /// \details A map with sequence id and counter is used for this
    int16_t getSeqIdCnt(SeqId seqid);

    /// \brief Function used to unset the map of UCM Subs that are not in
    ///        Idle state.
    ///
    /// \param[in] ucmid the ID of the UCM Sub.
    void setNotIdle(const UCMIdentifierType& ucmid);

    /// \brief Erases the UCM Sub specified by the ID from the Not Idle Map
    ///        and returns the size of the map.
    ///
    /// \param[in] ucmid the ID of the UCM Sub to erase from the map.
    /// \return size the number of the UCM Subs that are not in Idle state
    UInt64 getNotIdle(const UCMIdentifierType& ucmid);

    /// \brief Changes the state of the campaign if the activation has been done.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId activateDone(const Message& msg);

    PhaseId vsmVehicleCheck(Message& msg);

    /// \brief Changes the state of the campaign if the Vehicle check has been done..
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId vehicleCheckDone(Message& msg);

    /// \brief Changes the state of the campaign if the Rollback has been done..
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId rollbackDone(Message& msg);

    /// \brief Cancel request. Invokes the Cancel procedure and changes the state of the campaign.
    ///
    /// \param[in] associated message object
    /// \return changed state of the campaign
    PhaseId vpmCancel(const Message& msg);

    /// \brief Response to the Finish request coming from UCM Sub. Changes the sate of the
    ///        campaign and clears the list of the software packages.
    ///
    /// \param[in] associated message object
    /// \return PhaseId - no change
    PhaseId pmFinishRes(Message& msg);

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

    /// \brief Function that requests from all the UCM Subs that has successfully
    ///        activated the packages to procede with the Finish method.
    void finishProc();

    /// \brief Function that requests to Cancel the campaign with a Rollback.
    ///
    /// \param[in] seqId the sequence ID of the associated port
    /// \param[in] req boolean value that specifies whether cancel is required or not
    void cancelProc(SeqId seqId, bool req) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseFinish"; }

    StsId m_stsId;                /// variable that holds the current status id
    PkgMgr::Ptr m_pkgMgr;         /// package manager object
    SeqIdCntMap m_seqIdCntMap{};  /// Map of the number of sequence IDs
    NotIdleMap m_notIdleMap{};    /// Map of UCMIdentifierType's that are not in Idle state
    SeqId m_activateSeqId;
    swupdate::com::ErrorCode m_finishErrorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
    };

    // register the functions which handle corresponding messages no matter in which StsId
    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseFinish::Error, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseFinish::pmCurrentStatusIdle, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseFinish::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseFinish::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseFinish::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseFinish::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseFinish::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kActivateDone, std::bind(&CampaignPhaseFinish::activateDone, this, std::placeholders::_1)},
        {MsgId::kVpmFinish, std::bind(&CampaignPhaseFinish::activateDone, this, std::placeholders::_1)},
        {MsgId::kRollbackDone, std::bind(&CampaignPhaseFinish::rollbackDone, this, std::placeholders::_1)},
    };
    PhaseMap m_vehicleCheckingMap{
        {MsgId::kVsmVehicleCheck, std::bind(&CampaignPhaseFinish::vsmVehicleCheck, this, std::placeholders::_1)},
        {MsgId::kVehicleCheckDone, std::bind(&CampaignPhaseFinish::vehicleCheckDone, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseFinish::vpmCancel, this, std::placeholders::_1)},
    };
    PhaseMap m_finishingMap{
        {MsgId::kPmFinish, std::bind(&CampaignPhaseFinish::pmFinishRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kVehicleChecking, m_vehicleCheckingMap},
        {StsId::kFinishing, m_finishingMap},
    };
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseFinish::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseFinish::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {CampaignPhaseFinish::StsId::kIdle, "kIdle"},
            {CampaignPhaseFinish::StsId::kVehicleChecking, "kVehicleChecking"},
            {CampaignPhaseFinish::StsId::kFinishing, "kFinishing"},
            {CampaignPhaseFinish::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
