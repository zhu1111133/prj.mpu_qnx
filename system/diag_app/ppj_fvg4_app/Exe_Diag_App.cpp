#include <cstring>
#include <cstdio>          // Added for printf
#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "diag_app_hard_reset.h"
#include "diag_app_soft_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_reportsupportdtc.h"
#include "diag_app_cleardtc.h"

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

// Define logging macros if not already defined
#ifndef PR_DEBUG_WITH_TAG
#define PR_DEBUG_WITH_TAG(tag, fmt, ...) printf("[DEBUG] %s: " fmt, tag, ##__VA_ARGS__)
#endif

#ifndef PR_INFO_WITH_TAG
#define PR_INFO_WITH_TAG(tag, fmt, ...) printf("[INFO] %s: " fmt, tag, ##__VA_ARGS__)
#endif

#ifndef PR_ERR_WITH_TAG
#define PR_ERR_WITH_TAG(tag, fmt, ...) fprintf(stderr, "[ERROR] %s: " fmt, tag, ##__VA_ARGS__)
#endif

#pragma clang diagnostic push             //PRQA S 1040
#pragma clang diagnostic ignored "-Wconversion"  //PRQA S 1040

namespace {
constexpr const char MODULE_NAME[] = "Exe_Diag_App";
[[maybe_unused]] constexpr std::uint32_t SMP_1KB_LEN = 1024U; /**< sample send and recv data length */
constexpr std::uint32_t SMP_4KB_LEN = 1024U * 4U; /**< sample send and recv data length */
[[maybe_unused]] constexpr std::uint32_t PAYLOAD_LENGTH = 4U;
constexpr std::int32_t SMP_TIMEOUT_VAL = 1000; /**< sample recv timeout value */
constexpr unsigned int SMP_SLEEP_1S = 1U; /**< sample sleep 1s */
constexpr unsigned int SMP_SLEEP_10S = 10U; /**< sample sleep 10s */
constexpr std::uint32_t SMP_100CNT = 100U; /**< sample 100 counts */
constexpr std::uint32_t SMP_CHAN_NUM = 2U; /**< sample channel number */
constexpr std::size_t SMP_THREAD_NUM_IPC = 2U; /**< sample thread number */
constexpr std::size_t SMP_THREAD_NUM_MAX = 2U; /**< sample thread number */
[[maybe_unused]] constexpr std::uint32_t SMP_ROLL_POS = 4U; /**< sample rolling count position */
constexpr const char SMP_CFG_FILE[] = "/opt/app/diag_app/etc/EvM_ipcfhal_config.json";
[[maybe_unused]] constexpr const char DATA_HEADER[] = "Exe_Diag_App";
constexpr const char CONTROL_MSG_START[] = "start";
constexpr const char CONTROL_MSG_STOP[] = "stop";
constexpr const char IPC_IFACE_NAME[] = "dwceqos0";
[[maybe_unused]] constexpr std::uint32_t SMP_RUN_TIME = 600U; /**< sample run time, unit: s */
constexpr std::int32_t RES_TIMEOUT_VAL = 1800; /**< recv timeout value */

// Define the custom ioctl commands
constexpr int DWCEQOS_CMD_TESTMODE1 = 1000; // write command
constexpr int DWCEQOS_CMD_TESTMODE2 = 1001;
constexpr int DWCEQOS_CMD_TESTMODE4 = 1003;
constexpr int DWCEQOS_CMD_TESTMODE5 = 1004;
constexpr int DWCEQOS_CMD_EXITTESTMODE = 1005;
constexpr int DWCEQOS_CMD_LINKSTATUS = 1006; // write command
constexpr int DWCEQOS_CMD_SQI = 1007; // write command
constexpr int SIOCS_DRV_SPEC = static_cast<int>(SIOCSDRVSPEC);

/* thread arg */
struct th_arg_t {
    int num; // thread number
    bool is_running; // running status
    const char* device; // ShareMeM or IPC device name
};

struct service_context_t {
    std::uint32_t package_size; /* Max package size */
    const char* ipcfhal_config; /* ipcfhal json config file */
};

bool g_diag_thread_running = false;
std::uint8_t g_diag_link_status = 0U; // PRQA S 2300 // Dv test
std::uint8_t g_diag_sqi_status = 0U; // PRQA S 2300 // Dv test
std::uint32_t g_diag_test_mode_value = 0U; // PRQA S 2300 // Dv test
std::atomic<std::uint8_t> g_diag_send_requested{0U};

service_context_t g_diag_ctx{SMP_4KB_LEN, SMP_CFG_FILE};

th_arg_t g_diag_thread_arg[SMP_THREAD_NUM_MAX];
pthread_t g_diag_thread_tid[SMP_THREAD_NUM_IPC];
ipcfhal_chan_t g_diag_ipcf_generic_ch{};
bool g_diag_flag_initialized = false;
ipcfhal_chan_t g_diag_ipcf_generic_ch_tx{};
bool g_diag_flag_initialized_tx = false;

}

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> g_diag_ipc_is_ready{false};

