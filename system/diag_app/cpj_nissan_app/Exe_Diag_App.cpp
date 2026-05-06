#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <iostream>
#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "diag_app_hard_reset.h"
#include "diag_app_keyoffon_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_cleardtc.h"
#include "diag_app_readdtc.h"

// ipc header files
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Socket and network includes for Ethernet register access
#include <net/if.h>
#include <unistd.h>

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> diagapp::g_ipc_is_ready{false};

namespace Executable
{
    // --- IPC and signal infrastructure (internal to this executable) ---
    constexpr std::uint32_t SMP_SLEEP_1S{1U};      /**< sample sleep 1s */
    constexpr std::int32_t RES_TIMEOUT_VAL{1800};  /**< recv timeout value */
    constexpr std::size_t SMP_4KB_LEN{1024U * 4U}; /**< sample send and recv data length */
    constexpr const char *SMP_CFG_FILE{"/opt/app/diag_app/etc/EvM_ipcfhal_config.json"};

    struct service_context_t
    {
        std::uint32_t package_size; /* Max package size*/
        const char *ipcfhal_config; /* ipcfhal json config file */
    };

    namespace
    { // anonymous namespace: provides internal linkage without static keyword (QAC 2313/2314)
        const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
        std::atomic<bool> stopMain{false};

        service_context_t g_ctx{
            static_cast<std::uint32_t>(SMP_4KB_LEN),
            SMP_CFG_FILE};

        bool flag_initialized_tx = false;
        bool flag_initialized = false;
        ipcfhal_chan_t ipcf_generic_ch{};
        ipcfhal_chan_t ipcf_generic_ch_tx{};

        std::int32_t ipcfhal_send(ipcfhal_chan_t *channel, const std::uint8_t *data, std::uint32_t len)
        {
            std::int32_t retry_count = 5;

            while (retry_count > 0)
            {
                if (hb_ipcfhal_send(data, len, channel) == static_cast<std::int32_t>(len))
                {
                    break;
                }
                retry_count--;
                static_cast<void>(sleep(SMP_SLEEP_1S));
            }

            if (retry_count == 0)
            {
                std::cerr << "ipcfhal_send fail!\n";
                return -1;
            }

            return 0;
        }

        void signalHandler(std::int32_t sig) noexcept
        {
            std::ignore = sig; // PRQA S 4632 # signal handler parameter unused
            // std::cout << "[INFO] Received signal, shutting down...\n";
            stopMain = true;
        }

        bool registerSignalHandler(const std::int32_t signal_number)
        {
            struct sigaction action{};
            action.sa_handler = &signalHandler;
            static_cast<void>(sigemptyset(&action.sa_mask));
            action.sa_flags = 0;
            return sigaction(signal_number, &action, nullptr) == 0;
        }
    } // anonymous namespace

    class App
    {
    public:
        explicit App(const ara::core::StringView &root_ctx) : 
            mDid2700{root_ctx},
            mDidF011{root_ctx},
            mDidF012{root_ctx},
            mDidF062{root_ctx},
            mDidF188{root_ctx},
            mDidF18C{root_ctx},
            mDidF190{root_ctx},
            mDidF191{root_ctx},
            mDidF194{root_ctx},
            mDidF195{root_ctx},
            mDidF1A1{root_ctx},
            mDidF1A2{root_ctx},
            mDidFD45{root_ctx},
            mEcuResetHandlerHard{root_ctx}, 
            mEcuResetHandlerKeyOffOn{root_ctx}, 
            mSecurityAccessAppl{ara::core::String{root_ctx}},
            mGenericClearDtcUdsServiceAppl{root_ctx},
            mGenericReadDtcUdsServiceAppl{root_ctx}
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
            static_cast<void>(mDidF188.Offer());
            static_cast<void>(mDidF18C.Offer());
            static_cast<void>(mDidF190.Offer());
            static_cast<void>(mDidF191.Offer());
            static_cast<void>(mDidF194.Offer());
            static_cast<void>(mDidF195.Offer());
            static_cast<void>(mDidF1A1.Offer());
            static_cast<void>(mDidF1A2.Offer());
            static_cast<void>(mDidFD45.Offer());
            static_cast<void>(mEcuResetHandlerHard.Offer());
            static_cast<void>(mEcuResetHandlerKeyOffOn.Offer());
            static_cast<void>(mSecurityAccessAppl.Offer());
            static_cast<void>(mGenericClearDtcUdsServiceAppl.Offer());
            static_cast<void>(mGenericReadDtcUdsServiceAppl.Offer());
            std::cout << "[INFO] Service offered\n";
        }

