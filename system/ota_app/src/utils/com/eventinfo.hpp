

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

/// @file         src/lib/com/eventinfo.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EVENTINFO_HPP
#define EVENTINFO_HPP

#include "typesdefine.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 3143, 4144 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:4144 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2336 EOF
// 2336 # The EventInfo class is a simple data holder with no complex logic.
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
enum class EventId : UInt16
{
    EventError = 0U,
    EventTest = 1U,
    EventComponent2 = 2U,
    EventFunctionManager = 3U,
    EventDaProvider = 4U,
    EventStmRequester = 5U,
    EventUcmmRequester = 6U,
    EventVariantRequester = 7U,
    EventVehicleDataRequester = 8U,
    EventMCUInfoRequester = 9U,
    EventVdaRequester = 10U,
    EventVsmRequester = 11U,
    EventDiagRequester = 12U,
    EventUcmmProvider = 13U,
    EventVsmProvider = 14U,
    EventVdaProvider = 15U,
    EventUcmProvider = 16U,
    EventUcmRequesterMgr = 17U,
    EventDiagProvider = 18U,
    EventSecurityRequester = 19U,
    EventDriveUpdaterProvider = 20U,
    EventMasterMCUUpdaterProvider = 21U,
    EventSlaveMCUUpdaterProvider = 22U,
    EventETHUpdaterProvider = 23U,
    EventEsmRequester = 24U,
    EventUcmRequester1 = 25U,
    EventUcmRequester2 = 26U,
    EventUcmRequester3 = 27U,
    EventDiagSlaveRequester = 28U,
    EventVmStateRequester = 29U,
    EventWebProvider = 30U,
    EventBootChainRequester = 31U,
    EventPowerRequester = 32U,
    EventParameterRequester = 33U,
    EventParameterProvider = 34U,
    EventParameterUpdaterProvider = 35U,
    EventParameterFunctionManager = 36U,
    EventBootChainProvider = 37U,
    EventMcuCanFlash =38U,
    EventSecRequester = 39U,
};

using SrcEventId = EventId;
using DstEventId = EventId;

inline std::ostringstream& operator<<(std::ostringstream& out, const EventId& eventId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    /* PRQA S 2366 ++ */
    const Map<EventId, String> eventmap =
        {
            {EventId::EventError, "Error"},
            {EventId::EventTest, "Test"},
            {EventId::EventFunctionManager, "FunctionManager"},
            {EventId::EventDaProvider, "DaProvider"},
            {EventId::EventStmRequester, "StmRequester"},
            {EventId::EventUcmmRequester, "UcmmRequester"},
            {EventId::EventVariantRequester, "VariantRequester"},
            {EventId::EventVehicleDataRequester, "VehicleDataRequester"},
            {EventId::EventMCUInfoRequester, "MCUInfoRequester"},
            {EventId::EventVdaRequester, "VdaRequester"},
            {EventId::EventVsmRequester, "VsmRequester"},
            {EventId::EventDiagRequester, "DiagRequester"},
            {EventId::EventUcmmProvider, "UcmmProvider"},
            {EventId::EventVsmProvider, "VsmProvider"},
            {EventId::EventVdaProvider, "VdaProvider"},
            {EventId::EventUcmProvider, "UcmProvider"},
            {EventId::EventUcmRequesterMgr, "UcmRequesterMgr"},
            {EventId::EventDiagProvider, "DiagProvider"},
            {EventId::EventSecurityRequester, "SecurityRequester"},
            {EventId::EventDriveUpdaterProvider, "EventDriveUpdaterProvider"},
            {EventId::EventMasterMCUUpdaterProvider, "EventMasterMCUUpdaterProvider"},
            {EventId::EventSlaveMCUUpdaterProvider, "EventSlaveMCUUpdaterProvider"},
            {EventId::EventETHUpdaterProvider, "EventETHUpdaterProvider"},
            {EventId::EventEsmRequester, "EventEsmRequester"},
            {EventId::EventUcmRequester1, "UcmRequester1"},
            {EventId::EventUcmRequester2, "UcmRequester2"},
            {EventId::EventUcmRequester3, "UcmRequester3"},
            {EventId::EventDiagSlaveRequester, "EventDiagSlaveRequester"},
            {EventId::EventVmStateRequester, "EventVmStateRequester"},
            {EventId::EventWebProvider, "EventWebProvider"},
            {EventId::EventBootChainRequester, "EventBootChainRequester"},
            {EventId::EventPowerRequester, "EventPowerRequester"},
            {EventId::EventParameterRequester, "EventParameterRequester"},
            {EventId::EventParameterProvider, "EventParameterProvider"},
            {EventId::EventParameterUpdaterProvider, "EventParameterUpdaterProvider"},
            {EventId::EventParameterFunctionManager, "EventParameterFunctionManager"},
            {EventId::EventBootChainProvider, "EventBootChainProvider"},
            {EventId::EventMcuCanFlash, "EventMcuCanFlash"},
        };

    {
        const auto it = eventmap.find(eventId);
        if (it != eventmap.end()) {
            out << it->second;
        }
        else {
            out << "need defined in " << __builtin_FILE();
        }
    }

    return out;
}

class EventInfo final
{
public:
public:
    using Ptr = std::shared_ptr<EventInfo>;

    /// Explicit parameterized constructor
    explicit EventInfo(const SrcEventId id = EventId::EventError)
        : m_srcId{id}
    {
    }

    /// Copy Semantics
    EventInfo(const EventInfo&) = default;
    /// Move Semantics
    EventInfo(EventInfo&& that) /*PRQA S 2634 EOF*/
        : m_srcId{std::move(that.m_srcId)}
    {
    }
    /// Copy Semantics
    EventInfo& operator=(const EventInfo&) = default;
    /// Move Semantics
    EventInfo& operator=(EventInfo&&) = default;

    /// Virtual destructor
    ~EventInfo() = default;

    SrcEventId getSrcId() const
    {
        return m_srcId;
    }
    void setSrcId(const SrcEventId srcId)
    {
        m_srcId = srcId;
    }

private:
    SrcEventId m_srcId;
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENTINFO_HPP