void PrintBuffer(const void* pBuff, std::size_t len, int num)
{
    if ((pBuff == nullptr) || (len == 0U))
    {
        return;
    }

    const std::size_t nBytePerLine = len;
    const auto* p = static_cast<const std::uint8_t*>(pBuff);
    std::ostringstream line;
    line << std::hex << std::setfill('0');

    for (std::size_t i = 0U; i < len; ++i)
    {
        line << std::setw(2) << static_cast<unsigned int>(p[i]) << ' ';

        if (((i + 1U) % nBytePerLine) == 0U)
        {
            std::cout << "Thread[" << num << "] payload: " << line.str() << '\n';
            line.str("");
            line.clear();
        }
    }

    if ((len % nBytePerLine) != 0U)
    {
        std::cout << "Thread[" << num << "] payload: " << line.str() << '\n';
    }
}

void write_int32(std::uint8_t* s, std::uint32_t num)
{
    s[0] = static_cast<std::uint8_t>((num >> 0U) & 0xFFU);
    s[1] = static_cast<std::uint8_t>((num >> 8U) & 0xFFU);
    s[2] = static_cast<std::uint8_t>((num >> 16U) & 0xFFU);
    s[3] = static_cast<std::uint8_t>((num >> 24U) & 0xFFU);
}

int ipcfhal_send(ipcfhal_chan_t* channel, const std::uint8_t* data, int len)
{
    int retry_count = 5;

    while ((hb_ipcfhal_send(data, len, channel) != len) && (retry_count > 0))
    {
        --retry_count;
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        std::cerr << "ipcfhal_send fail!" << '\n';
        return -1;
    }

    return 0;
}

// Function to set test mode
//PRQA S 2000,2314,2427 ++ 
int set_test_mode(int fd, std::uint8_t current_request)
{
    struct ifdrv ifd;
    std::memset(&ifd, 0, sizeof(ifd));
    std::memset(ifd.ifd_name, 0, sizeof(ifd.ifd_name));
    std::memcpy(ifd.ifd_name, IPC_IFACE_NAME, sizeof(IPC_IFACE_NAME) - 1U);
    switch (current_request)
    {
        case 2:
            [[fallthrough]];
        case 4:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE1;
            break;
        case 5:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE2;
            break;
        case 6:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE4;
            break;
        case 7:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE5;
            break;
        case 8:
            ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;
            break;
        default:
            ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;
            break;
    }
    ifd.ifd_len = sizeof(uint32_t);
    ifd.ifd_data = &g_diag_test_mode_value;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCS_DRV_SPEC, &ifd);
	//PRQA S 2000,2314,2427 --
}