        static void Run()
        {
        }

    private:
        diagapp::DID_2700 mDid2700;
        diagapp::DID_F011 mDidF011;
        diagapp::DID_F012 mDidF012;
        diagapp::DID_F062 mDidF062;
        diagapp::DID_F188 mDidF188;
        diagapp::DID_F18C mDidF18C;
        diagapp::DID_F190 mDidF190;
        diagapp::DID_F191 mDidF191;
        diagapp::DID_F194 mDidF194;
        diagapp::DID_F195 mDidF195;
        diagapp::DID_F1A1 mDidF1A1;
        diagapp::DID_F1A2 mDidF1A2;
        diagapp::DID_FD45 mDidFD45;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        diagapp::EcuResetKeyOffOnResetHandler mEcuResetHandlerKeyOffOn;
        ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
        diagapp::GenericClearDtcUdsServiceAppl mGenericClearDtcUdsServiceAppl;
        diagapp::GenericReadDtcUdsServiceAppl mGenericReadDtcUdsServiceAppl;
    };
} // namespace Executable

bool diagapp::initialize_ipc()
{
    bool is_ok = true;
    const char *const json_path = Executable::g_ctx.ipcfhal_config;
    std::int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!Executable::flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch2", &Executable::ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] RX channel getchan failed!\n";
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&Executable::ipcf_generic_ch);
            if (ret < 0)
            {
                std::cerr << "[ERROR] RX channel init failed!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&Executable::ipcf_generic_ch);
            if (ret < 0)
            {
                std::cerr << "[ERROR] RX channel config failed!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            Executable::flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!Executable::flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch3", &Executable::ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            std::cerr << "[ERROR] TX channel getchan failed!\n";
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&Executable::ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << " Channel[] failed with hb_ipcfhal_init!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_config(&Executable::ipcf_generic_ch_tx);
            if (ret < 0)
            {
                std::cerr << "Channel failed with hb_ipcfhal_config!\n";
                is_ok = false;
            }
        }

        if (is_ok)
        {
            Executable::flag_initialized_tx = true;
        }
    }

    if (is_ok)
    {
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
std::int32_t diagapp::ipc_diag_request_response(const std::vector<uint8_t> &request_msg, std::vector<uint8_t> &response_msg) // PRQA S 4678,4287 # response_msg is the established IPC output buffer for the Nissan diagnostics API
{
    /// avoid qac warning 4678,4287
    std::ignore = response_msg;

    /// initial variable to hold the response from IPC, pre-allocated with max buffer size
    std::vector<uint8_t> poll_response(MAX_RESP_BUFFER_SIZE);

    /// Send the initial request and wait for the first response
    std::int32_t result = ipc_request_response(request_msg, poll_response);

    /// Check if the response indicates that the request is pending (NRC 0x7F with sub-code 0x78)
    if ((result > 0) && (poll_response[0] == NRC_7F) && (poll_response[2] == NRC_78))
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
                if ((poll_response[0] == NRC_7F) && (poll_response[2] == NRC_78))
                {
                    // Still pending, sleep and poll again later
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }
                else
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

// PRQA S 4678,4287 # response_msg is the established IPC output buffer used by the Nissan diagnostics API
// Implementation of the general request/response function
std::int32_t diagapp::ipc_request_response(const std::vector<uint8_t> &request_msg, std::vector<uint8_t> &response_msg)
{

    // 1. Send the request to MCU
    const std::int32_t send_ret = Executable::ipcfhal_send(&Executable::ipcf_generic_ch_tx, request_msg.data(), static_cast<std::uint32_t>(request_msg.size()));
    if (send_ret < 0)
    {
        std::cerr << " send to MCU failed!\n";
        return -1;
    }

    // 2. Wait for the response from MCU
    const std::int32_t timeout_ms = Executable::RES_TIMEOUT_VAL;
    const std::int32_t recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<std::uint32_t>(response_msg.size()), timeout_ms, &Executable::ipcf_generic_ch);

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
std::int32_t diagapp::ipc_send_msg(const std::vector<uint8_t> &transmit_msg)
{
    // Send the message to MCU
    const std::int32_t send_ret = Executable::ipcfhal_send(&Executable::ipcf_generic_ch_tx, transmit_msg.data(), static_cast<std::uint32_t>(transmit_msg.size()));
    if (send_ret < 0)
    {
        std::cerr << " send to MCU failed!\n";
        return -1;
    }
    return send_ret; // Return the result
}

// Generic IPC receive helper
std::int32_t diagapp::ipc_receive_msg(std::vector<uint8_t> &buf, std::size_t max_len, std::int32_t timeout_ms)
{
    if (max_len == 0)
    {
        return 0;
    }

    // Ensure buffer has the requested capacity
    buf.resize(max_len);

    const std::int32_t recv_ret = hb_ipcfhal_recv(buf.data(), static_cast<std::uint32_t>(max_len), timeout_ms, &Executable::ipcf_generic_ch);
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        std::cerr << "ipc_receive_msg: recv failed: " << recv_ret << '\n';
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        std::cerr << "ipc_receive_msg: recv timeout\n";
    }

    // Success: resize buffer to actual received length
    if (recv_ret > 0)
    {
        buf.resize(static_cast<std::size_t>(recv_ret));
    }
    return recv_ret;
}

void diagapp::cleanup_ipc()
{
    std::cout << "Cleaning up IPC channels.\n";
    if (Executable::flag_initialized)
    {
        static_cast<void>(hb_ipcfhal_deinit(&Executable::ipcf_generic_ch));
    }
    if (Executable::flag_initialized_tx)
    {
        static_cast<void>(hb_ipcfhal_deinit(&Executable::ipcf_generic_ch_tx));
    }
}

#ifndef DV_TEST
// PRQA S 2976 # app is fully constructed before use; Init() registers AUTOSAR service handlers
// PRQA S 4038 ++
int main()
{
    try
    {
        const ara::core::Result<void> rt{ara::core::Initialize()}; // PRQA S 4117 # initialization result is intentionally queried without mutation
        if (rt.HasValue() == false)
        {
            std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware\n";
            // ara::core::ErrorCode ec{rt.Error()}; //PRQA S 3803,4117  # Behavior is intended and safe
            // static_cast<void>(ec);
            return EXIT_FAILURE;
        }

        if (diagapp::initialize_ipc())
        {
            // Set the global flag to true only on complete success.
            diagapp::g_ipc_is_ready = true;
            std::cout << " IPC channels initialized successfully at startup.\n";
        }
        else
        {
            // If initialization fails, the application exits.
            std::cerr << "[ERROR] IPC initialization failed. Application exits.\n";
            return EXIT_FAILURE; // Exit immediately.
        }

        if (!Executable::registerSignalHandler(SIGINT))
        {
            std::cerr << "[ERROR] Failed to register SIGINT handler\n";
            return EXIT_FAILURE;
        }
        if (!Executable::registerSignalHandler(SIGTERM))
        {
            std::cerr << "[ERROR] Failed to register SIGTERM handler\n";
            return EXIT_FAILURE;
        }

        const Executable::App app(Executable::COMPONENT_CONTEXT);
        app.Init(); // PRQA S 2976 # app is fully constructed by its constructor; Init() registers AUTOSAR service handlers

        const ara::exec::ExecutionClient exec_client; // PRQA S 4117 # execution client is a framework handle used for reporting only
        const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!ret)
        {
            std::cerr << "[ERROR] Failed to report running state\n";
            const ara::core::Result<void> deinit_ret{ara::core::Deinitialize()};
            if (deinit_ret.HasValue() == false)
            {
                std::cerr << "[ERROR] Failed to Deinitialize after execution-state reporting failure\n";
            }
            return EXIT_FAILURE;
        }

        while (Executable::stopMain == false)
        {
            app.Run(); // PRQA S 2966 # all App members are initialized via the constructor and Init(); Run() is a static no-op loop tick
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        std::cout << "[INFO] Application shutting down\n";

        // Call cleanup function
        diagapp::cleanup_ipc();
        const auto deinit_ret = ara::core::Deinitialize();
        if (deinit_ret.HasValue() == false)
        {
            std::cerr << "[ERROR] Failed to Deinitialize\n";
            return EXIT_FAILURE;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "[FATAL] Unhandled exception: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    // PRQA S 4038 --

    return EXIT_SUCCESS;
}
#endif
