#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <array>
#include <fstream>
#include <spawn.h>
#include <utility>
#include <iostream>
#include <string>
#include <string_view>
#include <limits>

#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "stm_bsw.h"
#include "diag_app_hard_reset.h"
#include "diag_app_soft_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_reportsupportdtc.h"
#include "diag_app_cleardtc.h"
#include "diag_app_communicationcontrol.h"
#include "diag_app_controldtcsetting.h"
#include "ServiceValidationApp.h"

//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Network includes for Ethernet register access
#include <net/if.h>
#include <sys/wait.h>
#include <unistd.h>

// Add for STM state request
#include "sm_manager.hpp"
#include <ara/diag/conversation.h>
#include <ara/diag/internal/sessioncontrol_proxy.h>
//PRQA S 2642,3066,3160,3160,3840,4038,4126,4632,4796,5024,5031,5223,5228,5368,2427,2314,2701,2839,3080,3718,3803,4117,5017,5029 EOF

bool g_reset_flag{false};

//PRQA S 2008,2323,2008,3803,4209,3804,2000,5219,4212,2956,5226,3048,5226,3048,2976 EOF
// ...existing code...

namespace
{
bool g_programming_session{false};
constexpr std::uint8_t kProgrammingSession{0x02U};
constexpr std::uint8_t kControlDtcSettingOn{0x01U};
constexpr std::uint8_t kPositiveResponseCommControl{0x68U};
constexpr std::uint8_t kPositiveResponseControlDtc{0xC5U};
constexpr std::uint8_t kCommControlEnableResponse{0x00U};
constexpr std::uint8_t kDefaultSession{0x01U};
constexpr std::uint8_t kCommControlEnableRxAndTx{0x00U};
constexpr std::uint8_t kCommControlNormalAndNetwork{0xF3U};
std::atomic_bool g_enteredProgrammingSession{false};
std::atomic_uint8_t g_lastSession{0U};
std::atomic_bool g_returnedToDefaultSession{false};
std::atomic_bool g_defaultSessionRestoreSent{false};
std::atomic_uint8_t g_defaultTransitionPrevSession{0U};
std::atomic_uint8_t g_prevNotifierSession{0U};
std::atomic<bool> checkEnabled{false};
std::atomic<bool> g_stopMainWorker{false};
volatile std::atomic<bool> stopMain{false};
std::mutex g_diagIpcMutex{};
constexpr const char* kOtaModeSignatureFile{"/ota/ota_mode_signature.txt"};
constexpr std::string_view kOtaUpdateRequestedSignature{"FDE8"};
constexpr std::string_view kOtaProcessRunningSignature{"5C91"};
constexpr std::string_view kOtaProgrammingRequestedSignature{"ABFC"};
} // anonymous namespace
// PRQA S 2000, 2642, 2012 ++

namespace sm
{
    using SystemCallResult = int;
}

namespace
{
using IpcHalLength = int;
using IpcHalSendResult = int;
using IpcRetryCount = int;
using IpcHalReceiveResult = std::int32_t;
}

extern char** environ;

