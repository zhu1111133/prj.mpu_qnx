/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#include <cstring>

#include <map>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <functional>
#include <regex>
#include <csignal>

#include "ara/com/types.h"
#include "ara/core/initialization.h"

#include "../inc/einc_client_handler.h"
#include "../inc/einc_test_loopback_handler.h"
#include "../inc/einc_test_case.h"
#include "einc_log.h"
#include "einc_config.h"
#include "einc_channel.h"
#include "monitor/inc_monitor_shared.h"
#include "config/inc_config.h"
 
/*PRQA S 5003, 2641, 2519, 2642 EOF*/

namespace wave3 {
namespace einc {

const int32_t TEST_DATA_LEN = 14000;

typedef struct {
    uint8_t dest;
    uint8_t ch_id;
    std::string ch_name;
    bool sync;
    bool loop_test;
    std::string file_name;
} SendParamT;

typedef struct {
    uint8_t src;
    uint8_t ch_id;
} RecvParamT;

typedef struct {
    uint8_t tc_num; //0xff = all cases
} TestcaseParamT;

typedef struct {
    uint8_t node_id;
    int32_t  payload_len; //at least 4
    int32_t  test_num;
} TestloopbackParamT;

typedef struct {
    uint8_t obj;
} MonitorParamT;

typedef struct {
    bool dir;
    bool trx_mode;
    uint8_t node_id;
    uint8_t ch_id;
    uint8_t idx;
} InjectParamT;

typedef struct {
  SendParamT      send_param;
  RecvParamT      recv_param;
  TestcaseParamT  tc_param;
  TestloopbackParamT  testlb_param;
  MonitorParamT   monitor_param;
  InjectParamT    inject_param;
} ArgParamT;

bool _main_loop = true;
void printHelp() /*PRQA S 2642 EOF*/
{
    static_cast<void>(printf("einctest send|recv|tc|testloopback|mon|inject ...\n"));
}

void printHelpSend()
{
    static_cast<void>(printf("einctest send [-ls] node channel [file]\n"));
    static_cast<void>(printf("Usage example:einctest send MasterMcu SystemState\n"));
    static_cast<void>(printf("              einctest send MasterMcu SystemState -l\n"));
    static_cast<void>(printf("              einctest send MasterMcu SystemState -s\n"));
    static_cast<void>(printf("              einctest send MasterMcu SystemState -f file1\n"));

}

void printHelpRecv()
{
    static_cast<void>(printf("einctest recv channel\n"));
    static_cast<void>(printf("Usage example:einctest recv SystemState\n"));
}


void printHelpTescase()
{
    static_cast<void>(printf("einctest run tc [testcase number]\n"));
    static_cast<void>(printf("TC1: \n"));
    static_cast<void>(printf("TC2: \n"));
    static_cast<void>(printf("TC3: \n"));
    static_cast<void>(printf("Usage example:einctest run tc 1\n"));
    static_cast<void>(printf("              einctest run tc 2\n"));
}

void printHelpMonitor()
{
    static_cast<void>(printf("einctest mon trans|delay|err\n"));
    static_cast<void>(printf("Usage example:einctest mon trans\n"));
}

bool isValidNode(const std::string& node_name)
{
    return ((EincConfig::getInstance()->getNodeIdByName(node_name) == TARGET_NODE_INVALID) ? false : true);
}

bool isValidChannel(const std::string& ch_name)
{
    return ((EincConfig::getInstance()->getChannelId(ch_name) == CHAN_ID_INVALID) ? false : true);
}

void readFromFileAndSendData(const ArgParamT& param, EincClientHandler* handler)
{
    std::ifstream ifs(param.send_param.file_name);
    if(ifs.is_open())
    {
        static_cast<void>(ifs.seekg(0, std::ios::end));
        int32_t len = static_cast<int32_t>(ifs.tellg());
        static_cast<void>(ifs.seekg(0, std::ios::beg));
        char buffer[TEST_DATA_LEN] = {'\0'};
        int32_t len_final = (len > TEST_DATA_LEN) ? TEST_DATA_LEN : len;

        static_cast<void>(ifs.read(buffer, len_final)); /*PRQA S 3840 EOF*/
        if (ifs)
        {
            C_LOG_INFO("all characters read successfully, len = %d\n", len_final);

            std::string pattern = "[0-9a-fA-F][0-9a-fA-F]";
            std::regex re(pattern);
            
            if(len_final >= 2) //at least msg_id exist
            {
                uint8_t msg_id = 0x00;
                std::vector<uint8_t> msg_data;

                bool to_send = true;
                int32_t i = 0;
                while((i + 1) < len_final)
                {
                    std::string str_hex = {buffer[i], buffer[i + 1]};
                    if(!std::regex_match(str_hex, re) )
                    {
                        C_LOG_ERR("Get data[%c%c] in buffer not HEX, str_hex = %s\n", buffer[i], buffer[i+1], str_hex.c_str());
                        to_send = false;
                        break;
                    }
                    
                    if(i != 0)
                    {
                        msg_data.push_back(static_cast<uint8_t>(std::stoi (str_hex,nullptr,16)));
                    }
                    else
                    {
                        msg_id = static_cast<uint8_t>(std::stoi (str_hex,nullptr,16));
                    }

                    i += 3;
                }

                if(to_send)
                {
                    if(param.send_param.sync)
                    {
                        static_cast<void>(handler->sendEincData(true, param.send_param.dest, param.send_param.ch_name, msg_id, msg_data));
                    }
                    else
                    {
                        static_cast<void>(handler->sendEincData(false, param.send_param.dest, param.send_param.ch_name, msg_id, msg_data));
                    }
                }
            }
        }
        else
        {
            C_LOG_ERR("error: only %d could be read", static_cast<int32_t>(ifs.gcount()));
        }
            
        ifs.close();

        
    }
    else
    {
        C_LOG_ERR("Error open file\n");
    }     
}

void loopGetInputAndSendData(const ArgParamT& param, EincClientHandler *handler)
{
    while(_main_loop)
    {
        std::vector<uint8_t> msg_data;
        std::string input_str;

        static_cast<void>(printf("Input message ID (e.g. 0x01) or q for exit:\n"));
        static_cast<void>(std::getline(std::cin, input_str));
        if(input_str == "q")
        {
            break;
        }

        if((input_str.length() != 4) || (input_str.substr(0,2) != "0x"))
        {
            static_cast<void>(printf("Wrong input, repeat!\n"));
            continue;
        }

        uint8_t msg_id = static_cast<uint8_t>(stoi(input_str, nullptr, 16));

        static_cast<void>(printf("Input message data (e.g. 0x02,0x03,0x04,0x05) or q for exit:\n"));
        static_cast<void>(std::getline(std::cin, input_str));
        if(input_str == "q")
        {
            break;
        }

        std::string t_content = input_str;
        auto iter = std::remove(t_content.begin(), t_content.end(), ',');
        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        std::string l_content = t_content.substr(0, (iter - t_content.begin()));
        static_cast<void>(printf("After remove , content = %s\n", l_content.c_str()));
        if((l_content.length() == 0) || ((l_content.length() % 4) != 0))
        {
            static_cast<void>(printf("Wrong msgdata arg parameters %s\n", l_content.c_str()));
            continue;
        }

        uint32_t i = 0;

        while(i < l_content.length())
        {
            std::string elem = l_content.substr(i, 4);
            if(elem.substr(0,2) != "0x")
            {
                static_cast<void>(printf("Wrong input %s, repeat!\n", elem.substr(0,2).c_str()));
                break;
            }

            msg_data.emplace_back(static_cast<uint8_t>(stoi(elem, nullptr, 16)));
            static_cast<void>(printf("Get msgdata elem = %x\n", static_cast<uint8_t>(stoi(elem, nullptr, 16))));

            i += 4;
        }

        C_LOG_INFO("Einc client send, size = %d, data = ", static_cast<int32_t>(msg_data.size()));
        for(auto &elem : msg_data)
        {
            static_cast<void>(printf("%02x ", elem));
        }
        static_cast<void>(printf("\n"));

        if(param.send_param.sync)
        {
            static_cast<void>(handler->sendEincData(true, param.send_param.dest, param.send_param.ch_name, msg_id, msg_data));
        }
        else
        {
            static_cast<void>(handler->sendEincData(false, param.send_param.dest, param.send_param.ch_name, msg_id, msg_data));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    C_LOG_INFO("EXIT loopGetInputAndSendData\n");
}

void loopRecvData(const ArgParamT& param, EincClientHandler *handler)
{
    static_cast<void>(handler);
    static_cast<void>(param);

    while(_main_loop)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    C_LOG_INFO("EXIT loopRecvData\n");
}

void initArgParam(ArgParamT& param)
{
    param.send_param.ch_id = CHAN_ID_INVALID;
    param.send_param.dest = TARGET_NODE_INVALID;
    param.send_param.sync = false;
    param.send_param.loop_test = false;

    param.recv_param.src = TARGET_NODE_INVALID;
    param.recv_param.ch_id = CHAN_ID_INVALID;

    param.tc_param.tc_num = 0;

    param.testlb_param.node_id = TARGET_NODE_MASTER_MCU;
    param.testlb_param.payload_len = 5; //at least 5
    param.testlb_param.test_num = 0;

    param.monitor_param.obj = 0;

    param.inject_param.idx = 0;
}

bool parseCmdSend(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;
    int32_t c;
    initArgParam(param);

    int32_t idx = 2;
    while(true)
    {
        if(argc < 4)
        {
            C_LOG_ERR("Miss argument\n");
            ret = false;
            break;
        }

        idx = 2;
        if(idx >= argc || !isValidNode(argv[idx]))
        {
            C_LOG_ERR("Invalid node name %s\n", argv[idx]);
            ret = false;
            break;
        }
        else
        {
            param.send_param.dest = EincConfig::getInstance()->getNodeIdByName(argv[idx]);
        }

        idx ++;
        if(idx >= argc || !isValidChannel(argv[idx]))
        {
            C_LOG_ERR("Invalid channel name %s\n", argv[idx]);
            ret = false;
            break;
        }
        else
        {
            param.send_param.ch_name = argv[idx];
            param.send_param.ch_id = EincConfig::getInstance()->getChannelId(argv[idx]);
        }
                
        break;
    } // parse commands of operands
    
    if(ret)
    {   /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
        /* PRQA S 4290 EOF #RB_DEVIATION_PJ-W3_qacpp_4290 */
        while((c = getopt(argc - idx, argv + idx, "lsf:")) != -1) /*PRQA S 4074, 3902 EOF*/
        {
            //On NV QNX,  option shall start from the 2nd position of argv, which is different from UBUNTU LINUX
            C_LOG_INFO("Option %c\n", c);

            switch(c)
            {
            case 'l':
                param.send_param.loop_test = true;
                break;
            case 's':
                C_LOG_INFO("Send SYNC data\n");
                param.send_param.sync = true;
                break;
            case 'f':
                C_LOG_INFO("Send file name %s\n", optarg);
                param.send_param.file_name = optarg;
                break;
            default:
                C_LOG_ERR("Invalid input %c\n", c);
                ret = false;
                break;
            }
        }

        if(!param.send_param.file_name.empty())
        {
            C_LOG_INFO("file name %s\n", param.send_param.file_name.c_str());
            std::ifstream ifs(param.send_param.file_name);
            if(!ifs.is_open())
            {
                C_LOG_ERR("Error in open file %s\n", param.send_param.file_name.c_str());
                ret = false;
                param.send_param.file_name.clear(); //
            }
            else
            {
                ifs.close();
            }
        }
    } //parse option

    if(!ret)
    {
        printHelpSend();
    }
    else
    {
        C_LOG_INFO("Parse result of einctest send:\n");
        C_LOG_INFO("ch_id[%d], ch_name[%s], dest[%d], file[%s], sync[%d]\n",
                    param.send_param.ch_id, param.send_param.ch_name.c_str(), param.send_param.dest, 
                    param.send_param.file_name.c_str(), static_cast<int32_t>(param.send_param.sync));
    }
    
    return ret;
}

bool parseCmdRecv(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;

    initArgParam(param);

    if(argc < 3)
    {
        C_LOG_ERR("param not enough, argc = %d\n", argc);
        ret = false;
    }
    else
    {
        // if(isValidNode(argv[2]) && argc == 4)
        // {
        //     if(isValidChannel(argv[3]))
        //     {
        //         param.recv_param.src = EincConfig::getInstance()->getNodeIdByName(argv[2]);
        //         param.recv_param.ch_id = EincConfig::getInstance()->getChannelId(argv[3]);
        //     }
        // }
        // else 
        if(isValidChannel(argv[2]) && argc == 3)
        {
            param.recv_param.src = 0xff;
            param.recv_param.ch_id = EincConfig::getInstance()->getChannelId(argv[2]);

        }
        else
        {
            C_LOG_ERR("Invalid param, argc = %d, argv[2] = %s\n", argc, argv[2]);
            ret = false;
        }
    }

    if(!ret)
    {
        printHelpRecv();
    }
    else
    {
        C_LOG_INFO("Parse result of einctest recv:\n");
        C_LOG_INFO("ch_id[%d], src[%d]\n",
                    param.recv_param.ch_id, param.recv_param.src);
    }

    return ret;
}

bool parseCmdTestcase(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;

    initArgParam(param);
    /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    if((argc != 3) || (memcmp(argv[1], "tc", 2) != 0))
    {
        C_LOG_ERR("param not enough, argc = %d\n", argc);
        ret = false;
    }
    else 
    {
        param.tc_param.tc_num = static_cast<uint8_t>(atoi(argv[2]));
    }

    return ret;
}

/* PRQA S 2839 EOF #RB_DEVIATION_PJ-W3_qacpp_2839 */

bool parseTestloopback(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;

    initArgParam(param);

    if(((argc != 4) && (argc != 5)) || (strcmp(argv[1], "testloopback") != 0))
    {
        C_LOG_ERR("param not enough, argc = %d\n", argc);
        ret = false;
    }
    else if(isValidNode(argv[2]))
    {
        param.testlb_param.node_id = EincConfig::getInstance()->getNodeIdByName(std::string(argv[2]));

        param.testlb_param.test_num = static_cast<int32_t>(atoi(argv[3]));

        if(param.testlb_param.test_num < 1 || param.testlb_param.test_num > 360000/*1 hour*/ )
        {
            C_LOG_ERR("test num over limit\n");
            ret = false;
        }
        else
        {
            if(argc == 5)
            {
                param.testlb_param.payload_len = static_cast<int32_t>(atoi(argv[4]));
                if((param.testlb_param.payload_len < 5) || (param.testlb_param.payload_len > 4096))
                {
                    C_LOG_ERR("invalid payload number %d\n", param.testlb_param.payload_len);
                    ret = false;
                }
            }
        }
    }
    else
    {
        C_LOG_ERR("dest node %s is wrong\n", argv[2]);
        ret = false;
    }

    return ret;
}

bool parseCmdMonitor(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;

    initArgParam(param);

    if(argc < 3)
    {
        C_LOG_ERR("param not enough, argc = %d\n", argc);
        ret = false;
    }
    else
    {
        ClientMonitorShm::getInstance().init();

        uint8_t node_id = TARGET_NODE_MASTER_MCU;
        if (argc == 4)
        {
            node_id = EincConfig::getInstance()->getNodeIdByName(argv[3]);
        }
        
        if(memcmp(argv[2], "trans", 5) == 0)
        {
            ClientMonitorShm::getInstance().qry(platform::inc::MON_CMD_QRY_TRANS_STATUS, node_id);
        }
        else if(memcmp(argv[2], "delay", 5) == 0)
        {
            ClientMonitorShm::getInstance().qry(platform::inc::MON_CMD_QRY_TRANS_DELAY, node_id);
        }
        else if(memcmp(argv[2], "err", 3) == 0)
        {
            ClientMonitorShm::getInstance().qry(platform::inc::MON_CMD_QRY_EINC_ERR, node_id);
        }
        else
        {
            C_LOG_ERR("argv[2] invalid, = %s\n", argv[2]);
            ret = false;
        }
    }

    if(!ret)
    {
        printHelpMonitor();
    }

    return ret;
}

bool parseCmdInject(int32_t argc, char *argv[], ArgParamT& param)
{
    bool ret = true;

    initArgParam(param);

    uint8_t ch_id   = CHAN_ID_INVALID;

    if(argc != 7)     
    {
        C_LOG_ERR("param not enough, argc = %d\n", argc);
        ret = false;
    }
    else if(strcmp(argv[1], "inject") != 0)
    {
        C_LOG_ERR("command[%s] not inject\n", argv[1]);
        ret = false;
    }
    else if((strcmp(argv[2], "ul") != 0) && (strcmp(argv[2], "dl") != 0))
    {
        C_LOG_ERR("direction[%s] not ul or dl\n", argv[2]);
        ret = false;
    }
    else if((strcmp(argv[3], "sync") != 0) && (strcmp(argv[3], "async") != 0))
    {
        C_LOG_ERR("trx mode[%s] not sync or async\n", argv[3]);
        ret = false;
    }
    else if(TARGET_NODE_INVALID == EincConfig::getInstance()->getNodeIdByName(std::string(argv[4])))
    {
        C_LOG_ERR("node[%s] is invalid NODE\n", argv[4]);
        ret = false;
    }
    else if((ch_id = EincConfig::getInstance()->getChannelId(std::string(argv[5]))) == CHAN_ID_INVALID)
    {
        C_LOG_ERR("channel[%s] is invalid\n", argv[5]);
        ret = false;
    }
    else 
    {
        if(strcmp(argv[2], "dl") == 0)
        {
            param.inject_param.dir = platform::inc::INC_DOWN;
        }
        else
        {
            param.inject_param.dir = platform::inc::INC_UP;
        }

        if(strcmp(argv[3], "async") == 0)
        {
            param.inject_param.trx_mode = platform::inc::INC_ASYNC;
        }
        else
        {
            param.inject_param.trx_mode = platform::inc::INC_SYNC;
        }

        param.inject_param.node_id = EincConfig::getInstance()->getNodeIdByName(std::string(argv[4]));
        param.inject_param.ch_id = ch_id;
        param.inject_param.idx = static_cast<uint8_t>(atoi(argv[6]));

        ClientErrInjectShm::getInstance().init();
        ClientErrInjectShm::getInstance().injectErr(param.inject_param.dir,
                                                   param.inject_param.trx_mode,
                                                   param.inject_param.node_id,
                                                   param.inject_param.ch_id,
                                                   param.inject_param.idx);
    }

    return ret;
}

void handleCmdSend(const ArgParamT& param)
{
    std::string str_inst_id;
    EincConfig::getInstance()->getChannelInstance(param.send_param.ch_id, str_inst_id);
    
    if(str_inst_id.empty())
    {
        C_LOG_ERR("Empty channel instance string, channel id = %d\n", static_cast<int32_t>(param.send_param.ch_id));
        return;
    }

    ara::com::InstanceIdentifier inst_identifier(str_inst_id.c_str());
    EincClientHandler *_einc_client_handler = new EincClientHandler(inst_identifier);

    if(!_einc_client_handler->findAndSubscribeEinc(true))
    {
        C_LOG_ERR("findAndSubscribeEinc failed, instance identifier = %s\n", str_inst_id.c_str());
        return; 
    }

    if(!param.send_param.file_name.empty())
    {
        //read data from file
        C_LOG_INFO("Try to send file %s\n", param.send_param.file_name.c_str());
        readFromFileAndSendData(param, _einc_client_handler);
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    }
    else
    {
        //no data file, get data from input
        loopGetInputAndSendData(param, _einc_client_handler);
    }
}

void handleCmdRecv(const ArgParamT& param)
{
    std::string str_inst_id;
    EincConfig::getInstance()->getChannelInstance(param.recv_param.ch_id, str_inst_id);

    if(str_inst_id.empty())
    {
        C_LOG_ERR("Empty channel instance string, channel id = %d\n", static_cast<int32_t>(param.recv_param.ch_id));
        return;
    }

    ara::com::InstanceIdentifier inst_identifier(str_inst_id.c_str());
    EincClientHandler *_einc_client_handler = new EincClientHandler(inst_identifier);

    if(!_einc_client_handler->findAndSubscribeEinc(false))
    {
        C_LOG_ERR("findAndSubscribeEinc failed, instance identifier = %s\n", str_inst_id.c_str());
        return; 
    }

    loopRecvData(param, _einc_client_handler);
}

void handleCmdTestcase(const ArgParamT& param )
{
    bool ret = EincTestCase::getInstance()->doTest(param.tc_param.tc_num);

    if(ret)
    {
        C_LOG_INFO("Succeeded in running EINC test case [%d]\n", param.tc_param.tc_num);
    }
    else
    {
        C_LOG_INFO("Failed in running EINC test case [%d]\n", param.tc_param.tc_num);
    }
}

void handleTestloopback(const ArgParamT& param )
{
    ara::com::InstanceIdentifier inst_identifier(INST_IDENTIFIER_LOOPBACK_TEST);
    EincTestLoopbackHandler testlb_handler(inst_identifier);

    if(!testlb_handler.findAndSubscribeEinc(param.testlb_param.test_num))
    {
        C_LOG_ERR("findAndSubscribeEinc failed, instance identifier = %s\n", INST_IDENTIFIER_LOOPBACK_TEST.c_str());
        return; 
    }

    testlb_handler.setCompareParam(param.testlb_param.payload_len);

    C_LOG_INFO("Sending loopback data %d times ...\n", param.testlb_param.test_num);
    int32_t i = 0;
    while(i < param.testlb_param.test_num)
    {
        if(((i + 1) % 20) == 0)
        {
            C_LOG_INFO("sending number %d\r", i + 1);
            static_cast<void>(fflush(stdout));
        }

        std::vector<uint8_t> msg_data(param.testlb_param.payload_len - 1, 0x1b);
        std::ignore = testlb_handler.sendEincData(param.testlb_param.node_id, 0x1b, msg_data);
        ++ i;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    C_LOG_INFO("\n");

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    static_cast<void>(testlb_handler.sendRecvEqual());
}

void handleCmdMonitor(const ArgParamT& param)
{
    static_cast<void>(param);
}

void handleCmdInject(const ArgParamT& param)
{
    static_cast<void>(param);
}

/* PRQA S 2300 EOF #RB_DEVIATION_PJ-W3_qacpp_2300 */
/* PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400 */
using ArgCmdParser = std::function<bool(int32_t, char**, ArgParamT&)>;
using ArgCmdHandler = std::function<void(const ArgParamT&)>;

std::map<std::string, ArgCmdParser> _map_cmd_parser = {
    {"send", &parseCmdSend },
    {"recv", &parseCmdRecv},
    {"tc", &parseCmdTestcase},
    {"testloopback", &parseTestloopback},
    {"mon", &parseCmdMonitor },
    {"inject", &parseCmdInject }
};

std::map<std::string, ArgCmdHandler> _map_cmd_handler = {
    {"send", &handleCmdSend },
    {"recv", &handleCmdRecv },
    {"tc", &handleCmdTestcase},
    {"testloopback", &handleTestloopback},
    {"mon", &handleCmdMonitor },
    {"inject", &handleCmdInject }
};

void sigHandler(int32_t f_sig)
{
    C_LOG_INFO("sigHandler %d\n", f_sig);
    std::ignore = f_sig;

    _main_loop = false;

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    // caught SIGINT or SIGTERM, now exit gracefully
    ara::core::Result<void> rt{ara::core::Deinitialize()};
    static_cast<void>(rt);
    exit(EXIT_SUCCESS); /* PRQA S 5024 #RB_DEVIATION_PJ-W3_certcppcm_5024 */
}

}
}

using namespace wave3::einc;

int32_t main(int32_t argc, char *argv[])
{
    try {
        if(argc < 2 || argc > 10 || argv == nullptr)
        {
            C_LOG_ERR("Too few or too many arguments %d\n", argc);
            printHelp();
            return EXIT_FAILURE;
        }

        std::vector<uint8_t> msg_data;
        std::string node = "MasterSoc";

        // Instantiate ara runtime with an unique application ID to connect to Com deamon
        static_cast<void>(ara::core::Initialize());
        std::string reg_name = "/EincClient";
        reg_name += std::to_string(time(nullptr));
        static_cast<void>(ara::Runtime::GetInstance(reg_name.c_str()));
        EincLoggerContext::getInstance().createLogger(std::make_shared<EincAraLogger>("EINC", "EINC Client Log"),
                                                    LOG_LEVEL_DEBUG);

        static_cast<void>(EincConfig::getInstance()->init(node));

        std::string arg_cmd = argv[1];

        ArgParamT arg_param;
        bool parse_ret = false;

        if(_map_cmd_parser.find(arg_cmd) != _map_cmd_parser.end())
        {
            ArgCmdParser func = _map_cmd_parser[arg_cmd];
            parse_ret = func(argc, argv, arg_param);
        }
        else
        {
            C_LOG_ERR("Unknown command %s\n", arg_cmd.c_str());
            printHelp();
            return EXIT_SUCCESS;
        }

        if(!parse_ret)
        {
            printHelp();
            ara::core::Result<void> rt{ara::core::Deinitialize()};
            static_cast<void>(rt);
            return(EXIT_SUCCESS);
        }

        struct sigaction act;
        static_cast<void>(sigemptyset(&act.sa_mask));
        act.sa_handler = &sigHandler;
        act.sa_flags = 0;
        if(-1 == sigaction(SIGINT, &act, nullptr))
        {
            C_LOG_ERR("Calling sigaction() failed");
            return(EXIT_FAILURE);
        }

        if(-1 == sigaction(SIGTERM, &act, nullptr))
        {
            C_LOG_ERR("Calling sigaction() failed");
            return(EXIT_FAILURE);
        }

        if(_map_cmd_handler.find(arg_cmd) != _map_cmd_handler.end())
        {
            ArgCmdHandler func = _map_cmd_handler[arg_cmd];
            func(arg_param);
        }
        else
        {
            C_LOG_ERR("Unknown command %s\n", arg_cmd.c_str());
            return EXIT_SUCCESS;
        }

        ara::core::Result<void> rt{ara::core::Deinitialize()};
        static_cast<void>(rt);

        return(EXIT_SUCCESS);
    }
    catch (...) {
        // std::cout << "Caught an exception of EincClient";
        return EXIT_FAILURE;
    }
}
