#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <array>
#include <utility>
#include <iostream>
#include <string>
#include <limits>

#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "diag_app_hard_reset.h"
#include "diag_app_soft_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_reportsupportdtc.h"
#include "diag_app_cleardtc.h"
#include "diag_app_communicationcontrol.h"
#include "diag_app_controldtcsetting.h"

//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Network includes for Ethernet register access
#include <net/if.h>
#include <unistd.h>

// Add for STM state request
#include "sm_manager.hpp"
#include <ara/diag/conversation.h>
#include <ara/diag/internal/sessioncontrol_proxy.h>
//PRQA S 3160,3160,5228,2701,3840,2427,2314,5024,3080,4117,3718,5031,5368,4038,4126,2839,5223,5017,5029,3803 EOF

bool g_reset_flag{false};

//PRQA S 2008,2323,2008,3803,4209,3804,2000,5219,4212,2956,5226,3048,5226,3048,2976 EOF
// ...existing code...

namespace
{
bool g_programming_session{false};
constexpr std::uint8_t kProgrammingSession{0x02U};
std::atomic_bool g_enteredProgrammingSession{false};
std::atomic_uint8_t g_lastSession{0U};
std::atomic_uint8_t g_prevControllerState{
static_cast<std::uint8_t>(ControllerSmState::kUnknown)};
std::atomic<bool> checkEnabled{false};
} // anonymous namespace
// PRQA S 2000, 2642, 2012 ++

namespace sm
{
    using SystemCallResult = int;
}


namespace {
void RewriteOtaFile(void)
{  
    const sm::SystemCallResult ret = system("echo 5C91 > /ota/ota_mode_signature.txt");
    g_programming_session = true;
    if (ret != 0)
    {
        /* Handle error */
    }
}
} // anonymous namespace

// PRQA S 2000, 2642, 2012 --
// Register session-change notifiers for all active diagnostic conversations.
//
// - Reads the current diagnostic session at registration time and stores it in g_lastSession.
// - Registers a callback that is invoked whenever the diagnostic session changes.
// - Detects the first transition into Programming Session and sets a one-shot flag
//   (g_enteredProgrammingSession) so the rest of the system can react (e.g., enter OTA Mode,
//   restrict services, enable special flows, etc.).
namespace
{
void RegisterSessionChangeNotifiers()
{
    // Retrieve all currently active diagnostic conversations (sessions/clients).
    const ara::core::Vector<ara::diag::Conversation::ConversationRef> rbdy_session =
        ara::diag::Conversation::GetAllConversations();

    if (!rbdy_session.empty())
    {
        for (ara::diag::Conversation& conversation : rbdy_session)
        {
            const std::uint8_t initSess =
                static_cast<std::uint8_t>(conversation.GetDiagnosticSession().Value());
            g_lastSession.store(initSess, std::memory_order_relaxed);

            std::ignore = conversation.SetDiagnosticSessionNotifier(
                [](ara::diag::SessionControlType s)
                {
                    // Persistent previous-session tracking
                    static std::atomic<std::uint8_t> prev{0U}; //PRQA S 2336 #Persistent state required across calls

                    const std::uint8_t curr = static_cast<std::uint8_t>(s);
                    g_lastSession.store(curr, std::memory_order_relaxed);
                    // Detect change: fetch old value and update prev to curr atomically.
                    const std::uint8_t old = prev.exchange(curr, std::memory_order_acq_rel);
                    if ((curr == kProgrammingSession) && (old != kProgrammingSession))
                    {
                        g_enteredProgrammingSession.store(true, std::memory_order_release);
                    }
                });
        }
    }
}
} // anonymous namespace

