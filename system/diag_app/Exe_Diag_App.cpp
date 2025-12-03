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

// QNX logging includes
#include <sys/slog.h>
#include <sys/slogcodes.h>

//ipc header files 
#include <errno.h>
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Socket and network includes for Ethernet register access
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <sys/socket.h>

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

#define SMP_1KB_LEN		    (1024)/**< sample send and recv data length*/
#define SMP_4KB_LEN         (1024*4)/**< sample send and recv data length*/
#define PAYLOAD_LENGTH      4
#define SMP_TIMEOUT_VAL		(8000)/**< sample recv timeout value*/
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/
#define SMP_SLEEP_10S       (10u)/**< sample sleep 10s*/
#define SMP_100CNT          (100u)/**< sample 100 counts*/
#define SMP_CHAN_NUM        (2)/**< sample channel number*/
#define SMP_THREAD_NUM_IPC   (2)/**< sample thread number*/
#define SMP_THREAD_NUM_MAX   (2)/**< sample thread number*/
#define SMP_ROLL_POS		(4)/**< sample rolling count position*/
#define SMP_CFG_FILE        "/opt/app/diag_app/etc/EvM_ipcfhal_config.json"  // need to be checked 
#define DATA_HEADER         "Exe_Diag_App"
#define CONTROL_MSG_START   "start"
#define CONTROL_MSG_STOP    "stop"
#define SMP_RUN_TIME        (600u)/**< sample run time, unit: s*/

// Define the custom ioctl commands
#define DWCEQOS_CMD_TESTMODE   1000  // write command
#define DWCEQOS_CMD_LINKSTATUS 1006  // write command
#define DWCEQOS_CMD_SQI 1007 // write command
const uint8_t DIAG_SID_READ_DID_REQUEST = 0x22;
const uint8_t DIAG_SID_WRITE_DID_REQUEST = 0x2e;
static const uint8_t SSID_UNUSED         = 0xFFU;
static ipcfhal_chan_t ipcf_generic_ch;
static bool flag_initialized = false;
static ipcfhal_chan_t ipcf_generic_ch_tx;
static bool flag_initialized_tx = false;

//void handleRequestFromMcu(uint8_t sid, uint8_t subid, uint16_t id, const std::vector<uint8_t>& dt);
static bool g_thread_running = false;

static std::atomic<std::uint8_t> g_send_requested{0};

struct DiagMessage {
    uint8_t msg_id;               // Service ID (e.g., 0x19, 0x14, 0x22, 0x31, 0x2E)
    std::vector<uint8_t> msg_data; // Service-specific data(subfunction ,DID high,DID low,.. ) excluding the Service ID
};

static void send_rx_data();
static void send_tx_data(const DiagMessage& diagMsg);
void handle_response_19(const std::vector<uint8_t>& buffer);
void handle_response_22(const std::vector<uint8_t>& buffer);
void handle_negative_response(const std::vector<uint8_t>& buffer);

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

static struct service_context_t g_ctx {
    .package_size=SMP_4KB_LEN,
    .ipcfhal_config=SMP_CFG_FILE,
};

static th_arg_t g_thread_arg[SMP_THREAD_NUM_MAX];
static pthread_t g_thread_tid[SMP_THREAD_NUM_IPC];

