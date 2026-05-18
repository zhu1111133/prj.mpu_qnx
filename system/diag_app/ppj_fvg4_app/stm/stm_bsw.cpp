/**
 * @file stm_bsw.cpp
 * @brief STM BSW module implementation for MPU Controller State Machine.
 *
 * Provides initialization, HR IPC channel management, and state-change
 * notification for the SM_CORE Controller SM (S_Startup -> S_ShutdownVrte).
 * HR IPC channels used:
 *   - ch6 (cpu2mcu_ins4ch6): MCU -> MPU  (sleep/shutdown request)
 *   - ch7 (cpu2mcu_ins4ch7): MPU -> MCU  (running notification / sleep ACK)
 */
#include "stm_bsw.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <thread>

#include "sm_manager.hpp"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
// PRQA S 3160,5228,2701,3840,2314,3080,4117,3718,4038,4126,2839,5223,5017,5029,3803 EOF

namespace
{
constexpr std::uint32_t kSmp1KbLen{1024U};
constexpr std::uint32_t kRetrySleepMs{1000U};
constexpr std::int32_t kHrPollTimeoutMs{200};
constexpr const char* kSmpCfgFile{"/opt/app/diag_app/etc/EvM_ipcfhal_config.json"};

constexpr std::uint32_t kStmSleepShutdownRequestWord{
    static_cast<std::uint32_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint32_t kStmRunningNotificationWord{
    static_cast<std::uint32_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0OnRunning_e)};
constexpr std::uint32_t kStmShutdownOngoingWord{
    static_cast<std::uint32_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint32_t kStmReprogrammingWord{
    static_cast<std::uint32_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0OnProgramming_e)};

constexpr const char* kIpcStmRxCfgName{"cpu2mcu_ins4ch6"};
constexpr const char* kIpcStmTxCfgName{"cpu2mcu_ins4ch7"};

ipcfhal_chan_t ipcf_stm_ch{};
bool flag_stm_initialized{false};
ipcfhal_chan_t ipcf_stm_ch_tx{};
bool flag_stm_initialized_tx{false};
std::atomic_uint8_t g_prevControllerState{
static_cast<std::uint8_t>(ControllerSmState::kUnknown)};

// PRQA S 2000, 4290, 3000, 3230, 4074, 3363, 3803 ++
/**
 * @brief Retry-wrapper around hb_ipcfhal_send.
 *
 * Attempts to send @p len bytes from @p data on @p channel. Retries up to 5
 * times (sleeping @ref kRetrySleepMs ms between attempts) if the underlying
 * send does not transfer the expected number of bytes.
 *
 * @param[in] channel  Pointer to the IPC channel handle to transmit on.
 * @param[in] data     Pointer to the byte buffer to send.
 * @param[in] len      Number of bytes to send.
 * @return 0 on success, -1 if all retries are exhausted.
 */
std::int32_t ipcfhal_send(ipcfhal_chan_t* channel, const std::uint8_t* data, std::int32_t len)
{
    std::int32_t retry_count = 5;

    while ((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(kRetrySleepMs));
    }

    if (retry_count == 0)
    {
        std::cerr << "ipcfhal_send fail!" << std::endl;
        return -1;
    }

    return 0;
}
// PRQA S 2000, 4290, 3000, 3230, 4074, 3363, 3803 --

/**
 * @brief Checks whether a received IPC message is a sleep/shutdown request.
 *
 * A valid sleep request is a 4-byte little-endian payload whose uint32 enum
 * value equals @ref kStmSleepShutdownRequestWord.
 *
 * @param[in] msg  Message buffer received from MCU over ch6.
 * @return true if @p msg carries a sleep/shutdown request, false otherwise.
 */
bool IsSleepRequestMessage(const std::vector<std::uint8_t>& msg)
{
    if (msg.size() != sizeof(std::uint32_t))
    {
        return false;
    }

    const std::uint32_t value_le =
        static_cast<std::uint32_t>(msg[0]) |
        (static_cast<std::uint32_t>(msg[1]) << 8U) |
        (static_cast<std::uint32_t>(msg[2]) << 16U) |
        (static_cast<std::uint32_t>(msg[3]) << 24U);

    return value_le == kStmSleepShutdownRequestWord;
}

/**
 * @brief Checks whether a received IPC message is a reprogramming-mode notification.
 *
 * A valid reprogramming notification is a 4-byte little-endian payload whose
 * uint32 enum value equals @ref kStmReprogrammingWord
 * (stm_apuSoc0OnProgramming_e = 5).
 *
 * @param[in] msg  Message buffer received from MCU over ch6.
 * @return true if @p msg signals reprogramming mode, false otherwise.
 */
bool IsReprogrammingModeMessage(const std::vector<std::uint8_t>& msg)
{
    if (msg.size() != sizeof(std::uint32_t))
    {
        return false;
    }

    const std::uint32_t value_le =
        static_cast<std::uint32_t>(msg[0]) |
        (static_cast<std::uint32_t>(msg[1]) << 8U) |
        (static_cast<std::uint32_t>(msg[2]) << 16U) |
        (static_cast<std::uint32_t>(msg[3]) << 24U);

    return value_le == kStmReprogrammingWord;
}

std::vector<std::uint8_t> BuildLe32Payload(std::uint32_t value)
{
    return std::vector<std::uint8_t>{
        static_cast<std::uint8_t>(value & 0xFFU),
        static_cast<std::uint8_t>((value >> 8U) & 0xFFU),
        static_cast<std::uint8_t>((value >> 16U) & 0xFFU),
        static_cast<std::uint8_t>((value >> 24U) & 0xFFU)};
}
} // namespace

