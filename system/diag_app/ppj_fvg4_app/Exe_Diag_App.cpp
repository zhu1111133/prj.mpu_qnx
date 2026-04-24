#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <string>
#include <cctype>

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

bool g_reset_flag = false;
#include <ara/diag/conversation.h>  
//PRQA S 3160,3160,5228,2701,3840,2427,2314,5024,3080,4117,3718,5031,5368,4038,4126,2839,5223,5017,5029 EOF
namespace
{
constexpr std::uint8_t kProgrammingSession{0x02U};
std::atomic_bool g_enteredProgrammingSession{false};
std::atomic_uint8_t g_lastSession{0U};
} // anonymous namespace
// PRQA S 2000, 2642, 2012 ++

namespace sm
{
    using SystemCallResult = int;
}

void RewriteOtaFile(void)
{  
    const sm::SystemCallResult ret = system("echo 5C91 > /ota/ota_mode_signature.txt");
    if (ret != 0)
    {
        /* Handle error */
    }
}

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

            (void)conversation.SetDiagnosticSessionNotifier(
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
                (void)std::printf(
                    "[DIAG_SM]: Already in OTA mode ('%s'). "
                    "Skipping transition.\n",
                    currentState.c_str());
            }
            else
            {
                (void)std::printf(
                    "[DIAG_SM]: Current state is '%s'. "
                    "Triggering ON->OTA...\n",
                    currentState.c_str());

                // qacpp-4117 / 4126: return value explicitly handled
                const std::string switchResult =
                    SMManager::Instance().TriggerOnToOta();

                (void)std::printf(
                    "[DIAG_SM]: Transition Result=%s\n",
                    switchResult.c_str());
            }
        }
        else
        {
            (void)std::printf(
                "[DIAG_SM]: Failed to read current state. "
                "Attempting transition anyway...\n");

            const std::string switchResult =
                SMManager::Instance().TriggerOnToOta();

            (void)std::printf(
                "[DIAG_SM]: Transition Result=%s\n",
                switchResult.c_str());
        }
    }
    else
    {
        (void)std::printf(
            "[DIAG_SM]: Warning: State Machine not ready, "
            "skipping transition logic.\n");
    }
}

//PRQA S 2410 ++ 
bool IsOtaUpdateRequested(void)
{
    bool flag = false;
    char buf[32];

    FILE* fp = fopen("/ota/ota_mode_signature.txt", "r");
    if (fp != nullptr)
    {
        if (fgets(buf, sizeof(buf), fp) != nullptr)
        {
            /* remove newline if present */
            //PRQA S 5029, 5223, 2839, 2956 ++
            buf[strcspn(buf, "\r\n")] = '\0';
            //PRQA S 5029, 5223, 2839, 2956 --

            if (strcmp(buf, "FDE8") == 0)
            {
                flag = true;
            }
        }
        (void)fclose(fp);
    }

    return flag;
}
//PRQA S 2410 --