static void PrintBuffer(void* pBuff, unsigned int len, int num)
{
    if (NULL == pBuff || 0 == len)
    {
        return;
    }

    unsigned int nBytePerLine = len;
    unsigned char* p = (unsigned char*)pBuff;
    char szHex[3*nBytePerLine+1] = {0};

    for (unsigned int i=0; i<len; ++i)
    {
        int idx = 3 * (i % nBytePerLine);
        if (0 == idx)
        {
            memset(szHex, 0, sizeof(szHex));
        }

        snprintf(&szHex[idx], 4, "%02x ", p[i]);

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

static void write_int32(uint8_t * s, int num)
{
    s[0] = (num >> 0) & 0xFF;
    s[1] = (num >> 8) & 0xFF;
    s[2] = (num >> 16) & 0xFF;
    s[3] = (num >> 24) & 0xFF;
}

static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    int retry_count = 5;

    while((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        printf("ipcfhal_send fail!\n");
        return -1;
    }

    return 0;
}

// Function to set test mode
static int set_test_mode(int fd, uint32_t test_mode_value)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos1", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE;
    ifd.ifd_len = sizeof(uint32_t);
    ifd.ifd_data = &test_mode_value;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
}

// Function to read link status
static int read_link_status(int fd, char link_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos1", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &link_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
}

// Function to read SQI status
static int read_SQI_status(int fd, char SQI_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos1", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
}


static void *ipc_rx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
    th_arg_t* arg = (th_arg_t*)argv;
    int32_t timeout = SMP_TIMEOUT_VAL;
    uint32_t rx_cnt = 0u;
    //const size_t RX_STRING_LEN = 100;
    uint8_t mcu_flag; //flag from MCU
    printf("[%s:%d] diag_start_ipc_send successfully!\n", __func__, __LINE__);
    printf("Thread[%d] started\n", arg->num);

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_getchan_byjson!\n", arg->num, arg->device);
        arg->is_running = false;
        return NULL;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_init!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_config!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
    }

    //uint8_t data[RX_STRING_LEN] = {0};

    if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_START, strlen(CONTROL_MSG_START)) != 0)
    {
        hb_ipcfhal_deinit(&ipcf_ch);
        arg->is_running = false;
        return NULL;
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

        if (ret == sizeof(mcu_flag)) 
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

    if (ipcfhal_send(&ipcf_ch, (const uint8_t*)CONTROL_MSG_STOP, strlen(CONTROL_MSG_START)) != 0)
    {
        printf("Thread[%d] Channel[%s] failed with ipcfhal_send!\n", arg->num, arg->device);
        pr_err_with_tag(MODULE_NAME,"Thread[%d] Channel[%s] failed with ipcfhal_send!\n",arg->num, arg->device);
    }
    printf("Thread[%d] Ins[%u] Ch[%u] RxCnt[%u]\n", arg->num, ipcf_ch.instance, ipcf_ch.id, rx_cnt);

    arg->is_running = false;
    (void)hb_ipcfhal_deinit(&ipcf_ch);
    return NULL;
}

static void *ipc_tx_pthread(void *argv)
{
    int ret;
    ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
    th_arg_t* arg = (th_arg_t*)argv;
    uint8_t tx_data[30] = {0};
    uint32_t test_mode_value = 1; // test mode value
    char link_status;
    char SQI_status;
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
        return NULL;
    }

    ret = hb_ipcfhal_getchan_byjson(arg->device, &ipcf_ch, json_path);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_getchan_byjson!\n", arg->num, arg->device);
        close(fd);
        arg->is_running = false;
        return NULL;
    }

    ret = hb_ipcfhal_init(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_init!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        close(fd);
        arg->is_running = false;
        return NULL;
    }

    ret = hb_ipcfhal_config(&ipcf_ch);
    if (ret < 0) {
        printf("Thread[%d] Channel[%s] failed with hb_ipcfhal_config!\n", arg->num, arg->device);
        hb_ipcfhal_deinit(&ipcf_ch);
        close(fd);
        arg->is_running = false;
        return NULL;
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

        uint8_t current_request = g_send_requested.load();
        printf("Thread[%d] Processing request: 0x%02X\n", arg->num, current_request);

        memset(tx_data, 0, sizeof(tx_data));

        if (current_request == 0x01) {
            //link status
            uint8_t link_status_ret = read_link_status(fd, link_status);
            if (link_status_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "LF:%d", link_status_ret);
                printf("Thread[%d] Link status read failed: %d\n", arg->num, link_status_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "LP:%u", link_status);
                printf("Thread[%d] Link status read successfully: %u\n", arg->num, link_status);
            }
            
        } else if (current_request == 0x02) {
            //test mode
            int set_ret = set_test_mode(fd, test_mode_value);
            if (set_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "TF:%d", set_ret);
                printf("Thread[%d] Failed to set test mode: %d\n", arg->num, set_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "TP:%u", test_mode_value);
                printf("Thread[%d] Test mode set successfully to: %u\n", arg->num, test_mode_value);
            }
        }else if (current_request == 0x03) {
            //SQI mode
            uint8_t set_ret = read_SQI_status(fd, SQI_status);
            if (set_ret < 0) {
                snprintf((char*)tx_data, sizeof(tx_data), "SF:%d", set_ret);
                printf("Thread[%d] Failed to set SQI_status mode: %d\n", arg->num, set_ret);
            } else {
                snprintf((char*)tx_data, sizeof(tx_data), "SP:%u", SQI_status);
                printf("Thread[%d] SQI_status mode set successfully to: %u\n", arg->num, SQI_status);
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
        g_send_requested = 0;
        
        //small delay to prevent busy waiting
        usleep(10000);
    }

    printf("Thread[%d] TX thread shutting down\n", arg->num);
    close(fd);
    hb_ipcfhal_deinit(&ipcf_ch);
    arg->is_running = false;
    
    printf("Thread[%d] TX thread finished, total fail_cnt=%u\n", arg->num, fail_cnt);
    return NULL;
}

