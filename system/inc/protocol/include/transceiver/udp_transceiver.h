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

#ifndef UDP_TRANSCEIVER_H_
#define UDP_TRANSCEIVER_H_

#include <string>
#include <sstream>
#include <cctype>
#include <vector>
#include <algorithm>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <memory>
#include <thread>
#include <netinet/in.h>
#include "transceiver.h"



namespace platform {
namespace inc {

const std::string Invalid_IP = "0.0.0.0";
constexpr int32_t Invalid_Port = 0;
constexpr int32_t Invalid_FD = -1;
constexpr uint32_t UDP_BIND_RETRY_TIMES = 5;
constexpr uint32_t UDP_BIND_RETRY_PERIOD = 200;


struct UDP_Node
{
    std::string ip;
    int32_t    port;

    UDP_Node(std::string ip = Invalid_IP, uint16_t port = Invalid_Port)
        :ip(ip),port(port)
    {

    }

    bool isValidate()
    {
        if((ip != Invalid_IP) && (isValidIPv4Address(ip)) && (port != 0))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    bool isValidIPv4Address(const std::string& ip)
    {
        std::istringstream iss(ip);
        std::string token;
        int num = 0;

        int count = 0; 
        while (std::getline(iss, token, '.')) {
            /* PRQA S 3116 EOF # This is Risk-free */
            if (token.empty() || token.size() > 3 || !std::all_of(token.begin(), token.end(), ::isdigit)) {
                return false;
            }

            std::istringstream(token) >> num;
            if (num < 0 || num > 255) {
                return false;
            }

            count++;
        }

        return count == 4;
    }
};

const UDP_Node Invalid_Node(Invalid_IP, Invalid_Port);

void log_lsof();

class UdpTransceiver : public IncTransceiver {
public:
    explicit UdpTransceiver(uint8_t node_id, TransceiverType type, const std::string config, TransRecvHandler func = nullptr);
    ~UdpTransceiver() noexcept override;
    int32_t init() override;
    void start() override;
    int32_t parseConfigFile(const std::string configData) override;
    int32_t sendData(uint8_t* data_buf, uint32_t data_size) override;
    void recv() override;
private:

    UdpTransceiver(const UdpTransceiver&);
    UdpTransceiver& operator=(const UdpTransceiver&)&;

    int32_t bind();
    void setSockaddr(sockaddr_in& sockaddr,UDP_Node node);
    bool validateConfig();
    bool validateSource(std::string ip);
    UDP_Node _source_node;
    UDP_Node _target_node;
    struct sockaddr_in _srv_sockaddr;
    struct sockaddr_in _target_sockaddr;
    int32_t _udp_sockfd;           /**< UDP Server bind socket fd*/
    std::atomic<bool> _do_recv;
    std::shared_ptr<std::thread> _th_recv;
};

}
}

#endif
