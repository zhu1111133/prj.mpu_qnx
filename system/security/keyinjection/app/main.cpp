#include "security_app_rpmb_keyinjection.hpp"
#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <atomic>
#include <cstring>
//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

#define SMP_CFG_FILE        "/opt/app/secmanager/etc/Sec_ipcfhal_config.json"  // need to be checked 
namespace {
    // IPC variables and definitions
    constexpr uint32_t SMP_4KB_LEN         (1024*4);//send and recv data length
    bool flag_initialized = false;
    // IPC context structure
    struct service_context_t {
        uint32_t package_size; //Max package size
        const char* ipcfhal_config; //ipcfhal json config file 
    };
    struct service_context_t g_ctx {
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
    sec_rpmb_Msg_st g_sec_rpmb_Msg;

    ipcfhal_chan_t ipcf_generic_ch {0};
    ipcfhal_chan_t ipcf_generic_ch_tx {0};
    bool flag_initialized_tx = false;
// definition for the global IPC status flag.
    std::atomic<bool> g_ipc_is_ready_sec{false};
    // Receive buffer typed as an IPC frame
    uint8_t g_ipc_rx_frame[SMP_4KB_LEN]={0};
    // Number of valid bytes in the last received frame (includes the subfunction byte)
    uint16_t g_ipc_recv_len = 0U;
    // End flag to stop the IPC polling thread
    std::atomic<bool> g_endflag{false};
    // IPC polling thread handle
    std::thread g_ipcPollThread;
    /// Maximum payload length inside one IPC frame
    constexpr uint32_t IPC_MAX_PAYLOAD_LEN = (SMP_4KB_LEN - 1U);
    constexpr uint32_t IPC_RECV_TIMEOUT_MS  = 5000u; ///< IPC receive timeout in milliseconds
    constexpr uint32_t IPC_STARTUP_DELAY_MS = 1000u; ///< Initial delay before starting the poll loop

    /// @brief  Receive IPC frame from the MCU on the RX channel.
    /// @param  frame  Reference to the frame.
    /// @return Number of bytes received (> 0), 0 on timeout, or negative errno on error.
    int32_t ipc_recv_keyinject(uint8_t* frame)
    {
        const int32_t ret = hb_ipcfhal_recv(
            frame,
            4096,
            IPC_RECV_TIMEOUT_MS,
            &ipcf_generic_ch);
        if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT)
        {
            std::cout << "[ERROR] ipc_recv_keyinject failed: ret = " << ret << std::endl;
        }
        return ret;
    }

