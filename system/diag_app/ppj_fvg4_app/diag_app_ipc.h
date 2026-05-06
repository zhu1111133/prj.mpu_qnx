#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>
#include <cstddef>

namespace ipc_impl {
    // IPC status flag - Global but organized within namespace
    // PRQA S 3218 # Required for IPC state sharing; global scope justified.
    extern std::atomic<bool> g_ipc_ready;
}

namespace diagapp {

 //Bit length per byte
 constexpr uint8_t BITS_PER_BYTE         = 8;

 //Bitmask
 constexpr uint16_t  G_CONST_MASK_VALUE = 0xFF;

 //Service identifier for Read DID service
 constexpr uint8_t  SID_READ_DID = 0x22;  
 constexpr uint16_t MPU_DID = 0x0458;
 constexpr uint16_t Read_OTA_MODE_DID = 0x0459;
 constexpr uint8_t  POS_RESP_READ_DID = 0x62; //POSITIVE RESPONSE for Read DID

 //Service identifier for ECU reset service
 constexpr uint8_t SID_ECU_RESET = 0x11;
 constexpr uint8_t SUBFUNC_HARD_RESET = 0x01;  //subfunction for hard reset
 constexpr uint8_t SUBFUNC_SOFT_RESET = 0x03;  //subfunction for soft reset
 constexpr uint8_t POS_RESP_ECU_RESET = 0x51;  //POSITIVE RESPONSE for ECU Reset

 //Service identifier for clear DTC service
 constexpr uint8_t SID_CLEAR_DTC = 0x14;      
 constexpr uint8_t POS_RESP_CLEAR_DTC = 0x54; //POSITIVE RESPONSE for CLEAR DTC

 //Service identifier for Read DTC service
 constexpr uint8_t SID_READ_DTC = 0x19;
 constexpr uint8_t REPORTSUPPORTEDDTC = 0x0A;
 constexpr uint8_t POS_RESP_READ_DTC = 0x59; //POSITIVE RESPONSE for READ DTC

 //Service identifier for communication control
 constexpr uint8_t SID_Comm_CControl = 0x28; 

 //Service identifier for Control DTC Setting
 constexpr uint8_t SID_CONTROL_DTC = 0x85;      
 constexpr uint8_t POS_RESP_CONTROL_DTC = 0xC5; //POSITIVE RESPONSE for CONTROL DTC SETTING

 //Security access service SID
 constexpr uint8_t SID_SECURITY_ACCESS = 0x27;
 constexpr uint8_t SEC_LEVEL1_SUBFUN_01 = 0x01;
 constexpr uint8_t SEC_LEVEL1_SUBFUN_02 = 0x02;
 constexpr uint8_t POS_RESP_SECURITY_ACCESS = 0x67; //POSITIVE RESPONSE for SECURITY ACCESS

 //NRC's
 constexpr uint8_t NRC_CONDITIONS_NOT_CORRECT = 0x22;
 constexpr uint8_t NRC_REQUEST_OUT_OF_RANGE = 0x31;
 constexpr uint8_t NRC_78 = 0x78; // Error response code for pending request

 //Acknowledgement SID used when sending ACK messages (used by reset handlers)
 constexpr uint8_t SID_ACK = 0xA0u;

 //Maximum Response buffer size
 constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

 //Array index 0 - 3
 constexpr uint8_t ARRAY_INDEX_0 = 0x00U;
 constexpr uint8_t ARRAY_INDEX_1 = 0x01U;
 constexpr uint8_t ARRAY_INDEX_2 = 0x02U;
 constexpr uint8_t ARRAY_INDEX_3 = 0x03U;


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

} // namespace diagapp


namespace diagapp {

// PRQA S 2000 # Required global function for IPC interface; legacy/compatibility.
bool initialize_ipc();


IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg, std::vector<std::uint8_t>& response_msg);
IpcResult ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg);
IpcResult ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms);

// ProcessIncomingMcuMessage() will be called in the main loop to continuously check for incoming messages from MCU
// Then forward the received messages to respective handlers to process further based on service ID
void ProcessIncomingMcuMessage();

} // namespace diagapp

#endif
