#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>
#include "hb_ipcf_hal.h"

 // Global flag to indicate the status of the IPC initialization. Set to true on success.
 // Other modules should check this before attempting IPC calls.
 extern std::atomic<bool> g_ipc_is_ready;

namespace diagapp {
    //Bit length per byte
    constexpr uint8_t BITS_PER_BYTE         = 8;

    //Bitmask
    constexpr uint16_t  G_CONST_MASK_VALUE = 0xFF;

    //Diagnostic Identifier (DID) for the specific data being requested.
    constexpr uint16_t MPU_DID = 0x0458;

    //Service identifier for Read DID service
    constexpr uint8_t SID_ECU_RESET = 0x11;
    //subfunction for hard reset
    constexpr uint8_t SUBFUNC_HARD_RESET = 0x01;
    //subfunction for soft reset
    constexpr uint8_t SUBFUNC_SOFT_RESET = 0x03;
    //POSITIVE RESPONSE for ECU Reset
    constexpr uint8_t POS_RESP_ECU_RESET = 0x51;

    //Service identifier for clear dtcservice
    constexpr uint8_t SID_CLEAR_DTC = 0x14;
    //POSITIVE RESPONSE for CLEAR DTC
    constexpr uint8_t POS_RESP_CLEAR_DTC = 0x54;

    //Service identifier for Read DTC service
    constexpr uint8_t SID_READ_DTC = 0x19;
    constexpr uint8_t REPORT_NUMBER_OF_DTC_BY_STATUS_MASK = 0x01;
    constexpr uint8_t REPORT_DTC_BY_STATUS_MASK = 0x02;
    constexpr uint8_t REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER = 0x04;
    constexpr uint8_t REPORT_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER = 0x06;
    constexpr uint8_t REPORT_SUPPORTED_DTC = 0x0A;
    constexpr uint8_t POS_RESP_READ_DTC = 0x59; //POSITIVE RESPONSE for READ DTC

    //Service identifier for Read DID service
    constexpr uint8_t SID_READ_DID = 0x22;
    //POSITIVE RESPONSE for Read DID
    constexpr uint8_t POS_RESP_READ_DID = 0x62;

    //Security access service SID
    constexpr uint8_t SID_SECURITY_ACCESS = 0x27;
    constexpr uint8_t SEC_LEVEL1_SUBFUN_01 = 0x01;
    constexpr uint8_t SEC_LEVEL1_SUBFUN_02 = 0x02;
    constexpr uint8_t SEC_LEVEL9_SUBFUN_11 = 0x11;
    constexpr uint8_t SEC_LEVEL9_SUBFUN_12 = 0x12;
    //POSITIVE RESPONSE for SECURITY ACCESS
    constexpr uint8_t POS_RESP_SECURITY_ACCESS = 0x67;

    //Service identifier for Write DID service
    constexpr uint8_t SID_WRITE_DID = 0x2E;
    //POSITIVE RESPONSE for Write DID
    constexpr uint8_t POS_RESP_WRITE_DID = 0x6E;

    //Service identifier for Routine service
    constexpr uint8_t SID_ROUTINE_CONTROL = 0x31;
    //subfunction for start routine
    constexpr uint8_t SUBFUNC_START_ROUTINE = 0x01;
    //subfunction for stop routine
    constexpr uint8_t SUBFUNC_STOP_ROUTINE = 0x02;
    //subfunction for request routine results
    constexpr uint8_t SUBFUNC_REQUEST_ROUTINE_RESULTS = 0x03;
    //POSITIVE RESPONSE for Routine control
    constexpr uint8_t POS_RESP_ROUTINE_CONTROL = 0x71;

    //Service identifier for Control DTC Setting
    constexpr uint8_t SID_CONTROL_DTC = 0x85;
    //POSITIVE RESPONSE for CONTROL DTC SETTING
    constexpr uint8_t POS_RESP_CONTROL_DTC = 0xC5;

    // Acknowledgement SID used when sending ACK messages (used by reset handlers)
    constexpr uint8_t SID_ACK = 0xA0u;

    //Maximum Response buffer size
    constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

    //Array index 0 - 3
    constexpr uint8_t ARRAY_INDEX_0 = 0x00U;
    constexpr uint8_t ARRAY_INDEX_1 = 0x01U;
    constexpr uint8_t ARRAY_INDEX_2 = 0x02U;
    constexpr uint8_t ARRAY_INDEX_3 = 0x03U;


    // Error response code for pending request
    constexpr uint8_t NEG_RSP = 0x7F;
    constexpr uint8_t NRC_78 = 0x78;
    constexpr uint8_t NRC_31 = 0x31;
    constexpr uint8_t NRC_72 = 0x72;
    constexpr uint8_t NRC_10 = 0x10;
    constexpr uint8_t NRC_22 = 0x22;
    constexpr uint8_t NRC_12 = 0x12;

    // De-initializes the global IPC channels (Rx and Tx) before the application exits.
    void cleanup_ipc();

    // Initialize IPC channel
    bool initialize_ipc();

    std::int32_t ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, std::int32_t len);

    std::int32_t ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

    std::int32_t ipc_send_msg(const std::vector<uint8_t>& transmit_msg);

    // Receive a message from MCU via IPC. On success returns number of bytes received (>0),
    // returns -IPCF_HAL_E_TIMEOUT on timeout, or a negative error code on failure.
    std::int32_t ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, std::int32_t timeout_ms);

    std::int32_t read_link_status(std::uint8_t& f_link_status);
    std::int32_t read_SQI_status(std::uint8_t& f_SQI_status);
    std::int32_t read_worst_SQI_status(std::uint8_t& f_worst_SQI_status);
    std::int32_t read_master_slave_status(std::uint8_t& f_master_slave_status);
    std::int32_t read_test_mode_status(std::uint8_t& f_test_mode_status);
    std::int32_t start_Cable_diag(std::uint8_t& f_cable_diag_status);
    std::int32_t set_Master_Slave(char f_master_slave);
    std::int32_t set_test_mode(uint8_t test_mode_request);

    void process_DID_request(void);
    void process_RID_request(void);
    void HandleIPCRequestPerEachcycle(void);

} // namespace diagapp

#endif