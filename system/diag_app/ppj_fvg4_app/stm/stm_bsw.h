/**
 * @file stm_bsw.h
 * @brief Public interface for the STM BSW module (MPU VRTE Controller State Machine).
 *
 * Declares all types, enumerations, and functions for managing the SM_CORE
 * Controller SM lifecycle and the dedicated HR IPC channels used to exchange
 * state information with the MCU:
 *   - ch6 (cpu2mcu_ins4ch6): MCU -> MPU  (sleep/shutdown request)
 *   - ch7 (cpu2mcu_ins4ch7): MPU -> MCU  (running notification / sleep ACK)
 */
#ifndef SRC_STM_BSW_H_
#define SRC_STM_BSW_H_

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <thread>
#include <vector>

namespace stm {

/**
 * @brief Return codes for STM IPC operations.
 */
enum class IpcResult : std::uint8_t
{
    Ok             = 0, ///< Operation completed successfully.
    NotOk          = 1, ///< Operation failed (send/receive error).
    LengthTooSmall = 2, ///< Provided buffer length is zero or exceeds UINT32_MAX.
    Timeout        = 3  ///< Receive timed out; no message available within the deadline.
};

/**
 * @brief MPU SOC0 Controller state enumeration as defined by the MCU STM interface.
 *
 * Values are exchanged over HR IPC between the MCU and the MPU.
 * The sleep-request receiver expects a 4-byte enum payload from MCU.
 */
enum class stm_apuSoc0States_ten : std::uint32_t
{
    stm_apuSoc0NoStm_e           = 0U, ///< No STM present / not yet established.
    stm_apuSoc0Init_e            = 1U, ///< STM initializing.
    stm_apuSoc0OnRunning_e       = 2U, ///< MPU application is running (sent on S_Startup entry).
    stm_apuSoc0OnSafeState_e     = 3U, ///< MPU is in safe state.
    stm_apuSoc0OnLowPowerMode_e  = 4U, ///< MPU is in low-power mode.
    stm_apuSoc0OnProgramming_e   = 5U, ///< MPU is in programming/flashing mode.
    stm_apuSoc0OnRbEol_e         = 6U, ///< MPU is in end-of-line test mode.
    stm_apuSoc0ShutdownOngoing_e = 7U, ///< Shutdown is in progress (sleep request / ACK payload).
    stm_apuSoc0NumOfStates_e     = 8U, ///< Sentinel: total number of valid states.
    stm_apuSoc0InvalidState_e    = 9U, ///< Sentinel: invalid / unrecognised state.
};

/**
 * @brief Initializes the SM_CORE Controller State Machine instance.
 *
 * Must be called once at application startup before any RequestState or
 * TriggerToOff operations are performed on the Controller SM.
 */
void InitializeStmController();

/**
 * @brief Registers a state-change callback on the Controller SMS proxy.
 *
 * On the first stable transition from kUnknown to kStartup, sends
 * stm_apuSoc0OnRunning_e (value 2) to the MCU over ch7 to signal that
 * the MPU application has reached a running state.
 */
void RegisterStmControllerStartupNotifier();

/**
 * @brief Spawns the HR IPC worker thread for Controller sleep/shutdown handling.
 *
 * The thread polls ch6 for MCU sleep requests. On reception of
 * stm_apuSoc0ShutdownOngoing_e (value 7), it sends an ACK over ch7 and
 * triggers SM_CORE -> S_ShutdownVrte. The thread exits when @p stopMain
 * is set to true.
 *
 * @param[in,out] stopMain  Shared atomic flag set by the main thread to
 *                          signal graceful exit.
 * @return A joinable std::thread handle for the spawned worker.
 */
std::thread StartStmHrIpcWorker(std::atomic_bool& stopMain);

/**
 * @brief Opens and configures the Controller HR IPC channels (ch6 and ch7).
 *
 * Initialization is idempotent; already-initialized channels are skipped.
 *
 * @return IpcResult::Ok on success, IpcResult::NotOk on any channel failure.
 */
IpcResult initialize_stm_ipc();

/**
 * @brief Releases the Controller HR IPC channels (ch6 and ch7).
 *
 * Safe to call multiple times; already-deinitialized channels are skipped.
 */
void deinitialize_stm_ipc();

/**
 * @brief Sends a raw byte message to the MCU over ch7 (TX channel).
 *
 * @param[in] transmit_msg  Byte vector to transmit.
 * @return IpcResult::Ok on success, IpcResult::NotOk if the send fails.
 */
IpcResult stm_ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg);

/**
 * @brief Receives a raw byte message from the MCU over ch6 (RX channel).
 *
 * @param[out] buf         Filled with received bytes on success; cleared on timeout.
 * @param[in]  max_len     Maximum bytes to receive (must be > 0 and <= UINT32_MAX).
 * @param[in]  timeout_ms  Receive timeout in milliseconds.
 * @return IpcResult::Ok on success, IpcResult::Timeout if no message arrived,
 *         IpcResult::LengthTooSmall for invalid @p max_len,
 *         IpcResult::NotOk on other errors.
 */
IpcResult stm_ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms);

/**
 * @brief Sends the running notification payload to the MCU over ch7.
 *
 * Transmits stm_apuSoc0OnRunning_e (value 2) to inform the MCU that the
 * MPU has entered S_Startup and is operational.
 *
 * @return IpcResult::Ok on success, IpcResult::NotOk if the send fails.
 */
IpcResult NotifyControllerRunningToMcu();

/**
 * @brief Polls ch6 once for MCU messages (sleep/shutdown or reprogramming) and handles them.
 *
 * Called repeatedly by the HR IPC worker thread. On a valid sleep request,
 * sends an ACK over ch7 and triggers SM_CORE -> S_ShutdownVrte.
 * On a reprogramming notification, logs and returns.
 */
void ProcessControllerRequest();

} // namespace stm

#endif
