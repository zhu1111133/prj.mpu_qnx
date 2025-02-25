#include <iostream>
#include <memory>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "NvEpl.h"

#include "einc_log.h"
#include "einc_config.h"
#include "einc_safety_err.h"
#include "einc_safety_handler.h"
#include "einc_monitor.h"
#include "einc_data_handler.h"
#include "einc_err.h"
#include "gtest/gtest.h"
#include "einc_task.h"
#include "einc_transceiver_if.h"
#include "stub.h"

using namespace wave3::einc;

class TestTransceiver: public ::testing::Test
{
protected:
    void SetUp() override {
        EincLoggerContext::getInstance().createLogger(std::make_shared<EincAraLogger>("EINC", "EINC Server Log"),
                                                  LOG_LEVEL_DEBUG);
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
    
    std::string _basic_config_file = "einc/einc_basic_config_ut.json";
};

TEST_F(TestTransceiver, tc1_UdpSend)
{
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    std::string target_ip = "10.43.0.147";
    uint16_t target_port = 34502;

    for(uint8_t node_id = 1; node_id <= 4; node_id ++) //loop from master soc to slave mcu
    {       
        udp_tx.initTarget(node_id, target_ip, target_port);
    }

    uint8_t buf[10];
    memset(buf, 0x00, sizeof(buf));
    int err = 0;
    int ret = udp_tx.send(TARGET_NODE_MASTER_MCU, buf, 10, err);
    EXPECT_EQ(ret, -1);

    udp_tx._udp_sockfd = 2; 
    ret = udp_tx.send(TARGET_NODE_MASTER_MCU, buf, 10, err);
    EXPECT_EQ(ret, -1);

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    ret = udp_tx.send(TARGET_NODE_MASTER_MCU, buf, 10, err);
    EXPECT_EQ(ret, 10);
    EXPECT_EQ(err, ERR_NONE);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc2_loopbackRecvEvent)
{
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);
    EincUdpTransceiver::srvRecvEvent(&udp_tx);

    std::string self_node = "MasterSoc";

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr); 

    EincConfig::getInstance()->init(self_node);
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);                                                  

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(50007);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(1);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc2_2_loopbackRecvEvent)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr); 
    
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    sleep(1);
    udp_tx._do_recv = true;
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();
                                                   
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(50007);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(2);
    udp_tx._do_recv = false;

    EincConfig::getInstance()->deinit();
}

ssize_t recvfrom_stub(int sockfd, void *buf, size_t len, int flags,
                        struct sockaddr *src_addr, socklen_t *addrlen)
{
    return -1;
}

TEST_F(TestTransceiver, tc2_3_loopbackRecvEvent)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr); 
    
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);

    udp_tx._do_recv = true;
    Stub stub;
    stub.set(recvfrom, recvfrom_stub);
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();

    sleep(2);
    udp_tx._do_recv = false;
    stub.reset(recvfrom);
    sleep(2);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc3_srvRecvEvent)
{
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);
    EincUdpTransceiver::srvRecvEvent(&udp_tx);

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(34501);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));

        udp_tx._ut_src_node = 1;
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));

        sleep(1);
        udp_tx._ut_src_node = 10;
        ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
        
        sleep(1);

        TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                            std::placeholders::_2,
                                                            std::placeholders::_3,
                                                            std::placeholders::_4,
                                                            std::placeholders::_5,
                                                            std::placeholders::_6);
        
        udp_tx.setRecvHandler(func, nullptr);
        udp_tx._ut_src_node = 4;
        ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }

    sleep(2);
    EincConfig::getInstance()->deinit();
}

int socket_stub(int domain, int type, int protocol)
{
    return -1;
}

int setsockopt_stub(int sockfd, int level, int optname,
                const void *optval, socklen_t optlen)
{
    return -1;
}

TEST_F(TestTransceiver, tc4_EincUdpTransceiver_init_error)
{
    Stub stub;
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    
    stub.set(socket, socket_stub);
    int ret = udp_tx.initSrv(src_ip, src_port);
    EXPECT_EQ(ret, -1);

    stub.reset(socket);

    stub.set(setsockopt, setsockopt_stub);
   
    ret = udp_tx.initSrv(src_ip, src_port);
    EXPECT_EQ(ret, 0);
    stub.reset(setsockopt);

}

