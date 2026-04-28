#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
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
bool g_programming_session = false;
#include <ara/diag/conversation.h>  
#include <ara/diag/internal/sessioncontrol_proxy.h>
#include <ara/exec/execution_client.h>
//PRQA S 3160,3160,5228,2701,3840,2427,2314,5024,3080,4117,3718,5031,5368,4038,4126,2839,5223,5017,5029 EOF
namespace
{
constexpr std::uint8_t kProgrammingSession{0x02U};
std::atomic_bool g_enteredProgrammingSession{false};
std::atomic_uint8_t g_lastSession{0U};
std::atomic<bool> checkEnabled{false};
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

/*using Proxy  = ara::diag::internal::proxy::SessionControlProxy;
using Handle = ara::diag::internal::proxy::SessionControlProxy::HandleType;
std::unique_ptr<ara::diag::internal::proxy::SessionControlProxy> m_sessionControlProxy;
uint16_t                m_clientAddress { 0x0E80 };
 
void waitUntilHandleAvailable(std::atomic<bool>& enableCheck)
{
    using Proxy  = ara::diag::internal::proxy::SessionControlProxy;
    using Handle = Proxy::HandleType;

    const ara::com::InstanceIdentifier instance("1");

    while (enableCheck.load())
    {
        const ara::core::Result<
            ara::com::ServiceHandleContainer<Handle>> result =
            Proxy::FindService(instance);

        if (result.HasValue())
        {
            const auto& handleList = result.Value();

            if (handleList.size() == 1U)
            {
                Handle handle = handleList[0];

                Proxy proxy(handle);
                proxy.SetProgrammingSession(0x0E80);
                checkEnabled.store(false);

                std::cout << "Service handle found, proceeding..." << std::endl;
                return;   
            }
        }

        // Service not ready yet → wait and retry
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "Check disabled before service became available" << std::endl;
} */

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
      //  bool otaUpdateRequested = IsOtaUpdateRequested();
       // if(otaUpdateRequested == true)
       if (g_programming_session != 0)
        {
            g_programming_session = 0;
            
           // EnableOTA();
           // RewriteOtaFile();
        }
        else{
            // Try to set OTA flag
            const int ret = system("sh -c 'echo ABFC > /ota/ota_mode_signature.txt'"); //PRQA S 2427, 5024, 5031, 5368

            g_reset_flag = true;
        }
    }
}

constexpr std::uint32_t kSmp4KbLen{1024U * 4U};
constexpr std::uint32_t kSmpSleep1s{1U};
constexpr const char* kSmpCfgFile{"/opt/app/diag_app/etc/EvM_ipcfhal_config.json"};
constexpr std::int32_t kResTimeoutVal{1800};

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

ipcfhal_chan_t ipcf_generic_ch{};        
bool flag_initialized{false};            
ipcfhal_chan_t ipcf_generic_ch_tx{};     
bool flag_initialized_tx{false}; 

struct service_context_t g_ctx {0}; 

void InitServiceContext()
    {
        g_ctx.package_size = kSmp4KbLen;
        g_ctx.ipcfhal_config = kSmpCfgFile;
    }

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

void waitForServiceAndTrigger(uint16_t clientAddress);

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
               // waitForServiceAndTrigger(0x0E80);
            }
            if (g_programming_session != 0)
            {
               // g_programming_session = 0;
                waitForServiceAndTrigger(0x0E80);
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

namespace {
    std::unique_ptr<ara::diag::internal::proxy::SessionControlProxy> m_sessionControlProxy;
    std::mutex              m_mutex;
    std::condition_variable m_cv;
    bool                    m_triggered { false };
    uint16_t                m_clientAddress { 0x0E80 };
} // namespace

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
        m_cv.wait(lock, [] { return m_triggered; });
    }

    ara::diag::internal::proxy::SessionControlProxy::StopFindService(
        findResult.Value());

    std::printf("[DIAG] Programming session triggered successfully\n");
}

bool initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch2", &ipcf_generic_ch, json_path);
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
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch3", &ipcf_generic_ch_tx, json_path);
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
}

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

    // Add for STM state request
    SMManager::Instance().Initialize(); // PRQA S 4038
    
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
    const bool otaUpdateRequested = IsOtaUpdateRequested();
    if(otaUpdateRequested == true)
    {
        EnableOTA();
        RewriteOtaFile();
    }
    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    printf("[INFO] Application shutting down\n");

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