    /// @brief  Decode the IPC frame, process KeyInjectHandle according to subfunction , then send the response back to the MCU.
    void KeyinjectIPCCmd(security_app::KeyInjectHandle& handle)
    {
        uint8_t payload_buf[IPC_MAX_PAYLOAD_LEN] = {0};
        uint8_t* const payload_ptr = payload_buf;
        const uint8_t messageID = g_ipc_rx_frame[0];
        uint8_t result = 0;
        uint16_t payload_len = 0;
        std::cout << "[INFO] message ID is " << static_cast<uint32_t>(messageID) << std::endl;
        // message ID == 1 indicates the message is sent from MCU to request a key injection operation
        if (1u==messageID)
        {
            // subfunction is in the second byte of the frame
            const uint8_t subfunc = g_ipc_rx_frame[1];
            std::cout << "[INFO] subfunc is " << static_cast<uint32_t>(subfunc) << std::endl;
            // two bytes of payload length is key length + 3 bytes of metadata (keyid+keylen)
            payload_len = ((static_cast<uint16_t>(g_ipc_rx_frame[3]) << 8U) | static_cast<uint16_t>(g_ipc_rx_frame[2])) + 3u; // PRQA S 3010, 3003 # narrowing and bitwise operation is required for extracting length of uint16_t from payload bytes
            std::cout << "[INFO] payload len is " << static_cast<uint32_t>(payload_len) << std::endl;
            // copy the data to a local payload buffer
            static_cast<void>(memcpy(payload_ptr, &g_ipc_rx_frame[4], payload_len)); // PRQA S 2849, 4884, 2869, 5017 # memset required to reinitialize the buffer to zero, paload_len is derived from the length field of IPC frame

            switch (subfunc)
            {
                case static_cast<uint8_t>(0x01U): // Subfunction 01 inject key
                {
                    std::cout << "[INFO] IPC subfunction 0x01: key injection (payload_len=" << static_cast<uint32_t>(payload_len) << ")" << std::endl;
                    // payload contains the raw key bytes
                    result = handle.security_app_subfunc01(payload_ptr);
                    std::cout << "[INFO] Subfunction 01 result: " << static_cast<uint32_t>(result) << std::endl;
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = subfunc;
                    g_sec_rpmb_Msg.data = result;
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx); // PRQA S 3030 # expects uint8_t* for struct - safe cast
                    if(result == 0x00)
                    {
                        std::cout << "[INFO] Key injection init successful, sending response to MCU" << std::endl;
                        handle.security_app_injection(payload_ptr);
                    }
                    else{
                        std::cout << "[INFO] Key injection init failed with code " << static_cast<uint32_t>(result) << ", sending response to MCU" << std::endl;
                    }
                    break;
                }
                case static_cast<uint8_t>(0x03U): // Subfunction 03 query injection status
                {
                    std::cout << "[INFO] IPC subfunction 0x03: query key injection status" << std::endl;
                    result = handle.security_app_subfunc03();
                    std::cout << "[INFO] Subfunction 03 result: " << static_cast<uint32_t>(result) << std::endl;
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = subfunc;
                    g_sec_rpmb_Msg.data = result;
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx); // PRQA S 3030 # expects uint8_t* for struct - safe cast
                    break;
                }
                default:
                {
                    std::cout << "IPC subfunction 0x" << std::hex << static_cast<uint32_t>(subfunc) << std::endl;
                    g_sec_rpmb_Msg.messageID = 0x02;
                    g_sec_rpmb_Msg.subfunc = 0xFF;
                    g_sec_rpmb_Msg.data = static_cast<uint8_t>(0x03U); // General error for unknown subfunction
                    handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx); // PRQA S 3030 # expects uint8_t* for struct - safe cast
                    break;
                }
            }
        }
        else
        {
                std::cout << "IPC message ID unknown" << std::endl;
                g_sec_rpmb_Msg.messageID = 0x02;
                g_sec_rpmb_Msg.subfunc = 0xFF;
                g_sec_rpmb_Msg.data = static_cast<uint8_t>(0x03U); // General error for unknown message ID
                handle.ipc_send_keyinject((reinterpret_cast<uint8_t*>(&g_sec_rpmb_Msg)), sizeof(sec_rpmb_Msg_st), &ipcf_generic_ch_tx); // PRQA S 3030 # expects uint8_t* for struct - safe cast
        }
    }

    bool initialize_ipc_sec()
    {
        bool is_ok = true; 
        const char* const json_path = g_ctx.ipcfhal_config;
        int32_t ret = 0;

        // --- Initialize RX channel ---
        if (!flag_initialized)
        {
            ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins3ch0", &ipcf_generic_ch, json_path);
            if (ret < 0)
            {
                std::cout << "[ERROR] RX channel getchan failed!" << std::endl;
                is_ok = false; // On failure, set the flag to false.
            }

            if (is_ok) // Only proceed if the previous step was successful.
            {
                ret = hb_ipcfhal_init(&ipcf_generic_ch);
                if (ret < 0) {
                    std::cout << "[ERROR] RX channel init failed!" << std::endl;
                    is_ok = false;
                }
            }

            if (is_ok)
            {
            ret = hb_ipcfhal_config(&ipcf_generic_ch);
            if (ret < 0) {
                    std::cout << "[ERROR] RX channel config failed!" << std::endl;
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
                std::cout << "[ERROR] TX channel getchan failed!" << std::endl;
                is_ok = false;
            }

            if (is_ok) 
            {
                ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
                if (ret < 0) { 
                std::cout << "[ERROR] TX channel init failed!" << std::endl;
                is_ok = false;
                }
            }

            if(is_ok)
            {
            ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cout << "[ERROR] TX channel config failed!" << std::endl;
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

// Function to clean up IPC channels on shutdown
    void cleanup_ipc()
    {
        if (flag_initialized)
        {
            static_cast<void>(hb_ipcfhal_deinit(&ipcf_generic_ch));
        }
        if (flag_initialized_tx)
        {
            static_cast<void>(hb_ipcfhal_deinit(&ipcf_generic_ch_tx));
        }
    }
}// Anonymous namespace
namespace Executable
{

        // Main application class for key injection
        class KeyInjectionApp
        {
            public:
                // Atomic flag to signal main loop termination
                static std::atomic<bool> stopMain;
                KeyInjectionApp()
                {
                        std::cout << "[INFO] KeyInjectionApp constructor called" << std::endl;
                }

                // Initialization logic for the application
                void Init() const // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
                {
                        std::cout << "[INFO] Initializing KeyInjection application" << std::endl;
                }

                /// @brief Launches the IPC polling thread (ReadIPCdataPerEachcycle_sec).
                ///        Must be called once after Init() and after IPC channels are ready.
                void StartIPCPollThread() // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
                {
                        g_endflag = false;
                        g_ipcPollThread = std::thread(&KeyInjectionApp::ReadIPCdataPerEachcycle_sec);
                        std::cout << "[INFO] IPC polling thread started" << std::endl;
                }

                /// @brief Signals the IPC polling thread to stop and waits for it to join.
                void StopIPCPollThread() // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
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
                void Run() // PRQA S 4212 # RB_DEVIATION_PJ-W3_qacpp_4212
                {
                    // do nothing in the main loop as all IPC handling is done in the background thread
                }
            private:
                /// @brief  Continuously polls the IPC RX channel for incoming key injection commands.
                ///         Runs on a dedicated background thread started by KeyInjectionApp::StartIPCPollThread().
                /// @details
                ///  1. Waits IPC_STARTUP_DELAY_MS (1 s) for the system to fully initialise.
                ///  2. On each iteration calls ipc_recv_keyinject() which wraps hb_ipcfhal_recv()
                ///     with a IPC_RECV_TIMEOUT_MS timeout.
                ///  3. When data arrives (return value > 0) the received length is stored in
                ///     g_ipc_recv_len and KeyinjectIPCCmd() is called for further processing
                static void ReadIPCdataPerEachcycle_sec()
                {
                    std::cout << "[INFO] IPC polling thread: ReadIPCdataPerEachcycle_sec started." << std::endl;
                    security_app::KeyInjectHandle handle {};
                    // Initial delay allow IPC channels and dependent services to come up
                    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<uint64_t>(IPC_STARTUP_DELAY_MS)));

                    while (false==g_endflag)
                    {
                        const int32_t recv_ret = ipc_recv_keyinject(&g_ipc_rx_frame[0]);

                        if (recv_ret > 0)
                        {
                            g_ipc_recv_len = static_cast<uint16_t>(recv_ret);
                            KeyinjectIPCCmd(handle);
                            g_ipc_recv_len = 0U;
                            static_cast<void>(memset(&g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame))); //PRQA S 5017 # memset required to reinitialize the buffer to zero
                        }
                        // Timeout and other negative values are silently ignored (normal idle state)
                    }
                }
        };
        // Out-of-class definition required by the linker for the static data member
        std::atomic<bool> KeyInjectionApp::stopMain{false};
} // namespace Executable

