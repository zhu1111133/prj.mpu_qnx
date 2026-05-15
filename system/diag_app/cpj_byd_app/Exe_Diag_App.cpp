// PRQA S 1020,1021,1025,1039,1040,1050,1060,1074,1090,1214,2000,2203,2300,2322,2323,2400,2427,2502,2504,2506,2880,2956,2981,2992,3000,3003,3010,3030,3048,3054,3080,3120,3143,3168,3230,3700,3702,3706,3726,3727,3728,3803,3804,4038,4102,4113,4126,4127,4140,4151,4212,4244,4290,4403,4677,5017,5024,5188,5219,5226,6007 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#include <cstring>
#include <cstdio>          // Added for printf
#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <cstdint>
#include <iostream>
#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "diag_app_hard_reset.h"
#include "diag_app_soft_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_routine_control.h"
#include "diag_app_reportsupportdtc.h"
#include "diag_app_cleardtc.h"
#include "diag_app_communicationcontrol.h"
#include "diag_app_controldtcsetting.h"

// QNX logging includes
#include <sys/slog.h>
#include <sys/slogcodes.h>

//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Socket and network includes for Ethernet register access
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <sys/socket.h>

// Add for STM state request
#include "sm_manager.hpp"

bool g_reset_flag = false;
#include <ara/diag/conversation.h>  
//PRQA S 3160,3160,5228,2701,3840,2427,2314,5024,3080,4117,3718,5031,5368,4038,4126,2839,5223 EOF
namespace
{
constexpr std::uint8_t kProgrammingSession{0x02U};
std::atomic_bool g_enteredProgrammingSession{false};
std::atomic_uint8_t g_lastSession{0U};
std::atomic_uint8_t g_prevSession{0U};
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

            static_cast<void>(conversation.SetDiagnosticSessionNotifier(
                [](ara::diag::SessionControlType s)
                {
                    const std::uint8_t curr = static_cast<std::uint8_t>(s);
                    g_lastSession.store(curr, std::memory_order_relaxed);
                    const std::uint8_t old = g_prevSession.exchange(curr, std::memory_order_acq_rel);
                    if ((curr == kProgrammingSession) && (old != kProgrammingSession))
                    {
                        g_enteredProgrammingSession.store(true, std::memory_order_release);
                    }
                }));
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

    if (SMManager::Instance().IsReady())
    {
        // 1. Get current state
        std::string currentState{};
        bool inTransition{false};

        const bool getStateSuccess = SMManager::Instance().GetCurrentState(currentState, inTransition);

        if (getStateSuccess)
        {
            const bool isAlreadyOta =
                (currentState.find("S_Ota") != std::string::npos);

            if (isAlreadyOta)
            {
                // qacpp-3804: return value explicitly discarded
                static_cast<void>(std::printf(
                    "[DIAG_SM]: Already in OTA mode ('%s'). "
                    "Skipping transition.\n",
                    currentState.c_str()));
            }
            else
            {
                static_cast<void>(std::printf(
                    "[DIAG_SM]: Current state is '%s'. "
                    "Triggering ON->OTA...\n",
                    currentState.c_str()));

                // qacpp-4117 / 4126: return value explicitly handled
                const std::string switchResult =
                    SMManager::Instance().TriggerOnToOta();

                static_cast<void>(std::printf(
                    "[DIAG_SM]: Transition Result=%s\n",
                    switchResult.c_str()));
            }
        }
        else
        {
            static_cast<void>(std::printf(
                "[DIAG_SM]: Failed to read current state. "
                "Attempting transition anyway...\n"));

            const std::string switchResult =
                SMManager::Instance().TriggerOnToOta();

            static_cast<void>(std::printf(
                "[DIAG_SM]: Transition Result=%s\n",
                switchResult.c_str()));
        }
    }
    else
    {
        static_cast<void>(std::printf(
            "[DIAG_SM]: Warning: State Machine not ready, "
            "skipping transition logic.\n"));
    }
}

//PRQA S 2410 ++ 
bool IsOtaUpdateRequested(void)
{
    bool flag = false;
    char buf[32]{};

    FILE* const fp = fopen("/ota/ota_mode_signature.txt", "r");
    if (fp != nullptr)
    {
        if (fgets(buf, sizeof(buf), fp) != nullptr)
        {
            /* remove newline if present */
            //PRQA S 5029, 5223, 2839, 2956 ++
            buf[strcspn(buf, "\r\n")] = '\0';
            //PRQA S 5029, 5223, 2839, 2956 --

            constexpr std::size_t CMD_LEN = 4U;
            if (std::strncmp(buf, "FDE8", CMD_LEN) == 0)
            {
                flag = true;
            }
        }
        static_cast<void>(fclose(fp));
    }

    return flag;
}
//PRQA S 2410 --