namespace
{
void EnableOTA(void)
{
    // ============================================================
    // Once Session changes to Programming session, check current state
    // if S_On  -> trigger S_On -> S_Ota
    // if S_Ota -> do nothing
    // ============================================================
    if (SMManager::Instance().IsReady() == true)
    {
        // 1. Get current state
        std::string currentState{};
        bool inTransition{false};

        const bool getStateSuccess = SMManager::Instance().GetCurrentState(currentState, inTransition);

        if (getStateSuccess == true)
        {
            const bool isAlreadyOta =
                (currentState.find("S_Ota") != std::string::npos);

            if (isAlreadyOta == true)
            {
                // qacpp-3804: return value explicitly discarded
                std::cout << "[DIAG_SM]: Already in OTA mode ('" << currentState << "'). "
                          << "Skipping transition." << std::endl;
            }
            else
            {
                std::cout << "[DIAG_SM]: Current state is '" << currentState << "'. "
                          << "Triggering ON->OTA..." << std::endl;

                // qacpp-4117 / 4126: return value explicitly handled
                const std::string switchResult =
                    SMManager::Instance().TriggerOnToOta();

                std::cout << "[DIAG_SM]: Transition Result=" << switchResult << std::endl;
            }
        }
        else
        {
            std::cout << "[DIAG_SM]: Failed to read current state. "
                      << "Attempting transition anyway..." << std::endl;

            const std::string switchResult =
                SMManager::Instance().TriggerOnToOta();

            std::cout << "[DIAG_SM]: Transition Result=" << switchResult << std::endl;
        }
    }
    else
    {
        std::cout << "[DIAG_SM]: Warning: State Machine not ready, "
                  << "skipping transition logic." << std::endl;
    }
}

//PRQA S 2410 ++ 
bool IsOtaUpdateRequested(void)
{
    bool flag = false;
    std::array<char, 32U> buf{};

    FILE* fp = fopen("/ota/ota_mode_signature.txt", "r");
    if (fp != nullptr)
    {
        if (fgets(buf.data(), static_cast<int>(buf.size()), fp) != nullptr)
        {
            /* remove newline if present */
            //PRQA S 5029, 5223, 2839, 2956 ++
            buf[strcspn(buf.data(), "\r\n")] = '\0';
            //PRQA S 5029, 5223, 2839, 2956 --

            if (strcmp(buf.data(), "FDE8") == 0)
            {
                flag = true;
            }
        }
        std::ignore = fclose(fp);
    }

    return flag;
}
//PRQA S 2410 --

//PRQA S 2410 ++ 
bool IsOtaprocessisrunning(void)
{
    bool flag = false;
    std::array<char, 32U> buf{};

    FILE* fp = fopen("/ota/ota_mode_signature.txt", "r");
    if (fp != nullptr)
    {
        if (fgets(buf.data(), static_cast<int>(buf.size()), fp) != nullptr)
        {
            /* remove newline if present */
            //PRQA S 5029, 5223, 2839, 2956 ++
            buf[strcspn(buf.data(), "\r\n")] = '\0';
            //PRQA S 5029, 5223, 2839, 2956 --

            if (strcmp(buf.data(), "5C91") == 0)
            {
                flag = true;
            }
        }
        std::ignore = fclose(fp);
    }

    return flag;
}
//PRQA S 2410 --

void CyclicCheckAndSetFlag()
{
    // If there is a transition into programming since last cycle, handle once
    if(g_enteredProgrammingSession.exchange(false, std::memory_order_acq_rel))
    {
       if (g_programming_session != 0)
        {
            g_programming_session = 0;
        }
        else{
            // Try to set OTA flag
            const int ret = system("sh -c 'echo ABFC > /ota/ota_mode_signature.txt'"); //PRQA S 2427, 5024, 5031, 5368

            g_reset_flag = true;
        }
    }
}

constexpr std::uint32_t kSmp4KbLen{1024U * 4U};
constexpr std::uint32_t kSmp1KbLen{1024U};
constexpr std::uint32_t kSmpSleep1s{1U};
constexpr const char* kSmpCfgFile{"/opt/app/diag_app/etc/EvM_ipcfhal_config.json"};
constexpr std::int32_t kResTimeoutVal{1800};
constexpr std::int32_t kHrPollTimeoutMs{200};
// STM IPC payload bytes (HR IPC channels 6/7, 1 KB)
// Current active protocol values:
//   sleep request = stm_apuSoc0ShutdownOngoing_e (7)
//   running notif = stm_apuSoc0OnRunning_e (2)
constexpr std::uint8_t kStmSleepShutdownRequestByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint8_t kStmRunningNotificationByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0OnRunning_e)};
constexpr std::uint8_t kStmShutdownOngoingByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint8_t kStmInvalidStateByte{
    static_cast<std::uint8_t>(stm::stm_apuSoc0States_ten::stm_apuSoc0InvalidState_e)};