// Function to read link status
//PRQA S 2000,2314,2427 ++ 
int read_link_status(int fd)
{
    struct ifdrv ifd;
    std::memset(&ifd, 0, sizeof(ifd));
    std::memset(ifd.ifd_name, 0, sizeof(ifd.ifd_name));
    std::memcpy(ifd.ifd_name, IPC_IFACE_NAME, sizeof(IPC_IFACE_NAME) - 1U);
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &g_diag_link_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCS_DRV_SPEC, &ifd);
	//PRQA S 2000,2314,2427 --
}

// Function to read SQI status
//PRQA S 2000,2314,2427 ++ 
int read_SQI_status(int fd)
{
    struct ifdrv ifd;
    std::memset(&ifd, 0, sizeof(ifd));
    std::memset(ifd.ifd_name, 0, sizeof(ifd.ifd_name));
    std::memcpy(ifd.ifd_name, IPC_IFACE_NAME, sizeof(IPC_IFACE_NAME) - 1U);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &g_diag_sqi_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCS_DRV_SPEC, &ifd);
	//PRQA S 2000,2314,2427 --
}


void* ipc_rx_pthread(void* argv)
{
    int ret = 0;
    ipcfhal_chan_t ipcf_ch{};
    const char* const json_path = g_diag_ctx.ipcfhal_config;
    th_arg_t* const arg = static_cast<th_arg_t*>(argv);
    const std::int32_t timeout = SMP_TIMEOUT_VAL;
    uint32_t rx_cnt = 0u;
    //const size_t RX_STRING_LEN = 100;
    std::uint8_t mcu_flag = 0U; // flag from MCU
    std::cout << "diag_start_ipc_send successfully!" << '\n';
    std::cout << "Thread[" << arg->num << "] started" << '\n';

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {
        std::cerr << "Thread[" << arg->num << "] Channel[" << arg->device
                  << "] failed with hb_ipcfhal_getchan_byjson!" << '\n';
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        std::cerr << "Thread[" << arg->num << "] Channel[" << arg->device
                  << "] failed with hb_ipcfhal_init!" << '\n';
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        std::cerr << "Thread[" << arg->num << "] Channel[" << arg->device
                  << "] failed with hb_ipcfhal_config!" << '\n';
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    //uint8_t data[RX_STRING_LEN] = {0};

    if (ipcfhal_send(&ipcf_ch, reinterpret_cast<const std::uint8_t*>(CONTROL_MSG_START),
                     static_cast<int>(std::strlen(CONTROL_MSG_START))) != 0)
    {
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return nullptr;
    }

    PR_INFO_WITH_TAG(MODULE_NAME,"Thread[%d] Ins[%u]Ch[%u] recv start!\n",arg->num, ipcf_ch.instance, ipcf_ch.id);

    while (g_diag_thread_running) {

        //memset(data, 0, RX_STRING_LEN);
        //ret = hb_ipcfhal_recv(data, RX_STRING_LEN, timeout, &ipcf_ch);
        ret = hb_ipcfhal_recv(&mcu_flag, sizeof(mcu_flag), timeout, &ipcf_ch);
        
        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
            std::cerr << "Thread[" << arg->num << "] Ins[" << ipcf_ch.instance
                      << "]Ch[" << ipcf_ch.id << "] recv failed: " << ret << '\n';
            g_diag_thread_running = false;
            break;
        }

        if (ret == -IPCF_HAL_E_TIMEOUT)
        {
            std::cout << "Thread[" << arg->num << "] Ins[" << ipcf_ch.instance
                      << "]Ch[" << ipcf_ch.id << "] recv timeout" << '\n';
            continue;
        }

        if (ret == static_cast<int>(sizeof(mcu_flag))) 
        {
            std::cout << "Thread[" << arg->num << "] Received flag from MCU: 0x"
                      << std::hex << std::setw(2) << std::setfill('0')
                      << static_cast<unsigned int>(mcu_flag) << std::dec << '\n';
            
            // set the global flag to trigger TX thread to send data to MPU
            if (mcu_flag == 0x01) { 
                g_diag_send_requested = 0x01;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to read link status" << '\n';
            }
            else if (mcu_flag == 0x02){
                g_diag_send_requested = 0x02;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x03){
                g_diag_send_requested = 0x03;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x04){
                g_diag_send_requested = 0x04;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x05){
                g_diag_send_requested = 0x05;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x06){
                g_diag_send_requested = 0x06;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x07){
                g_diag_send_requested = 0x07;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else if (mcu_flag == 0x08){
                g_diag_send_requested = 0x08;
                std::cout << "Thread[" << arg->num
                          << "] Send request triggered to write test mode value" << '\n';
            }
            else
            {
                //nothing
            }
        }

        if (rx_cnt <= 100)
        {
            std::cout << "Thread[" << arg->num << "] receving payload length:" << ret << '\n';
            //printf("Thread[%d] received: %s\n", arg->num, reinterpret_cast<char*>(data));
        }
        if (rx_cnt % SMP_100CNT == 1u)
        {
            std::cout << "Thread[" << arg->num << "] \tIns[" << ipcf_ch.instance
                      << "]Ch[" << ipcf_ch.id << "]\t-------\tRxCnt[" << rx_cnt << "]" << '\n';
        }
        rx_cnt++;

        //memset(data, 0u, RX_STRING_LEN); 
    }

    if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_STOP, strlen(CONTROL_MSG_START)) != 0)
    {
        printf("Thread[%d] Channel[%s] failed with ipcfhal_send!\n", arg->num, arg->device);
        PR_ERR_WITH_TAG(MODULE_NAME,"Thread[%d] Channel[%s] failed with ipcfhal_send!\n",arg->num, arg->device);
    }
    printf("Thread[%d] Ins[%u] Ch[%u] RxCnt[%u]\n", arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt);

    arg->is_running = false;
    (void)hb_ipcfhal_deinit(&ipcf_ch);
    return nullptr;
}

