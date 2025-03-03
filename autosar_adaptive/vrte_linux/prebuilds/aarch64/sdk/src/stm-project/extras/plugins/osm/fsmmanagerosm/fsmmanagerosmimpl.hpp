//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/osm/fsmmanagerosm/fsmmanagerosmimpl.hpp
/// @brief     State machine implementation for OSM plugin (header)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMMANAGEROSMIMPL_HPP_INCLUDED
#define FSMMANAGEROSMIMPL_HPP_INCLUDED

#include "smcosmvrte.h"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/timeoutthread.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <memory>  //std::unique_ptr
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}  // namespace eh

namespace ecucfg
{
class CIConfigManager;
}  // namespace ecucfg

namespace osm
{

class CIOperationalStateManager;

class CFsmManagerOsmImpl : public smcosmvrte::FsmBehaviour
{
public:
    CFsmManagerOsmImpl(eh::CIEventHandler&            f_eh,
                       CIOperationalStateManager&     f_osm,
                       const ecucfg::CIConfigManager& f_ecucfg);

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmManagerOsmImpl);

    /// @brief Get current state of internal state machine.
    ///
    /// @return                 state name
    std::string getCurrentState() const;

    /// @brief Accept event from EH
    ///
    /// @param f_event          Event id
    /// @param f_data           Event data
    void acceptEvent(const uint64_t f_event, const std::string& f_data);

private:
    eh::CIEventHandler&              m_eh;
    CIOperationalStateManager&       m_osm;
    std::unique_ptr<smcosmvrte::Fsm> m_fsm{nullptr};

    // We want the state PREPARE_SHUTDOWN to proceed to SHUTDOWN if it did not leave
    // PREPARE_SHUTDOWN after 60 seconds.
    std::chrono::milliseconds m_prepareShutdownTimeout =
        ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE;
    CTimeoutThread m_prepareShutdownTimeoutThread;

    // Wait until we allow a shutdown request after we started an update.
    std::chrono::milliseconds m_preventShutdownTimeout = ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE;
    CTimeoutThread            m_preventShutdownTimeoutThread;

    // Wait until we allow a shutdown request after we started an update.
    std::chrono::milliseconds m_afterRunTimeout = ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE;
    CTimeoutThread            m_delayShutdownTimeoutThread;

    bool m_diagActivity  = false;
    bool m_ucmActivity   = false;
    bool m_ponr          = false;
    bool m_rapidShutdown = true;

    void handleSetFgState(const uint64_t f_event, const std::string& f_data);

    // FSM actions
    void EntryCalibrate(void* pArg) override;
    void EntryDiagnostic(void* pArg) override;
    void EntryDiagnosticReset(void* pArg) override;
    void EntryInit(void* pArg) override;
    void EntryPrepare_Shutdown(void* pArg) override;
    void EntryRun(void* pArg) override;
    void EntryShutdown(void* pArg) override;
    void EntryUpdate(void* pArg) override;
    void ExitCalibrate(void* pArg) override;
    void ExitDiagnostic(void* pArg) override;
    void ExitDiagnosticReset(void* pArg) override;
    void ExitInit(void* pArg) override;
    void ExitPrepare_Shutdown(void* pArg) override;
    void ExitRun(void* pArg) override;
    void ExitUpdate(void* pArg) override;
    void vActivateUCMActivity(void* pArg) override;
    void vCalibrateEntered(void* pArg) override;
    void vDeactivateUCMActivity(void* pArg) override;
    void vDiagnosticEntered(void* pArg) override;
    void vDiagnosticResetEntered(void* pArg) override;
    void vPointOfNoReturnReached(void* pArg) override;
    void vPrepareShutdownEntered(void* pArg) override;
    void vPrepareShutdownReached(void* pArg) override;
    void vRunEntered(void* pArg) override;
    void vSendDiagnosticResetReqNOK(void* pArg) override;
    void vSendDiagnosticResetReqOK(void* pArg) override;
    void vSendStartUpdateReqNOK(void* pArg) override;
    void vSetPreventShutdown(void* pArg) override;
    void vShutdownEntered(void* pArg) override;
    void vShutdownReached(void* pArg) override;
    void vUpdateEntered(void* pArg) override;

    // FSM guards
    bool isDiagNotActivated(void* pArg) override;
    bool isPONRnotReached(void* pArg) override;
    bool isUCMNOTActivated(void* pArg) override;
};

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMMANAGEROSMIMPL_HPP_INCLUDED
