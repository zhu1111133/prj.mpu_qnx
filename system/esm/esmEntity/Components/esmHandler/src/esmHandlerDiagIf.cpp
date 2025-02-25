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

// PRQA S 5022,5029 EOF #RB_DEVIATION_PJ-W3_certcppcm_5022 #RB_DEVIATION_PJ-W3_certcppcm_5029
// PRQA S 2839,3030,3705,4304,4687,4899 EOF #RB_DEVIATION_PJ-W3_qac_2839 #RB_DEVIATION_PJ-W3_qac_3705 #RB_DEVIATION_PJ-W3_qac_3030 #RB_DEVIATION_PJ-W3_qac_4304 #RB_DEVIATION_PJ-W3_qac_4687 #RB_DEVIATION_PJ-W3_qac_4899

#include <unistd.h>
#include <cstdio>   /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "esmLog.h"
#include "esmHandlerDiagIf.h"
#include "CEsm.h"
#include "CNetif.h"
#include "CEsmEfuse.h"
#include "CRMU.h"
#include "CEsmServer.h"
#include "impl_type_esmresult.h"
#include "impl_type_vector_uint32_t.h"
#include "EsmShellCmd.h"
#include <algorithm>

using localEsm::TcpdumpInfo_t;
using localEsm::esmHandlerDiagIf;
using localEsm::EsmMcuComCmdId;
using localEsm::TcpdumpDstPort;
using localEsm::esmShellCmdPing;
using localEsm::EsmDiagData;
using localEsm::urStatus;
using localEsm::UrRespCode;
using localEsm::socketId_t;

/************************************************************************************************
 *                                        Local Macro Define
*************************************************************************************************/
#define DIAG_COM_BUF_LEN          2000

#ifdef ESM_SYS_LINUX
#define ETH_MONITOR_PATH         "/usr/sbin/EthMonitor.sh"
#define ETH_MONITOR_OPEN         "/usr/sbin/EthMonitor.sh &"
#else
#define ETH_MONITOR_PATH         "/system/usr/sbin/EthMonitor.sh"
#define ETH_MONITOR_OPEN         "/system/usr/sbin/EthMonitor.sh &"
#endif
/************************************************************************************************
 *                                        Local variable Define
*************************************************************************************************/
static TcpdumpInfo_t TcpdumpInfo;    /* PRQA S 2300 #RB_DEVIATION_PJ-W3_qac_2300 */

socketId_t localEsm::esmHandlerDiagIf::swKeepAliveSocketId = -1;