void CyclicCheckAndSetFlag()
{
    // If there is a transition into programming since last cycle, handle once
    if(g_enteredProgrammingSession.exchange(false, std::memory_order_acq_rel))
    {
        bool otaUpdateRequested = IsOtaUpdateRequested();
        if(otaUpdateRequested == true)
       {
            EnableOTA();
            RewriteOtaFile();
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
    static_cast<std::uint8_t>(stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint8_t kStmRunningNotificationByte{
    static_cast<std::uint8_t>(stm_apuSoc0States_ten::stm_apuSoc0OnRunning_e)};
constexpr std::uint8_t kStmShutdownOngoingByte{
    static_cast<std::uint8_t>(stm_apuSoc0States_ten::stm_apuSoc0ShutdownOngoing_e)};
constexpr std::uint8_t kStmInvalidStateByte{
    static_cast<std::uint8_t>(stm_apuSoc0States_ten::stm_apuSoc0InvalidState_e)};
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

struct service_context_t g_ctx {0}; 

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

#if SHUTDOWN_SIM
// Simulation trigger state shared between the SIGUSR1 handler and the worker thread.
// Set to true by the signal handler; consumed (and cleared) in the worker loop.
static constexpr const char* kSimShutdownTriggerFile{"/tmp/sim_ctrl_shutdown"};
std::atomic_bool g_sim_shutdown_requested{false};
#endif // SHUTDOWN_SIM

} // unnamed namespace

#define MODULE_NAME         "Exe_Diag_App"

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> g_ipc_is_ready{false};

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

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        // PRQA S 2203,2323,3803 EOF
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx),mRead_OTA_Mode(root_ctx),mEcuResetHandlerHard(root_ctx),mEcuResetHandlerSoft(root_ctx),mSecurityAccessAppl(ara::core::String{root_ctx}),mGenericReadDtcUdsServiceAppl(root_ctx),mGenericClearDtcUdsServiceAppl(root_ctx),mGenericCommunicationControlUdsServiceAppl(root_ctx),mGenericControlDtcSettingUdsServiceAppl(root_ctx)
        {
            printf("[INFO] App constructor called\n");   
        }
        
        void Init() const
        {
            printf("[INFO] Initializing application\n");
            mMyReadWrite.Offer();
            mRead_OTA_Mode.Offer();
            mEcuResetHandlerHard.Offer();
            mEcuResetHandlerSoft.Offer();
            mSecurityAccessAppl.Offer();
            mGenericReadDtcUdsServiceAppl.Offer();
            mGenericClearDtcUdsServiceAppl.Offer();
            mGenericCommunicationControlUdsServiceAppl.Offer();
            mGenericControlDtcSettingUdsServiceAppl.Offer();
            printf("[INFO] Service offered\n");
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
            // Execute cyclic monitoring logic for session change and update internal flags
            CyclicCheckAndSetFlag();
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        diagapp::Read_OTA_Mode mRead_OTA_Mode;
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
        printf("[INFO] Received signal, shutting down...\n");
        Executable::stopMain = true;
    }
} // namespace Executable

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
            printf("[ERROR] RX channel getchan failed!\n");
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                printf("[ERROR] RX channel init failed!\n");
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&ipcf_generic_ch);
           if (ret < 0) {
                printf("[ERROR] RX channel config failed!\n");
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
            printf("[ERROR] TX channel getchan failed!\n");
            is_ok = false;
        }

        if (is_ok) 
        {
             ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0) { 
            printf(" Channel[] failed with hb_ipcfhal_init!\n"); 
             is_ok = false;
            }
        }

        if(is_ok)
        {
          ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
          if (ret < 0)
          {
            printf("Channel failed with hb_ipcfhal_config!\n");
             is_ok = false;
           
           }  
        }

        if(is_ok) {
            flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        printf("[INFO] IPC channels initialized successfully.\n");
    }

    return is_ok; 
}

// initialize_stm_ipc:
//   Opens and configures the two HR IPC channels dedicated to Controller state
//   machine notifications (separate from the diagnostic request/response channels).
//     ch6 (ipcf_stm_ch)    : MCU -> MPU  receive sleep request
//     ch7 (ipcf_stm_ch_tx) : MPU -> MCU  send running notification / sleep ACK
//   These channels are intentionally kept separate from the diag IPC (ch2/ch3)
//   to allow independent initialization and avoid blocking diag traffic.
bool initialize_stm_ipc()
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
            printf("[ERROR] STM RX channel getchan failed!\n");
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_stm_ch);
            if (ret < 0)
            {
                printf("[ERROR] STM RX channel init failed!\n");
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_stm_ch);
            if (ret < 0)
            {
                printf("[ERROR] STM RX channel config failed!\n");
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
            printf("[ERROR] STM TX channel getchan failed!\n");
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_stm_ch_tx);
            if (ret < 0)
            {
                printf("[ERROR] STM TX channel init failed!\n");
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_stm_ch_tx);
            if (ret < 0)
            {
                printf("[ERROR] STM TX channel config failed!\n");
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
        printf("[INFO] STM IPC channels initialized successfully.\n");
    }

    return is_ok;
}

