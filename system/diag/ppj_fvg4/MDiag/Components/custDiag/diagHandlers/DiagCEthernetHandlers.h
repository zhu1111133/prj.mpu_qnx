#ifndef DIAGCETHERNETHANDLERS_H_
#define DIAGCETHERNETHANDLERS_H_
#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace CEthernet {

/****************************** CUSTOMER RELATED ******************************/
enum class ETH_PHY_CUST_ID : uint8_t
{
    FLZCU = 1
};
static const std::vector<uint8_t> ETH_PHY_CUST_V =
{
    static_cast<uint8_t>(ETH_PHY_CUST_ID::FLZCU)
};

static constexpr uint8_t ETH_CUST_LEN_OVERALL = 6u;     // payload len corresponds to how many phy, including reserve besides FLZCU

static constexpr uint8_t DID_4008_RESERVE = 0x00u;
static constexpr uint8_t DID_4009_RESERVE = 0xFFu;
static constexpr uint32_t DID_400A_RESERVE = 0u;
static constexpr uint8_t DID_400B_RESERVE = 0xFFu;
static constexpr uint8_t DID_400C_RESERVE = 0x00u;
static constexpr uint8_t DID_400D_RESERVE = 0xFFu;
static constexpr uint8_t DID_400E_RESERVE = 0x00u;
static constexpr uint8_t RID_4085_01_RESERVE = 0xFFu;
static constexpr uint8_t RID_4086_01_RESERVE = 0x00u;
static constexpr uint8_t RID_4087_01_RESERVE = 0x03u;

static constexpr uint8_t ETH_RESERVE_BIT = 2u;
static constexpr uint8_t ETH_PHY_ID_BIT = 1u;
static constexpr uint8_t ETH_PHY_TEST_MODE_BIT = 2u;
static constexpr uint8_t ETH_RET_ERROR_FLAG_BIT = 0x80u;

static constexpr uint8_t ETH_SET_SUCCESS = 0x00u;
static constexpr uint8_t ETH_SET_FAILED = 0x01u;
static constexpr uint8_t ETH_SET_NOT_SUPPORTED = 0x02u;
static constexpr uint8_t ETH_SET_WITHOUT_REQ = 0x03u;
static constexpr uint8_t ETH_INVALID_DATA = 0xFFu;

enum class ETH_PHY_REQ : uint8_t
{
    INACTIVE = 0,
    ACTIVE = 1
};
/****************************** CUSTOMER RELATED ******************************/

/**
* @brief The ReadPHYLLinkStatus class is used for reading ethernet phy Link status
* DID: 4008
*/
DEF_DISPACTHER_HANDLER(ReadPHYLinkStatus)

/**
* @brief The ReadPHYMIN_SQI class is used for reading ethernet phy min sqi
* DID: 4009
*/
DEF_DISPACTHER_HANDLER(ReadPHYMinSqi)

/**
* @brief The ReadPHYDroppedFrameVcc class is used for reading ethernet phy Dropped Frame
* DID: 400A
*/
DEF_DISPACTHER_HANDLER(ReadPHYDroppedFrame)

/**
* @brief The ReadPHYSqi class is used for reading ethernet phy Sqi
* DID: 400B
*/
DEF_DISPACTHER_HANDLER(ReadPHYSqi)

/**
* @brief The ReadPHYMode class is used for reading ethernet phy Mode
* DID: 400C
*/
DEF_DISPACTHER_HANDLER(ReadPHYMode)

/**
* @brief The ReadPHYTestMode class is used for reading ethernet phy Test Mode
* DID: 400D
*/
DEF_DISPACTHER_HANDLER(ReadPHYTestMode)

/**
* @brief The ReadPHYDroppedFramePercentange class is used for reading ethernet phy Dropped Frame Percentange
* DID: 400E
*/
DEF_DISPACTHER_HANDLER(ReadPHYDroppedFramePercentange)

/**
* @brief The ReadPHYDroppedFramePercentange class is used for reading ethernet phy Dropped Frame Percentange
* RID: 4085
*/
DEF_DISPACTHER_HANDLER(GetPortLineStatus)

/**
* @brief The ReadPHYDroppedFramePercentange class is used for reading ethernet phy Dropped Frame Percentange
* RID: 4086
*/
DEF_DISPACTHER_HANDLER(SetPortMode)

/**
* @brief The ReadPHYDroppedFramePercentange class is used for reading ethernet phy Dropped Frame Percentange
* RID: 4087
*/
DEF_DISPACTHER_HANDLER(SetPortTestMode)

} // namespace CEthernet
} // namespace MDiag
} // namespace Diag

#endif