/***************************************************************************************
 * Summary:
 *   The diagnostic information of PHY 88Q2221M is obtained from master MCU through UDP socket
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandlerDiagIf::esmHandlerDiagIf()
{
    mcuComSocketId = -1;
}

/***************************************************************************************
 * Summary:
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandlerDiagIf::~esmHandlerDiagIf()
{
    if (mcuComSocketId > 0)
    {
        static_cast<void>(close(mcuComSocketId));
    }
}

/***************************************************************************************
 * Summary:
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandlerDiagIf& esmHandlerDiagIf::getInstance()
{
    static esmHandlerDiagIf esmHandlerDiagIfInstance;    // PRQA S 2328 #RB_DEVIATION_PJ-W3_qac_2328

    return esmHandlerDiagIfInstance;
}

/***************************************************************************************
 * Summary:
 *   Get Switch firmware version from ur
 * Parameters:
 *   out: Firmware version string
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
std::string& esmHandlerDiagIf::GetSwitchFwVersion()    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    return CEsm::getInstance().mEsmUrIf->GetFwVersion();
}

/***************************************************************************************
 * Summary:
 *   Start switch firmware upgrade
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::StartSwitchFwUpdate(const char_t* fwPath)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    CEsm::getInstance().mEsmUrIf->triggerUr(fwPath);
}

/***************************************************************************************
 * Summary:
 *   Get switch firmware upgrade progress and status
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::SwitchFwUpdateState(FwUpdateState& state)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    urStatus fwstate = { 0, E_OK, false };

    fwstate = CEsm::getInstance().mEsmUrIf->GetUpdateState();

    switch (fwstate.code)
    {
        case E_OK:
            {
                if (fwstate.inProgress)
                {
                    state.state  = FwUpdateCode::IN_PROGRESS;
                }
                else 
                {
                    if (100 == fwstate.percentage)
                    {
                        state.state  = FwUpdateCode::COMPLETE_WAIT_FOR_REBOOT;
                    }
                    else
                    {
                        state.state  = FwUpdateCode::NORMAL;
                    }
                }
                break;
            }

        case ESM_UR_FILE_NOT_FOUND:
            {
                state.state  = FwUpdateCode::FW_FILE_NOT_FOUND;
                break;
            }

        case UR_FILE_OPERATION_ERROR:
            {
                state.state  = FwUpdateCode::FW_FILE_OPERATION_ERROR;
                break;
            }

        case UR_FILE_READ_ERROR:
            {
                state.state  = FwUpdateCode::FW_FILE_READ_ERROR;
                break;
            }

        case EN_ESM_FW_UPDATE_FILE_SIZE_ERROR:
            {
                state.state  = FwUpdateCode::FW_FILE_SIZE_ERROR;
                break;
            }

        default :
            {
                state.state  = FwUpdateCode::GENERIC_ERROR;
                break;
            }
    }

    state.percent = fwstate.percentage;
}

/***************************************************************************************
 * Summary:
 *   Get switch efuse status
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
EfuseStatus esmHandlerDiagIf::DiagIfGetSwitchEfuseStatus(void)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    if (EFUSE_FLASHED == CEsm::getInstance().mEsmEfuse->GetEfuseStatus())
    {
        return EfuseStatus::EFUSE;
    }
    else
    {
        return EfuseStatus::NONE_EFUSE;
    }
}
/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports link status,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 link status, byte2 -- port2 link status, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortLinkStatus(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_LINK_STATUS, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(static_cast<uint8_t>(EsmResult::FAIL));
        }
        
        delete [] buf;
        return;
    }
    
    // return all port link status
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports current sqi value,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * pkt: byte1 -- port1 sqi, byte2 -- port2 sqi, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortCurSqiValue(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_CUR_SQI, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(static_cast<uint8_t>(EsmResult::FAIL));
        }
        
        delete [] buf;
        return;
    }
    
    // return all port sqi
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports minimum sqi value,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 sqi, byte2 -- port2 sqi, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortMinSqiValue(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_MIN_SQI, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(0xFF);
        }
        
        delete [] buf;
        return;
    }
    
    // return all port sqi
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports polarity status,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 pol, byte2 -- port2 pol, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortPolarityStatus(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_POL_STATUS, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(static_cast<uint8_t>(EsmResult::FAIL));
        }
        
        delete [] buf;
        return;
    }
    
    // return all port polarity status
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports master/salve mode,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 mode, byte2 -- port2 mode, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortMode(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_MODE, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(static_cast<uint8_t>(EsmResult::FAIL));
        }
        
        delete [] buf;
        return;
    }
    
    // return all port polarity status
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Set ports master/salve mode,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 return code, byte2 -- port2 return code, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfSetPortMode(const vector_uint8_t& port, const vector_PortMode mode, vector_EsmResult& rsp)
{
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    //bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (port.size() != mode.size())
    {
        ESM_LOG_E() << "Para err port.size(" << port.size() << ") != mode.size(" << mode.size() << ")"; 
        delete [] buf;
        return;
    }

    // Get req packet
    GetReqPktHeader(SET_PORT_MODE, static_cast<uint16_t>(port.size() + mode.size()), buf);

    i = 0;
    j = 0;
    for (; i < static_cast<uint8_t>(port.size()); i++)
    {
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = port[i];
        j++;
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = static_cast<uint8_t>(mode[i]);
        j++;
    }
    
    SendMcuComPkt(buf, (static_cast<uint8_t>(ESM_MCU_COM_REQ_HEADER_LEN) + j));
    if (WaitForMcuReplay())
    {
        RcvMcuComReplyPkt(buf, &bufLen);
        if (bufLen < static_cast<int32_t>((ESM_MCU_COM_RSP_HEADER_LEN - 1) + static_cast<int32_t>(port.size())))
        {
            rsp.push_back(EsmResult::FAIL);
            delete [] buf;
            return;
        }
    }
    else
    {
        rsp.push_back(EsmResult::FAIL);
        delete [] buf;
        return;
    }

    i = 0;
    j = 0;
    for (; i < port.size(); i++)
    {
        if (static_cast<uint8_t>(EsmResult::SUCCESS) == buf[(ESM_MCU_COM_RSP_HEADER_LEN - 1) + i])
        {
            rsp.push_back(EsmResult::SUCCESS);
        }
        else
        {
            rsp.push_back(EsmResult::FAIL);
        }
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get ports speed,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 speed, byte2 -- port2 speed, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortSpeed(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_SPEED, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < static_cast<uint8_t>(port.size()); i++)
        {
            rsp.push_back(static_cast<uint8_t>(EsmResult::FAIL));
        }

        delete [] buf;
        return;
    }
    
    // return all port speed
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Set ports speed,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 return code, byte2 -- port2 return code, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfSetPortSpeed(const vector_uint8_t& port, const vector_PortSpeed speed, vector_EsmResult& rsp)
{
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    //bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (port.size() != speed.size())
    {
        ESM_LOG_E() << "Para err port.size(" << port.size() << ") != speed.size(" << speed.size() << ")"; 
        delete [] buf;
        return;
    }

    // Get req packet
    GetReqPktHeader(SET_PORT_SPEED, static_cast<uint16_t>(port.size() + speed.size()), buf);

    i = 0;
    j = 0;
    for (; i < static_cast<uint8_t>(port.size()); i++)
    {
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = port[i];
        j++;
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = static_cast<uint8_t>(speed[i]);
        j++;
    }
    
    SendMcuComPkt(static_cast<uint8_t *>(buf), (static_cast<uint8_t>(ESM_MCU_COM_REQ_HEADER_LEN) + j));
    if (WaitForMcuReplay())
    {
        RcvMcuComReplyPkt(buf, &bufLen);
        if (bufLen < static_cast<int32_t>((ESM_MCU_COM_RSP_HEADER_LEN - 1) + static_cast<int32_t>(port.size())))
        {
            rsp.push_back(EsmResult::FAIL);
            delete [] buf;
            return;
        }
    }
    else
    {
        rsp.push_back(EsmResult::FAIL);
        delete [] buf;
        return;
    }

    i = 0;
    for (; i < port.size(); i++)
    {
        rsp.push_back(static_cast<EsmResult>(buf[(ESM_MCU_COM_RSP_HEADER_LEN - 1) + i]));
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get all port test mode,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 test mode, byte2 -- port2 test mode, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortTestMode(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_TEST_MODE, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size()))))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(0xFF);
        }
        delete [] buf;
        return;
    }
    
    // return all port test mode
    for (i = 0; i < port.size(); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Set all port test mode,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 return code, byte2 -- port2 return code, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfSetPortTestMode(const vector_uint8_t& port, const vector_uint8_t testMode, vector_EsmResult& rsp)
{
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (port.size() != testMode.size())
    {
        ESM_LOG_E() << "Para err port.size(" << port.size() << ") != testMode.size(" << testMode.size() << ")"; 
        delete [] buf;
        return;
    }

    // Get req packet
    GetReqPktHeader(SET_PORT_TEST_MODE, static_cast<uint16_t>(port.size() + testMode.size()), buf);

    i = 0;
    j = 0;
    for (; i < port.size(); i++)
    {
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = port[i];
        j++;
        buf[ESM_MCU_COM_REQ_HEADER_LEN + j] = testMode[i];
        j++;
    }
    
    SendMcuComPkt(buf, (static_cast<uint8_t>(ESM_MCU_COM_REQ_HEADER_LEN) + j));
    if (WaitForMcuReplay())
    {
        RcvMcuComReplyPkt(buf, &bufLen);
        if (bufLen < static_cast<int32_t>((ESM_MCU_COM_RSP_HEADER_LEN - 1) + static_cast<int32_t>(port.size())))
        {
            rsp.push_back(EsmResult::FAIL);
            ESM_LOG_E() << "DiagIfSetPortTestMode ret len(" << bufLen << ") err";
            delete [] buf;
            return;
        }
    }
    else
    {
        rsp.push_back(EsmResult::FAIL);
        delete [] buf;
        return;
    }

    i = 0;
    for (; i < port.size(); i++)
    {
        rsp.push_back(static_cast<EsmResult>(buf[(ESM_MCU_COM_RSP_HEADER_LEN - 1) + i]));
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get all port line status(open/short),  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 line status, byte2 -- port2 line status, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortLineStatus(const vector_uint8_t& port, vector_uint8_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_LINE_STATUS, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>((ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size())))))
    {
        for (i = 0; i < static_cast<uint8_t>(port.size()); i++)
        {
            rsp.push_back(0xFF);
        }
        delete [] buf;
        return;
    }
    
    // return all port test mode
    for (i = 0; i < static_cast<uint8_t>(port.size()); i++)
    {
        rsp.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i]);
    }

    delete [] buf;
}


/***************************************************************************************
 * Summary:
 *   Diagnostic interface, Get port drop packet number,  
 *   port1 ~ port7 from master MCU, port8 from master SoC
 * Parameters:
 *   
 * Returns:
 * rsp: byte1 -- port1 drop pkt, byte2 -- port2 drop pkt, ...... 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortDropPktNum(const vector_uint8_t& port, vector_uint32_t& rsp)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    uint32_t temp = 0;
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(GET_PORT_DROP_PKT_NUM, port, buf, &bufLen);
    if ((!ret) || (bufLen < static_cast<int32_t>(ESM_MCU_COM_RSP_HEADER_LEN + static_cast<int32_t>(port.size())*4)))
    {
        for (i = 0; i < port.size(); i++)
        {
            rsp.push_back(0xFF);
        }
        delete [] buf;
        return;
    }
    
    // return all port test mode
    for (i = 0; i < port.size(); i++)
    {
        temp  = buf[ESM_MCU_COM_RSP_HEADER_LEN + i*4];
        temp  = (temp << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + i*4 + 1];
        temp  = (temp << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + i*4 + 2];
        temp  = (temp << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + i*4 + 3];
        rsp.push_back(temp);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Private Protocol Packet Interface, Get req packet header
 * Parameters:
 *   msgId: IN, message id(EsmMcuComCmdId)
 *   paraLen: IN, The length of the parameter field
 *   pktBuf: OUT, Req packet header
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::GetReqPktHeader(uint16_t msgId, uint16_t paraLen, uint8_t *pktBuf)    /* PRQA S 4212,1724 #RB_DEVIATION_PJ-W3_qac_4212 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static uint16_t reqId = 0;

    reqId++;

    pktBuf[0] = static_cast<uint8_t>(MSG_REQ);
    pktBuf[1] = static_cast<uint8_t>(msgId >> 8);
    pktBuf[2] = static_cast<uint8_t>(msgId & 0xFF);
    pktBuf[3] = static_cast<uint8_t>((paraLen + 2) >> 8);    // "2" is the length of Req ID
    pktBuf[4] = static_cast<uint8_t>((paraLen + 2) & 0xFF);

    pktBuf[5] = static_cast<uint8_t>(reqId >> 8);
    pktBuf[6] = static_cast<uint8_t>(reqId & 0xFF);
}

/***************************************************************************************
 * Summary:
 *   Private Protocol Packet Interface, send packet to master MCU
 * Parameters:
 *   pkt: IN, packet buf
 *   pktLen: IN, packet len
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::SendMcuComPkt(uint8_t *pkt, uint32_t pktLen)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    struct sockaddr_in toAddr;
    std::array<char_t, 1000> pktLog = { 0 }; 
    uint32_t i = 0;

    if (mcuComSocketId < 0)
    {
        ESM_LOG_E() << "Mcu com socket invalid!";
        return;
    }

    toAddr.sin_family = AF_INET;
    toAddr.sin_addr.s_addr = inet_addr(ESM_MCU_COM_REMOTE_IP);
    toAddr.sin_port   = htons(ESM_MCU_COM_REMOTE_PORT);   // PRQA S 3080 #RB_DEVIATION_PJ-W3_qac_3080
    
    static_cast<void>(sendto(mcuComSocketId, pkt, pktLen, 0, reinterpret_cast<const struct sockaddr*>(&toAddr), sizeof(toAddr)));

    pktLog.fill('\0');
    static_cast<void>(snprintf(pktLog.data(), 1000, "ESM socket send(%d): ", pktLen));
    for (i = 0; i < pktLen; i++)
    {
        static_cast<void>(snprintf((pktLog.data() + strlen(pktLog.data())), (1000 - strlen(pktLog.data())), "0x%x ", pkt[i]));
    }

    ESM_LOG_I() << pktLog.data();
}

/***************************************************************************************
 * Summary:
 *   Private Protocol Packet Interface, Waiting for MCU reply packet.
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
bool esmHandlerDiagIf::WaitForMcuReplay()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    fd_set         rdset;
    struct timeval waitTimeout = { 0, 0 };
    int32_t        ret = 0;

    FD_ZERO(&rdset);   // PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017
    static_cast<void>(FD_SET(mcuComSocketId, &rdset));  /* PRQA S 2427,3133,3144,5003 #RB_DEVIATION_PJ-W3_qac_2427 #RB_DEVIATION_PJ-W3_qac_3133 #RB_DEVIATION_PJ-W3_qac_3144 #RB_DEVIATION_PJ-W3_certcppcm_5003 */

    waitTimeout.tv_sec   = ESM_WAIT_FOR_MCU_REPLY_TIMEOUT/1000000;
    waitTimeout.tv_usec  = ESM_WAIT_FOR_MCU_REPLY_TIMEOUT;

    ret = select(mcuComSocketId+1, &rdset, static_cast<fd_set *>(0), static_cast<fd_set *>(0),static_cast<struct timeval *>(&waitTimeout));
    if (ret > 0)
    {
        return true;
    }
    else
    {
        ESM_LOG_E() << "Wait for MCU pkt fail: " << ret;
        return false;
    }
}

