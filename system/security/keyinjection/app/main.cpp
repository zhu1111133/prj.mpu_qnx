#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <atomic>
#include <cstring>
#include <csignal>
//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"


uint8_t g_rootPubKey[181] = {0x02,0x00, 0xB2, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x50, 0x55, 0x42, 
                                0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A, 0x4D, 0x46, 0x6B, 0x77, 0x45, 
                                0x77, 0x59, 0x48, 0x4B, 0x6F, 0x5A, 0x49, 0x7A, 0x6A, 0x30, 0x43, 0x41, 0x51, 0x59, 0x49, 0x4B, 0x6F, 0x5A, 0x49,
                                0x7A, 0x6A, 0x30, 0x44, 0x41, 0x51, 0x63, 0x44, 0x51, 0x67, 0x41, 0x45, 0x50, 0x67, 0x73, 0x31, 0x39, 0x5A, 0x71,
                                0x6E, 0x2F, 0x35, 0x33, 0x66, 0x2B, 0x45, 0x78, 0x53, 0x37, 0x65, 0x64, 0x53, 0x31, 0x4E, 0x5A, 0x4B, 0x71, 0x67,
                                0x59, 0x58, 0x0A, 0x7A, 0x4C, 0x74, 0x4E, 0x37, 0x59, 0x63, 0x2F, 0x6D, 0x2B, 0x6A, 0x4B, 0x73, 0x58, 0x6F, 0x35,
                                0x77, 0x71, 0x57, 0x52, 0x72, 0x66, 0x4D, 0x42, 0x48, 0x32, 0x4B, 0x6F, 0x6A, 0x44, 0x45, 0x4D, 0x7A, 0x45, 0x57, 
                                0x55, 0x68, 0x74, 0x64, 0x67, 0x58, 0x2F, 0x34, 0x47, 0x2F, 0x66, 0x66, 0x4E, 0x56, 0x6D, 0x30, 0x38, 0x76, 0x6C, 
                                0x2F, 0x54, 0x63, 0x77, 0x3D, 0x3D, 0x0A, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x50, 0x55, 0x42, 
                                0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A};

// IPC variables and definitions
#define SMP_4KB_LEN         (1024*4)//send and recv data length
#define SMP_CFG_FILE        "/opt/app/secmanager/etc/Sec_ipcfhal_config.json"  // need to be checked 
static bool flag_initialized = false;
// IPC context structure
struct service_context_t {
    uint32_t package_size; //Max package size
    const char* ipcfhal_config; //ipcfhal json config file 
};
static struct service_context_t g_ctx {
    .package_size=SMP_4KB_LEN,
    .ipcfhal_config=SMP_CFG_FILE,
};
// IPC Key injection response message structure definition
struct sec_rpmb_Msg_st{
        uint8_t messageID; // 01 -> request to MPU, 02 -> response from MPU
        uint8_t subfunc; // subfunction ID for the key injection operation
        uint8_t data; // keyinjection response
    };

// structure instance 
static sec_rpmb_Msg_st g_sec_rpmb_Msg;
ipcfhal_chan_t ipcf_generic_ch;
ipcfhal_chan_t ipcf_generic_ch_tx;
static bool flag_initialized_tx = false;
// definition for the global IPC status flag.
std::atomic<bool> g_ipc_is_ready{false};

/// Maximum payload length inside one IPC frame
#define IPC_MAX_PAYLOAD_LEN  (SMP_4KB_LEN - 1U)

// Receive buffer typed as an IPC frame
uint8_t g_ipc_rx_frame[SMP_4KB_LEN]={0};
// Number of valid bytes in the last received frame (includes the subfunction byte)
static uint16_t g_ipc_recv_len = 0U;
// End flag to stop the IPC polling thread
static std::atomic<bool> g_endflag{false};
// IPC polling thread handle
static std::thread g_ipcPollThread;

#define IPC_RECV_TIMEOUT_MS  (1000) ///< IPC receive timeout in milliseconds
#define IPC_POLL_INTERVAL_MS (10)  ///< Polling interval per cycle in milliseconds
#define IPC_STARTUP_DELAY_MS (1000)///< Initial delay before starting the poll loop

// Forward declarations
static int32_t ipc_recv_keyinject(uint8_t* frame);
static void    KeyinjectIPCCmd(security_app::KeyInjectHandle& handle);

