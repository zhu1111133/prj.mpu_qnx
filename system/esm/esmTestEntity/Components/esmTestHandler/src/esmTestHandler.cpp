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

#include <unistd.h>
#include <cstdio>    /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <string>
#include <thread>
#include <algorithm>
#include <map>
#include <iomanip>
#include <bitset>
#include "esmTestHandler.h"

using namespace std;        /* PRQA S 2519 #RB_DEVIATION_PJ-W3_qac_2519 */
using localEsm::esmTestHandler;
using localEsm::EsmRegInfo;
using localEsm::EsmToolPara;
using localEsm::char_t;

#define REQ_ALL_PORTS            0
#define SWITCH_PHY_NUM           7
#define TOTAL_PHY_NUM            5
#define TOTAL_SWITCH_PORT_NUM    9
#define TOTAL_ECU_PORT_NUM       7
#define TCPDUMP_PORT_NUM         1

static const vector_uint8_t AllPhyList { 1, 2, 3, 4, 20 };
static const vector_uint8_t AllECUList { 1, 2, 3, 4, 5, 6, 7, 20 };
static const vector_uint8_t SwitchPortNum { 1, 2, 3, 4, 5, 6, 7, 8, 9, 0x1B, 0x1C, 0x1F};

/***************************************************************************************
 * Summary:Constructor
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmTestHandler::esmTestHandler()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    :m_esmProxy(nullptr)
{
    m_findInterface = findAndSubscribeToEsmInterface();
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
esmTestHandler& esmTestHandler::getInstance()
{
    static esmTestHandler esmTestHandlerInstance;
    
    return esmTestHandlerInstance;
}

void esmTestHandler::printVector(int32_t i)
{
    cout << i << " ";
    return;
}

void esmTestHandler::parseVectorResult(const vector_uint8_t& v_info, const vector_uint8_t& port)    /* PRQA S 4212,1724 #RB_DEVIATION_PJ-W3_qac_4212 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    uint32_t i = 0;

    if((v_info.empty()) || (v_info.size() != port.size()))
    {
        cout << "[Exe_esmTest] return an empty string or incorrect number of results.\n";
        return;
    }
    for (uint8_t it : port)
    {
        cout << "[Exe_esmTest] Phy " << static_cast<uint32_t>(it) << "'s values is: " << static_cast<uint32_t>(v_info[i]) << "\n";
        i++;
    }

    return;
}

const vector_uint8_t esmTestHandler::createPortVector(uint8_t portNum)    /* PRQA S 4212,1724 #RB_DEVIATION_PJ-W3_qac_4212 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    if (portNum == REQ_ALL_PORTS)
    {
        return AllPhyList;
    }
    const vector_uint8_t port(1, portNum);
    return port;
}

void esmTestHandler::reqDiag(uint8_t cmdId, uint8_t portNum, uint64_t value)
{
    if (m_findInterface == false)
    {
        cout << "[Exe_esmTest]: reqDiag() can not find service : EsmInterface.\n";
        return;
    }
    switch (cmdId)
    {
        case GET_PHY_LINK_STATUS:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortLinkStatus(port);
            const vector_uint8_t v_info = res.get().status;
            cout << "[Exe_esmTest] GET_PHY_LINK_STATUS:\n";
            parseVectorResult(v_info, port);
            cout << "(NOTE::0 LINK_DOWN; 1 LINK_UP; 2 LINK_PORT_ERR)\n";
            break;
        }
        case GET_PHY_CUR_SQI_VALUE:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortCurSqiValue(port);
            const vector_uint8_t v_info = res.get().sqi;
            cout << "[Exe_esmTest] GET_PHY_CUR_SQI_VALUE:\n";
            parseVectorResult(v_info, port);
            cout << "\n";
            break;
        }
        case GET_PHY_MIN_SQI_VALUE:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortMinSqiValue(port);
            const vector_uint8_t v_info = res.get().sqi;
            cout << "[Exe_esmTest] GET_PHY_MIN_SQI_VALUE:\n";
            parseVectorResult(v_info, port);
            cout << "\n";
            break;
        }
        case GET_PHY_POLAR_STATUS:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortPolarityStatus(port);
            const vector_uint8_t v_info = res.get().status;
            cout << "[Exe_esmTest] GET_PHY_POLAR_STATUS:\n";
            parseVectorResult(v_info, port);
            cout << "(NOTE::0 POL_CORRECT; 1 POL_OPPOSITE; 2 POL_PORT_ERR)\n";
            break;
        }
        case GET_PHY_MODE:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortMode(port);
            const vector_uint8_t v_info = res.get().mode;
            cout << "[Exe_esmTest] GET_PHY_MODE:\n";
            parseVectorResult(v_info, port);
            cout << "(NOTE::0 MODE_SLAVE; 1 MODE_MASTER; 2 MODE_PORT_ERR)\n";
            break;
        }
        case GET_PHY_SPEED:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortSpeed(port);
            const vector_uint8_t v_info = res.get().speed;
            cout << "[Exe_esmTest] GET_PHY_SPEED:\n";
            parseVectorResult(v_info, port);
            cout << "(NOTE::0 SPEED_10M; 1 SPEED_100M; 2 SPEED_1G; 3 SPEED_10G; 4 SPEED_PORT_ERR)\n";
            break;
        }
        case GET_PHY_TEST_MODE:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortTestMode(port);
            const vector_uint8_t v_info = res.get().mode;
            cout << "[Exe_esmTest] GET_PHY_TEST_MODE:\n";
            parseVectorResult(v_info, port);
            cout << "\n";
            break;
        }
        case GET_PHY_LINE_STATUS:
        {
            const vector_uint8_t port = createPortVector(portNum);
            auto res = m_esmProxy->GetPortLineStatus(port);
            const vector_uint8_t v_info = res.get().status;
            cout << "[Exe_esmTest] GET_PHY_LINE_STATUS:\n";
            parseVectorResult(v_info, port);
            cout << "(NOTE::0 LINE_STATUS_ACCESS; 1 LINE_STATUS_SHORT; 2 LINE_STATUS_OPEN)\n";
            break;
        }
        case GET_PHY_ID:
        case GET_PHY_TEMPERATURE:
        {
            //TODO
            break;
        }
        case GET_SWITCH_FW_VER:
        {
            auto res = m_esmProxy->GetEsmSwitchFwVersion();
            cout << "Switch Firmware Version is: " << res.get().switchFwVer << ".\n";
            break;
        }
        case GET_SWITCH_EHSM_STATUS:
        {
            auto res = m_esmProxy->GetSwitchEfuseStatus();
            cout << "Switch eHSM Status is: " << ((EfuseStatus::NONE_EFUSE == res.get().status) ? "NONE_eHSM":"eHSM")  << ".\n";
            break;
        }
        case GET_SWITCH_ATU_TABLE:
        {
            auto res = m_esmProxy->GetSwitchATU();
            vector_SwitchATU v_info = res.get().atu;
            if(v_info.empty())
            {
                cout << "[Exe_esmTest] GET_SWITCH_ATU return an empty string.\n";
                break;
            }
            sort(v_info.begin(), v_info.end(), [](const SwitchATU &i, const SwitchATU &j) -> bool {return (i.port < j.port);});   // PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724
            for (int32_t i = 0; i < static_cast<int32_t>(v_info.size()); i++)
            {
                cout << "MAC Addr: " << setw(2) << setfill('0') << hex << static_cast<int32_t>(v_info[i].macAddr[0]);
                cout << ":" << setw(2) << setfill('0') << static_cast<int32_t>(v_info[i].macAddr[1]) << ":" << static_cast<int32_t>(v_info[i].macAddr[2]);
                cout << ":" << setw(2) << setfill('0') << static_cast<int32_t>(v_info[i].macAddr[3]) << ":" << static_cast<int32_t>(v_info[i].macAddr[4]);
                cout << ":" << setw(2) << setfill('0') << static_cast<int32_t>(v_info[i].macAddr[5]) ;
                cout << dec << ", Port " << static_cast<int32_t>(v_info[i].port) << "\n";
            }
            break;
        }
        case GET_SWITCH_MIB_STATISTICS: //Need to adjust per MIB contents
        {
            std::map <uint8_t, std::string> Counter = {
                { 0, "InUnicast" }, { 1, "InBroadcasts" }, { 2, "InMulticasts" },
                { 3, "InPause" }, { 4, "InUndersize" },  { 5, "InFragments" },
                { 6, "InOversize" }, { 7, "InJabber" }, { 8, "InRxErr" },
                { 9, "InFCSErr" }, { 10, "InDiscards" }, { 11, "InFiltered" },
                { 12, "OutUnicast" }, { 13, "OutBroadcasts" }, { 14, "OutMulticasts" },
                { 15, "OutPause" }, { 16, "OutFCSErr" }, { 17, "OutOctetsLo" },
                { 18, "OutOctetsHi" }
            };

            vector_uint8_t::const_iterator it = find(AllECUList.begin(), AllECUList.end(), portNum);
            if (it ==  AllECUList.end())
            {
                cout << "[Exe_esmTest] GET_SWITCH_MIB_STATISTICS Failed, invalid port num.\n";
                break;
            }
            auto res = m_esmProxy->GetPortMibStatistics(portNum);
            const vector_uint32_t v_info = res.get().mib;
            if(v_info.empty())
            {
                cout << "[Exe_esmTest] GET_SWITCH_MIB_STATISTICS return an empty string.\n";
                break;
            }
            cout << "[Exe_esmTest] Port " << static_cast<int32_t>(portNum) << "'s MIB Statistics are:" << "\n";
            for (uint8_t i = 0; i < 19; i++)
            {
                cout << Counter[i].c_str() << ": " << v_info[i] << "\n";
            }
            break;
        }
        case GET_PORT_DROP_PKT_COUNT:
        {
            vector_uint32_t v_info;
            if (portNum == REQ_ALL_PORTS)
            {
                auto res = m_esmProxy->GetPortDropPktNum(AllECUList);
                v_info = res.get().pktNum;
                if ((v_info.empty()) || (v_info.size() != AllECUList.size()))
                {
                    cout << "[Exe_esmTest] GET_PORT_DROP_PKT_COUNT return an empty string or incorrect number of results.\n";
                    break;
                }
                for (int32_t i = 0; i < static_cast<int32_t>(AllECUList.size()); i++)
                {
                    cout << "Switch Port " << static_cast<int32_t>(AllECUList[i]) << "'s drop pkt count is " << (uint32_t)v_info[i] << "\n";
                }
            }
            else
            {
                const vector_uint8_t port(1, portNum);
                auto res = m_esmProxy->GetPortDropPktNum(port);
                v_info = res.get().pktNum;
                if ((v_info.size() != 1))
                {
                    cout << "[Exe_esmTest] GET_PORT_DROP_PKT_COUNT return incorrect number of results.\n";
                    break;
                }

                cout << "[Exe_esmTest] GET_PORT_DROP_PKT_COUNT: Switch Port " << portNum << "'s drop pkt count is ";
                cout << (uint32_t)(v_info[0]) << "\n";
            }
            break; 
        }
        case GET_SWITCH_INIT_STATE:
        case GET_SWITCH_PORT_STATE:
        case GET_SWITCH_ID:
        {
            //TODO
            //port enable or disable, get switch ID by RMU
            break;
        }
        case SET_PHY_MODE:
        {
            vector_uint8_t::const_iterator it = find(AllPhyList.begin(), AllPhyList.end(), portNum);
            if (it == AllPhyList.end())
            {
                cout << "[Exe_esmTest] SET_PHY_MODE Failed! Invalid port num " << static_cast<int32_t>(portNum) << ".\n";
                break;
            }
            vector_uint8_t port(1, portNum);
            enum PortMode portMode;
            portMode = (PortMode)(value);
            vector<PortMode> portModeVec(1, portMode);
            auto res = m_esmProxy->SetPortMode(port, portModeVec);
            vector<EsmResult> esmRes = res.get().result;
            if(EsmResult::FAIL == esmRes[0])
            {
                cout << "[Exe_esmTest] SET_PHY_MODE Failed! port Num " << static_cast<int32_t>(portNum) << ", value " << static_cast<int32_t>(portMode) << ".\n";
            }
            else
            {
                cout << "[Exe_esmTest] SET_PHY_MODE of port " << static_cast<int32_t>(portNum) << " to " << ((PortMode::SLAVE == portMode) ? "SLAVE":"MASTER") << ".\n";     
            }
            break;
        }
        case SET_PHY_SPEED:
        {
            vector_uint8_t::const_iterator it = find(AllPhyList.begin(), AllPhyList.end(), portNum);
            if (it == AllPhyList.end())
            {
                cout << "[Exe_esmTest] SET_PHY_SPEED Failed! Invalid port num " << static_cast<int32_t>(portNum) << ".\n";
                break;
            }
            vector_uint8_t port(1, portNum);
            enum PortSpeed portSpeed;
            portSpeed = (PortSpeed)(value);
            vector_PortSpeed portSpeedVec(1, portSpeed);
            auto res = m_esmProxy->SetPortSpeed(port, portSpeedVec);
            vector<EsmResult> esmRes = res.get().result;
            if(EsmResult::FAIL == esmRes[0])
            {
                cout << "[Exe_esmTest] SET_PHY_SPEED Failed! port Num " << static_cast<int32_t>(portNum) << ", value " << static_cast<int32_t>(portSpeed) << ".\n";
            }
            else
            {
                cout << "[Exe_esmTest] SET_PHY_SPEED of port " << static_cast<int32_t>(portNum) << " to " << static_cast<int32_t>(portSpeed) << ".\n";    
            }
            cout << "(NOTE:: 0 SPEED_10M; 1 SPEED_100M; 2 SPEED_1G; 3 SPEED_10G)\n";
            break;
        }
        case SET_PHY_TEST_MODE:
        {
            vector_uint8_t::const_iterator it = find(AllPhyList.begin(), AllPhyList.end(), portNum);
            if (it == AllPhyList.end())
            {
                cout << "[Exe_esmTest] SET_PHY_TEST_MODE Failed! Invalid port num " << static_cast<int32_t>(portNum) << ".\n";
                break;
            }
            vector_uint8_t port(1, portNum);
            vector_uint8_t portTestMode(1, (uint8_t)value);
            auto res = m_esmProxy->SetPortTestMode(port, portTestMode);
            vector_EsmResult setRes = res.get().result;
            if((EsmResult::FAIL == setRes[0]) || (EsmResult::TEST_MODE_NOT_SUPPORT == setRes[0]))
            {
                cout << "[Exe_esmTest] SET_PHY_TEST_MODE Failed! port Num " << static_cast<int32_t>(portNum) << ", value " << static_cast<int32_t>(portTestMode[0]) << ".\n";
            }
            else
            {
                cout << "[Exe_esmTest] SET_PHY_TEST_MODE of port " << static_cast<int32_t>(portNum) << " to " << static_cast<int32_t>(portTestMode[0]) << ".\n";    
            }
            break;
        }
        case SET_SWITCH_PORT_STATE:
            //TODO, enable/disable switch port
        case ADD_SWITCH_ATU_TABLE:
            //TODO
            break;
        default:
            break;
    }
}

void esmTestHandler::accessReg(uint8_t cmdId, EsmRegInfo *regInfo) const
{
    if (false == m_findInterface)
    {
        cout << "[Exe_esmTest]: accessReg() can not find service : EsmInterface.\n";
        return;
    }
    if (regInfo == nullptr) {
        cout << "[Exe_esmTest]: regInfo nullptr.\n ";
        return;
    }
    switch (cmdId)
    {
        case READ_SWITCH_REG:
        {
            if (find(SwitchPortNum.begin(), SwitchPortNum.end(), regInfo->port_num) == SwitchPortNum.end())
            {
                cout << "[Exe_esmTest] READ_SWITCH_REG Failed! Invalid port num:" << static_cast<int32_t>(regInfo->port_num) << ".\n";
                break;
            }
            auto res = m_esmProxy->ReadSwitchReg(regInfo->port_num, regInfo->reg_addr);
            cout << "[Exe_esmTest] READ_SWITCH_REG Succeed: Port: " << static_cast<int32_t>(regInfo->port_num) << "; Reg: 0x" << hex << static_cast<int32_t>(regInfo->reg_addr) << ";\n";
            cout << "Get Reg Value: 0x" << hex << res.get().regVal << ".\n";
            break;
        }
        case READ_PHY_REG:
        {
            if (find(AllPhyList.begin(), AllPhyList.end(), regInfo->port_num) == AllPhyList.end())
            {
                cout << "[Exe_esmTest] READ_PHY_REG Failed! Invalid port num:" << static_cast<int32_t>(regInfo->port_num) << ".\n";
                break;
            }
            auto res = m_esmProxy->ReadPhyReg(regInfo->port_num, regInfo->dev_addr, regInfo->reg_addr);
            cout << "[Exe_esmTest] READ_PHY_REG Succeed: Port: " << static_cast<int32_t>(regInfo->port_num) << "; Dev: 0x" << hex << static_cast<int32_t>(regInfo->dev_addr);
            cout << "; Reg: 0x" << hex << static_cast<int32_t>(regInfo->reg_addr) << ";\n" << "Get Reg Value: 0x" << hex << res.get().regVal << ".\n";
            break;
        }
        case WRITE_SWITCH_REG:
        {
            if (find(SwitchPortNum.begin(), SwitchPortNum.end(), regInfo->port_num) == SwitchPortNum.end())
            {
                cout << "[Exe_esmTest] WRITE_SWITCH_REG Failed! Invalid port num:" << static_cast<int32_t>(regInfo->port_num) << ".\n";
                break;
            }
            auto res = m_esmProxy->WriteSwitchReg(regInfo->port_num, regInfo->reg_addr, regInfo->reg_value);
            EsmResult esmRes = res.get().result;
            if (EsmResult::FAIL == esmRes)
            {
                cout << "[Exe_esmTest] WRITE_SWITCH_REG Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] WRITE_SWITCH_REG Succeed: Port: " << static_cast<int32_t>(regInfo->port_num) << "; Reg: 0x" << hex << static_cast<int32_t>(regInfo->reg_addr) << ";\n";
                cout << "Set Reg Value: 0x" << hex << static_cast<int32_t>(regInfo->reg_value) << ".\n";
            }
            break;
        }
        case WRITE_PHY_REG:
        {
            if (find(AllPhyList.begin(), AllPhyList.end(), regInfo->port_num) == AllPhyList.end())
            {
                cout << "[Exe_esmTest] WRITE_PHY_REG Failed! Invalid port num:" << static_cast<int32_t>(regInfo->port_num) << ".\n";
                break;
            }
            auto res = m_esmProxy->WritePhyReg(regInfo->port_num, regInfo->dev_addr, regInfo->reg_addr, regInfo->reg_value);
            EsmResult esmRes = res.get().result;
            if (EsmResult::FAIL == esmRes)
            {
                cout << "[Exe_esmTest] WRITE_PHY_REG Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] WRITE_PHY_REG Succeed: Port: " << static_cast<int32_t>(regInfo->port_num) << "; Dev: 0x" << hex << static_cast<int32_t>(regInfo->dev_addr);
                cout << "; Reg: 0x" << hex << static_cast<int32_t>(regInfo->reg_addr) << ";\n" << "Set Reg Value: 0x" << hex << static_cast<int32_t>(regInfo->reg_value) << ".\n";
            }
            break;
        }
        default:
            cout << "[Exe_esmTest]: accessReg() Failed. Wrong type request.\n";
            break;
    }
}

void esmTestHandler::enableTool(uint8_t cmdId, EsmToolPara *toolPara) const
{
    if (false == m_findInterface)
    {
        cout << "[Exe_esmTest]: enableTool() can not find service : EsmInterface.\n";
        return;
    }
    switch (cmdId)
    {
        case ENABLE_TCPDUMP:
        {
            if (toolPara->dst_port > TCPDUMP_PORT_NUM)
            {
                cout << "[Exe_esmTest] Invalid tcpdump dst port:" << static_cast<int32_t>(toolPara->dst_port) << " (ETH_0 = 0; ETH_1= 1)\n";
                break;
            }
            auto res = m_esmProxy->EnableTcpdump(toolPara->dst_port, toolPara->time);
            EsmResult result = static_cast<EsmResult>(res.get().result);
            if (EsmResult::SUCCESS != result)
            {
                cout << "[Exe_esmTest] ENABLE_TCPDUMP Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] ENABLE_TCPDUMP of tcpdump_port " << static_cast<int32_t>(toolPara->dst_port) << " Succeed.";
                cout << "(ETH_0 = 0; ETH_1= 1)\n";
            }
            break;
        }
        case ENABLE_PORT_MIRROR:
        {
            if (toolPara->dst_port > TOTAL_SWITCH_PORT_NUM)
            {
                cout << "[Exe_esmTest] Invalid mirror dst port:" << static_cast<int32_t>(toolPara->dst_port) << ".\n";
                break;
            }
            auto res = m_esmProxy->EnableSwitchPortMirror(toolPara->dst_port, toolPara->src_port, toolPara->time);
            EsmResult result = static_cast<EsmResult>(res.get().result);
            if (EsmResult::SUCCESS != result)
            {
                cout << "[Exe_esmTest] ENABLE_PORT_MIRROR Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] ENABLE_PORT_MIRROR Succeed. Dst Port: " << static_cast<int32_t>(toolPara->dst_port);
                cout << "; Src Port Mask: " << bitset<sizeof(int32_t) * 3>(toolPara->src_port) << "(Refer to ECU Port ID).\n";
            }
            break;
        }
        default:
            cout << "[Exe_esmTest] ENABLE_TOOL Failed. Wrong type request.\n";
            break;
    }
}

void esmTestHandler::disableTool(uint8_t cmdId) const
{
    if (false == m_findInterface)
    {
        cout << "[Exe_esmTest]: disableTool() can not find service : EsmInterface.\n";
        return;
    }
    switch (cmdId)
    {
        case DISABLE_TCPDUMP:
        {
            auto res = m_esmProxy->DisableTcpDump();
            EsmResult result = static_cast<EsmResult>(res.get().result);
            if(EsmResult::SUCCESS != result)
            {
                cout << "[Exe_esmTest] DISABLE_TCPDUMP Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] DISABLE_TCPDUMP Succeed.\n";          
            }
            break;
        }
        case DISABLE_PORT_MIRROR:
        {
            auto res = m_esmProxy->DisableSwitchPortMirror();
            EsmResult result = static_cast<EsmResult>(res.get().result);
            if(EsmResult::SUCCESS != result)
            {
                cout << "[Exe_esmTest] DISABLE_PORT_MIRROR Failed!\n";
            }
            else
            {
                cout << "[Exe_esmTest] DISABLE_PORT_MIRROR Succeed.\n";          
            }
            break;
        }
        default:
            cout << "[Exe_esmTest] DISABLE_TOOL Failed. Wrong type request.\n";
            break;
    }
}

void esmTestHandler::reqFwUpdate(const char_t *imagePath) const
{
    // If Switch Efuse Status = EFUSE, Only signed firmware can be updated
    auto res = m_esmProxy->GetSwitchEfuseStatus();
    if(EfuseStatus::EFUSE == res.get().status)
    {
        // The file name needs to has "Signed"
        std::string path(imagePath);
        if (path.find("signed") == std::string::npos) 
        {
            cout << "[Exe_esmTest] reqFwUpdate() Execution failed. Switch is EFUSE, Only signed firmware can be updated.\n";
            return;
        } 
    }
    std::map<FwUpdateCode, std::string> strCodeMap =
    {
        {FwUpdateCode::NORMAL, "NORMAL"},
        {FwUpdateCode::IN_PROGRESS, "IN_PROGRESS"},
        {FwUpdateCode::COMPLETE_WAIT_FOR_REBOOT, "COMPLETE_WAIT_FOR_REBOOT"},
        {FwUpdateCode::FW_FILE_NOT_FOUND, "FW_FILE_NOT_FOUND"},
        {FwUpdateCode::FW_FILE_OPERATION_ERROR, "FW_FILE_OPERATION_ERROR"},
        {FwUpdateCode::FW_FILE_READ_ERROR, "FW_FILE_READ_ERROR"},
    };

    if (false == m_findInterface)
    {
        cout << "[Exe_esmTest] reqFwUpdate() can not find service : EsmInterface.\n";
        return;
    }

    m_esmProxy->SwitchFwUpdate(imagePath);
    FwUpdateState fwUpdateState;
    int32_t durationTime = 0;
    do {
        static_cast<void>(sleep(5));
        auto res = m_esmProxy->GetSwitchFwUpdateState();
        fwUpdateState = res.get().updateState;
        durationTime += 1;
        cout << "update percent = " << static_cast<int32_t>(fwUpdateState.percent) << "%.\n";
    }while ((fwUpdateState.state == FwUpdateCode::IN_PROGRESS) && (durationTime <= 12));

    cout << "[Exe_esmTest] FW Update state is " << strCodeMap[fwUpdateState.state] << ".\n";
    return;
}

void esmTestHandler::wildcardReq(const char_t *reqCmd) const
{
    if (false == m_findInterface)
    {
        cout << "[Exe_esmTest] wildcardReq() can not find service : EsmInterface.\n";
        return;
    }

    auto res = m_esmProxy->EthWildcardCmd(reqCmd);
    cout << "[Exe_esmTest] WildcardReq: " << reqCmd << "; Received reply: " << res.get().rsp << ".\n";
    return;
}

bool esmTestHandler::findAndSubscribeToEsmInterface()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    bool ret{true};

    if (m_esmProxy == nullptr)
    {
        ara::com::InstanceIdentifier insIden("1");
        auto serviceHandlesResult =
            com::bosch::wave3::esm::proxy::EsmInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_esmProxy = unique_ptr<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>(
                    new com::bosch::wave3::esm::proxy::EsmInterfaceProxy(serviceHandles[0U]));
                ret = true;
            }
            else
            {
                ret = false;
                cout << "[Exe_esmTest]: findAndSubscribeToEsmInterface(): server list is 0.\n";
            }
        }
        else
        {
            ret = false;
            cout << "[Exe_esmTest]: findAndSubscribeToEsmInterface(): server not found.\n";
        }
    }
    else
    {
        ret = true;
    }
    return ret;
}
