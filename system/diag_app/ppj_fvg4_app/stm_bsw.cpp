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

constexpr std::uint8_t kStmSleepShutdownRequestByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint8_t kStmRunningNotificationByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0OnRunning_e)};
constexpr std::uint8_t kStmShutdownOngoingByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};

constexpr const char* kIpcStmRxCfgName{"cpu2mcu_ins4ch6"};
constexpr const char* kIpcStmTxCfgName{"cpu2mcu_ins4ch7"};

ipcfhal_chan_t ipcf_stm_ch{};
bool flag_stm_initialized{false};
ipcfhal_chan_t ipcf_stm_ch_tx{};
bool flag_stm_initialized_tx{false};

static int ipcfhal_send(ipcfhal_chan_t* channel, const std::uint8_t* data, int len)
{
    int retry_count = 5;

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

bool IsSleepRequestMessage(const std::vector<std::uint8_t>& msg)
{
    if (msg.empty())
    {
        return false;
    }

    return (msg.size() == 1U) && (msg[0] == kStmSleepShutdownRequestByte);
}
} // namespace

namespace stm {

void InitializeStmController()
{
    SMManager::ControllerInstance().Initialize(
        SMConfig::CTRL_SMS_ID,
        SMConfig::CTRL_TO_ID,
        "DiagApp_SM_Ctrl");
}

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

IpcResult stm_ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg)
{
    const int send_ret = ipcfhal_send(&ipcf_stm_ch_tx,
                                      transmit_msg.data(),
                                      static_cast<int>(transmit_msg.size()));
    if (send_ret < 0)
    {
        std::cerr << "STM IPC: send to MCU failed!" << std::endl;
        return IpcResult::NotOk;
    }
    return IpcResult::Ok;
}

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
    const int recv_ret = hb_ipcfhal_recv(buf.data(),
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

IpcResult NotifyControllerRunningToMcu()
{
    const std::vector<std::uint8_t> running_msg{kStmRunningNotificationByte};
    return stm_ipc_send_msg(running_msg);
}

void ProcessControllerSleepRequest()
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

    if (!IsSleepRequestMessage(recv_buf))
    {
        std::cerr << "[STM-IPC] Unknown message from MCU (expected sleep request 0x"
                  << std::hex
                  << static_cast<unsigned int>(kStmSleepShutdownRequestByte)
                  << std::dec
                  << "). Ignoring." << std::endl;
        return;
    }

    const std::vector<std::uint8_t> ack_msg{kStmShutdownOngoingByte};
    const IpcResult ack_ret = stm_ipc_send_msg(ack_msg);
    if (ack_ret == IpcResult::Ok)
    {
        std::cout << "[STM-IPC] Sleep ACK sent (stm_apuSoc0ShutdownOngoing_e=7) to MCU."
                  << std::endl;
    }
    else
    {
        std::cerr << "[STM-IPC] ERROR: Failed to send sleep ACK to MCU (ret="
                  << static_cast<unsigned int>(ack_ret)
                  << ")." << std::endl;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    std::cout << "[STM-IPC] Requesting SM_CORE -> S_ShutdownVrte." << std::endl;
    (void)SMManager::ControllerInstance().TriggerToOff();

    std::cout << "[STM-IPC] Shutdown triggered. Waiting for STM/EM managed shutdown sequence."
              << std::endl;
}

} // namespace stm