// stm_ipc_send_msg: Transmits a message to MCU via STM TX channel (ch7, MPU->MCU).
// AUTOSAR SMS proxy (Controller) triggers the state request; this function sends the
// accompanying notification/ACK byte over the raw HR IPC path.
int stm_ipc_send_msg(const std::vector<uint8_t>& transmit_msg)
{
    const int send_ret = ipcfhal_send(&ipcf_stm_ch_tx,
                                      transmit_msg.data(),
                                      static_cast<int>(transmit_msg.size()));
    if (send_ret < 0)
    {
        printf("STM IPC: send to MCU failed!\n");
        return -1;
    }
    return send_ret;
}

// stm_ipc_receive_msg: Receives a message from MCU via STM RX channel (ch6, MCU->MPU).
// The state returned by the Notifier field (TriggerOut Controller proxy) is the
// authoritative source of truth; this function receives the raw sleep-request byte.
int stm_ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms)
{
    if (max_len == 0)
    {
        return 0;
    }

    buf.resize(max_len);
    const int recv_ret = hb_ipcfhal_recv(buf.data(), max_len, timeout_ms, &ipcf_stm_ch);

    if ((recv_ret != -IPCF_HAL_E_TIMEOUT) && (recv_ret < 0))
    {
        printf("stm_ipc_receive_msg: recv failed: %d\n", recv_ret);
        return recv_ret;
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        buf.clear();
        return recv_ret;
    }

    buf.resize(static_cast<size_t>(recv_ret));
    return recv_ret;
}

// ProcessControllerSleepRequest:
//   Polls the STM RX channel (ch6, MCU->MPU) for an incoming sleep request.
//   On reception, requests the SM_CORE Controller to transition to shutdown via the
//   Controller SMS proxy (write path, AUTOSAR standard: RequestState triggers 1000).
//   This causes a graceful S_Startup -> S_Shutdown transition, allowing all Adaptive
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
    const int recv_ret = stm_ipc_receive_msg(recv_buf, kSmp1KbLen, kHrPollTimeoutMs);
    if (recv_ret <= 0)
    {
        return;
    }

    // Log raw bytes received from MCU for debugging
    printf("[STM-IPC] Received %d byte(s) from MCU:", recv_ret);
    for (const uint8_t byte : recv_buf)
    {
        printf(" 0x%02X", byte);
    }
    printf("\n");

    if (!IsSleepRequestMessage(recv_buf))
    {
        printf("[STM-IPC] Unknown message from MCU (expected sleep request 0x%02X). Ignoring.\n",
               kStmSleepShutdownRequestByte);
        return;
    }

    printf("[STM-IPC] Sleep request received from MCU. Requesting SM_CORE -> S_Shutdown and triggering system shutdown.\n");

    // Request state transition via Controller SMS proxy (write path, AUTOSAR standard).
    // TriggerToOff() internally calls RequestState(CTRL_TRIG_STARTUP_TO_SHUTDOWN=1000).
    const std::string off_result = SMManager::ControllerInstance().TriggerToOff();

    // Map result string to typed enum for a definitive success check
    const ControllerSmState result_state = ParseControllerSmState(off_result);
    const bool set_off_ok =
        (result_state == ControllerSmState::kShutdown) ||
        (result_state == ControllerSmState::kOff);

    // Send ACK to MCU **FIRST** over STM TX channel (ch7: MPU -> MCU) before shutdown.
    // Single-byte response per stm_apuSoc0States_ten protocol:
    //   stm_apuSoc0ShutdownOngoing_e (7) = shutdown accepted (success)
    //   stm_apuSoc0InvalidState_e    (9) = transition failed (failure)
    const std::vector<uint8_t> ack_msg{
        set_off_ok ? kStmShutdownOngoingByte : kStmInvalidStateByte};
    (void)stm_ipc_send_msg(ack_msg);

    printf("[STM-IPC] Sleep ACK sent (%s). Transition result=%s\n",
           set_off_ok ? "stm_apuSoc0ShutdownOngoing_e=7" : "stm_apuSoc0InvalidState_e=9",
           off_result.c_str());

    // Give MCU a moment to receive the ACK before triggering cascade shutdown
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Do not force local app termination here.
    // Let STM/EM orchestration drive shutdown cascade according to MachineManifest.
    printf("[STM-IPC] ACK delivered; waiting for STM/EM managed shutdown sequence.\n");
}