static void start_rx()
{
    const char *chan_name[SMP_CHAN_NUM] = {
        "cpu2mcu_ins4ch2", // MCU to MPU --> Rx 
        "cpu2mcu_ins4ch3", // MPU to MCU --> Tx
    };
    printf("Hello, world!\n");
    g_thread_running = true;
    
    // RX thread for "cpu2mcu_ins4ch2"
    g_thread_arg[0].num = 0;
    g_thread_arg[0].is_running = true;
    g_thread_arg[0].device = chan_name[0];
    int ret1 = pthread_create(&g_thread_tid[0], NULL, ipc_rx_pthread, &g_thread_arg[0]);

    if (ret1 != 0) {
        printf("RX thread creation failed! Error: %d\n", ret1);
    } else {
        printf("RX thread created successfully with ID: %lu\n", g_thread_tid[0]);
    }

    // TX thread for "cpu2mcu_ins4ch3"
    g_thread_arg[1].num = 1;
    g_thread_arg[1].is_running = true;
    g_thread_arg[1].device = chan_name[1];
    int ret2 = pthread_create(&g_thread_tid[1], NULL, ipc_tx_pthread, &g_thread_arg[1]);

    if (ret2 != 0) {
        printf("TX thread creation failed! Error: %d\n", ret2);
    } else {
        printf("TX thread created successfully with ID: %lu\n", g_thread_tid[1]);
    }
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};
  
 
    class App
    {
    public:
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx)
        {
            printf("[INFO] App constructor called\n");   
        }

        void Init() const
        {
            printf("[INFO] Initializing application\n");
            mMyReadWrite.Offer();
            printf("[INFO] Service offered\n"); 
        }

        void Run()
        {
             send_rx_data(); 
         
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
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
        pthread_join(g_thread_tid[i], NULL);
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




/*static void send_rx_data()
{
     th_arg_t arg1;
    arg1.device = "cpu2mcu_ins4ch2";
   // static int flag = 1;
    int32_t ret = IPCF_HAL_E_OK, err = 0;
   // ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t timeout = SMP_TIMEOUT_VAL;
 if (!flag_initialized)
 {
    ret = hb_ipcfhal_getchan_byjson(arg1.device, &ipcf_generic_ch, json_path);
    if (ret < 0) 
    {
        //return NULL;
    }
    
    ret = hb_ipcfhal_init(&ipcf_generic_ch);
    if (ret < 0) { printf(" Channel[] failed with hb_ipcfhal_init!\n"); }

     ret = hb_ipcfhal_config(&ipcf_generic_ch);
     if (ret < 0)
    {
     printf("Channel failed with hb_ipcfhal_config!\n");
             
    }
    flag_initialized = true;
 }
 

    std::vector<uint8_t> buffer(ipcf_generic_ch.ipcf_hal.pkg_size_max);
     
     ret = hb_ipcfhal_recv(buffer.data(), buffer.size(), timeout , &ipcf_generic_ch);
        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
             printf("Recv failed: ret=%d\n",ret);
       
        } 
        else if (ret == -IPCF_HAL_E_TIMEOUT)
        {
            printf("Recv timeout: ret=%d\n", ret);
           
        }
        else if ((uint32_t)ret > ipcf_generic_ch.ipcf_hal.pkg_size_max)
         {
		  printf("Recv data too big, lenth[%d] > pkg_size_max[%u].\n",
			ret, ipcf_generic_ch.ipcf_hal.pkg_size_max);
	    } 
        else 
        {
		  printf("Recv data length[%d]\n", ret);
          buffer.resize(ret);
          uint8_t msg_id = buffer[0];
          std::vector<uint8_t> msg_data(buffer.begin() + 1, buffer.end());
          switch (msg_id) 
          {
            case DIAG_SID_READ_DID_REQUEST:
            case DIAG_SID_WRITE_DID_REQUEST:
            {
              uint8_t sid = msg_id;
              uint8_t subid = SSID_UNUSED;
              uint16_t id = static_cast<uint16_t>((msg_data[0] << 8) | msg_data[1]);
              std::vector<uint8_t> dt(msg_data.begin() + 2, msg_data.end());
              handleRequestFromMcu(sid, subid, id, dt);
              break;
             }
      
              default:
              break;
            }
        }

        
        
 
}*/

static void send_rx_data()
{
     th_arg_t arg1;
    arg1.device = "cpu2mcu_ins4ch2";
   // static int flag = 1;
    int32_t ret = IPCF_HAL_E_OK, err = 0;
   // ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t timeout = SMP_TIMEOUT_VAL;
 if (!flag_initialized)
 {
    ret = hb_ipcfhal_getchan_byjson(arg1.device, &ipcf_generic_ch, json_path);
    if (ret < 0) 
    {
        //return NULL;
    }
    
    ret = hb_ipcfhal_init(&ipcf_generic_ch);
    if (ret < 0) { printf(" Channel[] failed with hb_ipcfhal_init!\n"); }

     ret = hb_ipcfhal_config(&ipcf_generic_ch);
     if (ret < 0)
    {
     printf("Channel failed with hb_ipcfhal_config!\n");
             
    }
    flag_initialized = true;
 }
 

    std::vector<uint8_t> buffer(ipcf_generic_ch.ipcf_hal.pkg_size_max);
     
     ret = hb_ipcfhal_recv(buffer.data(), buffer.size(), timeout , &ipcf_generic_ch);
        if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
             printf("Recv failed: ret=%d\n",ret);
       
        } 
        else if (ret == -IPCF_HAL_E_TIMEOUT)
        {
            printf("Recv timeout: ret=%d\n", ret);
           
        }
        else if ((uint32_t)ret > ipcf_generic_ch.ipcf_hal.pkg_size_max)
         {
		  printf("Recv data too big, lenth[%d] > pkg_size_max[%u].\n",
			ret, ipcf_generic_ch.ipcf_hal.pkg_size_max);
	    } 
        else 
        {
		  printf("Recv data length[%d]\n", ret);
          buffer.resize(ret);
          const uint8_t response_sid = buffer[0];
          
          switch (response_sid)
          {
              case 0x59: // Positive response for 0x19
                  handle_response_19(buffer);
                  break;
              case 0x62: // Positive response for 0x22
                  handle_response_22(buffer);
                  break;
              case 0x7F: // Negative response for any service
                  handle_negative_response(buffer);
                  break;
              default:
                  printf("MPU Error: Received an unknown response SID: 0x%02X\n", response_sid);
                  break;
          }
        }
}