/***************************************************************************************
 * Summary:
 *   Private Protocol Packet Interface, Rcv MCU reply packet.
 * Parameters:
 *   buf: OUT, replay packet buffer
 *   bufLen: INOUT, buffer len/rcv packet len
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::RcvMcuComReplyPkt(uint8_t *const buf, int32_t *const bufLen) const    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    ssize_t recvLen = 0;
    int32_t i = 0;
    struct sockaddr_in reAddr;
    socklen_t lenAddr = sizeof(reAddr);
    std::array<char_t, 1000> pktLog = { 0 }; 

    if (mcuComSocketId < 0)
    {
        *bufLen  = -1;
        ESM_LOG_E() << "Mcu com socket invalid!";
        return;
    }

    if ((nullptr == buf) || (nullptr == bufLen))
    {
        ESM_LOG_E() << "Parameter in null!!!";
        return;
    }

    recvLen = recvfrom(mcuComSocketId, buf, *bufLen, 0, reinterpret_cast<struct sockaddr*>(&reAddr), &lenAddr);   // PRQA S 4126 #RB_DEVIATION_PJ-W3_qac_4126
    *bufLen  = static_cast<int32_t>(recvLen);

    pktLog.fill('\0');
    static_cast<void>(snprintf(pktLog.data(), pktLog.max_size(), "ESM socket rcv(%d): ", *bufLen));
    for (i = 0; i < static_cast<int32_t>(recvLen); i++)
    {
        static_cast<void>(snprintf((pktLog.data() + strlen(pktLog.data())), (1000 - strlen(pktLog.data())), "0x%x ", buf[i]));
    }

    ESM_LOG_I() << pktLog.data();
}

/***************************************************************************************
 * Summary:
 *   Private Protocol Packet Interface, Send req and rcv reply
 * Parameters:
 *   buf: OUT, replay packet buffer
 *   bufLen: INOUT, buffer len/rcv packet len
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
bool esmHandlerDiagIf::ReqDiagInfoFromMcu(EsmMcuComCmdId cmdId, const vector_uint8_t& parameter, uint8_t *rspBuf, int32_t *bufLen)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    uint8_t i = 0;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return false;
    }

    if ((nullptr == rspBuf) || (nullptr == bufLen))
    {
        ESM_LOG_E() << "Parameter in null!!!";
        return false;
    }

    // Get req packet
    GetReqPktHeader(cmdId, static_cast<uint16_t>(parameter.size()), buf);
    for (i = 0; i < parameter.size(); i++)
    {
        buf[ESM_MCU_COM_REQ_HEADER_LEN + i] = parameter[i];
    }

    SendMcuComPkt(buf, (static_cast<uint8_t>(ESM_MCU_COM_REQ_HEADER_LEN) + i));
    if (WaitForMcuReplay())
    {
        RcvMcuComReplyPkt(rspBuf, bufLen);
        if (*bufLen < ESM_MCU_COM_RSP_HEADER_LEN)
        {
            delete [] buf;
            return false;
        }
    }
    else
    {
        delete [] buf;
        return false;
    }

    delete [] buf;

    return true;
}

/***************************************************************************************
 * Summary:
 *   Start tcpdump on the specified interface 
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
#define SYSTEM_LOG_DIR                "/log/BSW"
#define ESM_TCPDUMP_LOG_DIR           "/log/BSW/EthTcpdump"
void esmHandlerDiagIf::DiagIfEnableTcpdump(const TcpdumpDstPort dumpPort, const uint16_t time)   // PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212
{
    int32_t ret = 0;
    // FILE*          f = nullptr;

    if (0 == time)
    {
        return;
    }

    if (TcpdumpInfo.time > 0)
    {
        ESM_LOG_W() << "Tcpdump in running.";
        return;
    }

    ret = access(SYSTEM_LOG_DIR, F_OK);
    if (ret != 0)
    {
        ESM_LOG_E() << "Dir " << SYSTEM_LOG_DIR << " not exist!!!";
        return;
    }

    // Create tcpdump log directory
    if (access(ESM_TCPDUMP_LOG_DIR, F_OK) != 0)
    {
        ret = mkdir(ESM_TCPDUMP_LOG_DIR, S_IRWXU|S_IRWXG|S_IRWXO);    // PRQA S 3600 #RB_DEVIATION_PJ-W3_qac_3600
        if (ret != 0)
        {
            perror("mkdir");
            ESM_LOG_E() << "Dir EthTcpdump create Fail!!!";
            return;
        }
    }

    TcpdumpInfo.dumpPort  = dumpPort;
    TcpdumpInfo.time      = time;
    TcpdumpInfo.start     = true;
}

/***************************************************************************************
 * Summary:
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::TcpdumpManageCycTask(void)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static uint16_t timer = 0;
    FILE *fp = nullptr;

    if (TcpdumpInfo.start)
    {
        TcpdumpInfo.start = false;

        switch (TcpdumpInfo.dumpPort)
        {

            case TcpdumpDstPort::PORT_ETH_0:
                {
                    fp = popen("tcpdump -i eth0 -C 10 -W 10 -w /log/BSW/EthTcpdump/esm.pcap &", "r");   // PRQA S 5031
                    if (nullptr == fp)
                    {
                        ESM_LOG_E() << "Failed to execute tcpdump!";
                    }
                    break;
                }

            case TcpdumpDstPort::PORT_ETH_1:
                {
                    fp = popen("tcpdump -i eth1 -C 10 -W 10 -w /log/BSW/EthTcpdump/esm.pcap &", "r");   // PRQA S 5031
                    if (nullptr == fp)
                    {
                        ESM_LOG_E() << "Failed to execute tcpdump!";
                    }
                    break;
                }

            default :
                {
                    TcpdumpInfo.time      = 0;
                    ESM_LOG_E() << "Tcpdump invalid dump port!";
                    return;
                }
        }
    }
    else if (TcpdumpInfo.time > 0)
    {
        timer++;
        if (TcpdumpInfo.time <= timer/10)
        {
            fp = popen("kill -9  $(pidof tcpdump)", "r");   // PRQA S 5031
            if (nullptr == fp)
            {
                ESM_LOG_E() << "Failed to kill tcpdump!";
            }
            TcpdumpInfo.time = 0;
            timer            = 0;
            ESM_LOG_I() << "Tcpdump timeout!";
        }
    }
    else  // QAC 4070
    {

    }

    if (nullptr != fp)
    {
        std::ignore = pclose(fp);
    }
}

/***************************************************************************************
 * Summary:
 *   Stop tcpdump
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfDisableTcpDump(void)  // PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212
{
    TcpdumpInfo.time  = 1;
    ESM_LOG_I() << "Tcpdump stop";
}

/***************************************************************************************
 * Summary:
 *   Enable switch port mirror
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
static vector_uint8_t MirrorPortInfo;   // PRQA S 2300 #RB_DEVIATION_PJ-W3_qac_2300
void esmHandlerDiagIf::DiagIfEnableSwitchPortMirror(const uint8_t dstPort, const uint16_t srcPortMask, const uint16_t time)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (0 == time)
    {
        ESM_LOG_E() << "Time was set to 0, not execute Port Mirror!";
        delete [] buf;
        return;
    }

    if (!MirrorPortInfo.empty())
    {
        DiagIfDisableSwitchPortMirror();
        ESM_LOG_W() << "Disable current switch port mirror!\n";
    }
    
    MirrorPortInfo.push_back(dstPort);
    for (i = 0; i < sizeof(srcPortMask)*8; i++)
    {
        if ((srcPortMask & (0x0001u << i)) != 0)
        {
            MirrorPortInfo.push_back(static_cast<uint8_t>(i+1u));
        }
    }
    
    // send req and rcv replay
    // PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qac_4126
    ret = ReqDiagInfoFromMcu(ENABLE_SWITCH_PORT_MIRROR, MirrorPortInfo, buf, &bufLen);
    if ((!ret) || (buf[ESM_MCU_COM_RSP_HEADER_LEN - 1] != static_cast<uint8_t>(EsmResult::SUCCESS)))
    {
        ESM_LOG_E() << "Enable switch port mirror Fail!\n";
        MirrorPortInfo.clear();
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Disable switch port mirror
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfDisableSwitchPortMirror(void)
{
    // uint8_t i;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;
    
    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (MirrorPortInfo.empty())
    {
        ESM_LOG_W() << "Switch port mirror not enabled!\n";
        delete [] buf;
        return;
    }

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(DISABLE_SWITCH_PORT_MIRROR, MirrorPortInfo, buf, &bufLen);
    if ((!ret) || (buf[ESM_MCU_COM_RSP_HEADER_LEN - 1] != static_cast<uint8_t>(EsmResult::SUCCESS)))
    {
        ESM_LOG_E() << "Disable switch port mirror Fail!\n";
    }
    MirrorPortInfo.clear();

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Get MIB statistics
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetPortMibStatistics(const uint8_t port, vector_uint32_t& mib)   // PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212
{
    uint8_t *const req = new uint8_t[2];

    if (nullptr == req)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    req[0] = 1;
    req[1] = port;
    std::ignore = CEsmServer::getInstance()->mEsmDiag->getSwitchMIBInfo(req);

    std::ignore = mib.insert(mib.cend(), CEsmServer::getInstance()->mEsmDiag->mDiagData.begin(), CEsmServer::getInstance()->mEsmDiag->mDiagData.end());

    ESM_LOG_I() << "MIB read vector size" << mib.size();
    delete[] req;
}


/***************************************************************************************
 * Summary:
 *   Get switch ATU
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfGetSwitchATU(vector_SwitchATU& atu)   // PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212
{
    struct SwitchATU tmp = { 0, {0} };
    bool             ret = false;
    uint32_t         i   = 0;
    EsmDiagData      &atuVector  = CEsmServer::getInstance()->mEsmDiag->mDiagData;

    ret   = CEsmServer::getInstance()->mEsmDiag->getSwitchATUTable();

    if (!ret)
    {
        ESM_LOG_E() << "Switch ATU read fail!";
        return;
    }

    for (i = 0; i < atuVector.size(); i++)
    {
        tmp.port       = static_cast<uint8_t>(atuVector[i] >> 48);
        tmp.macAddr[0] = static_cast<uint8_t>(atuVector[i] >> 40);
        tmp.macAddr[1] = static_cast<uint8_t>(atuVector[i] >> 32);
        tmp.macAddr[2] = static_cast<uint8_t>(atuVector[i] >> 24);
        tmp.macAddr[3] = static_cast<uint8_t>(atuVector[i] >> 16);
        tmp.macAddr[4] = static_cast<uint8_t>(atuVector[i] >> 8);
        tmp.macAddr[5] = static_cast<uint8_t>(atuVector[i]);

        atu.push_back(tmp);
    }
}

/***************************************************************************************
 * Summary:
 *   Read switch register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
uint32_t esmHandlerDiagIf::DiagIfReadSwitchReg(const uint8_t port, const uint16_t regAddr)
{
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;
    vector_uint8_t para;
    uint32_t regVal = 0;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return 0xFFFFFFFFu;
    }

    para.push_back(port);
    para.push_back(static_cast<uint8_t>((regAddr >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regAddr & 0xFF));

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(READ_SWITCH_REG, para, buf, &bufLen);
    if ((!ret) || (bufLen < (ESM_MCU_COM_RSP_HEADER_LEN + 4)))
    {
        delete [] buf;
        return 0xFFFFFFFFu;
    }
    
    regVal  = buf[ESM_MCU_COM_RSP_HEADER_LEN];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 1];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 2];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 3];

    delete [] buf;

    return regVal;
}

/***************************************************************************************
 * Summary:
 *   Write switch register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
EsmResult esmHandlerDiagIf::DiagIfWriteSwitchReg(const uint8_t port, const uint16_t regAddr, const uint32_t regVal)
{
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;
    vector_uint8_t para;
    EsmResult result = EsmResult::SUCCESS;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return EsmResult::FAIL;
    }

    para.push_back(port);
    para.push_back(static_cast<uint8_t>((regAddr >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regAddr & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 24) & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 16) & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regVal & 0xFF));

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(WRITE_SWITCH_REG, para, buf, &bufLen);
    if ((!ret) || (bufLen < ESM_MCU_COM_RSP_HEADER_LEN))
    {
        delete [] buf;
        return EsmResult::FAIL;
    }

    result    = static_cast<EsmResult>(buf[ESM_MCU_COM_RSP_HEADER_LEN - 1]);
    delete [] buf;

    return result;
}

/***************************************************************************************
 * Summary:
 *   Read PHY register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
uint32_t esmHandlerDiagIf::DiagIfReadPhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr)
{
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;
    vector_uint8_t para;
    uint32_t regVal = 0;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return 0xFFFFFFFFu;
    }

    para.push_back(port);
    para.push_back(devAddr);
    para.push_back(static_cast<uint8_t>((regAddr >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regAddr & 0xFF));

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(READ_PHY_REG, para, buf, &bufLen);
    if ((!ret) || (bufLen < (ESM_MCU_COM_RSP_HEADER_LEN + 4)))
    {
        delete [] buf;
        return 0xFFFFFFFFu;
    }
    
    regVal  = buf[ESM_MCU_COM_RSP_HEADER_LEN];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 1];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 2];
    regVal  = (regVal << 8) | buf[ESM_MCU_COM_RSP_HEADER_LEN + 3];

    delete [] buf;

    return regVal;
}

/***************************************************************************************
 * Summary:
 *   Write PHY register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
EsmResult esmHandlerDiagIf::DiagIfWritePhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr, const uint32_t regVal)
{
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;
    vector_uint8_t para;
    EsmResult    result =  EsmResult::SUCCESS;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return EsmResult::FAIL;
    }

    para.push_back(port);
    para.push_back(devAddr);
    para.push_back(static_cast<uint8_t>((regAddr >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regAddr & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 24) & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 16) & 0xFF));
    para.push_back(static_cast<uint8_t>((regVal >> 8) & 0xFF));
    para.push_back(static_cast<uint8_t>(regVal & 0xFF));

    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(WRITE_PHY_REG, para, buf, &bufLen);
    if ((!ret) || (bufLen < ESM_MCU_COM_RSP_HEADER_LEN))
    {
        delete [] buf;
        return EsmResult::FAIL;
    }

    result   = static_cast<EsmResult>(buf[ESM_MCU_COM_RSP_HEADER_LEN - 1]);
    delete [] buf;

    return result;
}

/***************************************************************************************
 * Summary:
 *   Read port frame lose rate
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfReadPortFramLoseRate(const vector_uint8_t port, vector_uint8_t& rate)
{
    uint8_t i = 0;
    uint8_t *const buf = new uint8_t[DIAG_COM_BUF_LEN]();
    int32_t bufLen  = DIAG_COM_BUF_LEN;
    bool    ret = true;

    if (nullptr == buf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    if (0 == static_cast<uint8_t>(port.size()))
    {
        ESM_LOG_E() << "Port list null";
        delete [] buf;
        return;
    }
    // send req and rcv replay
    ret = ReqDiagInfoFromMcu(READ_FRAME_LOSE_RATE, port, buf, &bufLen);
    if (!ret)
    {
        for (i = 0; i < static_cast<uint8_t>(port.size()); i++)
        {
            rate.push_back(0);
            rate.push_back(0);
        }

        delete [] buf;
        return;
    }
    
    // return all port frame lose rate
    for (i = 0; i < port.size(); i++)
    {
        rate.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i*2]);
        rate.push_back(buf[ESM_MCU_COM_RSP_HEADER_LEN + i*2 + 1]);
    }

    delete [] buf;
}

/***************************************************************************************
 * Summary:
 *   Eth wildcard command
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandlerDiagIf::DiagIfEthWildcardCmd(const std::string& req, std::string& rsp)
{
    char_t        *const rspBuf = new char_t[4000]();
    uint32_t       i = 0;
    int32_t        rspLen  = 4000;
    bool           ret = true;
    const std::string cmdStr  = req.substr(4);
    vector_uint8_t para;    // PRQA S 4117 #RB_DEVIATION_PJ-W3_qac_4117

    if (nullptr == rspBuf)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return;
    }

    static_cast<void>(memset(static_cast<void *>(rspBuf), 0, 4000));   // PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017

    if (0 == req.compare(0,3,"mcu"))
    {
        para.assign(cmdStr.begin(), cmdStr.end());
        ret = ReqDiagInfoFromMcu(WILDCARD_CMD, para, reinterpret_cast<uint8_t *>(rspBuf), &rspLen);
        if (!ret)
        {
            rsp = "Cmd ret error\n";
            delete [] rspBuf;
            return;
        }

        const uint32_t len = static_cast<uint32_t>(rspLen) <= static_cast<uint32_t>(rsp.length()) ? static_cast<uint32_t>(rspLen) : static_cast<uint32_t>(rsp.length());
        for (i = 0; i < len; i++)
        {
            rsp[i] = rspBuf[i];
        }
    }
    else if (0 == req.compare(0,3,"soc"))
    {
        FILE *stream = nullptr;

        stream = popen(cmdStr.c_str(), "r" );
        static_cast<void>(memset(static_cast<void *>(rspBuf), 0, 4000));   // PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017
        rspLen = static_cast<int32_t>(fread(static_cast<void *>(rspBuf), sizeof(char_t), static_cast<size_t>(rspLen), stream));
        static_cast<void>(pclose(stream)); 
        if (rspLen > 0)
        {
            rsp = rspBuf;
        }
    }
    else
    {

    }

    delete [] rspBuf;
}

/***************************************************************************************
 * Summary:
 *   Tcpdump timer
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void *esmHandlerDiagIf::TickCycTimerThread(void *arg)
{
    if (arg != nullptr)
    {
        ESM_LOG_W() << "Just for compile warning!!!";
    }
#ifndef UNITTEST
    while (true)
    {
    	TcpdumpManageCycTask();
        NetworkMonitor();
        usleep(100000);
    }
#endif
    return nullptr;
}

/***************************************************************************************
 * Summary:
 *   Network monitor
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
#define ESM_ETH_POWER_ON_MONITOR_TIMEOUT       200    // unit: 100ms
#define ESM_SWITCH_KEEPALIVE_TIMEOUT           100    // unit: 100ms
#define ESM_PING_MONITOR_CYCLE                 100    // unit: 100ms
void esmHandlerDiagIf::NetworkMonitor(void)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static uint32_t monitorTimer  = 0;
    //static uint32_t switchKeepaliveTimer  = 0;
    int32_t         cmdRet = 0;
    FILE           *fp     = nullptr;
    //ssize_t         recvLen;
    //struct sockaddr_in reAddr;
    //socklen_t lenAddr = sizeof(reAddr);
    //uint8_t buf[100];
    //int32_t bufLen = sizeof(buf);

    monitorTimer++;
    if (0 == (monitorTimer%ESM_PING_MONITOR_CYCLE))    // 10s
    {
        cmdRet = esmShellCmdPing::getInstance().EsmShell_ping("10.43.0.147");
        if (cmdRet != 0)
        {
            ESM_LOG_E() << "R core ping fail";
        }
    }

    if (ESM_ETH_POWER_ON_MONITOR_TIMEOUT == monitorTimer)    // 20s
    {
        if (0 == access(ETH_MONITOR_PATH, F_OK))
        {
            fp = popen(ETH_MONITOR_OPEN, "r");
            if (nullptr == fp)
            {
                ESM_LOG_E() << "Failed to execute EthMonitor!";
            }
            std::ignore = pclose(fp);
        }
    }

    /*if (swKeepAliveSocketId > 0)
    {
        recvLen = recvfrom(swKeepAliveSocketId, buf, bufLen, 0, (struct sockaddr*)&reAddr, &lenAddr);
        if (recvLen > 0)
        {
            switchKeepaliveTimer = 0;
        }
        else
        {
            switchKeepaliveTimer++;
            if (switchKeepaliveTimer > ESM_SWITCH_KEEPALIVE_TIMEOUT)
            {
                switchKeepaliveTimer = 0;
                ESM_LOG_E() << "Switch keepalive timeout!!!";
            }
        }
    }*/
}

/************************************************************************************************
 *                                        End Of File
*************************************************************************************************/
