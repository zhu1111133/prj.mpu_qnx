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

#ifndef ESM_TEST_HANDLER_H
#define ESM_TEST_HANDLER_H

/* Include std libraries */
#include <array>
#include <csignal>   /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <iostream>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "esmType.h"
#include "ara/core/future.h"
#include "impl_type_portspeed.h"
#include "impl_type_vector_switchatu.h"
#include "com/bosch/wave3/esm/esminterface_proxy.h"

/***************************************************************************************
 *                                typedef
****************************************************************************************/


/**************************************ESM Read Reg cmd type***********************************/
#define READ_SWITCH_REG                   0x01
#define READ_PHY_REG                      0x02


/*************************************ESM Write Reg cmd type***********************************/
#define WRITE_SWITCH_REG                  0x03
#define WRITE_PHY_REG                     0x04

/**************************************ESM Diag cmd type***************************************/
#define GET_PHY_LINK_STATUS               0x01
#define GET_PHY_CUR_SQI_VALUE             0x02
#define GET_PHY_MIN_SQI_VALUE             0x03
#define GET_PHY_POLAR_STATUS              0x04
#define GET_PHY_MODE                      0x05
#define GET_PHY_SPEED                     0x06
#define GET_PHY_TEST_MODE                 0x07
#define GET_PHY_LINE_STATUS               0x08
#define GET_PHY_ID                        0x09
#define GET_PHY_TEMPERATURE               0x0A
#define GET_SWITCH_FW_VER                 0x0B
#define GET_SWITCH_EHSM_STATUS            0x0C
#define GET_SWITCH_ATU_TABLE              0x0D
#define GET_SWITCH_MIB_STATISTICS         0x0E
#define GET_PORT_DROP_PKT_COUNT           0x0F
#define GET_SWITCH_INIT_STATE             0x10
#define GET_SWITCH_PORT_STATE             0x11
#define GET_SWITCH_ID                     0x12

/***************************************ESM Setting cmd type***********************************/
#define SET_PHY_MODE                      0x20
#define SET_PHY_SPEED                     0x21
#define SET_PHY_TEST_MODE                 0x22
#define SET_SWITCH_PORT_STATE             0x23
#define ADD_SWITCH_ATU_TABLE              0x24

/*********************************ESM Firmware update cmd type*********************************/
#define REQ_FW_UPDATE                     0x01

/**********************************ESM enable tools cmd type***********************************/
#define ENABLE_TCPDUMP                    0x01
#define ENABLE_PORT_MIRROR                0x02

/**********************************ESM disable tools cmd type**********************************/
#define DISABLE_TCPDUMP                   0x01
#define DISABLE_PORT_MIRROR               0x02

namespace localEsm{

typedef char                char_t;

typedef struct
{
    uint8_t port_num;
    uint8_t dev_addr;
    uint16_t reg_addr;
    uint32_t reg_value;
} EsmRegInfo;

typedef struct
{
    uint8_t dst_port;
    uint16_t src_port;
    uint16_t time;
} EsmToolPara;

class esmTestHandler
{
private:
    std::unique_ptr<com::bosch::wave3::esm::proxy::EsmInterfaceProxy> m_esmProxy;
    bool m_findInterface;

    esmTestHandler();
    bool findAndSubscribeToEsmInterface();
    
    void parseVectorResult(const vector_uint8_t& v_info, const vector_uint8_t& port);
    const vector_uint8_t createPortVector(uint8_t portNum);
    static void printVector(int32_t i);
    static bool compare(SwitchATU i, SwitchATU j)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    { 
        return (i.port < j.port);
    };

public:
    ~esmTestHandler() = default;

    static esmTestHandler& getInstance();
    void reqDiag(uint8_t cmdId, uint8_t portNum, uint64_t value);
    void accessReg(uint8_t cmdId, EsmRegInfo *regInfo) const;
    void enableTool(uint8_t cmdId, EsmToolPara *toolPara) const;
    void disableTool(uint8_t cmdId) const;
    void reqFwUpdate(const char_t *imagePath) const;
    void wildcardReq(const char_t *reqCmd) const;
};

}

#endif
