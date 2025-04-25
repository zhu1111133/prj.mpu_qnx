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

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>
#include <cstring>
#include <map>
#include <cerrno>
#include <fstream>
#include <thread>
#include <pthread.h>

#include "frame/inc_frame.h"
#include "transceiver/udp_transceiver.h"
#include "log/logger.h"
#include "error/error_code.h"
#include "nlohmann/json.hpp"


namespace platform {
namespace inc {

using json = nlohmann::json;

#ifndef INC_UT
void log_lsof() {
    std::string filepath = "/log/inc/";

    std::string command = "mkdir -p ";
    command += filepath;
    /*PRQA S 5031 EOF #The is debug code.*/
    int result = system(command.c_str());

    filepath += "debug_log";

    command = "touch ";
    
    command += filepath;

    result = system(command.c_str());

    INC_LOGI << "Record port use status to " << filepath << "..." << std::endl;

    #ifdef LINUX
    command = "lsof | grep -e 34501 -e 34503 >> " + filepath;
    #endif

    #ifdef QNX
    command = "sockstat >> " + filepath;
    #endif

    result = system(command.c_str());
    if (result == -1) {
        INC_LOGE << "Failed to run debug command!" << std::endl;
    } else {
        INC_LOGI << "Port use status saved to " << filepath << std::endl;
    }
}
#endif

UdpTransceiver::UdpTransceiver(uint8_t node_id, TransceiverType type, const std::string config, TransRecvHandler func)
    : IncTransceiver(node_id, type, config, func),
      _source_node(),
      _target_node(),
      _srv_sockaddr(),
      _target_sockaddr(),
      _udp_sockfd(Invalid_FD),
      _do_recv(false),
      _th_recv(nullptr)
{
    INC_LOGI << "UdpTransceiver constructor";
    setSockaddr(_srv_sockaddr,  Invalid_Node);
    setSockaddr(_target_sockaddr,  Invalid_Node);
}

UdpTransceiver::~UdpTransceiver()
{
    try
    {
        INC_LOGI << "UdpTransceiver destructor type : " << static_cast<int32_t>(_type);

        if (_th_recv != nullptr && _th_recv->joinable())
        {
            _do_recv = false;
            _th_recv->join();
        }
        INC_LOGI << "Already exit thread of recv, type : " << static_cast<int32_t>(_type);

        if(_udp_sockfd != -1)
        {
            if (close(_udp_sockfd) == 0)
            {
                INC_LOGI << "close _udp_sockfd Successful";
            }
            else
            {
                /*PRQA S 4751 EOF #The is false positive. strerror*/
                INC_LOGE << "close _udp_sockfd Failed : " << strerror(errno);
            }
            _udp_sockfd = -1;
        }
        INC_LOGI << " UdpTransceiver destruct successful type : " << static_cast<int32_t>(_type);
        _type = TransceiverType::INVALID;
    }
    catch (...) {
        INC_LOGE << "An exception occurred, but it was caught!";
    }
}

int32_t UdpTransceiver::init()
{
    INC_LOGI << "Enter UdpTransceiver::init";
    int32_t ret = ERR_NONE;
    ret = parseConfigFile(_config);
    if (ret == ERR_NONE)
    {
        _udp_sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if(_udp_sockfd < 0)
        {
            perror("_udp_sockfd socket error\n");
            ret = ERR_INIT_UDP_ERROR;
        }
        else
        {
            constexpr int32_t reuse = 1;
            ret = setsockopt(_udp_sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int32_t));
            if(ret < 0)
            {
                ret = ERR_INIT_UDP_ERROR;
                /*PRQA S 4751 EOF #The is false positive. strerror*/
                INC_LOGE << "setsockopt _udp_sockfd SO_REUSEADDR error" << strerror(errno);
            }
            else
            {
                /*PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080*/
                setSockaddr(_srv_sockaddr, _source_node);
                setSockaddr(_target_sockaddr, _target_node);
                ret = bind();
                return ret;
            }
        }
    }
    return ret;
}

void UdpTransceiver::start()
{
    //start recv thread
    _do_recv = true;
    _th_recv = std::make_shared<std::thread>(&UdpTransceiver::recv, this);
}

void UdpTransceiver::recv()
{
    INC_LOGI << "ENTER UdpTransceiver::recv for " << toString(_type) << ", socket fd =" << _udp_sockfd;
    // set thread name
    std::string th_name = "UDP_Recv_";
    th_name += toString(_type);
    static_cast<void>(pthread_setname_np(pthread_self(), th_name.c_str()));
    /*Bind socket with address struct*/

    uint8_t recv_buf[FRAME_LEN_MAX_SIZE_V10 + 1] = {0};
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);

