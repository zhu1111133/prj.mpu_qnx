#ifndef DIAG_TYPE_H
#define DIAG_TYPE_H

#include <cstdint>
#include <functional>
#include <vector>
/* PRQA S 2300 EOF #RB_DEVIATION_PJ-W3_qacpp_2300 */

// msg source or destination
constexpr  uint8_t MASTER_SOC = 0x01;
constexpr  uint8_t MASTER_MCU = 0x02;
constexpr  uint8_t SLAVE_SOC = 0x03;
constexpr  uint8_t SLAVE_MCU = 0x04;
constexpr  uint8_t MASTER_FSI = 0x05;
constexpr  uint8_t SLAVE_FSI = 0x06;

// msg id with SID
constexpr  uint8_t DIAG_SID_READ_DID_REQUEST = 0x22;
constexpr  uint8_t READ_DID_RESPONSE = 0x62;
constexpr  uint8_t DIAG_SID_WRITE_DID_REQUEST = 0x2e;
constexpr  uint8_t WRITE_DID_RESPONSE = 0x6e;
constexpr  uint8_t DIAG_SIDROUTINE_REQUEST = 0x31;
constexpr  uint8_t ROUTINE_RESPONSE = 0x71;
constexpr  uint8_t DIAG_SID_RB_SEC_REQUEST  = 0x27;
constexpr  uint8_t RB_SEC_RESPONSE = 0x67;
constexpr  uint8_t DIAG_SID_TesterPresent = 0x3e;
constexpr  uint8_t DIAG_SID_ClearDiagnosticInfo = 0x14;
constexpr  uint8_t DIAG_RSID_ClearDiagnosticInfo = 0x54;
constexpr  uint8_t DIAG_SID_CommunicationCtrl  = 0x28;
constexpr  uint8_t DIAG_RSID_CommunicationCtrl  = 0x68;
constexpr  uint8_t DIAG_SID_ControlDTCSetting = 0x85u;
constexpr  uint8_t DIAG_RSID_ControlDTCSetting = 0xC5u;
constexpr  uint8_t DIAG_SID_reportDTCByStatusMask = 0x19;
constexpr  uint8_t DIAG_RSID_reportDTCByStatusMask = 0x59;
constexpr  uint8_t DIAG_SID_ECUReset = 0x11;
constexpr  uint8_t DIAG_RSID_ECUReset = 0x51;
constexpr  uint8_t DIAG_NegativeResponse = 0x7F;

// msg id
constexpr  uint8_t EVENT_STATUS_REPORT = 7;
constexpr  uint8_t FID_STATUS_REPORT = 8;
constexpr  uint8_t FSI_EVENT_STATUS_REPORT = 9;
constexpr  uint8_t FSI_FID_STATUS_REPORT = 10;
constexpr  uint8_t GENERAL_EVENT_MESSAGE = 14;
constexpr  uint8_t RB_SEC_SEED_REQUEST  = 16;
constexpr  uint8_t RB_SEC_SEED_RESPONSE = 17;
constexpr  uint8_t RB_SEC_VERIFY_REQUEST = 18;
constexpr  uint8_t RB_SEC_VERIFY_RESPONSE = 19;
constexpr  uint8_t FAULT_LIGHT_STATUS_REPORT = 20;
constexpr  uint8_t SHADOW_MODE_DTC_MSG = 21;
constexpr  uint8_t SHADOW_MODE_ITC_MSG = 22;
constexpr  uint8_t REMOTE_DTC_REPORT = 23;
constexpr  uint8_t CHECK_ITC_MESSAGE = 24;


static constexpr  uint16_t DID_UNUSED                    = 0xFFFFU;
static constexpr  uint8_t SSID_UNUSED                    = 0xFFU;
static constexpr  uint8_t SSID_ROUTINE_SUB_START         = 0x01U;
static constexpr  uint8_t SSID_ROUTINE_SUB_STOP          = 0x02U;
static constexpr  uint8_t SSID_ROUTINE_SUB_RESULT        = 0x03U;

static constexpr  uint8_t SSID_SEC_SUB_SEED_L31          = 0x61U;
static constexpr  uint8_t SSID_SEC_SUB_KEY_L31           = 0x62U;
// ethernet port
constexpr  uint8_t ETHERNET_PHY_1 = 1;
constexpr  uint8_t ETHERNET_PHY_7 = 7;
constexpr  uint8_t ETHERNET_PHY_8 = 8;

//safety error code
constexpr  uint16_t EVM_EPL_REPORTED_ID = 0x2206;
constexpr  uint32_t EVM_EPL_ERROR_CODE = 0x27000000;

//PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400
struct MsgProperty
{
    uint8_t src;
    uint8_t msg_id;
    uint16_t id; // did,rid
    void *refPtr;                                                   // handler instance
    std::function<bool(void *, uint8_t, std::vector<uint8_t>&)> cbk; // handler function
};

enum class eDiaResult : int32_t
{
    DIA_SUCCESS = 0,
    DIA_FAILED = -1,
    DIA_INVALID = -2,
};


#endif
