#ifndef FG_STATE_CHECK_HPP_INCLUDED
#define FG_STATE_CHECK_HPP_INCLUDED

#include <string>
#include <vector>

#include "ecu_state/EcuState_Enum.hpp"
#include "launch/IAswLaunchResultObserver.hpp"

namespace stm
{
namespace pm
{
class IBSWShutdownStateReceiver;
class IMachineFgShutdownStateReceiver;
class IProcessIntegrityNotifier;
}

namespace launch
{
class FgStateCollector : public IAswLaunchResultObserver
{
public:
    FgStateCollector(
        pm::IBSWShutdownStateReceiver &bsw_shutdown_state_receiver,
        pm::IMachineFgShutdownStateReceiver &machine_fg_shutdown_state_receiver,
        pm::IProcessIntegrityNotifier *process_integrity_notifier);
    ~FgStateCollector() noexcept override;
    FgStateCollector(const FgStateCollector&) = delete;
    FgStateCollector(FgStateCollector&& that) = delete;
    FgStateCollector& operator=(const FgStateCollector& that) = delete;
    FgStateCollector& operator=(FgStateCollector&&) = delete;

    /// @brief if fg set state failed, report it out
    ///        also need to be erased from stop fg checking list
    /// @param fg_name 
    void ReportFgStateSetFailed(const std::string &fg_name);

    /// @brief receive fg state set OK notification
    /// @param fg_name 
    /// @param fg_state 
    void ReceiveFgStateSetOK(const std::string &fg_name, const std::string &fg_state);

    /// @brief if asw not launched, then remove it from checking list
    void AswLaunchResult(bool is_ready_launch) override;
private:
    void reportFgStateSetResult(uint8_t result);
    void checkFgStart(const std::string &fg_name);
    void checkFgStop(const std::string &fg_name);

private:
    pm::IBSWShutdownStateReceiver &_bsw_shutdown_state_receiver;
    pm::IMachineFgShutdownStateReceiver &_machine_fg_shutdown_state_receiver;
    std::vector<std::string> _start_func_groups_checkinglist;
    std::vector<std::string> _stop_func_groups_checkinglist;
    pm::IProcessIntegrityNotifier *_process_integrity_notifier;
};

}  // namespace launch
}  // namespace stm


#endif /* FG_STATE_CHECK_HPP_INCLUDED */