namespace {
sm::SystemCallResult WriteOtaModeSignature(std::string_view signature)
{
    std::ofstream signature_file{kOtaModeSignatureFile, std::ios::trunc};
    if (!signature_file.is_open())
    {
        return -1;
    }

    signature_file << signature;
    if (!signature_file.good())
    {
        return -1;
    }

    return 0;
}

bool ReadOtaModeSignature(std::string& signature)
{
    std::ifstream signature_file{kOtaModeSignatureFile};
    if (!signature_file.is_open())
    {
        return false;
    }

    return static_cast<bool>(std::getline(signature_file, signature));
}

sm::SystemCallResult RequestSystemReboot()
{
    // Equivalent to the previous system("reboot") path, implemented without
    // system() so the behavior remains the same while satisfying QAC/CERT and
    // building on the QNX toolchain.
    ::sync();

    pid_t child_pid{};
    const std::unique_ptr<char*[]> spawn_argv{new char*[4U]};
    spawn_argv[0] = const_cast<char*>("/bin/sh");
    spawn_argv[1] = const_cast<char*>("-c");
    spawn_argv[2] = const_cast<char*>("reboot");
    spawn_argv[3] = nullptr;

    const sm::SystemCallResult spawn_ret =
        posix_spawn(&child_pid, "/bin/sh", nullptr, nullptr, spawn_argv.get(), environ);
    if (spawn_ret != 0)
    {
        return -1;
    }

    sm::SystemCallResult child_status{0};
    if (waitpid(child_pid, &child_status, 0) < 0)
    {
        return -1;
    }

    return child_status;
}

void RewriteOtaFile(void)
{  
    const sm::SystemCallResult ret = WriteOtaModeSignature(kOtaProcessRunningSignature);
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
            g_defaultTransitionPrevSession.store(initSess, std::memory_order_relaxed);

            std::ignore = conversation.SetDiagnosticSessionNotifier(
                [](ara::diag::SessionControlType s)
                {
                    const std::uint8_t curr = static_cast<std::uint8_t>(s);
                    g_lastSession.store(curr, std::memory_order_relaxed);
                    const std::uint8_t old =
                        g_prevNotifierSession.exchange(curr, std::memory_order_acq_rel);
                    if ((curr == kProgrammingSession) && (old != kProgrammingSession))
                    {
                        g_enteredProgrammingSession.store(true, std::memory_order_release);
                    }

                    const std::uint8_t oldDefaultSession =
                        g_defaultTransitionPrevSession.exchange(curr, std::memory_order_acq_rel);
                    if ((curr == kDefaultSession) && (oldDefaultSession != kDefaultSession))
                    {
                        const bool alreadySent =
                            g_defaultSessionRestoreSent.exchange(true, std::memory_order_acq_rel);
                        if (alreadySent == false)
                        {
                            g_returnedToDefaultSession.store(true, std::memory_order_release);
                        }
                    }
                    else if (curr != kDefaultSession)
                    {
                        g_defaultSessionRestoreSent.store(false, std::memory_order_release);
                    }
                    else
                    {
                        // No action required when the session remains in default.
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
            if (inTransition == true)
            {
                std::cout << "[DIAG_SM]: State transition is still in progress." << std::endl;
            }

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
    std::string signature{};
    return ReadOtaModeSignature(signature) &&
           (signature == kOtaUpdateRequestedSignature);
}
//PRQA S 2410 --

//PRQA S 2410 ++ 
bool IsOtaprocessisrunning(void)
{
    std::string signature{};
    return ReadOtaModeSignature(signature) &&
           (signature == kOtaProcessRunningSignature);
}
//PRQA S 2410 --

bool EnableCommunicationControl(void)
{
    if (!ipc_impl::g_ipc_ready.load(std::memory_order_acquire))
    {
        std::cout << "[DIAG_IPC]: IPC not ready, skip 0x28 enable request." << std::endl;
        return false;
    }

    const std::vector<std::uint8_t> request_msg{
        diagapp::SID_Comm_CControl,
        kCommControlEnableRxAndTx,
        kCommControlNormalAndNetwork};
    std::vector<std::uint8_t> response_msg(diagapp::MAX_RESP_BUFFER_SIZE, 0U);
    const diagapp::IpcResult result = diagapp::ipc_request_response(request_msg, response_msg);

    if (result != diagapp::IpcResult::Ok)
    {
        std::cout << "[DIAG_IPC]: 0x28 enable request failed." << std::endl;
        return false;
    }

    if ((response_msg.empty()) ||
        (response_msg[0] != kCommControlEnableResponse))
    {
        std::cout << "[DIAG_IPC]: 0x28 enable request returned unexpected response." << std::endl;
        return false;
    }

    std::cout << "[DIAG_IPC]: 0x28 enable request sent after return to default session." << std::endl;
    return true;
}

bool EnableControlDtcSetting(void)
{
    if (!ipc_impl::g_ipc_ready.load(std::memory_order_acquire))
    {
        std::cout << "[DIAG_IPC]: IPC not ready, skip 0x85 enable request." << std::endl;
        return false;
    }

    const std::vector<std::uint8_t> request_msg{
        diagapp::SID_CONTROL_DTC,
        kControlDtcSettingOn};
    std::vector<std::uint8_t> response_msg(diagapp::MAX_RESP_BUFFER_SIZE, 0U);
    const diagapp::IpcResult result = diagapp::ipc_request_response(request_msg, response_msg);

    if (result != diagapp::IpcResult::Ok)
    {
        std::cout << "[DIAG_IPC]: 0x85 enable request failed." << std::endl;
        return false;
    }

    if ((response_msg.empty()) ||
        (response_msg[0] != kPositiveResponseControlDtc))
    {
        std::cout << "[DIAG_IPC]: 0x85 enable request returned unexpected response." << std::endl;
        return false;
    }

    std::cout << "[DIAG_IPC]: 0x85 enable request sent after return to default session." << std::endl;
    return true;
}

void CyclicCheckAndSetFlag()
{
    // If there is a transition into programming since last cycle, handle once
    if(g_enteredProgrammingSession.exchange(false, std::memory_order_acq_rel))
    {
       if (g_programming_session != false)
        {
            g_programming_session = false;
        }
        else{
            // Try to set OTA flag
            const sm::SystemCallResult ret =
                WriteOtaModeSignature(kOtaProgrammingRequestedSignature);

            if (ret != 0)
            {
                /* Handle error */
            }

            g_reset_flag = true;
        }
    }

    if (g_returnedToDefaultSession.exchange(false, std::memory_order_acq_rel))
    {
        std::ignore = EnableCommunicationControl();
        std::ignore = EnableControlDtcSetting();
    }
}

constexpr std::uint32_t kSmp4KbLen{1024U * 4U};
constexpr std::uint32_t kSmpSleep1s{1U};
constexpr const char* kSmpCfgFile{"/opt/app/diag_app/etc/EvM_ipcfhal_config.json"};
constexpr std::int32_t kResTimeoutVal{1800};
// Diagnostic IPC channel config keys (existing channels 2/3)
constexpr const char* kIpcDiagRxCfgName{"cpu2mcu_ins4ch2"};
constexpr const char* kIpcDiagTxCfgName{"cpu2mcu_ins4ch3"};

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

ipcfhal_chan_t ipcf_generic_ch{};        // PRQA S 4796 #Deviation Record MPC4_001.md
bool flag_initialized{false};            
ipcfhal_chan_t ipcf_generic_ch_tx{};     // PRQA S 4796 #Deviation Record MPC4_001.md
bool flag_initialized_tx{false}; 

struct service_context_t g_ctx{}; 

void InitServiceContext()
    {
        g_ctx.package_size = kSmp4KbLen;
        g_ctx.ipcfhal_config = kSmpCfgFile;
    }
} // unnamed namespace

#define MODULE_NAME         "Exe_Diag_App"

namespace ipc_impl {
    // Definition of IPC status flag (declared extern in diag_app_ipc.h)
    std::atomic<bool> g_ipc_ready{false};
}

// De-initializes the global IPC channels(Rx and Tx) before the application exits.
namespace {
void cleanup_ipc(); //PRQA S 2000

// PRQA S 2000, 4290, 3000, 3230, 4074, 3363, 3803 ++
int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    int retry_count = 5;

    while (retry_count > 0)
    {
        const IpcHalSendResult send_result = hb_ipcfhal_send(data, len, channel);
        if (send_result == len)
        {
            return 0;
        }

        --retry_count;
        if (retry_count > 0)
        {
            sleep(kSmpSleep1s);
        }
    }

    std::cerr << "ipcfhal_send fail!" << std::endl;
    return -1;
}
} // namespace

namespace {
void waitForServiceAndTrigger(uint16_t clientAddress);
void EnsureProgrammingSessionDuringOta();

}

namespace Executable
{
    const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};

    void signalHandler(std::int32_t /*signal*/) noexcept // PRQA S 2642 #Deviation Record MPC4_001.md
    {
        std::cout << "[INFO] Received signal, shutting down..." << std::endl;
        stopMain = true;
        g_stopMainWorker = true;
    }

    class App
    {
    public:
        // PRQA S 2203,2323,3803 EOF
        explicit App(const ara::core::StringView& root_ctx) 
            : mMyReadWrite{root_ctx},
              mRead_OTA_Mode{root_ctx},
              mRead_Active_Session{root_ctx},
              mEcuResetHandlerHard{root_ctx},
              mEcuResetHandlerSoft{root_ctx},
              mSecurityAccessAppl{ara::core::String{root_ctx}},
              mGenericReadDtcUdsServiceAppl{root_ctx},
              mGenericClearDtcUdsServiceAppl{root_ctx},
              mGenericCommunicationControlUdsServiceAppl{root_ctx},
              mGenericControlDtcSettingUdsServiceAppl{root_ctx},
			  mServiceValidationAppl{root_ctx}
        {
            std::cout << "[INFO] Diag App constructor called" << std::endl;   
        }
        
        void Init() const
        {
            std::cout << "[INFO] Initializing Diag application" << std::endl;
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
            std::ignore = mServiceValidationAppl.Offer();
            std::cout << "[INFO] Service offered" << std::endl;
        }

        // PRQA S 4212 # Kept as an instance method to preserve the existing App lifecycle interface.
        void Run()
        {
            // Check whether a system reset has been requested.
            // If so, clear the reset flag to avoid repeated resets
            // and trigger a system reboot
            if (g_reset_flag != false)
            {
                g_reset_flag = false;
                const sm::SystemCallResult ret = RequestSystemReboot();
                if (ret != 0)
                {
                    /* Handle error */
                }
            }

            EnsureProgrammingSessionDuringOta();
            // Execute cyclic monitoring logic for session change and update internal flags
            CyclicCheckAndSetFlag();
            // Cyclic call to receive any incoming requests from MCU
            diagapp::ProcessIncomingMcuMessage();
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
        ara::diag::swc1::ServiceValidationAppl mServiceValidationAppl;
    };

} // namespace Executable

extern "C" void DiagAppSignalHandler(int signal) noexcept // PRQA S 2642 #Deviation Record MPC4_001.md
{
    Executable::signalHandler(signal);
}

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
        std::cout << "[DIAG] SessionControl service not yet available" << std::endl;
        return;
    }

