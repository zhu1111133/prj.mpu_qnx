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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funchistory.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef FUNCHISTORY_HPP
#define FUNCHISTORY_HPP

#include "functionbase.hpp"
#include "componentParameterRef.hpp"
#include "messageid.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2322, 2328, 2336, 2502, 2524, 4055, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// #include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/ // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::MsgId;

/// Class that manages the history statechart.
class FuncHistory : public FunctionBase
{
public:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kGetHistory = 1U,
    };

    /// Parameterized constructor.
    /* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
    FuncHistory(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase{paraRef, FuncId::kHistory, event}
    {
    }

    /// Default destructor.
    ~FuncHistory() override = default; /*PRQA S 0204 EOF*/

    /// Default constructor.
    FuncHistory() = delete;
    /// Copy constructor.
    FuncHistory(const FuncHistory&) = delete;
    /// Move constructor.
    FuncHistory(FuncHistory&&) = delete;
    /// Copy assignment.
    FuncHistory& operator=(const FuncHistory&) = delete;
    /// Move assignment.
    FuncHistory& operator=(FuncHistory&&) = delete;

    /// \brief Method responsible for starting the process depending on the message ID
    ///
    /// \param[in] msg the id of the message
    /// \return associated function ID
    FuncId proc(Message& msg) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "funchistory"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    /// \brief Method responsible for changing the status
    ///
    /// \param[in] stsId the expected status
    /// \return associated function ID
    FuncId changeSts(const StsId stsId);

    /// \brief Requester from Vpm to call GetHistory
    ///
    /// \param[in] msg the id of the message
    /// \return associated function ID
    FuncId vpmGetCampaignHistory(Message& msg);

    /// \brief Response to the request from Pm
    ///
    /// \param[in] msg the id of the message
    /// \return associated function ID
    FuncId pmGetHistory(Message& msg);

    StsId m_stsId{StsId::kIdle};    /// variable that holds the status id
    std::uint64_t m_timestampGE{};  /// variable that holds the GE timestamp
    std::uint64_t m_timestampLT{};  /// variable that holds the LT timestamp

    /// Idle map
    /* RULECHECKER_comment(1,6, check_clean_global_namespace, "false positive, see PWI #27172", false); */
    Map<MsgId, std::function<FuncId(Message&)>> m_idleMap{
        {MsgId::kError, std::bind(&FuncHistory::Error, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&FuncHistory::vpmGetCampaignHistory, this, std::placeholders::_1)},
    };

    /// History map
    /* RULECHECKER_comment(1,6, check_clean_global_namespace, "false positive, see PWI #27172", false); */
    Map<MsgId, std::function<FuncId(Message&)>> m_getHistoryMap{
        {MsgId::kError, std::bind(&FuncHistory::Error, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&FuncHistory::pmGetHistory, this, std::placeholders::_1)},
    };

    /// Status map
    /* RULECHECKER_comment(1,4, check_clean_global_namespace, "false positive, see PWI #27172", false); */
    Map<StsId, Map<MsgId, std::function<FuncId(Message&)>>> m_stsMap{
        {StsId::kIdle, m_idleMap},             /// status map kIdle: m_idleMap
        {StsId::kGetHistory, m_getHistoryMap}  /// status map kGetHistory: m_getHistoryMap
    };
};

inline std::ostringstream& operator<<(std::ostringstream& out, const FuncHistory::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<FuncHistory::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {FuncHistory::StsId::kIdle, "kIdle"},
            {FuncHistory::StsId::kGetHistory, "kGetHistory"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