// Diagnostic IPC channel config keys (existing channels 2/3)
constexpr const char* kIpcDiagRxCfgName{"cpu2mcu_ins4ch2"};
constexpr const char* kIpcDiagTxCfgName{"cpu2mcu_ins4ch3"};
// STM IPC channel config keys (new channels 6/7 for Controller state notifications)
// ch6: MCU -> MPU (receive sleep request)
// ch7: MPU -> MCU (send running notification and sleep ACK)
constexpr const char* kIpcStmRxCfgName{"cpu2mcu_ins4ch6"};
constexpr const char* kIpcStmTxCfgName{"cpu2mcu_ins4ch7"};

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

ipcfhal_chan_t ipcf_generic_ch{};        
bool flag_initialized{false};            
ipcfhal_chan_t ipcf_generic_ch_tx{};     
bool flag_initialized_tx{false}; 
// STM IPC channels (instance 4, channels 6 and 7).
// Separate from diagnostic IPC channels used by the diag service.
ipcfhal_chan_t ipcf_stm_ch{};           // STM RX: ch6  MCU -> MPU (sleep request)
bool flag_stm_initialized{false};
ipcfhal_chan_t ipcf_stm_ch_tx{};        // STM TX: ch7  MPU -> MCU (running notif + ACK)
bool flag_stm_initialized_tx{false};

struct service_context_t g_ctx{}; 

void InitServiceContext()
    {
        g_ctx.package_size = kSmp4KbLen;
        g_ctx.ipcfhal_config = kSmpCfgFile;
    }

// Determine whether a message received on the STM IPC RX channel (ch6) is a
// sleep request from the MCU.
// Current protocol: single-byte stm_apuSoc0ShutdownOngoing_e (7).
bool IsSleepRequestMessage(const std::vector<uint8_t>& msg)
{
    if (msg.empty())
    {
        return false;
    }

    return (msg.size() == 1U) && (msg[0] == kStmSleepShutdownRequestByte);
}
} // unnamed namespace

#define MODULE_NAME         "Exe_Diag_App"

namespace ipc_impl {
    // Definition of IPC status flag (declared extern in diag_app_ipc.h)
    std::atomic<bool> g_ipc_ready{false};
}

// De-initializes the global IPC channels(Rx and Tx) before the application exits.
static void cleanup_ipc(); //PRQA S 2000

// PRQA S 2000, 4290, 3000, 3230, 4074, 3363, 3803 ++
static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    int retry_count = 5;

    while((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        sleep(kSmpSleep1s); 
    }

    if (retry_count == 0)
    {
        printf("ipcfhal_send fail!\n");
        return -1;
    }

    return 0;
}
//PRQA S 2000, 4290, 3000, 3230, 4074, 3363, 3803 --

namespace {
void waitForServiceAndTrigger(uint16_t clientAddress);
void EnsureProgrammingSessionDuringOta();
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        // PRQA S 2203,2323,3803 EOF
        explicit App(const ara::core::StringView& root_ctx) 
            : mMyReadWrite{root_ctx},
              mRead_OTA_Mode{root_ctx},
			  mRead_Active_Session(root_ctx),
              mEcuResetHandlerHard{root_ctx},
              mEcuResetHandlerSoft{root_ctx},
              mSecurityAccessAppl{ara::core::String{root_ctx}},
              mGenericReadDtcUdsServiceAppl{root_ctx},
              mGenericClearDtcUdsServiceAppl{root_ctx},
              mGenericCommunicationControlUdsServiceAppl{root_ctx},
              mGenericControlDtcSettingUdsServiceAppl{root_ctx}
        {
            std::cout << "[INFO] App constructor called" << std::endl;   
        }
        
        void Init() const
        {
            std::cout << "[INFO] Initializing application" << std::endl;
            std::ignore = mMyReadWrite.Offer();
            std::ignore = mRead_OTA_Mode.Offer();
            std::ignore = mRead_Active_Session.Offer();
            std::ignore = mEcuResetHandlerHard.Offer();
            std::ignore = mEcuResetHandlerSoft.Offer();
            std::ignore = mSecurityAccessAppl.Offer();
            std::ignore = mGenericReadDtcUdsServiceAppl.Offer();
            std::ignore = mGenericClearDtcUdsServiceAppl.Offer();
            std::ignore = mGenericCommunicationControlUdsServiceAppl.Offer();
            std::ignore = mGenericControlDtcSettingUdsServiceAppl.Offer();
            std::cout << "[INFO] Service offered" << std::endl;
        }

