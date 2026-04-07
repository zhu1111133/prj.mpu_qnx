#include <cstring>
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
#include "diag_app_keyoffon_reset.h"
#include "diag_app_secure_access.h"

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
#define PR_DEBUG_WITH_TAG(tag, fmt, ...) slogf(_SLOG_SETCODE(1, 0), _SLOG_DEBUG1, "[DEBUG] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef PR_INFO_WITH_TAG
#define PR_INFO_WITH_TAG(tag, fmt, ...) slogf(_SLOG_SETCODE(1, 0), _SLOG_INFO, "[INFO] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef PR_ERR_WITH_TAG
#define PR_ERR_WITH_TAG(tag, fmt, ...) slogf(_SLOG_SETCODE(1, 0), _SLOG_ERROR, "[ERROR] " tag ": " fmt, ##__VA_ARGS__)
#endif

#define MODULE_NAME         "Exe_Diag_App"
constexpr std::uint32_t SMP_SLEEP_1S    {1U};      /**< sample sleep 1s */
constexpr std::int32_t  RES_TIMEOUT_VAL {1800};    /**< recv timeout value */
constexpr std::size_t   SMP_4KB_LEN     {1024U * 4U}; /**< sample send and recv data length */

#define SMP_CFG_FILE        "/opt/app/diag_app/etc/EvM_ipcfhal_config.json" 

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> g_ipc_is_ready{false};

// De-initializes the global IPC channels(Rx and Tx) before the application exits.
static void cleanup_ipc();

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

static struct service_context_t g_ctx {
    static_cast<uint32_t>(SMP_4KB_LEN),
    SMP_CFG_FILE
};

static bool flag_initialized_tx = false;
static bool flag_initialized = false;
static ipcfhal_chan_t ipcf_generic_ch{};
static ipcfhal_chan_t ipcf_generic_ch_tx{};

static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, uint32_t len)
{
    int retry_count = 5;

    while (retry_count > 0)
    {
        if (hb_ipcfhal_send(data, len, channel) == static_cast<int32_t>(len))
        {
            break;
        }
        retry_count--;
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        std::cerr << "ipcfhal_send fail!\n";
        return -1;
    }

    return 0;
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        explicit App(const ara::core::StringView& root_ctx) : mDid2700{root_ctx},mDidF011{root_ctx},mDidF012{root_ctx},mDidF062{root_ctx},mDidF18C{root_ctx},mDidF194{root_ctx},mDidF195{root_ctx},mEcuResetHandlerHard{root_ctx},mEcuResetHandlerKeyOffOn{root_ctx},mSecurityAccessAppl{ara::core::String{root_ctx}}
        {
            std::cout << "[INFO] App constructor called\n";
        }

        void Init() const
        {
            std::cout << "[INFO] Initializing application\n";
            static_cast<void>(mDid2700.Offer());
            static_cast<void>(mDidF011.Offer());
            static_cast<void>(mDidF012.Offer());
            static_cast<void>(mDidF062.Offer());
            static_cast<void>(mDidF18C.Offer());
            static_cast<void>(mDidF194.Offer());
            static_cast<void>(mDidF195.Offer());
            static_cast<void>(mEcuResetHandlerHard.Offer());
            static_cast<void>(mEcuResetHandlerKeyOffOn.Offer());
            static_cast<void>(mSecurityAccessAppl.Offer());
            std::cout << "[INFO] Service offered\n";
        }

        void Run()
        {
        }

    private:
        diagapp::DID_2700 mDid2700;
        diagapp::DID_F011 mDidF011;
        diagapp::DID_F062 mDidF062;
        diagapp::DID_F18C mDidF18C;
        diagapp::DID_F012 mDidF012;
        diagapp::DID_F194 mDidF194;
        diagapp::DID_F195 mDidF195;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        diagapp::EcuResetKeyOffOnResetHandler mEcuResetHandlerKeyOffOn;
        ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
    };

    static void signalHandler(std::int32_t sig) noexcept
    {
        static_cast<void>(sig);
        std::cout << "[INFO] Received signal, shutting down...\n";
        Executable::stopMain = true;
    }
} // namespace Executable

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
            std::cerr << "[ERROR] RX channel getchan failed!\n";
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                std::cerr << "[ERROR] RX channel init failed!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_generic_ch);
            if (ret < 0) {
                std::cerr << "[ERROR] RX channel config failed!\n";
                is_ok = false;
            }
        }

        if (is_ok) {
            flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch3", &ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] TX channel getchan failed!\n";
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0) {
                std::cerr << " Channel[] failed with hb_ipcfhal_init!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << "Channel failed with hb_ipcfhal_config!\n";
                is_ok = false;
            }
        }

        if (is_ok) {
            flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        std::cout << "[INFO] IPC channels initialized successfully.\n";
    }

    return is_ok;
}

/**
 * @brief Sends a diagnostic IPC request and retrieves the final response,
 *        handling NRC 0x78 (ResponsePending) polling transparently.
 *
 * Transmits @p request_msg to the MCU via IPC and waits for the first response.
 * If the MCU replies with NRC 0x7F / sub-code 0x78
 * (RequestCorrectlyReceived-ResponsePending), the function enters a polling loop,
 * re-sending the request every 10 ms until a definitive (non-pending) response
 * is received or an IPC error occurs. The final payload is written into
 * @p response_msg only on success.
 *
 * @param[in]  request_msg   Diagnostic request payload to send to the MCU.
 * @param[out] response_msg  Populated with the final MCU response on success.
 *                           Left unmodified on failure.
 * @return Number of bytes in the final response (> 0) on success,
 *         or a negative error code on failure.
 */
