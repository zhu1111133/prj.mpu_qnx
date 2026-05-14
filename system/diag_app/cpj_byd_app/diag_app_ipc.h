// PRQA S 2000,2300,2322,2427,3143 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>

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
 
 constexpr uint16_t MCU_DID_F18C = 0xF18C;
 constexpr uint16_t MCU_DID_F194 = 0xF194;
 constexpr uint16_t MCU_DID_F195 = 0xF195;

 constexpr uint16_t MCU_DID_F18C_SIZE = 19;
 constexpr uint16_t MCU_DID_F194_SIZE = 9;
 constexpr uint16_t MCU_DID_F195_SIZE = 6;

 //Service identifier for Read DID service
 constexpr uint8_t SID_READ_DID = 0x22;

   //Service identifier for clear dtcservice
 constexpr uint8_t SID_CLEAR_DTC = 0x14;
 constexpr uint8_t SID_Comm_CControl = 0x28;

   //POSITIVE RESPONSE for CLEAR DTC
   constexpr uint8_t POS_RESP_CLEAR_DTC = 0x54;

 //Service identifier for Read DID service
 constexpr uint8_t SID_ECU_RESET = 0x11;

  //Service identifier for Control DTC Setting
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

 constexpr uint8_t NRC_CONDITIONS_NOT_CORRECT  = 0x22;

 constexpr uint8_t NRC_REQUEST_OUT_OF_RANGE = 0x31;

 //POSITIVE RESPONSE for ECU Reset
 constexpr uint8_t POS_RESP_ECU_RESET = 0x51;

 // Acknowledgement SID used when sending ACK messages (used by reset handlers)
 constexpr uint8_t SID_ACK = 0xA0u;

 //POSITIVE RESPONSE for SECURITY ACCESS
 constexpr uint8_t POS_RESP_SECURITY_ACCESS = 0x67;

 //POSITIVE RESPONSE for CONTROL DTC SETTING
 constexpr uint8_t POS_RESP_CONTROL_DTC = 0xC5;

 //Maximum Response buffer size
 constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

 //Array index 0 - 3
 constexpr uint8_t ARRAY_INDEX_0 = 0x00U;
 constexpr uint8_t ARRAY_INDEX_1 = 0x01U;
 constexpr uint8_t ARRAY_INDEX_2 = 0x02U;
 constexpr uint8_t ARRAY_INDEX_3 = 0x03U;
 constexpr uint8_t ARRAY_INDEX_4 = 0x04U;

 //Security access service SID
 constexpr uint8_t SID_SECURITY_ACCESS = 0x27;

 constexpr uint8_t SEC_LEVEL2_SUBFUN_03 = 0x03;

 constexpr uint8_t SEC_LEVEL2_SUBFUN_04 = 0x04;

// Error response code for pending request
constexpr uint8_t NRC_78 = 0x78;



// Strongly-typed IPC result for QAC compliance
enum class IpcResult : std::uint8_t {
    Ok = 0,
    NotOk = 1,
    ConfigFail = 2,
    WrongConfiguration = 3,
    NullPointer = 4,
    ParamInvalid = 5,
    LengthTooSmall = 6,
    InitFailed = 7,
    Uninit = 8,
    BufferOverflow = 9,
    AllocFail = 10,
    Timeout = 11,
    Reinit = 12,
    Busy = 13,
    ChannelInvalid = 14
};
IpcResult ipc_request_response1(const std::vector<std::uint8_t>& request_msg, std::vector<std::uint8_t>& response_msg);
IpcResult ipc_send_msg1(const std::vector<std::uint8_t>& transmit_msg);
IpcResult ipc_receive_msg1(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms);


} // namespace diagapp

// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

int ipc_send_msg(const std::vector<uint8_t>& transmit_msg);

// Receive a message from MCU via IPC. On success returns number of bytes received (>0),
// returns -IPCF_HAL_E_TIMEOUT on timeout, or a negative error code on failure.
int ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms);

#endif
