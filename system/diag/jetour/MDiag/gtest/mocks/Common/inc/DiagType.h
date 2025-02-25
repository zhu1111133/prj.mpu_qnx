#ifndef _DIAG_TYPE_H_
#define _DIAG_TYPE_H_  /*PRQA S 5003 ++*/

#include <cstdint>
#include <functional>
#include <vector>

// msg source or destination
const uint8_t MASTER_SOC = 0x01;
const uint8_t MASTER_MCU = 0x02;
const uint8_t SLAVE_SOC = 0x03;
const uint8_t SLAVE_MCU = 0x04;
const uint8_t MASTER_FSI = 0x05;
const uint8_t SLAVE_FSI = 0x06;

// msg id with SID
const uint8_t DIAG_SID_READ_DID_REQUEST = 0x22;
const uint8_t READ_DID_RESPONSE = 0x62;
const uint8_t DIAG_SID_WRITE_DID_REQUEST = 0x2e;
const uint8_t WRITE_DID_RESPONSE = 0x6e;
const uint8_t DIAG_SIDROUTINE_REQUEST = 0x31;
const uint8_t ROUTINE_RESPONSE = 0x71;
const uint8_t DIAG_SID_RB_SEC_REQUEST  = 0x27;
const uint8_t RB_SEC_RESPONSE = 0x67;
const uint8_t DIAG_SID_TesterPresent = 0x3e;
const uint8_t DIAG_SID_ClearDiagnosticInfo = 0x14;
const uint8_t DIAG_RSID_ClearDiagnosticInfo = 0x54;
const uint8_t DIAG_SID_CommunicationCtrl  = 0x28;
const uint8_t DIAG_RSID_CommunicationCtrl  = 0x68;
const uint8_t DIAG_SID_ControlDTCSetting = 0x85u;
const uint8_t DIAG_RSID_ControlDTCSetting = 0xC5u;
const uint8_t DIAG_SID_reportDTCByStatusMask = 0x19;
const uint8_t DIAG_RSID_reportDTCByStatusMask = 0x59;
const uint8_t DIAG_SID_ECUReset = 0x11;
const uint8_t DIAG_RSID_ECUReset = 0x51;
const uint8_t DIAG_NegativeResponse = 0x7F;

// msg id
const uint8_t EVENT_STATUS_REPORT = 7;
const uint8_t FID_STATUS_REPORT = 8;
const uint8_t FSI_EVENT_STATUS_REPORT = 9;
const uint8_t FSI_FID_STATUS_REPORT = 10;
const uint8_t GENERAL_EVENT_MESSAGE = 14;
const uint8_t RB_SEC_SEED_REQUEST  = 16;
const uint8_t RB_SEC_SEED_RESPONSE = 17;
const uint8_t RB_SEC_VERIFY_REQUEST = 18;
const uint8_t RB_SEC_VERIFY_RESPONSE = 19;
const uint8_t FAULT_LIGHT_STATUS_REPORT = 20;
const uint8_t SHADOW_MODE_DTC_MSG = 21;
const uint8_t SHADOW_MODE_ITC_MSG = 22;
const uint8_t REMOTE_DTC_REPORT = 23;
const uint8_t CHECK_ITC_MESSAGE = 24;


static const uint16_t DID_UNUSED                    = 0xFFFFU;
static const uint8_t SSID_UNUSED                    = 0xFFU;
static const uint8_t SSID_ROUTINE_SUB_START         = 0x01U;
static const uint8_t SSID_ROUTINE_SUB_STOP          = 0x02U;
static const uint8_t SSID_ROUTINE_SUB_RESULT        = 0x03U;

static const uint8_t SSID_SEC_SUB_SEED_L31          = 0x61U;
static const uint8_t SSID_SEC_SUB_KEY_L31           = 0x62U;
// ethernet port
const uint8_t ETHERNET_PHY_1 = 1;
const uint8_t ETHERNET_PHY_7 = 7;
const uint8_t ETHERNET_PHY_8 = 8;

//safety error code
const uint16_t EVM_EPL_REPORTED_ID = 0x2206;
const uint32_t EVM_EPL_ERROR_CODE = 0x27000000;

enum EthPhyPortNO : uint8_t
{
    PORT_0 = 1,
    PORT_1,
    PORT_2,
    PORT_3,
    PORT_4,
    PORT_5,
    PORT_6,
    PORT_7
};

static const std::vector<uint8_t> ETH_PHY_RB_V{PORT_0, PORT_1, PORT_2, PORT_3, PORT_4, PORT_5, PORT_6, PORT_7};

/****************************** CUSTOMER RELATED ******************************/
enum ETH_PHY_CUST_ID
{
    VCC = 7,
    LCM = 1,
    FCM = 2,
    FLLM = 4,
    FLM = 5,
    FRLM = 3
};
static const std::vector<uint8_t> ETH_PHY_CUST_V
{
    static_cast<uint8_t>(ETH_PHY_CUST_ID::VCC),
    static_cast<uint8_t>(ETH_PHY_CUST_ID::LCM),
    static_cast<uint8_t>(ETH_PHY_CUST_ID::FCM),
    static_cast<uint8_t>(ETH_PHY_CUST_ID::FLLM),
    static_cast<uint8_t>(ETH_PHY_CUST_ID::FLM),
    static_cast<uint8_t>(ETH_PHY_CUST_ID::FRLM)
};
/****************************** CUSTOMER RELATED ******************************/

struct MsgProperty
{
    uint8_t src;
    uint8_t msg_id;
    uint16_t id; // did,rid
    void *refPtr;                                                   // handler instance
    std::function<bool(void *, uint8_t, std::vector<uint8_t>&)> cbk; // handler function
};

enum eDiaResult : int32_t
{
    DIA_SUCCESS = 0,
    DIA_FAILED = -1,
    DIA_INVALID = -2,
};


#endif