namespace stm {

/**
 * @brief Initializes the SM_CORE Controller State Machine instance.
 *
 * Calls SMManager::ControllerInstance().Initialize() with the compile-time
 * SMS ID, TriggerOut ID, and application identifier string. Must be called
 * once during application startup before any RequestState or TriggerToOff
 * operations are performed.
 */
void InitializeStmController()
{
    SMManager::ControllerInstance().Initialize(
        SMConfig::CTRL_SMS_ID,
        SMConfig::CTRL_TO_ID,
        "DiagApp_SM_Ctrl");
}

/**
 * @brief Registers a state-change callback on the Controller SMS proxy.
 *
 * The callback fires on every stable Controller SM state transition.
 * On the first stable entry into S_Startup (transition from kUnknown to
 * kStartup), it calls NotifyControllerRunningToMcu() to send
 * stm_apuSoc0OnRunning_e (value 2) over ch7 to inform the MCU that the
 * MPU application has reached a running state.
 *
 * @note The @p g_prevControllerState atomic is used to detect the
 *       first-time kUnknown -> kStartup transition and suppress duplicate sends.
 */
void RegisterStmControllerStartupNotifier()
{
    SMManager::ControllerInstance().SetStateChangeCallback(
        [](const std::string& state, bool in_transition)
        {
            if (in_transition)
            {
                return;
            }

            const ControllerSmState curr = SMConfig::ParseControllerSmState(state);
            const ControllerSmState prev = static_cast<ControllerSmState>(
                g_prevControllerState.exchange(static_cast<std::uint8_t>(curr),
                                              std::memory_order_acq_rel));

            if ((prev == ControllerSmState::kUnknown) &&
                (curr == ControllerSmState::kStartup))
            {
                const IpcResult send_ret = NotifyControllerRunningToMcu();
                if (send_ret == IpcResult::Ok)
                {
                    std::cout << "[STM-IPC] SM_CORE entered S_Startup (kStartup). "
                              << "Running notification (stm_apuSoc0OnRunning_e=2) sent to MCU."
                              << std::endl;
                }
                else
                {
                    std::cerr << "[STM-IPC] ERROR: Failed to send running notification to MCU (ret="
                              << static_cast<std::uint32_t>(send_ret)
                              << ")." << std::endl;
                }
            }
        });
}

/**
 * @brief Starts the dedicated HR IPC worker thread for Controller sleep handling.
 *
 * The thread loops, calling ProcessControllerRequest() on each iteration,
 * until @p stopMain is set to true. On reception of a shutdown request from
 * the MCU (via ch6), it sends an ACK over ch7 and triggers the SM_CORE
 * Controller -> S_ShutdownVrte transition.
 *
 * @param[in,out] stopMain  Shared atomic flag; set by the main thread to
 *                          signal the worker to exit gracefully.
 * @return A joinable std::thread handle for the spawned worker.
 */
std::thread StartStmHrIpcWorker(std::atomic<bool>& stopMain)
{
    return std::thread([&stopMain]()
    {
        while (!stopMain.load())
        {
            ProcessControllerRequest();
        }
    });
}

/**
 * @brief Opens and configures the Controller HR IPC channels.
 *
 * Initializes ch6 (RX: MCU -> MPU, config name @ref kIpcStmRxCfgName) and
 * ch7 (TX: MPU -> MCU, config name @ref kIpcStmTxCfgName) using the JSON
 * configuration file at @ref kSmpCfgFile. Initialization is idempotent;
 * already-initialized channels are skipped.
 *
 * @return IpcResult::Ok on success, IpcResult::NotOk if any channel
 *         getchan/init/config step fails.
 */
IpcResult initialize_stm_ipc()
{
    bool is_ok = true;
    const char* json_path = kSmpCfgFile;
    int32_t ret = 0;

    if (!flag_stm_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson(kIpcStmRxCfgName, &ipcf_stm_ch, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] STM RX channel getchan failed!" << std::endl;
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_stm_ch);
            if (ret < 0)
            {
                std::cerr << "[ERROR] STM RX channel init failed!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_stm_ch);
            if (ret < 0)
            {
                std::cerr << "[ERROR] STM RX channel config failed!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
            flag_stm_initialized = true;
        }
    }

    if (!flag_stm_initialized_tx && is_ok)
    {
        ret = hb_ipcfhal_getchan_byjson(kIpcStmTxCfgName, &ipcf_stm_ch_tx, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] STM TX channel getchan failed!" << std::endl;
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_stm_ch_tx);
            if (ret < 0)
            {
                std::cerr << "[ERROR] STM TX channel init failed!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_stm_ch_tx);
            if (ret < 0)
            {
                std::cerr << "[ERROR] STM TX channel config failed!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
            flag_stm_initialized_tx = true;
        }
    }

    if (is_ok)
    {
        std::cout << "[INFO] STM IPC channels initialized successfully." << std::endl;
    }

    return is_ok ? IpcResult::Ok : IpcResult::NotOk;
}

/**
 * @brief Releases the Controller HR IPC channels.
 *
 * Calls hb_ipcfhal_deinit() on ch6 and ch7 if they were previously
 * initialized, and resets the initialization flags. Safe to call multiple
 * times.
 */
void deinitialize_stm_ipc()
{
    if (flag_stm_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_stm_ch);
        flag_stm_initialized = false;
    }
    if (flag_stm_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_stm_ch_tx);
        flag_stm_initialized_tx = false;
    }
}

