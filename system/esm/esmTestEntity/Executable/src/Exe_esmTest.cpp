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

#include <atomic>
#include <csignal>   /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <thread>

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include "ara/runtime.h"

#include "esmTestHandler.h"

using localEsm::char_t;
using localEsm::EsmRegInfo;
using localEsm::EsmToolPara;
using localEsm::esmTestHandler;

using namespace std;        /* PRQA S 2519 #RB_DEVIATION_PJ-W3_qac_2519 */
/*********************************************************************************************
 *                                Local macro definition
 ********************************************************************************************/
// message type 
#define ESM_MSG_TYPE_HELP          1
#define ESM_MSG_TYPE_ACCESS_REG    2
#define ESM_MSG_TYPE_REQ_DIAG      3
#define ESM_MSG_TYPE_ENABLE_TOOL   4
#define ESM_MSG_TYPE_DISABLE_TOOL  5
#define ESM_MSG_TYPE_UPDATE        6
#define ESM_MSG_TYPE_WILDCMD       7
#define ESM_MSG_TYPE_UNKNOW        0xFF

/*********************************************************************************************
 *                                Local type definition
 ********************************************************************************************/


/*********************************************************************************************
 *                                Help information
 ********************************************************************************************/
namespace localEsm{

static bool esmClientCmdParaToRegInfo(int32_t argc, char_t **argv, EsmRegInfo *regInfo);
static bool esmClientCmdParaToToolPara(int32_t argc, char_t **argv, EsmToolPara *toolPara);
static bool esmClientCmdParaToDiagPara(int32_t argc, char_t **argv, uint8_t &portNum, uint64_t &value);
static uint8_t esmClientGetMsgType(char_t **argv);

static const char_t* usage =
"\n"
"show help infomation:\n"
"Exe_esmTest.sh -h\n"
"All input values has to be HEX"
"\n"
"-a   Access Switch Registers:\n"
"------------------------------------------------------------------------------------------------------------------\n"
" No.|          Command           | Sample Command                                                                |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  1 |  READ_SWITCH_REG           | Exe_esmTest.sh -a 0x01 -p [Port] -r [Reg]                                     |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  2 |  READ_PHY_REG              | Exe_esmTest.sh -a 0x02 -p [Port] -d [Dev_Addr] -r [Reg_Addr]                  |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  3 |  WRITE_SWITCH_REG          | Exe_esmTest.sh -a 0x03 -p [Port] -r [Reg] -v [Reg_Value]                      |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  4 |  WRITE_PHY_REG             | Exe_esmTest.sh -a 0x04 -p [Port] -d [Dev_Addr] -r [Reg_Addr] -v [Reg_Value]   |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"\n"
"-c   Get/Set SWITCH/PHY Info:\n"
"Exe_esmTest.sh -c [Command ID] -p [Port Num]\n"
"------------------------------------------------------------------------------------------------------------------\n"
" No.|          Command           | Command Id |                     Port                                         |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  1 |  GET_PHY_LINK_STATUS       |    0x01    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  2 |  GET_PHY_CUR_SQI_VALUE     |    0x02    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  3 |  GET_PHY_MIN_SQI_VALUE     |    0x03    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  4 |  GET_PHY_POLAR_STATUS      |    0x04    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  5 |  GET_PHY_MODE              |    0x05    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  6 |  GET_PHY_SPEED             |    0x06    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  7 |  GET_PHY_TEST_MODE         |    0x07    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  8 |  GET_PHY_LINE_STATUS       |    0x08    | 0 All Phys; 0x1 - 0x4 Phy 1 - Phy 4                              |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  9 |  GET_PHY_ID                |    0x09    | TO DO                                                            |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 10 |  GET_PHY_TEMPERATURE       |    0x0A    | TO DO                                                            |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 11 |  GET_SWITCH_FW_VER         |    0x0B    | Not Needed                                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 12 |  GET_SWITCH_EHSM_STATUS    |    0x0C    | Not Needed                                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 13 |  GET_SWITCH_ATU_TABLE      |    0x0D    | Not Needed                                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 14 |  GET_SWITCH_MIB_STATISTICS |    0x0E    | 0x1 - 0xb Port 1 - Port 11                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 15 |  GET_PORT_DROP_PKT_COUNT   |    0x0F    | 0 All Ports; 0x1 - 0x6 Port 1 - Port 6; 0x7 Port 11; 0x9 Port 10 |\n"
"                                              | 0xA Port 7; 0xB Port 9; 0xC Port 8                               |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 16 |  GET_SWITCH_INIT_STATE     |    0x10    | TO DO                                                            |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 17 |  GET_SWITCH_PORT_STATE     |    0x11    | TO DO                                                            |\n"
"------------------------------------------------------------------------------------------------------------------\n"
" 18 |  GET_SWITCH_ID             |    0x12    | TO DO                                                            |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"\n"
"Exe_esmTest.sh -c [Command ID] -p [Port Num] -v [Value]    \n"
"------------------------------------------------------------------------------------------------------------------\n"
" No.|          Command           | Command Id |                     Port                                         |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  1 |  SET_PHY_MODE              |    0x20    | 0x1 - 0x4 Phy 1 - Phy 4                                          |\n"
"    |  Value :  SLAVE = 0x0   MASTER = 0x1                                                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  2 |  SET_PHY_SPEED             |    0x21    | 0x1 - 0x4 Phy 1 - Phy 4                                          |\n"
"    |  Value :  SPEED_10M = 0x0; SPEED_100M = 0x1; SPEED_1G = 0x2; SPEED_10G = 0x3                               |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  3 |  SET_PHY_TEST_MODE         |    0x22    | 0x1 - 0x4 Phy 1 - Phy 4                                          |\n"
"    |  Value :  NORMAL OPER = 0x0  Test Mode 0x1,2,4,5,6,7                                                       |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  4 |  SET_SWITCH_PORT_STATE     |    0x23    | 0x1 - 0xB Port 1 - Port 11                                       |\n"
"    |  Value :  ENABLE, DISABLE  TO DO                                                                           |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  5 |  ADD_SWITCH_ATU_TABLE      |    0x24    | 0x1 - 0xB Port 1 - Port 11                                       |\n"
"    |  Value :  MAC ADDRESS(No ' '/'-'/':' between each byte)  Ex: 020304050607     TODO                         |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"\n"
"-e   Enable Esm Tools:\n"
"------------------------------------------------------------------------------------------------------------------\n"
" No.|       Tool Type            | Sample Command                                                                |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  1 |  ENABLE_TCPDUMP            | Exe_esmTest.sh -e 0x01 -d [Dst_Port] -t [Time(s)]                             |\n"
"    |  Dst_Port : ETH_0 = 0;    ETH_1 = 1                                                    |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  2 |  ENABLE_PORT_MIRROR        | Exe_esmTest.sh -e 0x02 -d [Dst_Port] -s [Src_Port_Mask] -t [Time(s)]          |\n"
"    |  Src_Port_Mask EX: 0x100 [0b000100000000], means ECU Port ID 9                                             |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"\n"
"-d Disable Esm Tools:\n"
"Exe_esmTest.sh -d [Tool Type]\n"
"------------------------------------------------------------------------------------------------------------------\n"
" No.|       Tool Type            | Sample Command                                                                |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  1 |  DISABLE_TCPDUMP           | Exe_esmTest.sh -d 0x01                                                        |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"  2 |  DISABLE_PORT_MIRROR       | Exe_esmTest.sh -d 0x02                                                        |\n"
"------------------------------------------------------------------------------------------------------------------\n"
"\n"
"-f Firmware Update:\n"
"Exe_esmTest.sh -f [firmware_path (MUST be absolute path)]\n"
"\n"
"-s WildcardCmd:\n"
"Exe_esmTest.sh -s [request cmd]\n"
"\n";

}