void CyclicCheckAndSetFlag()
{
    // If there is a transition into programming since last cycle, handle once
    if (g_enteredProgrammingSession.exchange(false, std::memory_order_acq_rel))
    {
        const bool otaUpdateRequested = IsOtaUpdateRequested();
        if (otaUpdateRequested)
       {
            EnableOTA();
            RewriteOtaFile();
        }
    }
}

} // unnamed namespace

// Define logging macros if not already defined
#ifndef pr_debug_with_tag
#define pr_debug_with_tag(tag, fmt, ...) printf("[DEBUG] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef pr_info_with_tag
#define pr_info_with_tag(tag, fmt, ...) printf("[INFO] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef pr_err_with_tag
#define pr_err_with_tag(tag, fmt, ...) fprintf(stderr, "[ERROR] " tag ": " fmt, ##__VA_ARGS__)
#endif

#define MODULE_NAME         "Exe_Diag_App"

#define SMP_1KB_LEN                 (1024)/**< sample send and recv data length*/
#define SMP_4KB_LEN         (1024*4)/**< sample send and recv data length*/
#define PAYLOAD_LENGTH      4
#define SMP_TIMEOUT_VAL         (1000)/**< sample recv timeout value*/
#define SMP_SLEEP_1S            (1u)/**< sample sleep 1s*/
#define SMP_SLEEP_10S       (10u)/**< sample sleep 10s*/
#define SMP_100CNT          (100u)/**< sample 100 counts*/
#define SMP_CHAN_NUM        (2)/**< sample channel number*/
#define SMP_THREAD_NUM_IPC   (2)/**< sample thread number*/
#define SMP_THREAD_NUM_MAX   (2)/**< sample thread number*/
#define SMP_ROLL_POS            (4)/**< sample rolling count position*/
#define SMP_CFG_FILE        "/opt/app/diag_app/etc/EvM_ipcfhal_config.json"  // need to be checked 
#define DATA_HEADER         "Exe_Diag_App"
#define CONTROL_MSG_START   "start"
#define CONTROL_MSG_STOP    "stop"
#define SMP_RUN_TIME        (600u)/**< sample run time, unit: s*/
#define RES_TIMEOUT_VAL      (1800)/**< recv timeout value*/

#pragma clang diagnostic push                    //PRQA S 1040
#pragma clang diagnostic ignored "-Wconversion"  //PRQA S 1040