/**
 * @brief Sends a raw byte message to the MCU over ch7 (TX channel).
 *
 * Wraps ipcfhal_send() with the configured TX channel handle.
 *
 * @param[in] transmit_msg  Byte vector to transmit.
 * @return IpcResult::Ok on success, IpcResult::NotOk if the send fails.
 */
IpcResult stm_ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg)
{
    const std::int32_t send_ret = ipcfhal_send(&ipcf_stm_ch_tx,
                                               transmit_msg.data(),
                                               static_cast<std::int32_t>(transmit_msg.size()));
    if (send_ret < 0)
    {
        std::cerr << "STM IPC: send to MCU failed!" << std::endl;
        return IpcResult::NotOk;
    }
    return IpcResult::Ok;
}

/**
 * @brief Receives a raw byte message from the MCU over ch6 (RX channel).
 *
 * Resizes @p buf to @p max_len, calls hb_ipcfhal_recv(), then trims @p buf
 * to the actual received length. Returns IpcResult::Timeout if no message
 * arrived within @p timeout_ms milliseconds.
 *
 * @param[out] buf         Buffer to fill with received bytes; resized to
 *                         actual received length on success, cleared on timeout.
 * @param[in]  max_len     Maximum number of bytes to receive (must be > 0
 *                         and <= UINT32_MAX).
 * @param[in]  timeout_ms  Receive timeout in milliseconds.
 * @return IpcResult::Ok on success, IpcResult::Timeout if timed out,
 *         IpcResult::LengthTooSmall if @p max_len is 0 or exceeds UINT32_MAX,
 *         IpcResult::NotOk on other receive errors.
 */
IpcResult stm_ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms)
{
    if (max_len == 0)
    {
        return IpcResult::LengthTooSmall;
    }

    if (max_len > static_cast<std::size_t>(std::numeric_limits<std::uint32_t>::max()))
    {
        return IpcResult::LengthTooSmall;
    }

    buf.resize(max_len);
    const std::int32_t recv_ret = hb_ipcfhal_recv(buf.data(),
                                                  static_cast<std::uint32_t>(max_len),
                                                  timeout_ms,
                                                  &ipcf_stm_ch);

    if ((recv_ret != -IPCF_HAL_E_TIMEOUT) && (recv_ret < 0))
    {
        std::cerr << "stm_ipc_receive_msg: recv failed: " << recv_ret << std::endl;
        return IpcResult::NotOk;
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        buf.clear();
        return IpcResult::Timeout;
    }

    buf.resize(static_cast<std::size_t>(recv_ret));
    return IpcResult::Ok;
}