TEST_F(TestTransceiver, tc5_EincUdpTransceiver_init_error)
{
    Stub stub;
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);
    std::string src_ip = "127.0.0.1";
    uint16_t src_port = 50007;
    
    stub.set(socket, socket_stub);
    int ret = udp_tx.initSrv(src_ip, src_port);
    EXPECT_EQ(ret, -1);
    stub.reset(socket);

    stub.set(setsockopt, setsockopt_stub);
    ret = udp_tx.initSrv(src_ip, src_port);
    EXPECT_EQ(ret, 0);
    stub.reset(setsockopt);
}

TEST_F(TestTransceiver, tc6_EincUdpTransceiver_rvRecvEvent_invalid_node)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr);

    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    sleep(1);
    udp_tx._do_recv = true;
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();
       
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(34501);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        udp_tx._ut_src_node = 10;
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(2);
    udp_tx._do_recv = false;

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc7_EincUdpTransceiver_srvRecvEvent_countErrMsg)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr);
    
    // int fake_func = 0x123456;
    // TransRecvHandlerT fake_handler = [fake_func](uint8_t, uint8_t *, uint32_t, void *, uint8_t&, uint8_t&){};
    // udp_tx._recv_handler = fake_handler; //wrong func address
    
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    sleep(1);
    udp_tx._do_recv = true;
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();
                                                   
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(34501);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        udp_tx._ut_src_node = 1; //master SOC
        EincDataHandler::getInstance()->_protocol_decided = false;
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(2);
    udp_tx._do_recv = false;

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc7_2_EincUdpTransceiver_srvRecvEvent_countErrMsg)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                          std::placeholders::_2,
                                                          std::placeholders::_3,
                                                          std::placeholders::_4,
                                                          std::placeholders::_5,
                                                          std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr);
    
    // int fake_func = 0x123456;
    // TransRecvHandlerT fake_handler = [fake_func](uint8_t, uint8_t *, uint32_t, void *, uint8_t&, uint8_t&){};
    // udp_tx._recv_handler = fake_handler; //wrong func address
    
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    sleep(1);
    udp_tx._do_recv = true;
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();
                                                   
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(34501);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        udp_tx._ut_src_node = 1; //master SOC
        EincDataHandler::getInstance()->_protocol_decided = false;
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(2);
    udp_tx._do_recv = false;

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc8_EincUdpTransceiver_rvRecvEvent_sync_trx)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincUdpTransceiver  udp_tx(UdpTransceiverType::SYNC); //SYNC TRX

    TransRecvHandlerT func = std::bind(EincDataHandler::handleUplinkFrame, std::placeholders::_1, 
                                                                            std::placeholders::_2,
                                                                            std::placeholders::_3,
                                                                            std::placeholders::_4,
                                                                            std::placeholders::_5,
                                                                            std::placeholders::_6);
    udp_tx.setRecvHandler(func, nullptr);
    
    std::string src_ip = EincConfig::getInstance()->getSelfNodeIp();
    uint16_t src_port = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    udp_tx.initSrv(src_ip, src_port);
    sleep(1);
    udp_tx._do_recv = true;
    std::thread th(EincUdpTransceiver::srvRecvEvent, &udp_tx);
    th.detach();
                                                   
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
    if(sockfd < 0)
    {
        perror("_sockfd socket error\n");
    }
    else
    {  
        struct sockaddr_in dest_sockaddr;              
        memset(&dest_sockaddr, 0x00, sizeof(dest_sockaddr));
        dest_sockaddr.sin_family = AF_INET;
        dest_sockaddr.sin_port = htons(34501);
        dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        
        uint8_t buf[10];
        memset(buf, 0x00, sizeof(buf));
        ssize_t ret = sendto(sockfd, buf, 10, 0,(struct sockaddr*) &dest_sockaddr,sizeof(struct sockaddr_in));
    }
    sleep(2);
    udp_tx._do_recv = false;

    EincConfig::getInstance()->deinit();
}

TEST_F(TestTransceiver, tc9_EincUdpTransceiver_srvRecvEvent_bindfail)
{
    EincUdpTransceiver  udp_tx(UdpTransceiverType::ASYNC);
    udp_tx._udp_sockfd = 10;
    EincUdpTransceiver::srvRecvEvent(&udp_tx);
}