static void *ipc_tx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_diag_ctx.ipcfhal_config;
    th_arg_t* arg = (th_arg_t*)argv;
    uint8_t tx_data[30] = {0};
    // uint32_t test_mode_value = 1; // test mode value
    // char link_status;
    // char SQI_status;
    uint32_t fail_cnt = 0u;
    
    // Timeout configuration
    const uint32_t timeout_ms = 5000; //5 second timeout
    const uint32_t sleep_interval_ms = 100; //Check every 100ms
    uint32_t elapsed_time_ms = 0;
    uint8_t current_request;
    printf("Thread[%d] Processing request: 0x%02X\n", arg->num, current_request);

    printf("Thread[%d] TX thread started on channel: %s\n", arg->num, arg->device);

    // Initialize socket for ioctl
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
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

    while (g_diag_thread_running) {
        elapsed_time_ms = 0; //reset timeout for each requested cycle
        
        // waiting for send request from RX thread with timeout instead of continuous while loop
        while (g_diag_thread_running && g_diag_send_requested == 0 && elapsed_time_ms < timeout_ms) {
            usleep(sleep_interval_ms * 1000); //converting  ms to microseconds
            elapsed_time_ms += sleep_interval_ms;
            
            if (elapsed_time_ms % 1000 == 0) { //Printing every second
                printf("Thread[%d] Waiting for request... (%ums/%ums elapsed)\n", 
                       arg->num, elapsed_time_ms, timeout_ms);
            }
        }

        // Check if timeout occurred
        if (elapsed_time_ms >= timeout_ms && g_diag_send_requested == 0) {
            printf("Thread[%d] Timeout waiting for request after %ums\n", 
                   arg->num, timeout_ms);
            continue; //waiting for next request from MCU
        }

        if (!g_diag_thread_running) {
            break;
        }

        uint8_t current_request = g_diag_send_requested.load();
        printf("Thread[%d] Processing request: 0x%02X\n", arg->num, current_request);

        memset(tx_data, 0, sizeof(tx_data));

        if (current_request == 0x01) {
            //link status
            uint8_t link_status_ret = read_link_status(fd); //PRQA S 4117,3000,3010   //DV test
            if (link_status_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "LF:%d", link_status_ret);
                printf("Thread[%d] Link status read failed: %d\n", arg->num, link_status_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "LP:%u", g_diag_link_status);  //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Link status read successfully: %u\n", arg->num, g_diag_link_status); //PRQA S 5228,3804   //DV test
            }
            
        } else if (current_request == 0x02) {
            //test mode
            int set_ret = set_test_mode(fd, current_request); //PRQA S 2427,4117   //DV test
            if (set_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "TF:%d", set_ret);
                printf("Thread[%d] Failed to set test mode: %d\n", arg->num, set_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "TP:%u", g_diag_test_mode_value); //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Test mode set successfully to: %u\n", arg->num, g_diag_test_mode_value); //PRQA S 5228,3804   //DV test
            }
        }else if (current_request == 0x03) {
            //SQI mode
            uint8_t set_ret = read_SQI_status(fd); //PRQA S 4117,3000,3010   //DV test
            if (set_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "SF:%d", set_ret);
                printf("Thread[%d] Failed to set SQI_status mode: %d\n", arg->num, set_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "SP:%u", g_diag_sqi_status);  //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] SQI_status mode set successfully to: %u\n", arg->num, g_diag_sqi_status);   //PRQA S 5228,3804   //DV test
            }
        } else if (current_request >= 0x04) {
            //test mode
            int set_ret = set_test_mode(fd, current_request); //PRQA S 4117,3000,3010,2427   //DV test
            if (set_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "TF:%d", set_ret);
                printf("Thread[%d] Failed to set test mode: %d\n", arg->num, set_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "TP:%u", g_diag_test_mode_value); //PRQA S 3803,3030,3080   //DV test
                printf("Thread[%d] Test mode set successfully to: %u\n", arg->num, g_diag_test_mode_value); //PRQA S 5228,3804   //DV test
            }
        }
        else{
            //nothing
        }

        // Send the response
        if (strlen((char*)tx_data) > 0) {
            ret = hb_ipcfhal_send(tx_data, strlen((char*)tx_data), &ipcf_ch);
            if (ret < 0) {
                printf("Thread[%d] TX send failed, ret = %d\n", arg->num, ret);
                fail_cnt++;
            } else {
                printf("Thread[%d] Sent: %s\n", arg->num, tx_data);
            }
        }

        //resetting the flag to 0 for next request
        g_diag_send_requested = 0;
        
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