static void showHelp()
{
    cout << localEsm::usage;
}

static bool localEsm::esmClientCmdParaToRegInfo(int32_t argc, char_t **argv, EsmRegInfo *regInfo)
{
    int32_t ret;
    bool parseDone = true;
    optind = 3;

    ret = getopt(argc, argv, "p:d:r:v:");
    while (ret != -1)
    {
        switch (ret)
        {
            case 'p':
                regInfo->port_num = static_cast<uint8_t>(strtol(optarg, nullptr, 0));
                break;
            case 'd':
                regInfo->dev_addr = static_cast<uint8_t>(strtol(optarg, nullptr, 0));
                break;
            case 'r':
                regInfo->reg_addr = static_cast<uint16_t>(strtol(optarg, nullptr, 16));
                break;
            case 'v':
                regInfo->reg_value = static_cast<uint32_t>(strtol(optarg, nullptr, 16));
                break;
            case '?':
                cout << "[Exe_esmTest]: Exe_esmTest access reg Fail. Invalid parameter: " << optopt << " or miss argument.\n";
                parseDone = false;
                break;

            default :
                break;
        }
        ret = getopt(argc, argv, "p:d:r:v:");
    }
    return parseDone;
}

static bool localEsm::esmClientCmdParaToToolPara(int32_t argc, char_t **argv, EsmToolPara *toolPara)
{
    int32_t ret;
    bool parseDone = true;
    optind = 3;

    ret = getopt(argc, argv, "d:s:t:");
    while (ret != -1)
    {
        switch (ret)
        {
            case 'd':
                toolPara->dst_port = static_cast<uint8_t>(strtol(optarg, nullptr, 0));
                break;
            case 's':
                toolPara->src_port = static_cast<uint16_t>(strtol(optarg, nullptr, 0));
                break;
            case 't':
                toolPara->time = static_cast<uint16_t>(strtol(optarg, nullptr, 0));
                break;
            case '?':
                cout << "[Exe_esmTest]: Exe_esmTest enable tool Fail. Invalid parameter: " << optopt << " or miss argument.\n";
                parseDone = false;
                break;
            
            default :
                break;
        }
        ret = getopt(argc, argv, "d:s:t:");
    }
    return parseDone;
}