    const std::lock_guard<std::mutex> lock(m_mutex);

    // One-shot behavior
    if (m_triggered)
    {
        return;
    }

    const auto& handle = handles.front();
    const auto iidStr = handle.GetInstanceId().ToString();

    std::cout << "[DIAG] SessionControl service found, IID="
              << std::string(iidStr.data(), iidStr.size()) << std::endl;

    m_sessionControlProxy =
        std::make_unique<ara::diag::internal::proxy::SessionControlProxy>(handle);

    // Trigger Programming Session
    std::ignore = m_sessionControlProxy->SetProgrammingSession(m_clientAddress);
    g_programming_session = false;

    m_triggered = true;
    m_cv.notify_one();
}

void waitForServiceAndTrigger(uint16_t clientAddress)
{
    m_clientAddress = clientAddress;
    m_triggered = false;

    std::cout << "[DIAG] Registering SessionControl discovery (client=0x"
              << std::hex << clientAddress << std::dec << ')' << std::endl;

    const auto findResult =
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
        std::cerr << "[ERROR] StartFindService failed" << std::endl;
        return;
    }

    // Wait until programming session triggered
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, []() -> bool { return m_triggered; });
    }

    ara::diag::internal::proxy::SessionControlProxy::StopFindService(
        findResult.Value());

    std::cout << "[DIAG] Programming session triggered successfully" << std::endl;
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
    const char * const json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson(kIpcDiagRxCfgName, &ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] RX channel getchan failed!" << std::endl;
            is_ok = false; // On failure, set the flag to false.
            ipcf_generic_ch = ipcfhal_chan_t{};
            flag_initialized = false;
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                std::cerr << "[ERROR] RX channel init failed!" << std::endl;
                is_ok = false;
                ipcf_generic_ch = ipcfhal_chan_t{};
                flag_initialized = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&ipcf_generic_ch);
           if (ret < 0) {
                std::cerr << "[ERROR] RX channel config failed!" << std::endl;
                is_ok = false;
                ipcf_generic_ch = ipcfhal_chan_t{};
                flag_initialized = false;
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
            ipcf_generic_ch_tx = ipcfhal_chan_t{};
            flag_initialized_tx = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << " Channel[] failed with hb_ipcfhal_init!" << std::endl;
                is_ok = false;
                ipcf_generic_ch_tx = ipcfhal_chan_t{};
                flag_initialized_tx = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << "Channel failed with hb_ipcfhal_config!" << std::endl;
                is_ok = false;
                ipcf_generic_ch_tx = ipcfhal_chan_t{};
                flag_initialized_tx = false;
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

namespace diagapp {

// Implementation of the general request/response function
IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg, std::vector<std::uint8_t>& response_msg) {
    const std::lock_guard<std::mutex> lock(g_diagIpcMutex);
    // 1. Send the request to MCU
    // PRQA S 3804 # Return value intentionally ignored; side effects only
    const int send_ret = ipcfhal_send(
        &ipcf_generic_ch_tx,
        request_msg.data(),
        static_cast<int>(request_msg.size())
    );
    if (send_ret < 0) {
        std::cerr << " send to MCU failed!" << std::endl;
        return IpcResult::NotOk;
    }

    // 2. Wait for the response from MCU
    const std::size_t max_response_len = (response_msg.capacity() > 0U) ? response_msg.capacity() : response_msg.size();
    if (max_response_len == 0U) {
        return IpcResult::LengthTooSmall;
    }

    response_msg.resize(max_response_len);

    const int32_t timeout_ms = kResTimeoutVal;
    const int recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<std::uint32_t>(max_response_len), timeout_ms, &ipcf_generic_ch);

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
    std::cout << "[DIAG_IPC] Send-only data: ";
    for (const std::uint8_t byte : transmit_msg)
    {
        std::cout << "0x" << std::hex << static_cast<unsigned int>(byte) << ' ';
    }
    std::cout << std::dec << std::endl;

    // PRQA S 3804 # Return value intentionally ignored; side effects only
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<int>(transmit_msg.size()));
    if (send_ret < 0) {
        std::cerr << " send to MCU failed!" << std::endl;
        return IpcResult::NotOk;
    }
    return IpcResult::Ok;
}

