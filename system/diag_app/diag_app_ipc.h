#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>

 // Global flag to indicate the status of the IPC initialization. Set to true on success.
 // Other modules should check this before attempting IPC calls.
 extern std::atomic<bool> g_ipc_is_ready;

 //Bit length per byte
 constexpr uint8_t BITS_PER_BYTE         = 8;

 //Bitmask
 constexpr uint16_t  G_CONST_MASK_VALUE = 0xFF;

 //Diagnostic Identifier (DID) for the specific data being requested.
 constexpr uint16_t MPU_DID = 0x0458;

 //Service identifier for Read DID service
 constexpr uint8_t SID_READ_DID = 0x22;

 //Service identifier for Read DID service
 constexpr uint8_t SID_ECU_RESET = 0x11;

 //subfunction for soft reset
 constexpr uint8_t SUBFUNC_SOFT_RESET = 0x03;

  //subfunction for hard reset
 constexpr uint8_t SUBFUNC_HARD_RESET = 0x01;

 //POSITIVE RESPONSE for Read DID
 constexpr uint8_t POS_RESP_READ_DID = 0x62;

 //POSITIVE RESPONSE for ECU Reset
 constexpr uint8_t POS_RESP_ECU_RESET = 0x51;

// Acknowledgement SID used when sending ACK messages (used by reset handlers)
constexpr uint8_t SID_ACK = 0xA0u;

 //Maximum Response buffer size
 constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

 //Array index 0
 constexpr size_t ARRAY_INDEX_0 = 0U;

 //Array index 3
 constexpr size_t ARRAY_INDEX_3 = 3U;



// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

int ipc_send_msg(const std::vector<uint8_t>& transmit_msg);

// Receive a message from MCU via IPC. On success returns number of bytes received (>0),
// returns -IPCF_HAL_E_TIMEOUT on timeout, or a negative error code on failure.
int ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms);

#endif