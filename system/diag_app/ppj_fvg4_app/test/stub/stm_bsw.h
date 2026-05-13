#ifndef STM_BSW_STUB_H_
#define STM_BSW_STUB_H_

#include <atomic>
#include <cstdint>
#include <thread>
#include <vector>

namespace stm {

enum class IpcResult : std::uint8_t {
    Ok = 0,
    NotOk = 1,
    LengthTooSmall = 2,
    Timeout = 3
};

inline void InitializeStmController() {}
inline void RegisterStmControllerStartupNotifier() {}

inline std::thread StartStmHrIpcWorker(std::atomic_bool&)
{
    return std::thread([]() {});
}

inline IpcResult initialize_stm_ipc()
{
    return IpcResult::Ok;
}

inline void deinitialize_stm_ipc() {}

inline IpcResult stm_ipc_send_msg(const std::vector<std::uint8_t>&)
{
    return IpcResult::Ok;
}

inline IpcResult stm_ipc_receive_msg(std::vector<std::uint8_t>&, std::size_t, std::int32_t)
{
    return IpcResult::Ok;
}

inline IpcResult NotifyControllerRunningToMcu()
{
    return IpcResult::Ok;
}

inline void ProcessControllerSleepRequest() {}

} // namespace stm

#endif // STM_BSW_STUB_H_