        void Run()
        {
            // Check whether a system reset has been requested.
            // If so, clear the reset flag to avoid repeated resets
            // and trigger a system reboot
            if (g_reset_flag != 0)
            {
                g_reset_flag = 0;
                const int ret = system("reboot");
                if (ret != 0)
                {
                    /* Handle error */
                }
            }

            EnsureProgrammingSessionDuringOta();
            // Execute cyclic monitoring logic for session change and update internal flags
            CyclicCheckAndSetFlag();
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        diagapp::Read_OTA_Mode mRead_OTA_Mode;
        diagapp::Read_Active_Session mRead_Active_Session;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        diagapp::EcuResetSoftResetHandler mEcuResetHandlerSoft;
        ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
        diagapp::GenericReadDtcUdsServiceAppl mGenericReadDtcUdsServiceAppl;
        diagapp::GenericClearDtcUdsServiceAppl mGenericClearDtcUdsServiceAppl;
        diagapp::GenericCommunicationControlUdsServiceAppl mGenericCommunicationControlUdsServiceAppl;
        diagapp::GenericControlDtcSettingUdsServiceAppl mGenericControlDtcSettingUdsServiceAppl;
    };

    static void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        std::cout << "[INFO] Received signal, shutting down..." << std::endl;
        Executable::stopMain = true;
    }
} // namespace Executable

namespace {
    std::unique_ptr<ara::diag::internal::proxy::SessionControlProxy> m_sessionControlProxy;
    std::mutex              m_mutex;
    std::condition_variable m_cv;
    bool                    m_triggered { false };
    uint16_t                m_clientAddress { 0x0E80 };
} // namespace

namespace {

void onServiceAvailable(
    ara::com::ServiceHandleContainer<
        ara::diag::internal::proxy::SessionControlProxy::HandleType> handles,
    ara::com::FindServiceHandle /*findHandle*/)
{
    if (handles.empty())
    {
        std::printf("[DIAG] SessionControl service not yet available\n");
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);

    // One-shot behavior
    if (m_triggered)
    {
        return;
    }

    const auto& handle = handles.front();
    const auto iidStr = handle.GetInstanceId().ToString();

    std::printf("[DIAG] SessionControl service found, IID=%s\n",
                std::string(iidStr.data(), iidStr.size()).c_str());

    m_sessionControlProxy =
        std::make_unique<ara::diag::internal::proxy::SessionControlProxy>(handle);

    // Trigger Programming Session
    m_sessionControlProxy->SetProgrammingSession(m_clientAddress);
    g_programming_session = false;

    m_triggered = true;
    m_cv.notify_one();
}

void waitForServiceAndTrigger(uint16_t clientAddress)
{
    m_clientAddress = clientAddress;
    m_triggered = false;

    std::printf(
        "[DIAG] Registering SessionControl discovery (client=0x%04X)\n",
        clientAddress);

    auto findResult =
        ara::diag::internal::proxy::SessionControlProxy::StartFindService(
            [](ara::com::ServiceHandleContainer<
                   ara::diag::internal::proxy::SessionControlProxy::HandleType> handles,
               ara::com::FindServiceHandle findHandle)
            {
                onServiceAvailable(std::move(handles), findHandle);
            },
            ara::com::InstanceIdentifier("1"));

    if (!findResult.HasValue())
    {
        std::printf("[ERROR] StartFindService failed\n");
        return;
    }

    // Wait until programming session triggered
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, []() -> bool { return m_triggered; });
    }

    ara::diag::internal::proxy::SessionControlProxy::StopFindService(
        findResult.Value());

    std::printf("[DIAG] Programming session triggered successfully\n");
}

void EnsureProgrammingSessionDuringOta()
{
    if (IsOtaprocessisrunning() == false)
    {
        return;
    }
    else
    {
        const std::uint8_t session = g_lastSession.load(std::memory_order_acquire);
        if ( (session != kProgrammingSession) && (g_programming_session == true) )
        {
            waitForServiceAndTrigger(0x0E80);
        }
    }
}

} // namespace