    INC_LOGI << "ENTER Recv loop for trx type " << toString(_type);

    fd_set readfds;
    struct timeval tv;
    /*PRQA S 3145 EOF #The is false positive.*/
    /*PRQA S 4079 EOF #The is false positive.*/
    while(_do_recv)
    {
        FD_ZERO(&readfds);
        FD_SET(_udp_sockfd, &readfds);

        tv.tv_sec = 0;
        tv.tv_usec = 100000;

        const int select_result = select(_udp_sockfd + 1, &readfds, nullptr, nullptr, &tv);

        if (select_result < 0)
        {
            INC_LOGE << "select error: " << strerror(errno) << ", trx type" << static_cast<int32_t>(_type);
            continue;
        }
        else if (select_result == 0)
        {
            continue;
        }
        else
        {
            /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
            std::ignore = memset(recv_buf, 0x00, sizeof(recv_buf));
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            const ssize_t recv_len = recvfrom(_udp_sockfd, recv_buf, sizeof(recv_buf) - 1, 0, reinterpret_cast<struct sockaddr *>(&client_addr), &addrlen);
            if( recv_len < 0)
            {
                //necessaryt statt status
                INC_LOGE << "recv from err = " << strerror(errno) << ", trx type" << toString(_type);
                continue;
            }

            std::string dataSourceIp = inet_ntoa(client_addr.sin_addr);
            if(validateSource(dataSourceIp))
            {
                try
                {
                    /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
                    _recv_handler(_id, recv_buf, static_cast<uint32_t>(recv_len));
                }
                catch (const std::exception &e)
                {
                    INC_LOGE << "Catch an exception for _recv_handler" << e.what() << "with trx type" << toString(_type);
                    /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
                    IncLogUtil::getInstance().traceMsgData(recv_buf, static_cast<uint32_t>(recv_len));
                }
            }
            else
            {
                INC_LOGE << "!!Recv EINC data from invalid Node , It's IP : " << dataSourceIp << "with trx type" << toString(_type);
                /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
                IncLogUtil::getInstance().traceMsgData(recv_buf, static_cast<uint32_t>(recv_len));
            }
        }
    }
    INC_LOGI << "Exit recv thread";
}

int32_t UdpTransceiver::parseConfigFile(const std::string configData)
{
    INC_LOGI << "Enter UdpTransceiver::parseConfigFile";
    // Parse the JSON string into a json object
    json config;
    try {
        config = json::parse(configData);
    } catch (const json::exception& e) {
        INC_LOGE << "Failed to parse JSON: " << e.what();
        return ERR_FILE_CFG_INVALIDATE; // Return error code if JSON parsing fails;
    }

    _source_node.ip = config["SouceIP"];

    if (TransceiverType::ASYNC == _type)
    {
        _source_node.port = config["SourceAsyncPort"];
    }
    else
    {
        _source_node.port = config["SourceSyncPort"];
    }

    INC_LOGI << "_source_node IP : " << _source_node.ip << " port : " << _source_node.port;

    _target_node.ip = config["TargetIP"];
    if (TransceiverType::ASYNC == _type)
    {
        _target_node.port = config["TargetAsyncPort"];
    }
    else
    {
        _target_node.port = config["TargetSyncPort"];
    }

    INC_LOGI << "_target_node IP : " << _target_node.ip << " port : " << _target_node.port;
    
    if (validateConfig())
    {
        return ERR_NONE;
    }
    else
    {
        return ERR_FILE_CFG_INVALIDATE;
    }
}

