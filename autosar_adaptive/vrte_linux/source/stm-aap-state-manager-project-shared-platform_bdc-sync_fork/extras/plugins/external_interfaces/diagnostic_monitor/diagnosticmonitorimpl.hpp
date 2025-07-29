//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorimpl.hpp
/// @brief     Diagnostic Monitor skeleton and error reporting header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef DIAGNOSTICMONITORIMPL_HPP_INCLUDED
#define DIAGNOSTICMONITORIMPL_HPP_INCLUDED

#include "ara/diag/monitor.h"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// Event definition for internally for Diagnostic Monitor plugin.
constexpr uint32_t DIAGNOSTIC_MONITOR_INIT{0U};

// Diagnostic InitMonitor Event
constexpr uint64_t EV_EH_DIAGNOSTIC_MONITOR_INIT{EV_VERSION | EV_EH | DIAGMONITOR_INTERFACE | DIAGNOSTIC_MONITOR_INIT};

// Forward declaration of CInterfaceHandler
class CIEventHandler;

/// @brief   Diagnostic Monitor Interface implementation class
/// @details This class creates the instances of ara::diag::Monitor class. On receiving an error event from any other
/// STM sub-component, it checks if the error event is mapped to an ara::diag::Monitor Instance. If a mapping is found
/// then the error is reported to Diagnostic Manager.
class CDiagnosticMonitorImpl : public CIExternalInterface
{
public:
    /// @brief Combining event ID with event data.
    struct Event
    {
        uint64_t    id;
        std::string data;
    };

    /// @brief Configuration for a diagnostic monitor.
    ///
    /// Contains monitor name as well as a list of passed or failed type events.
    struct MonitorConfig
    {
        std::string        name;
        std::vector<Event> passed;
        std::vector<Event> failed;
    };

    /// @brief     Helper class to invoke the APIs provided by ara::diag::Monitor class
    /// @details   This class provides the functionality to report an error event using the methods of
    /// ara::diag::Monitor class. This class is instantiated once for each configured DTC. A mapping between stm
    /// internal events and an instance of this class is done in the parent class (CDiagnosticMonitorImpl).
    class CDiagnosticMonitorHelper
    {
    public:
        /// @brief     Constructor
        /// @param[in] f_name              : Instance specifier for the ara::diag::Monitor interface
        /// @param[in] f_diagnosticMonitor : Reference to CDiagnosticMonitorImpl class
        explicit CDiagnosticMonitorHelper(const std::string& f_name, CDiagnosticMonitorImpl& f_diagnosticMonitor);

        /// @brief     Callback function for InitMonitor
        /// @param[in] f_initReasonType : InitMonitor reason type. See [SWS_DM_00540] for definition
        void InitMonitor(ara::diag::InitMonitorReason f_initReasonType);

        /// @brief     Method to report error event
        /// @param[in] f_status : Error event status. False if failed, true otherwise
        void sendErrorEvent(bool f_status);

    private:
        // Instance specifier for the interface
        std::string m_name;
        // Flag to store if an error was reported earlier
        bool m_errorReported = false;
        // Flag to indicate if monitor has been initialized through InitMonitor Method
        bool m_initializeMonitor = false;
        // Reference to CDiagnosticMonitorImpl class
        CDiagnosticMonitorImpl& m_diagnosticMonitor;
        // ara::diag::Monitor instance
        std::unique_ptr<ara::diag::Monitor> m_monitor;
    };

    /// @brief     Constructor
    /// @param[in] f_eh                     : Event handler reference
    /// @param[in] f_ecucfg                 : Reference to ConfigManager
    explicit CDiagnosticMonitorImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief     Deleted default constructor, copy and move assignment operator/constructor
    CDiagnosticMonitorImpl() = delete;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CDiagnosticMonitorImpl);

    /// @brief     Default destructor
    ~CDiagnosticMonitorImpl() override;

    /// @brief     Function to process stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEvent(const uint64_t f_event, const std::string& f_data = std::string());

    /// @brief     Overridden function of CInterfaceHandler to receive stm events
    /// @param[in] f_event : Event sent by Event Handler
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief     Initialize diagnostic monitor plugin by creating Diagnostic Monitor instances
    /// @param[in] f_monitorConfig : List of Monitor instance configurations
    void init(const std::vector<MonitorConfig>&& f_monitorConfig);

    /// @brief     Callback to get notified about InitMonitor
    /// @param[in] f_monitorName : Name of DiagnosticMonitor to be (re-)initialized
    void reportInitMonitor(const std::string& f_monitorName);

protected:
    // Diagnostic Monitor Service Interface Skeleton instances
    std::map<std::string, std::unique_ptr<CDiagnosticMonitorHelper>> m_monitors;

    /// @brief     Report error event to a DiagnosticMonitor
    /// @param[in] f_monitorName : Name of DiagnosticMonitor to send to
    /// @param[in] f_status      : Error event status. False if failed, true otherwise
    void sendErrorEvent(const std::string& f_monitorName, bool f_status);

private:
    // Create the Monitor instance
    void createMonitorInstance(const std::string& f_instanceIdentifierData);
    // Register instance state list to Monitor instance
    void registerStateListToMonitorInstance(const std::string&       f_monitorInstanceName,
                                            const std::string&       f_monitorInstanceId,
                                            std::vector<std::string> f_monitorInstanceStateList);
    // Register Events to Monitor instance
    void registerEventsToMonitorInstance(const std::string& f_instanceEventData);
    // Destroy registered Monitor instances
    void destroyMonitorInstance(const std::string& f_instanceIdentifier);

    // Reference to event handler object
    CIEventHandler& m_eh;
    // Reference to ecucfg object
    const ecucfg::CIConfigManager& m_ecucfg;
    // Event loop object
    CEventLoop m_events;
    // Exclude State List info
    std::vector<std::string> m_excludeStateList;

    // Mapping of kFailed error events to Diagnostic Monitor instance
    std::map<Event, std::string> m_failedEventsToMonitorTable;

    // Mapping of kPassed error events to Diagnostic Monitor instance
    std::map<Event, std::string> m_passedEventsToMonitorTable;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // DIAGNOSTICMONITORIMPL_HPP_INCLUDED
