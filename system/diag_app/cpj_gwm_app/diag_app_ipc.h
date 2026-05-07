#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>

 // Global flag to indicate the status of the IPC initialization. Set to true on success.
 // Other modules should check this before attempting IPC calls.
 extern std::atomic<bool> g_ipc_is_ready;

// namespace diagapp {
 //Bit length per byte
 constexpr uint8_t BITS_PER_BYTE         = 8;

 //Bitmask
 constexpr uint16_t  G_CONST_MASK_VALUE = 0xFF;

 //Diagnostic Identifier (DID) for the specific data being requested.
 constexpr uint16_t MPU_DID = 0x0458;

 //Service identifier for Read DID service
 constexpr uint8_t SID_READ_DID = 0x22;

 constexpr uint8_t SID_CLEAR_DTC = 0x14;
 constexpr uint8_t SID_Comm_CControl = 0x28;
   constexpr uint8_t POS_RESP_CLEAR_DTC = 0x54;
 //Service identifier for Read DID service
 constexpr uint8_t SID_ECU_RESET = 0x11;

  constexpr uint8_t SID_CONTROL_DTC = 0x85;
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
 //subfunction for soft reset
 constexpr uint8_t SUBFUNC_SOFT_RESET = 0x03;

  //subfunction for hard reset
 constexpr uint8_t SUBFUNC_HARD_RESET = 0x01;

 //POSITIVE RESPONSE for Read DID
 constexpr uint8_t POS_RESP_READ_DID = 0x62;

 //Service identifier for Write DID service (0x2E)
 constexpr uint8_t SID_WRITE_DID = 0x2E;

 //POSITIVE RESPONSE for Write DID
 constexpr uint8_t POS_RESP_WRITE_DID = 0x6E;

 constexpr uint8_t NRC_CONDITIONS_NOT_CORRECT  = 0x22;
 constexpr uint8_t NRC_REQUEST_OUT_OF_RANGE = 0x31;
 constexpr uint8_t NRC_PENDING = 0x78;
 constexpr uint8_t NRC_PROGRAMMING_FAILED = 0x72;
 //POSITIVE RESPONSE for ECU Reset
 constexpr uint8_t POS_RESP_ECU_RESET = 0x51;

// Acknowledgement SID used when sending ACK messages (used by reset handlers)
constexpr uint8_t SID_ACK = 0xA0u;

  //POSITIVE RESPONSE for SECURITY ACCESS
  constexpr uint8_t POS_RESP_SECURITY_ACCESS = 0x67;
  constexpr uint8_t POS_RESP_CONTROL_DTC = 0xC5;

 //Maximum Response buffer size
 constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

 //Array index 0 - 3
 constexpr uint8_t ARRAY_INDEX_0 = 0x00U;
 constexpr uint8_t ARRAY_INDEX_1 = 0x01U;
 constexpr uint8_t ARRAY_INDEX_2 = 0x02U;
 constexpr uint8_t ARRAY_INDEX_3 = 0x03U;

 //Security access service SID
 constexpr uint8_t SID_SECURITY_ACCESS = 0x27;

 constexpr uint8_t SEC_LEVEL1_SUBFUN_01 = 0x01;

 constexpr uint8_t SEC_LEVEL1_SUBFUN_02 = 0x02;

 constexpr uint8_t SEC_LEVEL35_SUBFUN_35 = 0x35;

 constexpr uint8_t SEC_LEVEL35_SUBFUN_36 = 0x36;

 constexpr uint8_t SEC_LEVEL19_SUBFUN_19 = 0x19;

 constexpr uint8_t SEC_LEVEL19_SUBFUN_1A = 0x1A;

 constexpr uint8_t SEC_LEVEL29_SUBFUN_29 = 0x29;

 constexpr uint8_t SEC_LEVEL29_SUBFUN_2A = 0x2A;

// Error response code for pending request
constexpr uint8_t NRC_78 = 0x78;

// } // namespace diagapp

// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

int ipc_send_msg(const std::vector<uint8_t>& transmit_msg);

// Receive a message from MCU via IPC. On success returns number of bytes received (>0),
// returns -IPCF_HAL_E_TIMEOUT on timeout, or a negative error code on failure.
int ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms);

#endif