namespace diagapp {

// PRQA S 2000 # Required global function for IPC interface; legacy/compatibility.
bool initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson(kIpcDiagRxCfgName, &ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] RX channel getchan failed!" << std::endl;
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                std::cerr << "[ERROR] RX channel init failed!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&ipcf_generic_ch);
           if (ret < 0) {
                std::cerr << "[ERROR] RX channel config failed!" << std::endl;
                is_ok = false;
           }
        }

        if(is_ok) {
            flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson(kIpcDiagTxCfgName, &ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] TX channel getchan failed!" << std::endl;
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << " Channel[] failed with hb_ipcfhal_init!" << std::endl;
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << "Channel failed with hb_ipcfhal_config!" << std::endl;
                is_ok = false;
            }
        }

        if(is_ok) {
            flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        std::cout << "[INFO] IPC channels initialized successfully." << std::endl;
    }

    return is_ok; 
}

} // namespace diagapp

namespace stm {

// initialize_stm_ipc:
//   Opens and configures the two HR IPC channels dedicated to Controller state
//   machine notifications (separate from the diagnostic request/response channels).
//     ch6 (ipcf_stm_ch)    : MCU -> MPU  receive sleep request
//     ch7 (ipcf_stm_ch_tx) : MPU -> MCU  send running notification / sleep ACK
//   These channels are intentionally kept separate from the diag IPC (ch2/ch3)
//   to allow independent initialization and avoid blocking diag traffic.
IpcResult initialize_stm_ipc()
{
    bool is_ok = true;
    const char* json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize STM RX channel (MCU -> MPU, ch6) ---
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

    // --- Initialize STM TX channel (MPU -> MCU, ch7) ---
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

// stm_ipc_send_msg: Transmits a message to MCU via STM TX channel (ch7, MPU->MCU).
// AUTOSAR SMS proxy (Controller) triggers the state request; this function sends the
// accompanying notification/ACK byte over the raw HR IPC path.
IpcResult stm_ipc_send_msg(const std::vector<uint8_t>& transmit_msg)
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

// stm_ipc_receive_msg: Receives a message from MCU via STM RX channel (ch6, MCU->MPU).
// The state returned by the Notifier field (TriggerOut Controller proxy) is the
// authoritative source of truth; this function receives the raw sleep-request byte.
IpcResult stm_ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, std::int32_t timeout_ms)
{
    if (max_len == 0)
    {
        return IpcResult::LengthTooSmall;
    }

    if (max_len > static_cast<size_t>(std::numeric_limits<std::uint32_t>::max()))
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

    buf.resize(static_cast<size_t>(recv_ret));
    return IpcResult::Ok;
}

// ProcessControllerSleepRequest:
//   Polls the STM RX channel (ch6, MCU->MPU) for an incoming sleep request.
//   On reception, requests the SM_CORE Controller to transition to shutdown via the
//   Controller SMS proxy (write path, AUTOSAR standard: RequestState triggers 1002).
//   This causes a graceful S_Startup -> S_ShutdownVrte transition, allowing all Adaptive
//   BSW applications to safely terminate. An ACK is then sent back to the MCU over
//   the STM TX channel (ch7) indicating success or failure.
void ProcessControllerSleepRequest()
{
    if (!SMManager::ControllerInstance().IsReady())
    {
        return;
    }

    // Receive via STM RX channel (ch6: MCU -> MPU)
    std::vector<uint8_t> recv_buf{};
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

    // DESIGN NOTE: The MCU sleep request is a SAFETY-CRITICAL command.
    // The MCU operates a watchdog timer on this request: if MPU does not ACK within
    // the timeout window, the MCU will trigger a forced PMIC power-off regardless.
    // A forced PMIC shutdown is uncontrolled and will terminate everything (including
    // any active OTA session, diagnostics, or file I/O) without any cleanup.
    // Therefore, this ACK + graceful shutdown sequence is ALWAYS executed
    // unconditionally -- no application state (OTA active, diagnostics in progress,
    // etc.) shall block or delay it. A graceful S_ShutdownVrte is always preferable
    // to a forced PMIC kill.
    //
    // Send ACK to MCU **FIRST** over STM TX channel (ch7: MPU -> MCU) BEFORE calling
    // TriggerToOff(). This is critical: TriggerToOff() sends RequestState(1002) to
    // SM_CORE which immediately starts the shutdown cascade. EM will then send SIGTERM
    // (and eventually SIGKILL) to this very process. If the ACK is sent after
    // TriggerToOff(), EM can terminate Exe_Diag_App before the ACK line is reached.
    // Sending "shutdown accepted" (7) here is safe because we are unconditionally about
    // to trigger the transition.
    // Single-byte response per stm_apuSoc0States_ten protocol:
    //   stm_apuSoc0ShutdownOngoing_e (7) = shutdown accepted
    const std::vector<uint8_t> ack_msg{kStmShutdownOngoingByte};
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

    // Small delay to allow the IPC layer to flush the ACK frame into the shared-memory
    // ring buffer before the shutdown cascade can terminate this process.
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // Now trigger SM_CORE Controller shutdown via SMS proxy (write path, AUTOSAR standard).
    // TriggerToOff() internally calls RequestState(CTRL_TRIG_STARTUP_TO_OFF=1002).
    // EM may terminate this process during or shortly after this call - that is expected.
    std::cout << "[STM-IPC] Requesting SM_CORE -> S_ShutdownVrte." << std::endl;
    (void)SMManager::ControllerInstance().TriggerToOff();

    std::cout << "[STM-IPC] Shutdown triggered. Waiting for STM/EM managed shutdown sequence."
              << std::endl;
}

} // namespace stm