// --- Implementation for 0x19 (Read DTCs) Response ---
void handle_response_19(const std::vector<uint8_t>& buffer) {
    printf("MPU: Handling response for service 0x19.\n");
    if (buffer.size() < 2) {
        printf("MPU Error: Positive response (0x59) is too short.\n");
        return;
    }
    uint8_t subfunction = buffer[1];
    printf("MPU: Received Subfunction: 0x%02X\n", subfunction);
    
}

// --- Implementation for 0x22 (Read DID) Response ---
void handle_response_22(const std::vector<uint8_t>& buffer) {
    printf("MPU: Handling response for service 0x22.\n");
    if (buffer.size() < 3) {
        printf("MPU Error: Positive response (0x62) is too short.\n");
        return;
    }
    uint16_t received_did = (buffer[1] << 8) | buffer[2];
    printf("MPU: Received Positive Response for DID: 0x%04X\n", received_did);

    printf("MPU: Received Data: ");
    for (size_t i = 3; i < buffer.size(); ++i) {
        printf("0x%02X ", buffer[i]);
    }
    printf("\n");
}

// --- Implementation for Negative Response ---
void handle_negative_response(const std::vector<uint8_t>& buffer) {
    
    uint8_t original_sid = buffer[1];
    uint8_t nrc = buffer[2];
    printf("MPU: Received Negative Response for SID 0x%02X. NRC: 0x%02X\n", original_sid, nrc);
}

