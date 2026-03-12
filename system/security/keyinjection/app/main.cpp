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

// =============================================================================
// STUB TEST — set to 1 to enable local self-test without a real MCU.
// Set to 0 (or remove) for production builds.
// =============================================================================
#define STUB_TEST_ENABLE  0

// stub values for testing 
/******************************************/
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

uint8_t aes_key[19] = {0x01, 0x00, 0x10, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

int64_t retVal = 0;
int trigger = 1;
int subfunction = 1;

// IPC variabled
#define SMP_4KB_LEN         (1024*4)//< sample send and recv data length
#define SMP_CFG_FILE        "/opt/app/keyinject_app/etc/Sec_ipcfhal_config.json"  // need to be checked 
static bool flag_initialized = false;
struct service_context_t {
    uint32_t package_size; //Max package size
    const char* ipcfhal_config; //ipcfhal json config file 
};
static struct service_context_t g_ctx {
    .package_size=SMP_4KB_LEN,
    .ipcfhal_config=SMP_CFG_FILE,
};

static ipcfhal_chan_t ipcf_generic_ch;
static ipcfhal_chan_t ipcf_generic_ch_tx;
static bool flag_initialized_tx = false;
// definition for the global IPC status flag.
std::atomic<bool> g_ipc_is_ready{false};

/// @brief Structure representing a single IPC frame received from MCU.
///        - subfunction : identifies the key injection operation to perform (e.g. 0x01, 0x03).
///        - payload     : variable-length data accompanying the command
///                        (e.g. raw key bytes for subfunction 01).
#pragma pack(push, 1)
struct IpcKeyInjectFrame_t
{
    uint8_t  subfunction;                    ///< Command / subfunction identifier
    uint8_t  payload[SMP_4KB_LEN - 1U];     ///< Payload bytes following the subfunction byte
};
#pragma pack(pop)

/// Maximum payload length inside one IPC frame
#define IPC_MAX_PAYLOAD_LEN  (SMP_4KB_LEN - 1U)

// Receive buffer typed as an IPC frame
static IpcKeyInjectFrame_t g_ipc_rx_frame{};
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
static int32_t ipc_recv_keyinject(IpcKeyInjectFrame_t& frame);
static int32_t ipc_send_keyinject(const uint8_t* data, int len);
static void    KeyinjectIPCCmd(security_app::KeyInjectHandle& handle);

// =============================================================================
// STUB TEST — injected inside ipc_recv_keyinject() so the always-on poll loop
// calls KeyinjectIPCCmd() naturally, exactly as in production.
//
// Test sequence (runs once, then returns timeout forever):
//   Step 0: Subfunction 0x01 — inject AES key  (aes_key[] as payload)
//   Step 1: Subfunction 0x03 — query injection status
// =============================================================================
#if STUB_TEST_ENABLE
enum class StubState { SUBFUNC_01, SUBFUNC_03, DONE };
static StubState g_stubState = StubState::SUBFUNC_01;
#endif // STUB_TEST_ENABLE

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
///     g_ipc_recv_len and KeyinjectIPCCmd() is called to inspect the
///     first byte (command ID) and invoke the matching KeyInjectHandle subfunction.
static void ReadIPCdataPerEachcycle_sec()
{
    security_app::KeyInjectHandle handle;

    // Initial delay — allow IPC channels and dependent services to come up
    std::this_thread::sleep_for(std::chrono::milliseconds(IPC_STARTUP_DELAY_MS));

    while (!g_endflag)
    {
        // Fixed polling interval between receive attempts
        std::this_thread::sleep_for(std::chrono::milliseconds(IPC_POLL_INTERVAL_MS));

        int32_t recv_ret = ipc_recv_keyinject(g_ipc_rx_frame);

        if (recv_ret > 0)
        {
            printf("[INFO] IPC frame received. subfunction=0x%02X,\n",
                   g_ipc_rx_frame.subfunction);
            g_ipc_recv_len = static_cast<uint16_t>(recv_ret);
            KeyinjectIPCCmd(handle);
            g_ipc_recv_len = 0U;
            (void)memset(&g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame));
        }
        // Timeout and other negative values are silently ignored (normal idle state)
    }
}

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