namespace diagapp {

// Implementation of the general request/response function
IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg, std::vector<std::uint8_t>& response_msg) {
    // 1. Send the request to MCU
    // PRQA S 3804 # Return value intentionally ignored; side effects only
    int send_ret = ipcfhal_send(
        &ipcf_generic_ch_tx,
        request_msg.data(),
        static_cast<int>(request_msg.size())
    );
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return IpcResult::NotOk;
    }

    // 2. Wait for the response from MCU
    const std::size_t max_response_len = (response_msg.capacity() > 0U) ? response_msg.capacity() : response_msg.size();
    if (max_response_len == 0U) {
        return IpcResult::LengthTooSmall;
    }

    response_msg.resize(max_response_len);

    int32_t timeout_ms = kResTimeoutVal;
    int recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<std::uint32_t>(max_response_len), timeout_ms, &ipcf_generic_ch);

    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        std::cerr << "Recv timeout: ret=" << recv_ret << std::endl;
        return IpcResult::Timeout;
    } else if (recv_ret < 0) {
        std::cerr << "Recv failed: ret=" << recv_ret << std::endl;
        // Map other errors to NotOk for now (can be extended)
        return IpcResult::NotOk;
    } else {
        response_msg.resize(static_cast<std::size_t>(recv_ret));
        return IpcResult::Ok;
    }
}

IpcResult ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg) {
    // PRQA S 3804 # Return value intentionally ignored; side effects only
    int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<int>(transmit_msg.size()));
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return IpcResult::NotOk;
    }
    return IpcResult::Ok;
}

IpcResult ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms) {
    if (max_len == 0) {
        return IpcResult::LengthTooSmall;
    }

    buf.resize(max_len);
    int recv_ret = hb_ipcfhal_recv(buf.data(), static_cast<std::uint32_t>(max_len), timeout_ms, &ipcf_generic_ch);
    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        std::cerr << "ipc_receive_msg: recv timeout" << std::endl;
        return IpcResult::Timeout;
    } else if (recv_ret < 0) {
        std::cerr << "ipc_receive_msg: recv failed: " << recv_ret << std::endl;
        return IpcResult::NotOk;
    } else {
        buf.resize(static_cast<std::size_t>(recv_ret));
        return IpcResult::Ok;
    }
}

} // namespace diagapp
static void cleanup_ipc()
{
    std::cout << "Cleaning up IPC channels." << std::endl;
    if (flag_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch);
    }
    if (flag_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
    }
    if (flag_stm_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_stm_ch);
    }
    if (flag_stm_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_stm_ch_tx);
    }
}