bool UdpTransceiver::validateConfig()
{
    if(_source_node.isValidate() && _target_node.isValidate())
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool UdpTransceiver::validateSource(std::string ip)
{
    if (ip == _target_node.ip)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int32_t UdpTransceiver::bind()
{
    INC_LOGI << "ENTER UdpTransceiver::bind for " << toString(_type) << ", socket fd =" << _udp_sockfd;
    /*Bind socket with address struct*/
    uint32_t count = 0;
    while(count < UDP_BIND_RETRY_TIMES)
    {
        if(_udp_sockfd < 0)
        {
            INC_LOGW << "bind failed, trx type " << toString(_type);
            count = UDP_BIND_RETRY_TIMES;
        }
        else
        {
            /*PRQA S 1436 EOF #RB_DEVIATION_PJ-W3_qacpp_1436*/
            /*PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030*/
            if(::bind(_udp_sockfd, reinterpret_cast<struct sockaddr *>(&(_srv_sockaddr)), sizeof(_srv_sockaddr)) < 0)
            {
                INC_LOGE << "count = " << count << " recv bind error : " << strerror(errno) << ", trx type : " << toString(_type);
                count ++;
                #ifndef INC_UT
                // record log
                log_lsof();

                setSockaddr(_srv_sockaddr, _source_node);
                close(_udp_sockfd);

                _udp_sockfd = socket(AF_INET, SOCK_DGRAM, 0);
                if(_udp_sockfd < 0)
                {
                    INC_LOGE << "recreate _udp_sockfd socket error";
                    count = UDP_BIND_RETRY_TIMES + 1;
                    break;
                }
                else
                {
                    constexpr int32_t reuse = 1;
                    INC_LOGI << "recreate _udp_sockfd socket successful fd : " << _udp_sockfd;
                    if(setsockopt(_udp_sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int32_t)) < 0)
                    {
                        INC_LOGE << "setsockopt _udp_sockfd SO_REUSEADDR error" << strerror(errno);
                        count = UDP_BIND_RETRY_TIMES + 1;
                        break;
                    }
                }
                #endif
            }
            else
            {
                INC_LOGI << "Bind successful port : " << ntohs(_srv_sockaddr.sin_port) << ", trx type : " << toString(_type);
                break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(UDP_BIND_RETRY_PERIOD));
    }

    if(count >= UDP_BIND_RETRY_TIMES)
    {
        INC_LOGE << "Bind failed in 10 sec for trx type " << toString(_type);
        return ERR_INIT_UDP_PORT_BIND_ERROR;
    }
    else
    {
        INC_LOGI << "Bind successful for trx type " << toString(_type) << " retry times : " << count;
        return ERR_NONE;
    }
}

void UdpTransceiver::setSockaddr(sockaddr_in& sockaddr, UDP_Node node)
{
    std::ignore = memset(&sockaddr, 0x00, sizeof(sockaddr));
    sockaddr.sin_family = AF_INET;
    sockaddr.sin_port = htons(static_cast<uint16_t>(node.port));
    sockaddr.sin_addr.s_addr = inet_addr(node.ip.c_str());
    /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    std::ignore = memset(sockaddr.sin_zero, '\0', sizeof(sockaddr.sin_zero)); /*PRQA S 3840 ++*/
}

int32_t UdpTransceiver::sendData(uint8_t* data_buf, uint32_t data_size)
{
    int32_t ret_code = ERR_NONE;
    if(_udp_sockfd == -1)
    {
        INC_LOGE << "Invalid _udp_sockfd";
        ret_code = ERR_INIT_UDP_ERROR;
        return ret_code;
    }

    // serialized sending to avoid MCU rx buffer overflow
    const std::lock_guard<std::mutex> lck (_mtx_send);
    ret_code = static_cast<int32_t>(sendto(_udp_sockfd, data_buf, data_size, 0, reinterpret_cast<struct sockaddr *>(&(_target_sockaddr)), sizeof(_target_sockaddr)));

    if (ret_code  <  0)
    {
        ret_code = ERR_SEND_FAIL;
        INC_LOGE << "Sendto failed, ret = " << ret_code << ", err = " << strerror(errno);
    }

    return ret_code;
}

}
}
