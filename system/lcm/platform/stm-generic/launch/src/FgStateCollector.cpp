#include <algorithm>

#define STM_LOG_CONTEXT LCH
#include "logging.hpp"

#include "FgStateCollector.hpp"
#include "pm/IShutdownStateReceiver.hpp"
#include "pm/IProcessIntegrityNotifier.hpp"
#include "global_config.hpp"

namespace stm
{
namespace launch
{

/*process integrity check result value*/
constexpr const uint8_t PROCESS_INTEGRITY_OK = 0x55;    /*PRQA S 2300 */
constexpr const uint8_t PROCESS_INTEGRITY_NOK = 0xAA;   /*PRQA S 2300 */

FgStateCollector::FgStateCollector(
    pm::IBSWShutdownStateReceiver &bsw_shutdown_state_receiver,
    pm::IMachineFgShutdownStateReceiver &machine_fg_shutdown_state_receiver,
    pm::IProcessIntegrityNotifier *process_integrity_notifier)
: IAswLaunchResultObserver{}
, _bsw_shutdown_state_receiver{bsw_shutdown_state_receiver}
, _machine_fg_shutdown_state_receiver{machine_fg_shutdown_state_receiver}
, _start_func_groups_checkinglist{FunctionGroupPlatformFG::NAME, FunctionGroupSysModeFG::NAME, FunctionGroupHlAppFG::NAME}
, _stop_func_groups_checkinglist{FunctionGroupPlatformFG::NAME, FunctionGroupSysModeFG::NAME, FunctionGroupHlAppFG::NAME}
, _process_integrity_notifier{process_integrity_notifier}
{

}

FgStateCollector::~FgStateCollector()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void FgStateCollector::AswLaunchResult(bool is_ready_launch)
{
    LOG_INFO << "is_ready_launch:" << is_ready_launch;
    if (is_ready_launch == false) {
        checkFgStart(FunctionGroupHlAppFG::NAME);
        checkFgStop(FunctionGroupHlAppFG::NAME);
    }
}

void FgStateCollector::checkFgStart(const std::string &fg_name)
{
    if (not _start_func_groups_checkinglist.empty()) {
        const auto iter = std::find(_start_func_groups_checkinglist.begin(), _start_func_groups_checkinglist.end(), fg_name);
        if (iter != _start_func_groups_checkinglist.end()) {
            std::ignore = _start_func_groups_checkinglist.erase(iter);
        }
        if (_start_func_groups_checkinglist.empty()) {
            LOG_DEBUG <<  "All groups start, report successful";
            reportFgStateSetResult(PROCESS_INTEGRITY_OK);
        }
    }
}

void FgStateCollector::checkFgStop(const std::string &fg_name)
{
    if (not _stop_func_groups_checkinglist.empty()) {
        const auto iter = std::find(_stop_func_groups_checkinglist.begin(), _stop_func_groups_checkinglist.end(), fg_name);
        if (iter != _stop_func_groups_checkinglist.end()) {
            std::ignore = _stop_func_groups_checkinglist.erase(iter);
        }

        if (_stop_func_groups_checkinglist.empty()) {
            LOG_DEBUG <<  "All app stoped,machineFG go to shutdown";
            _bsw_shutdown_state_receiver.BSWShutdownPhaseFinished();
        }
    }
}

void FgStateCollector::reportFgStateSetResult(uint8_t result)
{
    LOG_DEBUG << "NotifyProcessIntegrity " << ((result == 0x55) ? "success" : "failed");
    if (_process_integrity_notifier != nullptr) {
        _process_integrity_notifier->NotifyProcessIntegrity(result);
    }
}

void FgStateCollector::ReportFgStateSetFailed(const std::string &fg_name)
{
    LOG_DEBUG;
    checkFgStop(fg_name);
    reportFgStateSetResult(PROCESS_INTEGRITY_NOK);
}

void FgStateCollector::ReceiveFgStateSetOK(const std::string &fg_name, const std::string &fg_state)
{
    // fg shutdown case
    if (fg_state == FunctionGroupCommon::OFF) {
        checkFgStop(fg_name);
        return;
    }

    checkFgStart(fg_name);

    if ((fg_name == FunctionGroupMachineFG::NAME) && (fg_state == FunctionGroupMachineFGState::SHUTDOWN)) {
        LOG_DEBUG <<  "MachineFG shutdown successfull, go to shutdown os";
        _machine_fg_shutdown_state_receiver.MachineFgShutdownPhaseFinished();
    }
}

}  // namespace launch
}  // namespace stm