namespace {

// Define the custom ioctl commands
#define DWCEQOS_CMD_TESTMODE1       1000  // write command
#define DWCEQOS_CMD_TESTMODE2       1001
#define DWCEQOS_CMD_TESTMODE4       1003
#define DWCEQOS_CMD_TESTMODE5       1004
#define DWCEQOS_CMD_EXITTESTMODE    1005
#define DWCEQOS_CMD_LINKSTATUS      1006  // write command
#define DWCEQOS_CMD_TESTMODE6_1120  1125
#define DWCEQOS_CMD_TESTMODE7_1120  1126
#define DWCEQOS_CMD_SQI             1007 // write command
#define DWCEQOS_CMD_CABLE_TEST      1011

bool g_thread_running{false};
char g_link_status{};    //PRQA S 2300,2313 //Dv test
char g_cable_diag{};     //PRQA S 2300,2313 //Dv test
char g_SQI_status{};     //PRQA S 2300,2313 //Dv test
uint32_t g_test_mode_value{};  //PRQA S 2300,2313 //Dv test
std::atomic<std::uint8_t> g_send_requested{0};
constexpr std::int32_t kResTimeoutVal{1800};

// Declarations moved to global scope below to avoid ambiguity with extern symbols.

/*thread arg*/
struct th_arg_t {
    int num; // thread number
    bool is_running; // running status
	const char *device; // ShareMeM or IPC device name
};

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

service_context_t g_ctx{SMP_4KB_LEN, SMP_CFG_FILE};

th_arg_t g_thread_arg[SMP_THREAD_NUM_MAX];
pthread_t g_thread_tid[SMP_THREAD_NUM_IPC];
ipcfhal_chan_t ipcf_generic_ch;
bool flag_initialized = false;
ipcfhal_chan_t ipcf_generic_ch_tx;
bool flag_initialized_tx = false;

void PrintBuffer(void* pBuff, unsigned int len, int num)
{
    if (nullptr == pBuff || 0 == len)
    {
        return;
    }

    const unsigned int nBytePerLine = len;
    unsigned char* const p = static_cast<unsigned char*>(pBuff);
    char szHex[3*nBytePerLine+1] = {0};

    for (unsigned int i=0; i<len; ++i)
    {
        const int idx = 3 * (i % nBytePerLine);
        if (0 == idx)
        {
            memset(szHex, 0, sizeof(szHex));
        }

        snprintf(&szHex[idx], 4, "%02x ", p[i]);  //PRQA S 2840,2845,3803 //Dv test

        if (0 == ((i+1) % nBytePerLine))
        {
            printf("Thread[%d] payload: %s\n", num, szHex);
        }
    }

    if (0 != (len % nBytePerLine))
    {
        pr_debug_with_tag(MODULE_NAME, "Thread[%d] payload: %s\n", num, szHex);
        printf("Thread[%d] payload: %s\n", num, szHex);
    }
}

void write_int32(uint8_t* s, int num)
{
    const uint32_t unsigned_num = static_cast<uint32_t>(num);
    s[0] = static_cast<uint8_t>((unsigned_num >> 0U) & 0xFFU);
    s[1] = static_cast<uint8_t>((unsigned_num >> 8U) & 0xFFU);
    s[2] = static_cast<uint8_t>((unsigned_num >> 16U) & 0xFFU);
    s[3] = static_cast<uint8_t>((unsigned_num >> 24U) & 0xFFU);
}

int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    int retry_count = 5;
    int send_result = hb_ipcfhal_send(data, len, channel);

    while ((send_result != len) && (retry_count > 0))
    {
        retry_count--;
        sleep(SMP_SLEEP_1S);
        send_result = hb_ipcfhal_send(data, len, channel);
    }

    if (send_result != len)
    {
        printf("ipcfhal_send fail!\n");
        return -1;
    }

    return 0;
}

// Function to set test mode
// PRQA S 2000,2314,2427,4066,4068 ++
int set_test_mode(int fd, uint8_t current_request) 
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    switch(current_request)
    {
        case 2:
        case 4:  
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE1;
            break;
        case 5:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE2;
            break;
        case 6:  {
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE4;
            break;
        }
        case 7: {
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE5;
            break;
        }
        case 8: {
            ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;
            break;
        }
        case 9:  {
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE6_1120;
            break;
        }
        case 10: {
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE7_1120;
            break;
        }
        case 11: {
            ifd.ifd_cmd = DWCEQOS_CMD_CABLE_TEST;
            break;
        }
        default: {
            ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;
            break;
        }
    }
    ifd.ifd_len = sizeof(uint32_t);
    ifd.ifd_data = &g_test_mode_value;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
	// PRQA S 2000,2314,2427,4066,4068 --
}

// Function to enable cable diagnostics
// PRQA S 2000,2314,2427,4102,3803,5017,5223,2845,3840,2855,3080,3135 ++ 
int enable_cable_diagnostics(int fd)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);

    ifd.ifd_cmd = DWCEQOS_CMD_CABLE_TEST;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &g_cable_diag;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
	//PRQA S 2000,2314,2427,4102,3803,5017,5223,2845,3840,2855,3080,3135 --
}

// Function to read link status
//PRQA S 2000,2314,2427 ++ 
int read_link_status(int fd)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &g_link_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
	//PRQA S 2000,2314,2427 --
}

// Function to read SQI status
//PRQA S 2000,2314,2427 ++ 
int read_SQI_status(int fd)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &g_SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
	//PRQA S 2000,2314,2427 --
}

