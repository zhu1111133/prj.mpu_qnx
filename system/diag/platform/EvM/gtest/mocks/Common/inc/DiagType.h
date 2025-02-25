#ifndef _DIAG_TYPE_H_
#define _DIAG_TYPE_H_

#include <functional>
#include <vector>
#include <cstdint>
// msg source or destination
const uint8_t MASTER_SOC = 0x01;
const uint8_t MASTER_MCU = 0x02;
const uint8_t SLAVE_SOC = 0x03;
const uint8_t SLAVE_MCU = 0x04;
const uint8_t MASTER_FSI = 0x05;
const uint8_t SLAVE_FSI = 0x06;

// msg id
const uint8_t READ_DID_REQUEST = 0;
const uint8_t READ_DID_RESPONSE = 1;
const uint8_t WRITE_DID_REQUEST = 2;
const uint8_t WRITE_DID_RESPONSE = 3;
const uint8_t ROUTINE_START_REQUEST = 4;
const uint8_t ROUTINE_STOP_REQUEST = 5;
const uint8_t ROUTINE_RESULT_REQUEST = 6;
const uint8_t EVENT_STATUS_REPORT = 7;
const uint8_t FID_STATUS_REPORT = 8;
const uint8_t FSI_EVENT_STATUS_REPORT = 9;
const uint8_t FSI_FID_STATUS_REPORT = 10;
const uint8_t ROUTINE_START_RESPONSE = 11;
const uint8_t ROUTINE_STOP_RESPONSE = 12;
const uint8_t ROUTINE_RESULT_RESPONSE = 13;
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

// ethernet port
const uint8_t ETHERNET_PHY_1 = 1;
const uint8_t ETHERNET_PHY_7 = 7;
const uint8_t ETHERNET_PHY_8 = 8;

static const std::vector<uint8_t> ETH_PHY_RB_V = {1, 2, 3, 4, 5, 6, 7, 8};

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
static const std::vector<uint8_t> ETH_PHY_CUST_V =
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
    std::function<bool(void *, uint8_t, std::vector<uint8_t>)> cbk; // handler function
};

enum eDiaResult
{
    DIA_SUCCESS,
    DIA_FAILED
};

#endif
