#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>

namespace diagapp
{
    // Global flag to indicate the status of the IPC initialization. Set to true on success.
    // Other modules should check this before attempting IPC calls.
    extern std::atomic<bool> g_ipc_is_ready;

    // Bit length per byte
    constexpr std::uint8_t BITS_PER_BYTE = 8;

    // Bitmask
    constexpr std::uint16_t G_CONST_MASK_VALUE = 0xFF;

    // Diagnostic Identifier (DID) for the specific data being requested.
    constexpr std::uint16_t MPU_DID = 0x0458;

    // customer DIDs
    constexpr std::uint16_t MCU_DID_2700 = 0x2700;
    constexpr std::uint16_t MCU_DID_F011 = 0xF011;
    constexpr std::uint16_t MCU_DID_F012 = 0xF012;
    constexpr std::uint16_t MCU_DID_F062 = 0xF062;
    constexpr std::uint16_t MCU_DID_F187 = 0xF187;
    constexpr std::uint16_t MCU_DID_F188 = 0xF188;
    constexpr std::uint16_t MCU_DID_F18C = 0xF18C;
    constexpr std::uint16_t MCU_DID_F190 = 0xF190;
    constexpr std::uint16_t MCU_DID_F191 = 0xF191;
    constexpr std::uint16_t MCU_DID_F194 = 0xF194;
    constexpr std::uint16_t MCU_DID_F195 = 0xF195;
    constexpr std::uint16_t MCU_DID_F1A1 = 0xF1A1;
    constexpr std::uint16_t MCU_DID_F1A2 = 0xF1A2;

    constexpr std::uint16_t MCU_DID_2700_SIZE = 32;
    constexpr std::uint16_t MCU_DID_F011_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F012_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F062_SIZE = 1;
    constexpr std::uint16_t MCU_DID_F187_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F188_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F18C_SIZE = 20;
    constexpr std::uint16_t MCU_DID_F190_SIZE = 17;
    constexpr std::uint16_t MCU_DID_F191_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F194_SIZE = 32;
    constexpr std::uint16_t MCU_DID_F195_SIZE = 32;
    constexpr std::uint16_t MCU_DID_F1A1_SIZE = 10;
    constexpr std::uint16_t MCU_DID_F1A2_SIZE = 10;

    // Service identifier for Read DID service
    constexpr std::uint8_t SID_READ_DID = 0x22;
    constexpr std::uint8_t SID_WRITE_DID = 0x2E;

    // Service identifier for Read DID service
    constexpr std::uint8_t SID_ECU_RESET = 0x11;

    //Service identifier for clear dtc service
    constexpr uint8_t SID_CLEAR_DTC = 0x14;

    //Service identifier for read dtc service
    constexpr uint8_t SID_READ_DTC = 0x19;

    // subfunction for soft reset
    constexpr std::uint8_t SUBFUNC_SOFT_RESET = 0x03;

    // subfunction for key off on reset
    constexpr std::uint8_t SUBFUNC_KEYOFFON_RESET = 0x02;

    // subfunction for hard reset
    constexpr std::uint8_t SUBFUNC_HARD_RESET = 0x01;

    // subfunction for read dtc - Report DTC By Status Mask
    constexpr uint8_t SUBFUNC_READ_REPORT_DTC_BY_STATUS_MASK = 0x02;

    // subfunction for read dtc - Report DTC Snapshot Record By DTC Number
    constexpr uint8_t SUBFUNC_READ_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUM = 0x04;

    // subfunction for read dtc - Report Supported DTC
    constexpr uint8_t SUBFUNC_READ_REPORT_SUPPORTED_DTC = 0x0A; 

    // POSITIVE RESPONSE for Read DID
    constexpr std::uint8_t POS_RESP_READ_DID = 0x62;

    // POSITIVE RESPONSE for Write DID
    constexpr std::uint8_t POS_RESP_WRITE_DID = 0x6E;

    // POSITIVE RESPONSE for ECU Reset
    constexpr std::uint8_t POS_RESP_ECU_RESET = 0x51;

    //POSITIVE RESPONSE for CLEAR DTC
    constexpr uint8_t POS_RESP_CLEAR_DTC = 0x54;

    //POSITIVE RESPONSE for READ DTC
    constexpr uint8_t POS_RESP_READ_DTC = 0x59;

    // Acknowledgement SID used when sending ACK messages (used by reset handlers)
    constexpr std::uint8_t SID_ACK = 0xA0u;

    // POSITIVE RESPONSE for SECURITY ACCESS
    constexpr std::uint8_t POS_RESP_SECURITY_ACCESS = 0x67;

    // NEGATIVE RESPONSE
    constexpr std::uint8_t NEG_RESP = 0x7F;

    // Maximum Response buffer size
    constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

    // Array index 0 - 3
    constexpr std::uint8_t ARRAY_INDEX_0 = 0x00U;
    constexpr std::uint8_t ARRAY_INDEX_1 = 0x01U;
    constexpr std::uint8_t ARRAY_INDEX_2 = 0x02U;
    constexpr std::uint8_t ARRAY_INDEX_3 = 0x03U;

    // Security access service SID
    constexpr std::uint8_t SID_SECURITY_ACCESS = 0x27;

    constexpr std::uint8_t SEC_LEVEL1_SUBFUN_01 = 0x01;

    constexpr std::uint8_t SEC_LEVEL1_SUBFUN_02 = 0x02;

    constexpr std::uint8_t SEC_NRC_INVALID_KEY = 0x35;

    // Error response code for pending request
    constexpr std::uint8_t NRC_78 = 0x78U;
    constexpr std::uint8_t NRC_7F = 0x7FU;

    // Initialize IPC channel
    bool initialize_ipc();

    /// @brief Sends a diagnostic IPC request and retrieves the final response, handling NRC 0x78 (response pending) polling.
    ///
    /// Sends @p request_msg to the MCU via IPC and waits for a response. If the MCU returns a negative
    /// response code NRC 0x7F with sub-code NRC 0x78 (RequestCorrectlyReceivedResponsePending), the function
    /// enters a polling loop, re-sending the request and retrying until a final (non-pending) response is received
    /// or an error occurs. The final response is written into @p response_msg.
    ///
    /// @param[in]  request_msg   The diagnostic request payload to send to the MCU.
    /// @param[out] response_msg  The buffer into which the final MCU response is written.
    ///                           Populated only on success (result > 0).
    /// @return The number of bytes in the final response on success (> 0),
    ///         or a negative error code on failure.
    std::int32_t ipc_diag_request_response(const std::vector<std::uint8_t> &request_msg, std::vector<std::uint8_t> &response_msg);

    std::int32_t ipc_request_response(const std::vector<std::uint8_t> &request_msg, std::vector<std::uint8_t> &response_msg);

    std::int32_t ipc_send_msg(const std::vector<std::uint8_t> &transmit_msg);

    // Receive a message from MCU via IPC. On success returns number of bytes received (>0),
    // returns -IPCF_HAL_E_TIMEOUT on timeout, or a negative error code on failure.
    std::int32_t ipc_receive_msg(std::vector<std::uint8_t> &buf, std::size_t max_len, std::int32_t timeout_ms);

    /// @brief Closes the IPC channel and performs any necessary cleanup.
    void cleanup_ipc();

} // namespace diagapp

#endif