// ============================================================
// CONTROLLER SHUTDOWN SIMULATION  (SHUTDOWN_SIM build only)
// ============================================================
// Enable by adding -DSHUTDOWN_SIM to the compiler flags, e.g.:
//   add_compile_definitions(SHUTDOWN_SIM)   # in CMakeLists.txt, or
//   cmake -DCMAKE_CXX_FLAGS="-DSHUTDOWN_SIM" ...
//
// Two trigger methods (no MCU hardware required):
//   Signal-based : kill -USR1 <pid>              (from any shell)
//   File-based   : touch /tmp/sim_ctrl_shutdown  (from any shell)
//
// Both paths exercise the identical code that ProcessControllerSleepRequest()
// uses when a real MCU sleep-request byte arrives on the STM IPC RX channel:
//   1. SMManager::ControllerInstance().TriggerToOff()
//      -> RequestState(CTRL_TRIG_STARTUP_TO_SHUTDOWN=1000)
//      -> SM_CORE: S_Startup -> S_Shutdown
//   2. ACK byte sent back over the STM TX channel (ch7, MPU->MCU).
// ============================================================
#if SHUTDOWN_SIM
static void SimulateControllerSleepRequest()
{
    if (!SMManager::ControllerInstance().IsReady())
    {
        printf("[SIM-SHUTDOWN] SMManager not ready; cannot simulate shutdown.\n");
        return;
    }

    printf("[SIM-SHUTDOWN] Injecting synthetic MCU sleep request -> SM_CORE S_Shutdown...\n");

    // Request S_Startup -> S_Shutdown via Controller SMS proxy (same as real path).
    const std::string off_result = SMManager::ControllerInstance().TriggerToOff();
    const ControllerSmState result_state   = ParseControllerSmState(off_result);
    const bool              set_off_ok     =
        (result_state == ControllerSmState::kShutdown) ||
        (result_state == ControllerSmState::kOff);

    // Send simulated ACK over STM TX channel (ch7: MPU -> MCU).
    const std::vector<uint8_t> ack_msg{
        set_off_ok ? kStmShutdownOngoingByte : kStmInvalidStateByte};
    (void)stm_ipc_send_msg(ack_msg);

    printf("[SIM-SHUTDOWN] Transition result='%s', ACK sent (%s).\n",
           off_result.c_str(),
           set_off_ok ? "stm_apuSoc0ShutdownOngoing_e=7" : "stm_apuSoc0InvalidState_e=9");

    if (set_off_ok)
    {
        printf("[SIM-SHUTDOWN] Simulation complete. Waiting for STM/EM managed shutdown.\n");
    }
    else
    {
        printf("[SIM-SHUTDOWN] WARNING: Transition to S_Shutdown failed (result='%s').\n",
               off_result.c_str());
    }
}

// SIGUSR1 handler: sets the simulation flag so the worker thread picks it up
// on its next iteration (signal-safe: only writes an atomic).
static void SimShutdownSignalHandler(std::int32_t /*sig*/)
{
    g_sim_shutdown_requested.store(true, std::memory_order_release);
}
#endif // SHUTDOWN_SIM

