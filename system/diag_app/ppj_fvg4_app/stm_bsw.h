#ifndef SRC_STM_BSW_H_
#define SRC_STM_BSW_H_

#include <cstddef>
#include <cstdint>
#include <vector>

namespace stm {

enum class IpcResult : std::uint8_t
{
    Ok = 0,
    NotOk = 1,
    LengthTooSmall = 2,
    Timeout = 3
};

enum class stm_apuSoc0States_ten : std::uint8_t
{
    stm_apuSoc0NoStm_e = 0U,
    stm_apuSoc0Init_e = 1U,
    stm_apuSoc0OnRunning_e = 2U,
    stm_apuSoc0OnSafeState_e = 3U,
    stm_apuSoc0OnLowPowerMode_e = 4U,
    stm_apuSoc0OnProgramming_e = 5U,
    stm_apuSoc0OnRbEol_e = 6U,
    stm_apuSoc0ShutdownOngoing_e = 7U,
    stm_apuSoc0NumOfStates_e = 8U,
    stm_apuSoc0InvalidState_e = 9U,
};

void InitializeStmController();
IpcResult initialize_stm_ipc();
void deinitialize_stm_ipc();
IpcResult stm_ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg);
IpcResult stm_ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms);
IpcResult NotifyControllerRunningToMcu();
void ProcessControllerSleepRequest();

} // namespace stm

#endif