/**
 * @brief Sends the running notification byte to the MCU over ch7.
 *
 * Transmits a 4-byte little-endian payload containing
 * @ref kStmRunningNotificationWord
 * (stm_apuSoc0OnRunning_e = 2) to inform the MCU that the MPU application
 * has reached the S_Startup state and is operational.
 *
 * @return IpcResult::Ok on success, IpcResult::NotOk if the send fails.
 */
IpcResult NotifyControllerRunningToMcu()
{
    const std::vector<std::uint8_t> running_msg = BuildLe32Payload(kStmRunningNotificationWord);
    return stm_ipc_send_msg(running_msg);
}

/**
 * @brief Polls ch6 for MCU messages and dispatches them.
 *
 * Called repeatedly by the HR IPC worker thread. On each invocation:
 *  -# Returns immediately if the Controller SM is not yet ready.
 *  -# Blocks on hb_ipcfhal_recv() for up to @ref kHrPollTimeoutMs ms.
 *  -# If a valid sleep request (stm_apuSoc0ShutdownOngoing_e = 7) is received,
 *     sends an ACK over ch7, then calls SMManager::ControllerInstance().TriggerToOff()
 *     to request SM_CORE -> S_ShutdownVrte.
 *  -# If a reprogramming notification (stm_apuSoc0OnProgramming_e = 5) is received,
 *     logs the event and returns (OTA flow handled by diag session path).
 *  -# Logs and ignores unrecognised messages.
 */
void ProcessControllerRequest()
{
    if (!SMManager::ControllerInstance().IsReady())
    {
        return;
    }

    std::vector<std::uint8_t> recv_buf{};
    const IpcResult recv_ret = stm_ipc_receive_msg(recv_buf, kSmp1KbLen, kHrPollTimeoutMs);
    if (recv_ret != IpcResult::Ok)
    {
        return;
    }

    if (IsSleepRequestMessage(recv_buf))
    {
        // Sleep/shutdown request (stm_apuSoc0ShutdownOngoing_e = 7):
        // Send ACK to MCU and trigger SM_CORE -> S_ShutdownVrte.
        const std::vector<std::uint8_t> ack_msg = BuildLe32Payload(kStmShutdownOngoingWord);
        const IpcResult ack_ret = stm_ipc_send_msg(ack_msg);
        if (ack_ret == IpcResult::Ok)
        {
            std::cout << "[STM-IPC] Sleep ACK sent (stm_apuSoc0ShutdownOngoing_e=7) to MCU."
                      << std::endl;
        }
        else
        {
            std::cerr << "[STM-IPC] ERROR: Failed to send sleep ACK to MCU (ret="
                      << static_cast<std::uint32_t>(ack_ret)
                      << ")." << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        std::cout << "[STM-IPC] Requesting SM_CORE -> S_ShutdownVrte." << std::endl;
        (void)SMManager::ControllerInstance().TriggerToOff();

        std::cout << "[STM-IPC] Shutdown triggered. Waiting for STM/EM managed shutdown sequence."
                  << std::endl;
    }
    else if (IsReprogrammingModeMessage(recv_buf))
    {
        // Reprogramming-mode notification (stm_apuSoc0OnProgramming_e = 5):
        // The MCU signals that the ECU has entered reprogramming mode.
        // Log and return; actual OTA/programming flow is driven by the diagnostic session path.
        std::cout << "[STM-IPC] Reprogramming mode notification received from MCU "
                  << "(stm_apuSoc0OnProgramming_e=" << kStmReprogrammingWord
                  << ")." << std::endl;
    }
    else
    {
        std::cerr << "[STM-IPC] Unknown message from MCU (expected sleep 0x"
                  << std::hex << kStmSleepShutdownRequestWord
                  << " or reprogramming 0x" << kStmReprogrammingWord
                  << std::dec << " as 4-byte LE payload). Received "
                  << recv_buf.size() << " bytes. Ignoring." << std::endl;
    }
}

} // namespace stm