// Implementation of the general request/response function
int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg) {
    
    // 1. Send the request to MCU
    int send_ret = ipcfhal_send(
        &ipcf_generic_ch_tx,
        request_msg.data(),
        static_cast<int>(request_msg.size())
        );
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }

    // 2. Wait for the response from MCU
    const std::size_t max_response_len = (response_msg.capacity() > 0U) ? response_msg.capacity() : response_msg.size();
    if (max_response_len == 0U) {
        return 0;
    }

    response_msg.resize(max_response_len);

    int32_t timeout_ms = kResTimeoutVal;
    int recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<std::uint32_t>(max_response_len), timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
     {
             printf("Recv failed: ret=%d\n",recv_ret);

    } 
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
            printf("Recv timeout: ret=%d\n", recv_ret);

    }
    else 
    {
        response_msg.resize(recv_ret); 
    }

    return recv_ret; // Return the result 
}

// Generic IPC send helper
int ipc_send_msg(const std::vector<uint8_t>& transmit_msg) 
{
    // Send the message to MCU
    int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), transmit_msg.size());
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }
    return send_ret; // Return the result 
}

// Generic IPC receive helper
int ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms)
{
    if (max_len == 0) {
        return 0;
    }

    // Ensure buffer has the requested capacity
    buf.resize(max_len);

    int recv_ret = hb_ipcfhal_recv(buf.data(), max_len, timeout_ms, &ipcf_generic_ch);
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0) {
        printf("ipc_receive_msg: recv failed: %d\n", recv_ret);
       
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        printf("ipc_receive_msg: recv timeout\n");
        
    }

    // Success: resize buffer to actual received length
    buf.resize(recv_ret);
    return recv_ret;
}
void cleanup_ipc()
{
    printf("Cleaning up IPC channels.\n");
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


#ifndef DV_TEST
int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to initialize AUTOSAR middleware\n");
        ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe 
        return EXIT_FAILURE;
    }

    InitServiceContext();
     if (initialize_ipc())
    {
        // Set the global flag to true only on complete success.
        g_ipc_is_ready = true;
        printf(" IPC channels initialized successfully at startup.\n");
    }
    else
    {
        // If initialization fails, the application exits.
        fprintf(stderr, "[ERROR] IPC initialization failed. Application exits.\n");
         return EXIT_FAILURE; // Exit immediately.
    }

    if (!initialize_stm_ipc())
    {
        fprintf(stderr, "[ERROR] STM IPC initialization failed. Application exits.\n");
        return EXIT_FAILURE;
    }

    auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        fprintf(stderr, "[ERROR] Failed to register SIGINT handler\n");
        return EXIT_FAILURE;
    }
    signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        fprintf(stderr, "[ERROR] Failed to register SIGTERM handler\n");
        return EXIT_FAILURE;
    }

#if SHUTDOWN_SIM
    signal_ret = std::signal(SIGUSR1, &SimShutdownSignalHandler);
    if (signal_ret == SIG_ERR)
    {
        fprintf(stderr, "[ERROR] Failed to register SIGUSR1 simulation handler\n");
        return EXIT_FAILURE;
    }
    printf("[SIM-SHUTDOWN] Controller shutdown simulation ENABLED (no MCU required).\n");
    printf("[SIM-SHUTDOWN]   Signal : kill -USR1 %d\n", static_cast<int>(getpid()));
    printf("[SIM-SHUTDOWN]   File   : touch %s\n", kSimShutdownTriggerFile);