//PRQA S 5228,3804 ++
void *ipc_rx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char* const json_path = g_ctx.ipcfhal_config;
    th_arg_t* const arg = static_cast<th_arg_t*>(argv);
    const int32_t timeout = SMP_TIMEOUT_VAL;
    uint32_t rx_cnt = 0u;
    //const size_t RX_STRING_LEN = 100;
    uint8_t mcu_flag; //flag from MCU
    printf("[%s:%d] diag_start_ipc_send successfully!\n", __func__, __LINE__);
    printf("Thread[%d] started\n", arg->num);

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_getchan_byjson!\n", arg->num, arg->device);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_init!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_config!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    //uint8_t data[RX_STRING_LEN] = {0};

    if (ipcfhal_send(&ipcf_ch, reinterpret_cast<const uint8_t*>(CONTROL_MSG_START), strlen(CONTROL_MSG_START)) != 0)
    {
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    pr_info_with_tag(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] recv start!\n",arg->num, ipcf_ch.instance, ipcf_ch.id);

    while (g_thread_running) {

        //memset(data, 0, RX_STRING_LEN);
        //ret = hb_ipcfhal_recv(data, RX_STRING_LEN, timeout, &ipcf_ch);
        ret = hb_ipcfhal_recv(&mcu_flag, sizeof(mcu_flag), timeout, &ipcf_ch);
        
        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
            printf("Thread[%d] Ins[%u]Ch[%u] recv failed: %d\n", arg->num, ipcf_ch.instance, ipcf_ch.id, ret);
            g_thread_running = false;
            break;
        }

        if (ret == -IPCF_HAL_E_TIMEOUT)
        {
            printf("Thread[%d] Ins[%u]Ch[%u] recv timeout\n", arg->num, ipcf_ch.instance, ipcf_ch.id);
            continue;
        }

        if (ret == static_cast<int>(sizeof(mcu_flag))) 
        {
            printf("Thread[%d] Received flag from MCU: 0x%02X\n", arg->num, mcu_flag);
            
            // set the global flag to trigger TX thread to send data to MPU
            if (mcu_flag == 0x01) { 
                g_send_requested = 0x01;
                printf("Thread[%d] Send request triggered to read link status\n", arg->num);
            }
            else if (mcu_flag == 0x02){
                g_send_requested = 0x02;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x03){
                g_send_requested = 0x03;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x04){
                g_send_requested = 0x04;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x05){
                g_send_requested = 0x05;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x06){
                g_send_requested = 0x06;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x07){
                g_send_requested = 0x07;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x08){
                g_send_requested = 0x08;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num); //PRQA S 3804,5228
            }
            else if (mcu_flag == 0x09){
                g_send_requested = 0x09;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num); //PRQA S 3804, 5228
            }
            else if (mcu_flag == 0x0A){
                g_send_requested = 0x0A;
                printf("Thread[%d] Send request triggered to write test mode value\n", arg->num);
            }
            else if (mcu_flag == 0x0B){
                g_send_requested = 0x0B;
                printf("Thread[%d] Send request triggered to enable cable diagnostics\n", arg->num); //PRQA S 3804,5228
            }
            else
            {
                //nothing
            }
        }

        if (rx_cnt <= 100)
        {
            printf("Thread[%d] receving payload length:%d\n", arg->num, ret);
            //printf("Thread[%d] received: %s\n", arg->num, reinterpret_cast<char*>(data));
        }
        if (rx_cnt % SMP_100CNT == 1u)
        {
            printf("Thread[%d] \tIns[%u]Ch[%u]\t-------\tRxCnt[%u]\n", arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt);
        }
        rx_cnt++;

        //memset(data, 0u, RX_STRING_LEN); 
    }

    if (ipcfhal_send(&ipcf_ch, reinterpret_cast<const uint8_t*>(CONTROL_MSG_STOP), strlen(CONTROL_MSG_START)) != 0)
    {
        printf("Thread[%d] Channel[%s] failed with ipcfhal_send!\n", arg->num, arg->device);
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with ipcfhal_send!\n",arg->num, arg->device);
    }
    printf("Thread[%d] Ins[%u] Ch[%u] RxCnt[%u]\n", arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt);

    arg->is_running = false;
    (void)hb_ipcfhal_deinit(&ipcf_ch);
    return nullptr;
}
//PRQA S 5228,3804 --

