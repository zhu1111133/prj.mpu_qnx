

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphasetransfer.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASETRANSFER_HPP
#define CAMPAIGNPHASETRANSFER_HPP

#include <fstream>
#include "campaignphasebase.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
class CampaignPhaseTransfer : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseTransfer>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kTransfer = 1U,
        kUpdating = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };
    enum class BlockCounterCheckedResult : UInt8
    {
        kExpected = 0U,       // Ok
        kDuplicated = 1U,     // OK
        kNotContinuous = 2U,  // Not OK
    };

    /// Explicit parameterized constructor
    CampaignPhaseTransfer(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseTransfer(const CampaignPhaseTransfer&) = delete;
    /// Move Semantics
    CampaignPhaseTransfer(CampaignPhaseTransfer&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseTransfer& operator=(const CampaignPhaseTransfer& that) = delete;
    /// Move Semantics
    CampaignPhaseTransfer& operator=(CampaignPhaseTransfer&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseTransfer() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId ucmTransferStart(const Message& msg);
    PhaseId ucmTransferData(Message& msg);
    PhaseId ucmTransferExit(Message& msg);
    Bool prepareDir();

    void incExpectedBlockCounter();
    BlockCounterCheckedResult judgeBlockCounter(UInt64 blockCounter) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseTransfer"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kUpdating, PhaseId::kUpdating},
        {StsId::kDone, PhaseId::kCheck},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseTransfer::Error, this, std::placeholders::_1)},
        {MsgId::kPmTransferStart, std::bind(&CampaignPhaseTransfer::ucmTransferStart, this, std::placeholders::_1)},
    };

    PhaseMap m_transferMap{
        {MsgId::kError, std::bind(&CampaignPhaseTransfer::Error, this, std::placeholders::_1)},
        {MsgId::kPmTransferData, std::bind(&CampaignPhaseTransfer::ucmTransferData, this, std::placeholders::_1)},
        {MsgId::kPmTransferExit, std::bind(&CampaignPhaseTransfer::ucmTransferExit, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kTransfer, m_transferMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    std::ofstream m_stream{};
    UInt64 m_expectedBlockCounter;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseTransfer::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseTransfer::StsId, String> stsMapStr = {
        {CampaignPhaseTransfer::StsId::kIdle, "kIdle"},
        {CampaignPhaseTransfer::StsId::kTransfer, "kTransfer"},
        {CampaignPhaseTransfer::StsId::kUpdating, "kUpdating"},
        {CampaignPhaseTransfer::StsId::kDone, "kDone"},
        {CampaignPhaseTransfer::StsId::kCancelling, "kCancelling"},
    };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASETRANSFER_HPP