/// @brief  Receive one IPC frame from the MCU on the RX channel.
/// @param  frame  Reference to the IpcKeyInjectFrame_t to fill.
/// @return Number of bytes received (> 0), 0 on timeout, or negative errno on error.
static int32_t ipc_recv_keyinject(IpcKeyInjectFrame_t& frame)
{
#if STUB_TEST_ENABLE
    // Stub: synthesise frames in sequence; poll loop dispatches them normally.
    if (g_stubState == StubState::SUBFUNC_01)
    {
        printf("[STUB] Injecting frame: subfunction=0x01 (inject AES key)\n");
        (void)memset(&frame, 0, sizeof(frame));
        frame.subfunction = 0x01U;
        (void)memcpy(frame.payload, aes_key, sizeof(aes_key));
        g_stubState = StubState::SUBFUNC_03;
        return static_cast<int32_t>(1U + sizeof(aes_key)); // subfunction byte + key bytes
    }
    if (g_stubState == StubState::SUBFUNC_03)
    {
        printf("[STUB] Injecting frame: subfunction=0x03 (query status)\n");
        (void)memset(&frame, 0, sizeof(frame));
        frame.subfunction = 0x03U;
        g_stubState = StubState::DONE;
        printf("[STUB] ========== STUB TEST DONE — now waiting for real IPC ==========\n");
        return 1; // subfunction byte only
    }
    // DONE: behave like a normal timeout so the poll loop keeps running
    std::this_thread::sleep_for(std::chrono::milliseconds(IPC_RECV_TIMEOUT_MS));
    return 0;
#else
    int32_t ret = hb_ipcfhal_recv(
        reinterpret_cast<uint8_t*>(&frame),
        static_cast<int32_t>(sizeof(IpcKeyInjectFrame_t)),
        IPC_RECV_TIMEOUT_MS,
        &ipcf_generic_ch);
    if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT)
    {
        printf("[ERROR] ipc_recv_keyinject failed: ret = %d\n", ret);
    }
    return ret;
#endif
}

/// @brief  Send a response frame to the MCU via the TX channel.
/// @param  data  Pointer to the response payload.
/// @param  len   Length of the response payload in bytes.
/// @return 0 on success, -1 on failure.
static int32_t ipc_send_keyinject(const uint8_t* data, int len)
{
    int retry = 5;
    while ((hb_ipcfhal_send(data, len, &ipcf_generic_ch_tx) != len) && (retry-- > 0))
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    if (retry <= 0)
    {
        printf("[ERROR] ipc_send_keyinject failed after retries!\n");
        return -1;
    }
    return 0;
}

/// @brief  Decode the IPC frame and dispatch to the appropriate KeyInjectHandle
///         subfunction, then send the response back to the MCU.
///
/// IpcKeyInjectFrame_t layout:
///   .subfunction  — identifies the operation:
///       0x01  Subfunction 01: inject AES key  (payload = key bytes)
///       0x03  Subfunction 03: query injection status (payload unused)
///   .payload      — variable-length data for the subfunction
///                   (valid bytes = g_ipc_recv_len - 1)
///   other — Unknown subfunction; respond with NACK (0xFF)
static void KeyinjectIPCCmd(security_app::KeyInjectHandle& handle)
{
    if (g_ipc_recv_len == 0U)
    {
        return;
    }

    const uint8_t  subfunc     = g_ipc_rx_frame.subfunction;
    uint8_t* const payload_ptr = g_ipc_rx_frame.payload;
    // Payload length = total received bytes minus the one subfunction byte
    const uint16_t payload_len = static_cast<uint16_t>(g_ipc_recv_len - 1U);
    int64_t result = 0;

    switch (subfunc)
    {
        case 0x01: // Subfunction 01 — inject key
        {
            printf("[INFO] IPC subfunction 0x01: key injection (payload_len=%u)\n", payload_len);
            // payload contains the raw key bytes
            result = handle.security_app_subfunc01(payload_ptr);
            printf("[INFO] Subfunction 01 result: %lld\n", static_cast<long long>(result));

            // Response: [subfunction echo | result LSB]
            int64_t response = result;
            ipc_send_keyinject(reinterpret_cast<const uint8_t*>(&response), sizeof(response));
            break;
        }
        case 0x03: // Subfunction 03 — query injection status
        {
            printf("[INFO] IPC subfunction 0x03: query key injection status\n");
            result = handle.security_app_subfunc03();
            printf("[INFO] Subfunction 03 result: %lld\n", static_cast<long long>(result));

            int64_t response = result;
            ipc_send_keyinject(reinterpret_cast<const uint8_t*>(&response), sizeof(response));
            break;
        }
        default:
        {
            printf("[WARN] IPC subfunction 0x%02X: unknown — sending NACK\n", subfunc);
            uint8_t response[2] = {subfunc, 0xFFU}; // 0xFF = NACK
            ipc_send_keyinject(response, sizeof(response));
            break;
        }
    }
}

/******************************************/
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
            return EXIT_FAILURE; // Exit immediately.
        }
        Executable::KeyInjectionApp KeyInjectionApp_o;
        KeyInjectionApp_o.Init();

        // Start the background IPC polling thread (ReadIPCdataPerEachcycle_sec)
        KeyInjectionApp_o.StartIPCPollThread();

        // Install signal handlers so SIGTERM/SIGINT trigger a clean shutdown
        std::signal(SIGTERM, [](int) { Executable::stopMain = true; });
        std::signal(SIGINT,  [](int) { Executable::stopMain = true; });

        // Block here — the real work happens in the IPC polling thread.
        // Wake up only when a shutdown signal is received.
        std::cout << "[INFO] Application running. Waiting for shutdown signal..." << std::endl;
        while (!Executable::stopMain)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        std::cout << "[INFO] Shutdown signal received." << std::endl;

        // Stop the IPC polling thread gracefully before exiting
        KeyInjectionApp_o.StopIPCPollThread();

        return EXIT_SUCCESS;
}
