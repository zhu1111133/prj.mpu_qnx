/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#ifndef ESM_HANDLER_DIAG_IF_H
#define ESM_HANDLER_DIAG_IF_H

/* Include std libraries */
#include <array>
#include <csignal>   /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
/* Include generated proxy-skeletons and impl_types*/
#include "esmLog.h"
#include "impl_type_portspeed.h"
#include "impl_type_efusestatus.h"
#include "impl_type_vector_switchatu.h"
#include "com/bosch/wave3/esm/esminterface_skeleton.h"
//#include "impl_type_tcpdumpdstport.h"

/************************************************************************************************
 *                                  Constant Definition
*************************************************************************************************/
// Number of PHYs managed by MCU
#define ESM_PORT_NUM_ON_MCU                7
// The timeout value for waiting MCU response after the request is sent
#define ESM_WAIT_FOR_MCU_REPLY_TIMEOUT     1000000UL     // unit: us

#define ESM_MCU_COM_REMOTE_PORT            34567
#define ESM_MCU_COM_LOCAL_PORT             23123
#define ESM_SW_KEEPALIVE_LOCAL_PORT        34568
#define ESM_MCU_COM_REMOTE_IP              "10.43.0.147"
#define ESM_MCU_COM_LOCAL_IP               "10.43.0.28"

#define ESM_EQOS_PORT_NO                    8

/************************************************************************************************
 *                                  Port ID Description (For port mirror)
 * ----------------------------------------------------------------------------------------------
 * |        ECU         |  Port ID  |  switch/PHY Port |     Speed     |
 * ----------------------------------------------------------------------------------------------
 * |        IDC         |     1     |        1         |     1000M     |
 * ----------------------------------------------------------------------------------------------
 * |        Gateway     |     2     |        2         |     1000M     |
 * ----------------------------------------------------------------------------------------------
 * |        Reserved1   |     3     |        3         |      100M     |
 * ----------------------------------------------------------------------------------------------
 * |        Reserved2   |     4     |        4         |      100M     |
 * ----------------------------------------------------------------------------------------------
 * |        Reserved3   |     5     |        5         |      XXXX     |
 * ----------------------------------------------------------------------------------------------
 * |        A core      |     6     |        6         |     SGMII     |
 * ----------------------------------------------------------------------------------------------
 * |        R core      |     7     |        7         |     RGMII     |
 * ----------------------------------------------------------------------------------------------
 * |        Reserved4   |     8     |        8         |      XXXX     |
 * ----------------------------------------------------------------------------------------------
 * |        Reserved5   |     9     |        9         |      XXXX     |
 * ----------------------------------------------------------------------------------------------
 * |        PMT         |     20    |   PHY(88Q2221M)  |     1000M     |
 * ----------------------------------------------------------------------------------------------
*************************************************************************************************/

/************************************************************************************************
 *                  Definition of MCU and SoC Private Communication Protocol
*************************************************************************************************/
/*
// req packet format
-----------------------------------------------------------------------------------
| Msg Type(1 Byte) | Msg ID(2 Byte) | Len(2 Byte) | Req ID(2 Byte) | Para(n Byte) |
-----------------------------------------------------------------------------------

// req packet format
---------------------------------------------------------------------------------------------------------
| Msg Type(1 Byte) | Msg ID(2 Byte) | Len(2 Byte) | Req ID(2 Byte) | Return code(1 Byte) | Para(n Byte) |
---------------------------------------------------------------------------------------------------------
*/
// Request message header length
#define ESM_MCU_COM_REQ_HEADER_LEN         7
// Response message header length
#define ESM_MCU_COM_RSP_HEADER_LEN         8