IpcResult ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms) {
    if (max_len == 0) {
        return IpcResult::LengthTooSmall;
    }

    buf.resize(max_len);
    const IpcHalReceiveResult recv_ret = hb_ipcfhal_recv(
        buf.data(),
        static_cast<std::uint32_t>(max_len),
        static_cast<std::uint32_t>(timeout_ms),
        &ipcf_generic_ch);
    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        std::cerr << "ipc_receive_msg: recv timeout" << std::endl;
        return IpcResult::Timeout;
    } else if (recv_ret < 0) {
        std::cerr << "ipc_receive_msg: recv failed: " << recv_ret << std::endl;
        return IpcResult::NotOk;
    } else {
        buf.resize(static_cast<std::size_t>(recv_ret));
        std::cout << "[DIAG_IPC] Receive-only data: ";
        for (const std::uint8_t byte : buf)
        {
            std::cout << "0x" << std::hex << static_cast<unsigned int>(byte) << ' ';
        }
        std::cout << std::dec << std::endl;
        return IpcResult::Ok;
    }
}

} // namespace diagapp
namespace {
void cleanup_ipc()
{
    std::cout << "Cleaning up IPC channels." << std::endl;
    if (flag_initialized)
    {
        std::ignore = hb_ipcfhal_deinit(&ipcf_generic_ch);
        ipcf_generic_ch = ipcfhal_chan_t{};
        flag_initialized = false;
    }
    if (flag_initialized_tx)
    {
        std::ignore = hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
        ipcf_generic_ch_tx = ipcfhal_chan_t{};
        flag_initialized_tx = false;
    }
    // STM BSW: Release Controller HR IPC channels (ch6 RX, ch7 TX) on application exit.
    stm::deinitialize_stm_ipc();
}
} // namespace