static void start_rx()
{
    const char *chan_name[SMP_CHAN_NUM] = {
        "cpu2mcu_ins4ch2", // MCU to MPU --> Rx 
        "cpu2mcu_ins4ch3", // MPU to MCU --> Tx
    };
    printf("Hello, world!\n");
    g_diag_thread_running = true;
    
    // RX thread for "cpu2mcu_ins4ch2"
    g_diag_thread_arg[0].num = 0;
    g_diag_thread_arg[0].is_running = true;
    g_diag_thread_arg[0].device = chan_name[0];
    int ret1 = pthread_create(&g_diag_thread_tid[0], nullptr, ipc_rx_pthread, &g_diag_thread_arg[0]);

    if (ret1 != 0) {
        printf("RX thread creation failed! Error: %d\n", ret1);
    } else {
        printf("RX thread created successfully with ID: %lu\n", g_diag_thread_tid[0]);
    }

    // TX thread for "cpu2mcu_ins4ch3"
    g_diag_thread_arg[1].num = 1;
    g_diag_thread_arg[1].is_running = true;
    g_diag_thread_arg[1].device = chan_name[1];
    int ret2 = pthread_create(&g_diag_thread_tid[1], nullptr, ipc_tx_pthread, &g_diag_thread_arg[1]);

    if (ret2 != 0) {
        printf("TX thread creation failed! Error: %d\n", ret2);
    } else {
        printf("TX thread created successfully with ID: %lu\n", g_diag_thread_tid[1]);
    }
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        // PRQA S 2203,2323,3803 EOF
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx),mEcuResetHandlerHard(root_ctx),mEcuResetHandlerSoft(root_ctx),mSecurityAccessAppl(ara::core::String{root_ctx}),mGenericReadDtcUdsServiceAppl(root_ctx),mGenericClearDtcUdsServiceAppl(root_ctx)
        {
            printf("[INFO] App constructor called\n");   
        }
        
        void Init() const
        {
            printf("[INFO] Initializing application\n");
            mMyReadWrite.Offer();
            mEcuResetHandlerHard.Offer();
            mEcuResetHandlerSoft.Offer();
			mSecurityAccessAppl.Offer();
            mGenericReadDtcUdsServiceAppl.Offer();
            mGenericClearDtcUdsServiceAppl.Offer();
            printf("[INFO] Service offered\n");
        }

        void Run()
        {
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        diagapp::EcuResetSoftResetHandler mEcuResetHandlerSoft;
		ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
        diagapp::GenericReadDtcUdsServiceAppl mGenericReadDtcUdsServiceAppl;
        diagapp::GenericClearDtcUdsServiceAppl mGenericClearDtcUdsServiceAppl;
    };

    static void signalHandler(std::int32_t signal)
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

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to initialize AUTOSAR middleware\n");
        ara::core::ErrorCode ec{rt.Error()};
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
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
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
        pthread_join(g_diag_thread_tid[i], nullptr);
    }

    printf("[INFO] Application shutting down\n");
    auto deinit_ret = ara::core::Deinitialize();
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
    const char *json_path = g_diag_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!g_diag_flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch2", &g_diag_ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            printf("[ERROR] RX channel getchan failed!\n");
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&g_diag_ipcf_generic_ch);
            if (ret < 0) {
                printf("[ERROR] RX channel init failed!\n");
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&g_diag_ipcf_generic_ch);
           if (ret < 0) {
                printf("[ERROR] RX channel config failed!\n");
                is_ok = false;
           }
        }

        if(is_ok) {
            g_diag_flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!g_diag_flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch3", &g_diag_ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            printf("[ERROR] TX channel getchan failed!\n");
            is_ok = false;
        }

        if (is_ok) 
        {
             ret = hb_ipcfhal_init(&g_diag_ipcf_generic_ch_tx);
            if (ret < 0) { 
            printf(" Channel[] failed with hb_ipcfhal_init!\n"); 
             is_ok = false;
            }
        }

        if(is_ok)
        {
          ret = hb_ipcfhal_config(&g_diag_ipcf_generic_ch_tx);
          if (ret < 0)
          {
            printf("Channel failed with hb_ipcfhal_config!\n");
             is_ok = false;
           
           }  
        }

        if(is_ok) {
            g_diag_flag_initialized_tx = true;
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
    int send_ret = ipcfhal_send(&g_diag_ipcf_generic_ch_tx, request_msg.data(), request_msg.size());
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }

    // 2. Wait for the response from MCU
    int32_t timeout_ms = RES_TIMEOUT_VAL;
    int recv_ret = hb_ipcfhal_recv(response_msg.data(), response_msg.size(), timeout_ms, &g_diag_ipcf_generic_ch);
  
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
    int send_ret = ipcfhal_send(&g_diag_ipcf_generic_ch_tx, transmit_msg.data(), transmit_msg.size());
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

    int recv_ret = hb_ipcfhal_recv(buf.data(), max_len, timeout_ms, &g_diag_ipcf_generic_ch);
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
    if (g_diag_flag_initialized)
    {
        hb_ipcfhal_deinit(&g_diag_ipcf_generic_ch);
    }
    if (g_diag_flag_initialized_tx)
    {
        hb_ipcfhal_deinit(&g_diag_ipcf_generic_ch_tx);
    }
}

#pragma clang diagnostic pop //PRQA S 1040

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

    
     if (initialize_ipc())
    {
        // Set the global flag to true only on complete success.
        g_diag_ipc_is_ready = true;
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

    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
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
#endif