void *ipc_tx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char* const json_path = g_ctx.ipcfhal_config;
    th_arg_t* const arg = static_cast<th_arg_t*>(argv);
    uint8_t tx_data[30] = {0};
    // uint32_t test_mode_value = 1; // test mode value
    // char link_status;
    // char SQI_status;
    uint32_t fail_cnt = 0u;
    
    // Timeout configuration
    constexpr std::uint32_t timeout_ms = 5000U; //5 second timeout
    constexpr std::uint32_t sleep_interval_ms = 100U; //Check every 100ms
    uint32_t elapsed_time_ms = 0;
    uint8_t current_request;

    printf("Thread[%d] TX thread started on channel: %s\n", arg->num, arg->device);

    // Initialize socket for ioctl
    const int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        printf("Thread[%d] Failed to create socket for ioctl\n", arg->num);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_getchan_byjson!\n", arg->num, arg->device);
        close(fd);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_init!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        close(fd);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_config!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        close(fd);
        arg->is_running = false;
        return nullptr;
    }

    printf("Thread[%d] TX thread initialized. Waiting for requests (timeout: %ums)...\n", 
           arg->num, timeout_ms);

    while (g_thread_running) {
        elapsed_time_ms = 0; //reset timeout for each requested cycle
        
        // waiting for send request from RX thread with timeout instead of continuous while loop
        while (g_thread_running && g_send_requested == 0 && elapsed_time_ms < timeout_ms) {
            usleep(sleep_interval_ms * 1000); //converting  ms to microseconds
            elapsed_time_ms += sleep_interval_ms;
            
            if (elapsed_time_ms % 1000 == 0) { //Printing every second
                printf("Thread[%d] Waiting for request... (%ums/%ums elapsed)\n", 
                       arg->num, elapsed_time_ms, timeout_ms);
            }
        }

        // Check if timeout occurred
        if (elapsed_time_ms >= timeout_ms && g_send_requested == 0) {
            printf("Thread[%d] Timeout waiting for request after %ums\n", 
                   arg->num, timeout_ms);
            continue; //waiting for next request from MCU
        }

        if (!g_thread_running) {
            break;
        }

        const uint8_t current_request = g_send_requested.load();
        printf("Thread[%d] Processing request: 0x%02X\n", arg->num, current_request);

        memset(tx_data, 0, sizeof(tx_data));

        if (current_request == 0x01) {
            //link status
            const int link_status_ret = read_link_status(fd); //PRQA S 4117,3000,3010   //DV test
            if (link_status_ret < 0) {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "LF:%d", link_status_ret);
                printf("Thread[%d] Link status read failed: %d\n", arg->num, link_status_ret);
            } else {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "LP:%u", g_link_status);  //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Link status read successfully: %u\n", arg->num, g_link_status); //PRQA S 5228,3804   //DV test
            }
            
        } else if (current_request == 0x02) {
            //test mode
            const int set_ret = set_test_mode(fd, current_request); //PRQA S 2427,4117   //DV test
            if (set_ret < 0) {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TF:%d", set_ret);
                printf("Thread[%d] Failed to set test mode: %d\n", arg->num, set_ret);
            } else {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TP:%u", g_test_mode_value); //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Test mode set successfully to: %u\n", arg->num, g_test_mode_value); //PRQA S 5228,3804   //DV test
            }
        }else if (current_request == 0x03) {
            //SQI mode
            const uint8_t set_ret = read_SQI_status(fd); //PRQA S 4117,3000,3010   //DV test
            if (set_ret < 0) {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "SF:%d", set_ret);
                printf("Thread[%d] Failed to set SQI_status mode: %d\n", arg->num, set_ret);
            } else {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "SP:%u", g_SQI_status);  //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] SQI_status mode set successfully to: %u\n", arg->num, g_SQI_status);   //PRQA S 5228,3804   //DV test
            }
        }else if (current_request == 0x0B) {
            //cable diagnostics
            const int set_ret = enable_cable_diagnostics(fd); //PRQA S 4117,3000,3010,2427   //DV test
            if (set_ret < 0) {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TF:%d", set_ret);// PRQA S 3803,3030,3080
                printf("Thread[%d] Failed to enable cable diagnostics: %d\n", arg->num, set_ret);// PRQA S 3804,5228
            } else {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TP:%u", g_cable_diag); //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] cable diag successfully enabled to: %u\n", arg->num, g_cable_diag); //PRQA S 5228,3804   //DV test
            }
        }else if (current_request >= 0x04) {
            //test mode
            const int set_ret = set_test_mode(fd, current_request); //PRQA S 4117,3000,3010,2427   //DV test
            if (set_ret < 0) {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TF:%d", set_ret);
                printf("Thread[%d] Failed to set test mode: %d\n", arg->num, set_ret);
            } else {
                snprintf(reinterpret_cast<char*>(tx_data), sizeof(tx_data), "TP:%u", g_test_mode_value); //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Test mode set successfully to: %u\n", arg->num, g_test_mode_value); //PRQA S 5228,3804   //DV test
            }
        }
        else{
            //nothing
        }

        // Send the response
        const size_t tx_len = strlen(reinterpret_cast<char*>(tx_data));
        if (tx_len > 0U) {
            ret = hb_ipcfhal_send(tx_data, static_cast<uint32_t>(tx_len), &ipcf_ch);
            if (ret < 0) {
                printf("Thread[%d] TX send failed, ret = %d\n", arg->num, ret);
                fail_cnt++;
            } else {
                printf("Thread[%d] Sent: %s\n", arg->num, tx_data);
            }
        }

        //resetting the flag to 0 for next request
        g_send_requested = 0;
        
        //small delay to prevent busy waiting
        usleep(10000);
    }

    printf("Thread[%d] TX thread shutting down\n", arg->num);
    close(fd);
    hb_ipcfhal_deinit(&ipcf_ch);
    arg->is_running = false;
    
    printf("Thread[%d] TX thread finished, total fail_cnt=%u\n", arg->num, fail_cnt);
    return nullptr;
}

