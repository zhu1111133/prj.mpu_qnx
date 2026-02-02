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
 constexpr uint16_t MPU_DID = 0x0457;

 //Service identifier for Read DID service
 constexpr uint8_t SID_READ_DID = 0x22;

 //POSITIVE RESPONSE for Read DID
 constexpr uint8_t POS_RESP_READ_DID = 0x62;

  //POSITIVE RESPONSE for SECURITY ACCESS
 constexpr uint8_t POS_RESP_SECURITY_ACCESS = 0x67;

 //Maximum Response buffer size
 constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

 //Array index 0
 constexpr size_t ARRAY_INDEX_0 = 0U;

  //Array index 1
 constexpr size_t ARRAY_INDEX_1 = 1U;

   //Array index 2
 constexpr size_t ARRAY_INDEX_2 = 2U;

 //Array index 3
 constexpr size_t ARRAY_INDEX_3 = 3U;

 //Security access service SID
 constexpr uint8_t SID_SECURITY_ACCESS = 0x27;

 constexpr uint8_t SEC_LEVEL1_SUBFUN_01 = 0x01;

 constexpr uint8_t SEC_LEVEL1_SUBFUN_02 = 0x02;

// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

#endif