namespace
{
void InitializeStmStateManagers()
{
    SMManager::Instance().Initialize(); // PRQA S 4038
    SMManager::ControllerInstance().Initialize(
        SMConfig::CTRL_SMS_ID,
        SMConfig::CTRL_TO_ID,
        "DiagApp_SM_Ctrl");
}

void RegisterStmControllerStartupNotifier()
{
    SMManager::ControllerInstance().SetStateChangeCallback(
        [](const std::string& state, bool in_transition)
        {
            // Ignore intermediate transition-in-progress callbacks to preserve s_prev
            // until the state is stable and the notification can actually be sent.
            if (in_transition)
            {
                return;
            }

            const ControllerSmState curr = SMConfig::ParseControllerSmState(state);
            const ControllerSmState prev = static_cast<ControllerSmState>(
                g_prevControllerState.exchange(static_cast<std::uint8_t>(curr),
                                              std::memory_order_acq_rel));

            // Detect first-ever stable entry into S_Startup (kUnknown -> kStartup).
            // kUnknown is the initial value before any state has been observed.
            // S_Startup is the SM_CORE operational state per MachineManifest ARXML.
            if ((prev == ControllerSmState::kUnknown) &&
                (curr == ControllerSmState::kStartup))
            {
                const std::vector<std::uint8_t> running_msg{
                    kStmRunningNotificationByte};
                const stm::IpcResult send_ret = stm::stm_ipc_send_msg(running_msg);
                if (send_ret == stm::IpcResult::Ok)
                {
                    std::cout << "[STM-IPC] SM_CORE entered S_Startup (kStartup). "
                              << "Running notification (stm_apuSoc0OnRunning_e=2) sent to MCU."
                              << std::endl;
                }
                else
                {
                    std::cerr << "[STM-IPC] ERROR: Failed to send running notification to MCU (ret="
                              << static_cast<unsigned int>(send_ret)
                              << ")." << std::endl;
                }
            }
        });
}

std::thread StartStmHrIpcWorker()
{
    return std::thread([]()
    {
        while (!Executable::stopMain.load())
        {
            // Only sleep-request reception is polled here.
            // The Init->Running notification is handled event-driven
            // via the TriggerOut Notifier callback registered above.
            stm::ProcessControllerSleepRequest();
        }
    });
}

void HandleInitialStmOtaRequest()
{
    const bool otaUpdateRequested = IsOtaUpdateRequested();
    if (otaUpdateRequested == true)
    {
        EnableOTA();
        RewriteOtaFile();
    }
}
} // anonymous namespace

int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
        ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe 
        return EXIT_FAILURE;
    }

    InitServiceContext();
    if (diagapp::initialize_ipc())
    {
        // Set the global flag to true only on complete success.
        ipc_impl::g_ipc_ready = true;
        std::cout << " IPC channels initialized successfully at startup." << std::endl;
    }
    else
    {
        // If initialization fails, the application exits.
        std::cerr << "[ERROR] IPC initialization failed. Application exits." << std::endl;
        return EXIT_FAILURE; // Exit immediately.
    }

    if (stm::initialize_stm_ipc() != stm::IpcResult::Ok)
    {
        std::cerr << "[ERROR] STM IPC initialization failed. Application exits." << std::endl;
        return EXIT_FAILURE;
    }

    // m2cpp-5226 # Use of std::signal is intentional for graceful shutdown
    // qacpp-0228 # Language linkage difference is accepted for POSIX signal handler
    // qacpp-4697 # Handler is noexcept; exception will not be thrown
    auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT handler" << std::endl;
        return EXIT_FAILURE;
    }
    signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGTERM handler" << std::endl;
        return EXIT_FAILURE;
    }

    InitializeStmStateManagers();
    RegisterStmControllerStartupNotifier();
    
    if (!SMManager::Instance().IsReady()) {
    } else {
    }

    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    ara::exec::ExecutionClient exec_client;
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        std::cerr << "[ERROR] Failed to report running state" << std::endl;
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    RegisterSessionChangeNotifiers();

    std::thread hr_ipc_worker = StartStmHrIpcWorker();
    HandleInitialStmOtaRequest();
    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    std::cout << "[INFO] Application shutting down" << std::endl;

    if (hr_ipc_worker.joinable())
    {
        hr_ipc_worker.join();
    }

    // Call cleanup function 
    cleanup_ipc();
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to Deinitialize" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