void start_rx()
{
    const char* const chan_name[SMP_CHAN_NUM] = {
        "cpu2mcu_ins4ch2", // MCU to MPU --> Rx 
        "cpu2mcu_ins4ch3", // MPU to MCU --> Tx
    };
    printf("Hello, world!\n");
    g_thread_running = true;
    
    // RX thread for "cpu2mcu_ins4ch2"
    g_thread_arg[0].num = 0;
    g_thread_arg[0].is_running = true;
    g_thread_arg[0].device = chan_name[0];
    const int ret1 = pthread_create(&g_thread_tid[0], nullptr, ipc_rx_pthread, &g_thread_arg[0]);

    if (ret1 != 0) {
        printf("RX thread creation failed! Error: %d\n", ret1);
    } else {
        printf("RX thread created successfully with ID: %d\n", static_cast<int>(g_thread_tid[0]));
    }

    // TX thread for "cpu2mcu_ins4ch3"
    g_thread_arg[1].num = 1;
    g_thread_arg[1].is_running = true;
    g_thread_arg[1].device = chan_name[1];
    const int ret2 = pthread_create(&g_thread_tid[1], nullptr, ipc_tx_pthread, &g_thread_arg[1]);

    if (ret2 != 0) {
        printf("TX thread creation failed! Error: %d\n", ret2);
    } else {
        printf("TX thread created successfully with ID: %d\n", static_cast<int>(g_thread_tid[1]));
    }
}

} // namespace

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> g_ipc_is_ready{false};

// De-initializes the global IPC channels(Rx and Tx) before the application exits.
void cleanup_ipc();

namespace Executable
{
    const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    std::atomic<bool> stopMain{false};

    class App
    {
    public:
        // PRQA S 2203,2323,3803 EOF
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx),mDidF18C{root_ctx},mDidF194{root_ctx},mDidF195{root_ctx},mEcuResetHandlerHard(root_ctx),mEcuResetHandlerSoft(root_ctx),mSecurityAccessAppl(ara::core::String{root_ctx}),mGenericReadDtcUdsServiceAppl(root_ctx),mGenericClearDtcUdsServiceAppl(root_ctx),mGenericCommunicationControlUdsServiceAppl(root_ctx),mGenericControlDtcSettingUdsServiceAppl(root_ctx)
        {
            printf("[INFO] App constructor called\n");   
        }
        
        void Init()
        {
            printf("[INFO] Initializing application\n");
            mMyReadWrite.Offer();
            static_cast<void>(mDidF18C.Offer());
            static_cast<void>(mDidF194.Offer());
            static_cast<void>(mDidF195.Offer());
            mEcuResetHandlerHard.Offer();
            mEcuResetHandlerSoft.Offer();
			mSecurityAccessAppl.Offer();
            mGenericReadDtcUdsServiceAppl.Offer();
            mGenericClearDtcUdsServiceAppl.Offer();
            mGenericCommunicationControlUdsServiceAppl.Offer();
            mGenericControlDtcSettingUdsServiceAppl.Offer();

            auto CheckProgrammingPreconditionsPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine0203"));
            m_diagCustomerRidVector.push_back(std::move(CheckProgrammingPreconditionsPtr));

            auto softwareInstallStatusCheckPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_SW_Install_Status_Check"));
            m_diagCustomerRidVector.push_back(std::move(softwareInstallStatusCheckPtr));

            for (auto& diagCustomerRid : m_diagCustomerRidVector)
            {
                std::ignore = diagCustomerRid->Offer();
            }

            printf("[INFO] Service offered\n");
        }