namespace localEsm{

extern "C"
{
// Msg Type
typedef enum : uint8_t{
    MSG_REQ  = 1,
    MSG_RSP,
    MSG_EVENT
}EsmMcuComMsgType;

// Msg ID
typedef enum : uint16_t{
   GET_PORT_LINK_STATUS       = 0x01,          // Get all port(PHY) link status
   GET_PORT_CUR_SQI           = 0x02,          // Get all port(PHY) current sqi value
   GET_PORT_MIN_SQI           = 0x03,          // Get all port(PHY) min sqi value
   GET_PORT_POL_STATUS        = 0x04,          // Get all port(PHY) polarity detection status
   GET_PORT_MODE              = 0x05,          // Get all port(PHY) master/slave mode
   SET_PORT_MODE              = 0x06,          // Set port(PHY) master/slave mode
   GET_PORT_SPEED             = 0x07,          // Get all port(PHY) speed
   SET_PORT_SPEED             = 0x08,          // Set port(PHY) speed
   GET_PORT_TEST_MODE         = 0x09,          // Get all port(PHY) test mode
   SET_PORT_TEST_MODE         = 0x0A,          // Set port(PHY) test mode
   GET_PORT_LINE_STATUS       = 0x0B,          // Get all port(PHY) line status(open/short)
   GET_PORT_DROP_PKT_NUM      = 0x0C,          // Get port drop packet number
   ENABLE_SWITCH_PORT_MIRROR  = 0x0D,          // Enable switch port mirror
   DISABLE_SWITCH_PORT_MIRROR = 0x0E,          // Disable switch port mirror
   READ_SWITCH_REG            = 0x0F,          // Read switch register
   WRITE_SWITCH_REG           = 0x10,          // Write switch register
   READ_PHY_REG               = 0x11,          // Read phy register
   WRITE_PHY_REG              = 0x12,          // Write phy register
   READ_FRAME_LOSE_RATE       = 0x13,          // Read port frame lose rate
   WILDCARD_CMD               = 0xFFFF         // Wildcard command
}EsmMcuComCmdId;

typedef enum : uint8_t{
    PORT_ETH_0  = 0,
    PORT_ETH_1

}TcpdumpDstPort;
}

typedef struct {
    timer_t        tcpdumpTimerId;
    bool           start;
    TcpdumpDstPort dumpPort;
    uint16_t       time;
}TcpdumpInfo_t;

typedef int    socketId_t;

/************************************************************************************************
 *                                        Class Define
*************************************************************************************************/
class esmHandlerDiagIf
{
private:
    socketId_t mcuComSocketId;
    static socketId_t swKeepAliveSocketId;

    void GetReqPktHeader(uint16_t msgId, uint16_t paraLen, uint8_t *pktBuf);
    void SendMcuComPkt(uint8_t *pkt, uint32_t pktLen);
    bool WaitForMcuReplay();
    void RcvMcuComReplyPkt(uint8_t *const buf, int32_t *const bufLen) const;
    bool ReqDiagInfoFromMcu(EsmMcuComCmdId cmdId, const vector_uint8_t& parameter, uint8_t *rspBuf, int32_t *bufLen);

    static void *TickCycTimerThread(void *arg);

    static void TcpdumpManageCycTask(void);
    static void NetworkMonitor(void);

public:
    esmHandlerDiagIf();
    ~esmHandlerDiagIf();

    esmHandlerDiagIf & operator = (const esmHandlerDiagIf &) = delete;

    esmHandlerDiagIf(const esmHandlerDiagIf &)
    {
        mcuComSocketId      = -1;
    }
     
    static esmHandlerDiagIf& getInstance();
    void EnableComChannel(void);

    std::string& GetSwitchFwVersion();
    void StartSwitchFwUpdate(const char_t* fwPath);
    void SwitchFwUpdateState(FwUpdateState& state);
 
    EfuseStatus DiagIfGetSwitchEfuseStatus(void);
    void DiagIfGetPortLinkStatus(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfGetPortCurSqiValue(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfGetPortMinSqiValue(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfGetPortPolarityStatus(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfGetPortMode(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfSetPortMode(const vector_uint8_t& port, const vector_PortMode mode, vector_EsmResult& rsp);
    void DiagIfGetPortSpeed(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfSetPortSpeed(const vector_uint8_t& port, const vector_PortSpeed speed, vector_EsmResult& rsp);
    void DiagIfGetPortTestMode(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfSetPortTestMode(const vector_uint8_t& port, const vector_uint8_t testMode, vector_EsmResult& rsp);
    void DiagIfGetPortLineStatus(const vector_uint8_t& port, vector_uint8_t& rsp);
    void DiagIfGetPortDropPktNum(const vector_uint8_t& port, vector_uint32_t& rsp);
    void DiagIfEnableTcpdump(const TcpdumpDstPort dumpPort, const uint16_t time);
    void DiagIfDisableTcpDump(void);
    void DiagIfEnableSwitchPortMirror(const uint8_t dstPort, const uint16_t srcPortMask, const uint16_t time);
    void DiagIfDisableSwitchPortMirror(void);
    void DiagIfGetPortMibStatistics(const uint8_t port, vector_uint32_t& mib);
    void DiagIfGetSwitchATU(vector_SwitchATU& atu);
    uint32_t DiagIfReadSwitchReg(const uint8_t port, const uint16_t regAddr);
    EsmResult DiagIfWriteSwitchReg(const uint8_t port, const uint16_t regAddr, const uint32_t regVal);
    uint32_t DiagIfReadPhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr);
    EsmResult DiagIfWritePhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr, const uint32_t regVal);
    void DiagIfReadPortFramLoseRate(const vector_uint8_t port, vector_uint8_t& rate);
    void DiagIfEthWildcardCmd(const std::string& req, std::string& rsp);
};

}

#endif
 
/************************************************************************************************
 *                                        End Of File
*************************************************************************************************/