/// @brief  Continuously polls the IPC RX channel for incoming key injection commands.
///         Runs on a dedicated background thread started by KeyInjectionApp::StartIPCPollThread().
///
/// @details
///  1. Waits IPC_STARTUP_DELAY_MS (1 s) for the system to fully initialise.
///  2. Enters a loop that executes every IPC_POLL_INTERVAL_MS (10 ms) until
///     g_endflag is set (i.e. when the application is shutting down).
///  3. On each iteration calls ipc_recv_keyinject() which wraps hb_ipcfhal_recv()
///     with a IPC_RECV_TIMEOUT_MS timeout.
///  4. When data arrives (return value > 0) the received length is stored in
///     g_ipc_recv_len and KeyinjectIPCCmd() is called for further processing
static void ReadIPCdataPerEachcycle_sec()
{
    std::cout << "[INFO] IPC polling thread: ReadIPCdataPerEachcycle_sec started." << std::endl;
    security_app::KeyInjectHandle handle;

    // Initial delay — allow IPC channels and dependent services to come up
    std::this_thread::sleep_for(std::chrono::milliseconds(IPC_STARTUP_DELAY_MS));

    while (!g_endflag)
    {
        // Fixed polling interval between receive attempts
        std::this_thread::sleep_for(std::chrono::milliseconds(IPC_POLL_INTERVAL_MS));

        int32_t recv_ret = ipc_recv_keyinject(&g_ipc_rx_frame[0]);

        if (recv_ret > 0)
        {
            g_ipc_recv_len = static_cast<uint16_t>(recv_ret);
            KeyinjectIPCCmd(handle);
            g_ipc_recv_len = 0U;
            (void)memset(&g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame));
        }
        // Timeout and other negative values are silently ignored (normal idle state)
    }
}

/// @brief  Receive IPC frame from the MCU on the RX channel.
/// @param  frame  Reference to the frame.
/// @return Number of bytes received (> 0), 0 on timeout, or negative errno on error.
static int32_t ipc_recv_keyinject(uint8_t* frame)
{
    int32_t ret = hb_ipcfhal_recv(
        frame,
        4096,
        IPC_RECV_TIMEOUT_MS,
        &ipcf_generic_ch);
    if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT)
    {
        printf("[ERROR] ipc_recv_keyinject failed: ret = %d\n", ret);
    }
    return ret;
}

/// @brief  Decode the IPC frame, process KeyInjectHandle according to subfunction , then send the response back to the MCU.
static void KeyinjectIPCCmd(security_app::KeyInjectHandle& handle)
{
        uint8_t payload_buf[IPC_MAX_PAYLOAD_LEN] = {0};
        uint8_t* payload_ptr = payload_buf;
        const uint8_t messageID = g_ipc_rx_frame[0];
        uint8_t result = 0;
        printf("[INFO] message ID is %u\n\r", messageID);
        // message ID == 1 indicates the message is sent from MCU to request a key injection operation
        if (1u==messageID)
        {
            // subfunction is in the second byte of the frame
            const uint8_t subfunc = g_ipc_rx_frame[1];
            printf("[INFO] subfunc is %u\n\r", subfunc);
            // two bytes of payload length is key length + 3 bytes of metadata (keyid+keylen)
            const uint16_t payload_len = ((static_cast<uint16_t>(g_ipc_rx_frame[3]) << 8U) | static_cast<uint16_t>(g_ipc_rx_frame[2])) + 3u;
            printf("[INFO] payload len is %u\n\r", payload_len);
            // copy the data to a local payload buffer
            memcpy(payload_ptr, &g_ipc_rx_frame[4], payload_len);

            switch (subfunc)
            {
                case 0x01: // Subfunction 01 — inject key
                {
                    printf("[INFO] IPC subfunction 0x01: key injection (payload_len=%u)\n", payload_len);
                    // payload contains the raw key bytes
                    result = handle.security_app_subfunc01(payload_ptr);
                    printf("[INFO] Subfunction 01 result: %lld\n", static_cast<uint8_t>(result));
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = subfunc;
                    g_sec_rpmb_Msg.data = result;
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx);
                    if(result == 0x00)
                    {
                        printf("[INFO] Key injection init successful, sending response to MCU\n");
                        handle.security_app_injection(payload_ptr);
                    }
                    else{
                        printf("[INFO] Key injection init failed with code %u, sending response to MCU\n", result);
                    }
                    break;
                }
                case 0x03: // Subfunction 03 — query injection status
                {
                    printf("[INFO] IPC subfunction 0x03: query key injection status\n");
                    result = handle.security_app_subfunc03();
                    printf("[INFO] Subfunction 03 result: %lld\n", static_cast<uint8_t>(result));
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = subfunc;
                    g_sec_rpmb_Msg.data = result;
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx);
                    break;
                }
                default:
                {
                    printf("[WARN] IPC subfunction 0x%02X: unknown — sending NACK\n", subfunc);
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = 0xFF;
                    g_sec_rpmb_Msg.data = 0x03; // General error for unknown subfunction
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx);
                    break;
                }
            }
        }
        else
        {
                printf("[WARN] IPC message ID unknown — sending NACK\n");
                g_sec_rpmb_Msg.messageID = 0x02;
                g_sec_rpmb_Msg.subfunc = 0xFF;
                g_sec_rpmb_Msg.data = 0x03; // General error for unknown message ID
                handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx);
        }
}