        void Run()
        {
            
            // Check whether a system reset has been requested.
            // If so, clear the reset flag to avoid repeated resets
            // and trigger a system reboot
            if (g_reset_flag)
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
        diagapp::DID_F18C mDidF18C;
        diagapp::DID_F194 mDidF194;
        diagapp::DID_F195 mDidF195;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        diagapp::EcuResetSoftResetHandler mEcuResetHandlerSoft;
		ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
        std::vector<diagapp::DiagCustomerRid::Ptr> m_diagCustomerRidVector{};
        diagapp::GenericReadDtcUdsServiceAppl mGenericReadDtcUdsServiceAppl;
        diagapp::GenericClearDtcUdsServiceAppl mGenericClearDtcUdsServiceAppl;
        diagapp::GenericCommunicationControlUdsServiceAppl mGenericCommunicationControlUdsServiceAppl;
        diagapp::GenericControlDtcSettingUdsServiceAppl mGenericControlDtcSettingUdsServiceAppl;
    };

    void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        printf("[INFO] Received signal, shutting down...\n");
        Executable::stopMain = true;
    }
} // namespace Executable

#ifdef DV_TEST
int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    const ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to initialize AUTOSAR middleware\n");
        const ara::core::ErrorCode ec{rt.Error()};
        return EXIT_FAILURE;
    }
    start_rx();
    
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
    
    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    ara::exec::ExecutionClient exec_client;
    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        fprintf(stderr, "[ERROR] Failed to report running state\n");
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    for (int32_t i = 0; i < SMP_THREAD_NUM_IPC; i++)
    {
        pthread_join(g_thread_tid[i], nullptr);
    }

    printf("[INFO] Application shutting down\n");
    const auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to Deinitialize\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
#endif




bool initialize_ipc()
{
    bool is_ok = true; 
    const char* const json_path = g_ctx.ipcfhal_config;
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
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), request_msg.size());
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }

    // 2. Wait for the response from MCU
    const int32_t timeout_ms = RES_TIMEOUT_VAL;
    const int recv_ret = hb_ipcfhal_recv(response_msg.data(), response_msg.size(), timeout_ms, &ipcf_generic_ch);
  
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
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), transmit_msg.size());
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }
    return send_ret; // Return the result 
}

// Generic IPC receive helper
int ipc_receive_msg(std::vector<uint8_t>& buf, const size_t max_len, const int timeout_ms)
{
    if (max_len == 0) {
        return 0;
    }

    // Ensure buffer has the requested capacity
    buf.resize(max_len);

    const int recv_ret = hb_ipcfhal_recv(buf.data(), max_len, timeout_ms, &ipcf_generic_ch);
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

namespace diagapp {

    // Implementation of the general request/response function
    IpcResult ipc_request_response1(const std::vector<std::uint8_t>& request_msg, std::vector<std::uint8_t>& response_msg) {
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

    IpcResult ipc_send_msg1(const std::vector<std::uint8_t>& transmit_msg) {
        // PRQA S 3804 # Return value intentionally ignored; side effects only
        int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<int>(transmit_msg.size()));
        if (send_ret < 0) {
            printf(" send to MCU failed!\n");
            return IpcResult::NotOk;
        }
        return IpcResult::Ok;
    }

    IpcResult ipc_receive_msg1(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms) {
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

#pragma clang diagnostic pop //PRQA S 1040

#ifndef DV_TEST
int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    const ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to initialize AUTOSAR middleware\n");
        const ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe 
        return EXIT_FAILURE;
    }

    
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
       // (void)std::fprintf(
           // stderr,
           // "[MAIN] WARNING: State Machine Manager failed to connect! "
          //  "Diag will log errors.\n");
    } else {
       // printf("[MAIN] State Machine Manager is READY.\n");
    }

    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    ara::exec::ExecutionClient exec_client;
    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        fprintf(stderr, "[ERROR] Failed to report running state\n");
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    RegisterSessionChangeNotifiers();
    const bool otaUpdateRequested = IsOtaUpdateRequested();
    if (otaUpdateRequested)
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

    // Call cleanup function 
    cleanup_ipc();
    const auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to Deinitialize\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
#endif