#endif // SHUTDOWN_SIM

    // Add for STM state request
    SMManager::Instance().Initialize(); // PRQA S 4038
    SMManager::ControllerInstance().Initialize(
        SMConfig::CTRL_SMS_ID,
        SMConfig::CTRL_TO_ID,
        "DiagApp_SM_Ctrl");

    // Register an event-driven callback on the TriggerOut Controller Notifier field.
    // This fires exactly once per state change from the middleware notification
    // thread -- Init -> Running is detected here and sent to MCU immediately,
    // without any polling loop.
    SMManager::ControllerInstance().SetStateChangeCallback(
        [](const std::string& state, bool in_transition)
        {
            // Track previous stable state across calls using a thread-safe atomic.
            // s_prev is only updated once a transition is complete (in_transition==false)
            // to avoid the two-call pattern (in_transition=true then false) consuming
            // the kUnknown->kStartup gate prematurely.
            static std::atomic<std::uint8_t> s_prev{
                static_cast<std::uint8_t>(ControllerSmState::kUnknown)};

            // Ignore intermediate transition-in-progress callbacks to preserve s_prev
            // until the state is stable and the notification can actually be sent.
            if (in_transition)
            {
                return;
            }

            const ControllerSmState curr = ParseControllerSmState(state);
            const ControllerSmState prev = static_cast<ControllerSmState>(
                s_prev.exchange(static_cast<std::uint8_t>(curr),
                                std::memory_order_acq_rel));

            // Detect first-ever stable entry into S_Startup (kUnknown -> kStartup).
            // kUnknown is the initial value before any state has been observed.
            // S_Startup is the SM_CORE operational state per MachineManifest ARXML.
            if ((prev == ControllerSmState::kUnknown) &&
                (curr == ControllerSmState::kStartup))
            {
                const std::vector<std::uint8_t> running_msg{
                    kStmRunningNotificationByte};
                const int send_ret = stm_ipc_send_msg(running_msg);
                if (send_ret >= 0)
                {
                    printf("[STM-IPC] SM_CORE entered S_Startup (kStartup). "
                           "Running notification (stm_apuSoc0OnRunning_e=2) sent to MCU.\n");
                }
                else
                {
                    printf("[STM-IPC] ERROR: Failed to send running notification to MCU (ret=%d).\n",
                           send_ret);
                }
            }
        });
    
    if (!SMManager::Instance().IsReady()) {
    } else {
    }

    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    ara::exec::ExecutionClient exec_client;
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        fprintf(stderr, "[ERROR] Failed to report running state\n");
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    RegisterSessionChangeNotifiers();

    std::thread hr_ipc_worker([]()
    {
        while (!Executable::stopMain.load())
        {
            // Only sleep-request reception is polled here.
            // The Init->Running notification is handled event-driven
            // via the TriggerOut Notifier callback registered above.
#if SHUTDOWN_SIM
            // --- Simulation path (no MCU hardware needed) ---
            // Priority: signal flag > trigger file > real IPC poll
            if (g_sim_shutdown_requested.exchange(false, std::memory_order_acq_rel))
            {
                // SIGUSR1 was received; simulate shutdown immediately.
                SimulateControllerSleepRequest();
            }
            else if (access(kSimShutdownTriggerFile, F_OK) == 0)
            {
                // Trigger file detected; consume it and simulate shutdown.
                (void)remove(kSimShutdownTriggerFile);
                printf("[SIM-SHUTDOWN] Trigger file '%s' detected.\n", kSimShutdownTriggerFile);
                SimulateControllerSleepRequest();
            }
            else
            {
                // No simulation trigger; poll the real STM IPC channel as normal.
                ProcessControllerSleepRequest();
            }
#else
            ProcessControllerSleepRequest();
#endif // SHUTDOWN_SIM
        }
    });

    const bool otaUpdateRequested = IsOtaUpdateRequested();
    if(otaUpdateRequested == true)
    {
        EnableOTA();
        RewriteOtaFile();
    }
    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    printf("[INFO] Application shutting down\n");

    if (hr_ipc_worker.joinable())
    {
        hr_ipc_worker.join();
    }

    // Call cleanup function 
    cleanup_ipc();
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to Deinitialize\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
#endif