bool initialize_ipc_sec()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins3ch0", &ipcf_generic_ch, json_path);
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
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins3ch1", &ipcf_generic_ch_tx, json_path);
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

// Function to clean up IPC channels on shutdown
void cleanup_ipc()
{
    if (flag_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch);
    }
    if (flag_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
    }
}

namespace Executable
{
        // Atomic flag to signal main loop termination
        static volatile std::atomic<bool> stopMain{false};

        // Main application class for key injection
        class KeyInjectionApp
        {
        public:
                KeyInjectionApp()
                {
                        std::cout << "[INFO] KeyInjectionApp constructor called" << std::endl;
                }

                // Initialization logic for the application
                void Init() const
                {
                        std::cout << "[INFO] Initializing KeyInjection application" << std::endl;
                }

                /// @brief Launches the IPC polling thread (ReadIPCdataPerEachcycle_sec).
                ///        Must be called once after Init() and after IPC channels are ready.
                void StartIPCPollThread()
                {
                        g_endflag = false;
                        g_ipcPollThread = std::thread(ReadIPCdataPerEachcycle_sec);
                        std::cout << "[INFO] IPC polling thread started" << std::endl;
                }

                /// @brief Signals the IPC polling thread to stop and waits for it to join.
                void StopIPCPollThread()
                {
                        cleanup_ipc();
                        g_endflag = true;
                        if (g_ipcPollThread.joinable())
                        {
                                std::cout << "[INFO] Stopping IPC polling thread..." << std::endl;
                                g_ipcPollThread.join();
                                std::cout << "[INFO] IPC polling thread stopped" << std::endl;
                        }
                }

                // Main logic for running key injection operations
                void Run()
                {
                    // do nothing in the main loop as all IPC handling is done in the background thread
                }
        };
} // namespace Executable


int main(int argc, char *argv[])
{
        // Suppress unused parameter warnings
        std::ignore = argc;
        std::ignore = argv;
        // Create and initialize the KeyInjectionApp instance
        if (initialize_ipc_sec())
        {
            // Set the global flag to true only on complete success.
            g_ipc_is_ready = true;
            printf(" IPC channels initialized successfully at startup.\n");
        }
        else
        {
            // If initialization fails, the application exits.
            fprintf(stderr, "[ERROR] IPC initialization failed. Application exits.\n");
            cleanup_ipc(); // Clean up any partially initialized IPC resources.
            return EXIT_FAILURE; // Exit immediately.
        }
        Executable::KeyInjectionApp KeyInjectionApp_o;
        KeyInjectionApp_o.Init();

        // Start the background IPC polling thread (ReadIPCdataPerEachcycle_sec)
        KeyInjectionApp_o.StartIPCPollThread();

        // Wake up only when a shutdown signal is received.
        std::cout << "[INFO] Application running. Waiting for shutdown signal..." << std::endl;
        while (!Executable::stopMain)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        std::cout << "[INFO] Shutdown signal received." << std::endl;

        // Stop the IPC polling thread before exiting
        KeyInjectionApp_o.StopIPCPollThread();

        return EXIT_SUCCESS;
}