static bool localEsm::esmClientCmdParaToDiagPara(int32_t argc, char_t **argv, uint8_t &portNum, uint64_t &value)
{
    int32_t ret;
    bool parseDone = true;
    optind = 3;

    ret = getopt(argc, argv, "p:v:");

    while (ret != -1)
    {
        switch (ret)
        {
            case 'p':
                portNum = static_cast<uint8_t>(strtol(optarg, nullptr, 0));
                break;
            case 'v':
                value = static_cast<uint64_t>(strtol(optarg, nullptr, 16));
                break;
            case '?':
                cout <<"[Exe_esmTest]: Exe_esmTest req diag Fail. Invalid parameter: " << optopt << " or miss argument.\n";
                parseDone = false;
                break;

            default :
                break;
        }
        ret = getopt(argc, argv, "p:v:");
    }
    return parseDone;
}

static uint8_t localEsm::esmClientGetMsgType(char_t **argv)
{
    uint8_t msgType;

    if (0 == strcmp(argv[1], "-h"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_HELP;
    }
    else if (0 == strcmp(argv[1], "-a"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_ACCESS_REG;
    }
    else if (0 == strcmp(argv[1], "-c"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_REQ_DIAG;
    }
    else if (0 == strcmp(argv[1], "-e"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_ENABLE_TOOL;
    }
    else if (0 == strcmp(argv[1], "-d"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_DISABLE_TOOL;
    }
    else if (0 == strcmp(argv[1], "-f"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_UPDATE;
    }
    else if (0 == strcmp(argv[1], "-s"))    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    {
        msgType = ESM_MSG_TYPE_WILDCMD;
    }
    else
    {
        msgType = ESM_MSG_TYPE_UNKNOW;
    }

    return msgType;
}

int32_t main(int32_t argc, char_t* argv[])
{
    try {
    const std::string APP_NAME{"/ESM_TEST"}; // unique identifier
    uint8_t msgType;
    uint8_t cmdId;
    uint8_t portNo = 0;
    uint64_t value = 0;

    // Initalize adaptive AUTOSAR middleware components
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        return EXIT_FAILURE;
    }
    
    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

    static_cast<void>(esmTestHandler::getInstance());

    // Report running state of the executable as running
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (ret)
    {
        ;//ESM_LOG_I(logger) << "[EXM] Successfully reported execution state RUNNING";
    }
    else
    {
        ;//ESM_LOG_E(logger) << "[EXM] Could not report execution state RUNNING";
    }

    if (argc == 1)
    {
        cout << "[Exe_esmTest] Fail, Need Parameters.\n";
        showHelp();
        static_cast<void>(ara::core::Deinitialize());
        return 0;
    }

    msgType = localEsm::esmClientGetMsgType(argv);

    switch (msgType)
    {
        case ESM_MSG_TYPE_HELP:
            showHelp();
            break;
        case ESM_MSG_TYPE_ACCESS_REG:
            if ((argc == 7) || (argc == 9) || (argc == 11))
            {
                EsmRegInfo *regInfo = new EsmRegInfo();
                cmdId = (uint8_t)strtol(argv[2], nullptr, 16);
                if (!localEsm::esmClientCmdParaToRegInfo(argc, argv, regInfo))
                {
                    delete regInfo;
                    break;
                }
                esmTestHandler::getInstance().accessReg(cmdId, regInfo);
                delete regInfo;
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 6/8/10.\n";
            }
            break;
        case ESM_MSG_TYPE_REQ_DIAG:
            if ((argc == 3) || (argc == 5) || (argc == 7))
            {
                /* portNo can be OCT or HEX, value has to be HEX */
                cmdId = (uint8_t)strtol(argv[2], nullptr, 16);
                if (!localEsm::esmClientCmdParaToDiagPara(argc, argv, portNo, value))
                {
                    break;
                }
                esmTestHandler::getInstance().reqDiag(cmdId, portNo, value);
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 2/4/6.\n";
            }
            break;
        case ESM_MSG_TYPE_ENABLE_TOOL:
            if ((argc ==7) || (argc == 9))
            {
                EsmToolPara *toolPara = new EsmToolPara();
                cmdId = (uint8_t)strtol(argv[2], nullptr, 16);
                if (!localEsm::esmClientCmdParaToToolPara(argc, argv, toolPara))
                {
                    delete toolPara;
                    break;
                }
                esmTestHandler::getInstance().enableTool(cmdId, toolPara);
                delete toolPara;
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 6/8.\n";
            }
            break;
        case ESM_MSG_TYPE_DISABLE_TOOL:
            if (argc == 3)
            {
                cmdId = (uint8_t)strtol(argv[2], nullptr, 16);
                esmTestHandler::getInstance().disableTool(cmdId);
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 2.\n";
            }
            break;
        case ESM_MSG_TYPE_UPDATE:
            if (argc == 3)
            {
                esmTestHandler::getInstance().reqFwUpdate(static_cast<char_t *>(argv[2]));
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 2.\n";
            }
            break;
        case ESM_MSG_TYPE_WILDCMD:
            if (argc == 3)
            {
                esmTestHandler::getInstance().wildcardReq(static_cast<char_t *>(argv[2]));
            }
            else
            {
                cout << "[Exe_esmTest] Fail, invaild parameter number. Exe_esmTest -h for help. Num of para =";
                cout << (argc - 1) << ", desireNum = 2.\n";
            }
            break;
        default:
            cout << "[Exe_esmTest] Fail: wrong type requested!!!\n";
            showHelp();
            break;

    }

    static_cast<void>(ara::core::Deinitialize());
    }
    catch (...)
    {

    }
    return 0;
}