// guard to ensure that main() from app is not executed while compiling for gtest 
// to ensure there is no deadlock
// TODO: Will be moved to common file across security
#ifndef SECURITY_APP_UNIT_TEST
int main(int argc, char *argv[]) //PRQA S 1509 # Independent executable entry point by architecture design
{
    // Suppress unused parameter warnings
    std::ignore = argc; //PRQA S 4038, 2956 # Behavior is intended 
    std::ignore = argv; //PRQA S 4038, 2956 # Behavior is intended 
    // Create and initialize the KeyInjectionApp instance
    if (initialize_ipc_sec()) //PRQA S 4038 # Behavior is intended
    {
        // Set the global flag to true only on complete success.
        g_ipc_is_ready_sec = true;
        std::cout << "[INFO] IPC channels initialized successfully at startup." << std::endl; //PRQA S 4038 # Behavior is intended 
    }
    else
    {
        // If initialization fails, the application exits.
        std::cout << "[ERROR] IPC initialization failed. Application exits." << std::endl; //PRQA S 4038 # Behavior is intended 
        cleanup_ipc(); //PRQA S 4038 # Behavior is intended
        return EXIT_FAILURE; // Exit immediately.
    }
    Executable::KeyInjectionApp KeyInjectionApp_o; //PRQA S 4038 # Behavior is intended
    KeyInjectionApp_o.Init(); //PRQA S 4038 # Behavior is intended

    // Start the background IPC polling thread (ReadIPCdataPerEachcycle_sec)
    KeyInjectionApp_o.StartIPCPollThread(); //PRQA S 4038 # Behavior is intended

    // Wake up only when a shutdown signal is received.
    std::cout << "[INFO] Application running. Waiting for shutdown signal" << std::endl; //PRQA S 4038 # Behavior is intended
    while (false==Executable::KeyInjectionApp::stopMain)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10000)); //PRQA S 4038 # Behavior is intended
    }
    std::cout << "[INFO] Shutdown signal received." << std::endl; //PRQA S 4038 # Behavior is intended

    // Stop the IPC polling thread before exiting
    KeyInjectionApp_o.StopIPCPollThread(); //PRQA S 4038 # Behavior is intended

    return EXIT_SUCCESS;
}
#endif