/*void handleRequestFromMcu(uint8_t sid, uint8_t subid, uint16_t id, const std::vector<uint8_t>& dt)
{
    printf("Received SID: 0x%02X\n", sid);
    printf("Received SubID: 0x%02X\n", subid);
    printf("Received DID: 0x%04X\n", id);
    uint8_t response = 0x55; 
    send_tx_data((char*)&response); 
}*/

/*static void send_tx_data(char* data)
{
    int ret;
   // ipcfhal_chan_t ipcf_ch;
    const char *json_path = g_ctx.ipcfhal_config;

    uint32_t data_len = g_ctx.package_size;


    th_arg_t arg;
    arg.device = "cpu2mcu_ins4ch3";
    
    uint8_t tx_data[30] = {0}; 
    tx_data[0] = *data;


      if (!flag_initialized_tx)
 {
    ret = hb_ipcfhal_getchan_byjson(arg.device, &ipcf_generic_ch_tx, json_path);
    if (ret < 0) 
    {
        //return NULL;
    }
    
    ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
    if (ret < 0) { printf(" Channel[] failed with hb_ipcfhal_init!\n"); }

     ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
     if (ret < 0)
    {
     printf("Channel failed with hb_ipcfhal_config!\n");
             
    }
    flag_initialized_tx = true;
 }



   ret = ipcfhal_send(&ipcf_generic_ch_tx, tx_data,1);
    if (ret < 0) {
      //  printf(" TX send failed, ret = %d\n", ret);
              //  fail_cnt++;
            } else {
              //  printf(" Sent: %s\n", tx_data);
            }
}*/

static void send_tx_data(const DiagMessage& diagMsg)
{
    int ret;
    const char *json_path = g_ctx.ipcfhal_config;
    th_arg_t arg;
    arg.device = "cpu2mcu_ins4ch3";

    if (!flag_initialized_tx)
    {
        ret = hb_ipcfhal_getchan_byjson(arg.device, &ipcf_generic_ch_tx, json_path);
        if (ret < 0) 
        {
            printf("Channel[] failed with hb_ipcfhal_getchan_byjson!\n");
            return;
        }
        
        ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
        if (ret < 0) { 
            printf(" Channel[] failed with hb_ipcfhal_init!\n"); 
            return;
        }

        ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
        if (ret < 0)
        {
            printf("Channel failed with hb_ipcfhal_config!\n");
            return;
        }
        flag_initialized_tx = true;
    }

    std::vector<uint8_t> buffer;
    buffer.push_back(diagMsg.msg_id); // Add Service ID

    // Add all bytes from msg_data
    buffer.insert(buffer.end(), diagMsg.msg_data.begin(), diagMsg.msg_data.end());

    ret = ipcfhal_send(&ipcf_generic_ch_tx, buffer.data(), buffer.size());
    if (ret < 0) {
        printf(" TX send failed, ret = %d\n", ret);
    } else {
        printf(" Sent %d bytes.\n", ret);
        printf("Successfully sent message with SID: 0x%02X\n", diagMsg.msg_id);
        printf(" Total bytes sent: %u\n", buffer.size());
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
        ara::core::ErrorCode ec{rt.Error()};
        return EXIT_FAILURE;
    }
    
    /*while (1)
    {
        send_rx_data();
        
        printf("dia: Process is running...\n");
        //app.Run();
        
        sleep(5);
        //std::this_thread::sleep_for(std::chrono::seconds(5));
    }  /   */
    
 
    while (1)
    {
      DiagMessage mpu_request;
     
        printf("MPU: Sending request 22 F190 \n");
        mpu_request.msg_id = 0x22; 
        mpu_request.msg_data = {0xF1, 0x90}; 
            
      send_tx_data(mpu_request);
      send_rx_data(); // Wait for and process the response
        
     
      printf("dia: Process is running...\n");
      sleep(5);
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

  /*  while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }*/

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