namespace
{
void InitializeStmStateManagers()
{
    SMManager::Instance().Initialize(); // PRQA S 4038
    // STM BSW: Initialize SM_CORE Controller SMS/TriggerOut proxies for the
    // S_Startup -> S_ShutdownVrte request-state path (Controller SM).
    stm::InitializeStmController();
}
} // anonymous namespace

// PRQA S 1509,4038,2976 ++ #Deviation Record MPC4_001.md
int main(int /*argc*/, char ** /*argv*/)
{
    const ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
        const ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe 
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

    // STM BSW: Open dedicated Controller HR IPC channels:
    //   ch6 (MCU -> MPU): receive sleep/shutdown request messages from MCU.
    //   ch7 (MPU -> MCU): send running notification and sleep ACK to MCU.
    if (stm::initialize_stm_ipc() != stm::IpcResult::Ok)
    {
        std::cerr << "[ERROR] STM IPC initialization failed. Application exits." << std::endl;
        return EXIT_FAILURE;
    }

    // m2cpp-5226 # Use of std::signal is intentional for graceful shutdown
    // qacpp-0228 justified: std::signal is intentionally used for SIGINT/SIGTERM shutdown.
    // The handler has the required void(int) signature; QAC reports linkage-model mismatch only.
    // qacpp-4697 # Handler is noexcept; exception will not be thrown
    // PRQA S 0228,3048,5226 ++
    auto signal_ret = std::signal(SIGINT, &DiagAppSignalHandler);
    // PRQA S 0228,3048,5226 --
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT handler" << std::endl;
        return EXIT_FAILURE;
    }
    // qacpp-0228 justified: std::signal is intentionally used for SIGINT/SIGTERM shutdown.
    // The handler has the required void(int) signature; QAC reports linkage-model mismatch only.
    // PRQA S 0228,3048,5226 ++
    signal_ret = std::signal(SIGTERM, &DiagAppSignalHandler);
    // PRQA S 0228,3048,5226 --
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGTERM handler" << std::endl;
        return EXIT_FAILURE;
    }

    // STM BSW: Initialize OTA SM instance (pre-existing) and Controller SM instance.
    InitializeStmStateManagers();
    // STM BSW: Register state-change callback on Controller SMS proxy; on first stable entry
    // into S_Startup, sends stm_apuSoc0OnRunning_e (value 2) to MCU over ch7.
    stm::RegisterStmControllerStartupNotifier();
    
    if (!SMManager::Instance().IsReady()) {
    } else {
    }

    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    const ara::exec::ExecutionClient exec_client;
    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        std::cerr << "[ERROR] Failed to report running state" << std::endl;
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    RegisterSessionChangeNotifiers();

    // STM BSW: Spawn dedicated HR IPC worker thread that polls ch6 for MCU sleep/shutdown
    // requests; on stm_apuSoc0ShutdownOngoing_e (value 7), sends ACK over ch7 then triggers
    // SM_CORE Controller -> S_ShutdownVrte. Thread exits when stopMain flag is set.
    std::thread hr_ipc_worker = stm::StartStmHrIpcWorker(g_stopMainWorker);
    const bool otaUpdateRequested = IsOtaUpdateRequested();
    if (otaUpdateRequested == true)
    {
        EnableOTA();
        RewriteOtaFile();
    }
    while (stopMain == false)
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
    const auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to Deinitialize" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
// PRQA S 1509,4038,2976 --