int32_t ipc_diag_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg)
{
    /// initial variable to hold the response from IPC, pre-allocated with max buffer size
    std::vector<uint8_t> poll_response(MAX_RESP_BUFFER_SIZE);

    /// Send the initial request and wait for the first response
    int32_t result = ipc_request_response(request_msg, poll_response);

    /// Check if the response indicates that the request is pending (NRC 0x7F with sub-code 0x78)
    if ((result > 0) && (poll_response[0] == NRC_7F)  && (poll_response[2] == NRC_78))
    {
        /// The request is still pending, we need to poll for the response until it's ready
        while (true) 
        {
            /// Clear the buffer and restore full capacity before the next receive attempt
            poll_response.assign(MAX_RESP_BUFFER_SIZE, 0U);

            /// Re-send the same request to poll for the response
            result = ipc_request_response(request_msg, poll_response);

            // Check the result of the polling attempt
            if (result > 0)
            {
                /// Check if the response is still indicating pending status
                if ((poll_response[0] == NRC_7F)  && (poll_response[2] == NRC_78)) 
                {
                    // Still pending, sleep and poll again later
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                } else
                {
                    /// Received final response (not pending anymore), break the loop and return this response
                    response_msg = poll_response;
                    break;
                }
            }
            else
            {
                std::cerr << "Error during polling for ipc response: " << result << '\n';
                break;
            }
        }
    }
    /// If the initial response is not pending, return it directly
    else if (result > 0)
    {
        /// Received final response directly, return it
        response_msg = poll_response;
    }
    else
    {
        std::cerr << "Error sending ipc request: " << result << '\n';
    }

    return result;
}

// Implementation of the general request/response function
int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg) {

    // 1. Send the request to MCU
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), static_cast<uint32_t>(request_msg.size()));
    if (send_ret < 0) {
        std::cerr << " send to MCU failed!\n";
        return -1;
    }

    // 2. Wait for the response from MCU
    const int32_t timeout_ms = RES_TIMEOUT_VAL;
    const int recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<uint32_t>(response_msg.size()), timeout_ms, &ipcf_generic_ch);

    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        std::cerr << "Recv failed: ret=" << recv_ret << '\n';
    }
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        std::cerr << "Recv timeout: ret=" << recv_ret << '\n';
    }
    else
    {
        response_msg.resize(static_cast<std::size_t>(recv_ret));
    }

    return recv_ret; // Return the result
}

// Generic IPC send helper
int ipc_send_msg(const std::vector<uint8_t>& transmit_msg)
{
    // Send the message to MCU
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<uint32_t>(transmit_msg.size()));
    if (send_ret < 0) {
        std::cerr << " send to MCU failed!\n";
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

    const int recv_ret = hb_ipcfhal_recv(buf.data(), static_cast<uint32_t>(max_len), timeout_ms, &ipcf_generic_ch);
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0) {
        std::cerr << "ipc_receive_msg: recv failed: " << recv_ret << '\n';
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        std::cerr << "ipc_receive_msg: recv timeout\n";
    }

    // Success: resize buffer to actual received length
    if (recv_ret > 0) {
        buf.resize(static_cast<std::size_t>(recv_ret));
    }
    return recv_ret;
}

static void cleanup_ipc()
{
    std::cout << "Cleaning up IPC channels.\n";
    if (flag_initialized)
    {
        static_cast<void>(hb_ipcfhal_deinit(&ipcf_generic_ch));
    }
    if (flag_initialized_tx)
    {
        static_cast<void>(hb_ipcfhal_deinit(&ipcf_generic_ch_tx));
    }
}

#ifndef DV_TEST
int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    try
    {
        ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false)
        {
            std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware\n";
            ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe
            static_cast<void>(ec);
            return EXIT_FAILURE;
        }

        if (initialize_ipc())
        {
            // Set the global flag to true only on complete success.
            g_ipc_is_ready = true;
            std::cout << " IPC channels initialized successfully at startup.\n";
        }
        else
        {
            // If initialization fails, the application exits.
            std::cerr << "[ERROR] IPC initialization failed. Application exits.\n";
            return EXIT_FAILURE; // Exit immediately.
        }

        auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
        if (signal_ret == SIG_ERR)
        {
            std::cerr << "[ERROR] Failed to register SIGINT handler\n";
            return EXIT_FAILURE;
        }
        signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
        if (signal_ret == SIG_ERR)
        {
            std::cerr << "[ERROR] Failed to register SIGTERM handler\n";
            return EXIT_FAILURE;
        }

        Executable::App app(Executable::COMPONENT_CONTEXT);
        app.Init();

        ara::exec::ExecutionClient exec_client;
        const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!ret)
        {
            std::cerr << "[ERROR] Failed to report running state\n";
            ara::core::Deinitialize();
            return EXIT_FAILURE;
        }

        while (Executable::stopMain == false)
        {
            app.Run();
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        std::cout << "[INFO] Application shutting down\n";

        // Call cleanup function
        cleanup_ipc();
        const auto deinit_ret = ara::core::Deinitialize();
        if (deinit_ret.HasValue() == false)
        {
            std::cerr << "[ERROR] Failed to Deinitialize\n";
            return EXIT_FAILURE;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[FATAL] Unhandled exception: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
#endif
