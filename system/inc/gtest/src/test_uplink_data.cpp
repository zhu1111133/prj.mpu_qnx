#include <iostream>
#include <memory>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <net/if.h>

#include "einc_log.h"
#include "einc_config.h"
#include "einc_data_handler.h"
#include "einc_err.h"
#include "einc_task.h"
#include "gtest/gtest.h"

#include "com/bosch/wave3/einc/eincinterface_skeleton.h"

using namespace wave3::einc;

typedef struct stuIPHEADER
{
        unsigned char h_lenver;			// 8bit 4bit版本 + 4bit首部长度 (h_lenver &0xf) * 4
        unsigned char tos;				// 8bit 服务类型
        unsigned short total_len;		// 16bit 总长度(字节数)
        unsigned short ident;			// 16bit 标识
        unsigned short frag_and_flags;	// 16bit 3bit标志 + 13bit片偏移
        unsigned char ttl;				// 8bit 生存时间(TTL)
        unsigned char proto;			// 8bit 上层协议
        unsigned short checksum;		// 16bit 检验和
        unsigned int sourceIP;			// 32bit 源IP地址
        unsigned int destIP;			// 32bit 目的IP地址
}IPHEADER, *LPIPHEADER;

typedef struct _UDP_HEADER {
    unsigned short    nSourPort ;            // 源端口号
    unsigned short    nDestPort ;            // 目的端口号
    unsigned short    nLength ;				 // 数据包长度
    unsigned short    nCheckSum ;            // 校验和
} UDP_HEADER, *PUDP_HEADER ;

typedef struct _PSD_HEADER{
	unsigned long         saddr;	//源IP地址               
	unsigned long         daddr;	//目的IP地址
	char                  mbz;		//置空(0)
	char                  ptcl;		//协议类型
	unsigned short        plen;     //TCP/UDP数据包的长度(即从TCP/UDP报头算起到数据包结束的长度 单位:字节)
} UDP_PSDHEADER,*PUDP_PSDHEADER ;

#define DEST_IP "127.0.0.1"
#define SRC_IP  "10.43.0.147"

class TestUplinkData: public ::testing::Test
{
protected:
    void SetUp() override {
        EincLoggerContext::getInstance().createLogger(std::make_shared<EincAraLogger>("EINC", "EINC Server Log"),
                                                  LOG_LEVEL_DEBUG);
        std::cout << "SetUp runs before each case." << std::endl;

        if(_sockfd == -1)
        {
            _sockfd = socket(AF_INET, SOCK_DGRAM, 0); //socket RAW
            if(_sockfd < 0)
            {
                perror("_sockfd socket error\n");
                _sockfd = -1;
            }
            else
            {                
                memset(&_dest_sockaddr, 0x00, sizeof(_dest_sockaddr));
                _dest_sockaddr.sin_family = AF_INET;
                _dest_sockaddr.sin_port = htons(34501);
                _dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
            }
        }

        EXPECT_NE(_sockfd, -1);

        //!!!!No root rights to create SOCK_RAW socket....., so the source IP can't be pretended.
        // if(_sockfd == -1)
        // {
        //     _sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_UDP); //socket RAW
        //     if(_sockfd < 0)
        //     {
        //         perror("_sockfd socket error\n");
        //         _sockfd = -1;
        //     }
        //     else
        //     {
        //         bool flag = true;
        //         setsockopt(_sockfd, IPPROTO_IP, IP_HDRINCL, (char*)&flag, sizeof(flag));

        //         struct timeval nTimeOver={10,0};
        //         setsockopt(_sockfd, SOL_SOCKET, SO_SNDTIMEO, (char*)&nTimeOver,sizeof(struct timeval));
                
        //         memset(&_dest_sockaddr, 0x00, sizeof(_dest_sockaddr));
        //         _dest_sockaddr.sin_family = AF_INET;
        //         _dest_sockaddr.sin_port = htons(34501);
        //         _dest_sockaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

        //         struct ifreq ifr;
        //         memset(&ifr, 0, sizeof(ifr));
        //         strncpy(ifr.ifr_name, "eincut01", strlen("eincut01"));
        //         setsockopt(_sockfd, SOL_SOCKET, SO_BINDTODEVICE, (char *)&ifr, sizeof(ifr));
        //     }
        // }

        // EXPECT_NE(_sockfd, -1);
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }

    void deinitEincDataHandlerUdptrxPtrFirst()
    {
        //UDP transceiver uses block function recvfrom which can't be return without reception of data,
        //so make recvfrom return by free socket fd
        EincDataHandler::getInstance()->_aa_trx.reset();
        EincDataHandler::getInstance()->_aa_trx = nullptr;
        EincDataHandler::getInstance()->_ss_trx.reset();
        EincDataHandler::getInstance()->_ss_trx = nullptr;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    unsigned short CalculateChecksum(char *buffer1, int len1, char *buffer2, int len2)
    {
        unsigned long checksum=0;
        unsigned short* buffer;
        int i=0;
        buffer = (unsigned short*) buffer1;
        for (i=0; i<int(len1/sizeof(unsigned short)); i++)
            checksum += buffer[i];
        
        buffer = (unsigned short*) buffer2;
        for (i=0; i<int(len2/sizeof(unsigned short)); i++)
            checksum += buffer[i];
        
        if ((len2 & 0x1) != 0) 
            checksum += (unsigned char) buffer2[len2-1];
        
        checksum = (checksum >> 16) + (checksum & 0xffff);
        checksum += (checksum >>16); 
        return (unsigned short)(~checksum); 
    }

    void FinalIPHeader(char *pIpAndDataBuffer, int length)
    {
        IPHEADER* pIpHeader = (IPHEADER*) pIpAndDataBuffer;
        char* pDataBuffer = pIpAndDataBuffer + sizeof(IPHEADER);
        int dataLen = length - sizeof(IPHEADER);
        pIpHeader->checksum = CalculateChecksum(pIpAndDataBuffer, sizeof(IPHEADER), pDataBuffer, dataLen);
        pIpHeader->checksum = CalculateChecksum(pIpAndDataBuffer, sizeof(IPHEADER), pDataBuffer, 0);
    }
    
 
    void FinalUdpHeader(char *pUdpAndDataBuffer, int length)
    {
        UDP_PSDHEADER UDP_PSD_HEADER;
        memset(&UDP_PSD_HEADER,0,sizeof(UDP_PSDHEADER));
        UDP_HEADER* pUdpHeader = (UDP_HEADER*) pUdpAndDataBuffer;
        char* pDataBuffer = pUdpAndDataBuffer + sizeof(UDP_HEADER);
        int dataLen = length - sizeof(UDP_HEADER);
        
        UDP_PSD_HEADER.saddr = inet_addr(SRC_IP);
        UDP_PSD_HEADER.daddr = inet_addr(DEST_IP);
        UDP_PSD_HEADER.mbz   = 0; 
        UDP_PSD_HEADER.ptcl  = IPPROTO_UDP; 
        UDP_PSD_HEADER.plen  = htons(length); 
        
        pUdpHeader->nCheckSum = CalculateChecksum((char*) &UDP_PSD_HEADER, sizeof(UDP_PSD_HEADER), pUdpAndDataBuffer, length);
    
    }
 
    void ConstructUdpHeader(UDP_HEADER *pUdpHeader, int dataLength)
    {
        pUdpHeader->nSourPort	= htons((unsigned short)(34502));
        pUdpHeader->nDestPort	= htons((unsigned short)(34501));
        pUdpHeader->nLength	= htons(sizeof(UDP_HEADER) + dataLength);
        pUdpHeader->nCheckSum	= 0;
    }
 
    void ConstructIPHeader(IPHEADER *pIpHeader, int dataLength)
    {
    
        pIpHeader->h_lenver			= 0x45; 	//ip v4
        pIpHeader->tos				= 0;
        pIpHeader->total_len		= htons(dataLength);
        pIpHeader->ident            = htons(rand());
        pIpHeader->frag_and_flags	= 0;
        pIpHeader->ttl				= 128;
        pIpHeader->proto			= IPPROTO_UDP;
        pIpHeader->checksum			= 0;
        pIpHeader->sourceIP        	= inet_addr("10.43.0.147");
        pIpHeader->destIP			= inet_addr("127.0.0.1");
    }

    int _sockfd = -1;
    struct sockaddr_in _dest_sockaddr;

    std::string _basic_config_file = "einc/einc_basic_config_ut.json";
};

TEST_F(TestUplinkData, tc1_recv_from_msoc_loopback)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    //EincSkeletonImpl *skeleton_p = EincTask::getInstance()->_map_ch_id_skeleton[CHAN_ID_LOOPBACK_TEST].get();
    auto skeleton_p = EincTask::getInstance()->_map_ch_id_skeleton[CHAN_ID_LOOPBACK_TEST];
    //EXPECT_CALL(*skeleton_p, OfferService);

    EincTask::getInstance()->init();
    EincTask::getInstance()->start();
    

    uint8_t ch_id = CHAN_ID_LOOPBACK_TEST;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 2);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); //wait for finish recv process
    
    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestUplinkData, tc2_msoc_recv_data_from_mmcu_broadcast_fail)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    EXPECT_EQ(EincTask::getInstance()->_map_ch_id_skeleton.size(), 0);

    uint8_t data_buf[100] = {0};
    size_t data_size = 0;
    std::shared_ptr<EincFrameV10> data_frame = std::make_shared<EincFrameV10>(); //heartbeat use V10 protocol

    data_frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[] = {0xaa, 0xbb, 0xcc, 0xdd};
    data_frame->fillPayload(payload, 4);
    data_frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame->_frame_size;
    memcpy(data_buf, data_frame->_frame_data, data_size);
    EXPECT_EQ(data_size, 24);

    //create sending a data from a fake source IP 10.43.0.147
    // IPHEADER ipHeader;
    // memset(&ipHeader,0,sizeof(IPHEADER));
    // ConstructIPHeader(&ipHeader, data_size+sizeof(IPHEADER)+sizeof(UDP_HEADER));
 
    // UDP_HEADER udpHeader;
    // memset(&udpHeader,0,sizeof(UDP_HEADER));
    // ConstructUdpHeader(&udpHeader, data_size);
   
    // char send_buf[65536];
    // memset(send_buf, 0, sizeof(send_buf));
    // memcpy(send_buf, &ipHeader, sizeof(IPHEADER));
    // memcpy(send_buf+sizeof(IPHEADER), &udpHeader, sizeof(UDP_HEADER));
    // memcpy(send_buf+sizeof(IPHEADER)+sizeof(UDP_HEADER), data_buf, data_size);	
  
    // FinalIPHeader(send_buf, data_size + sizeof(IPHEADER) + sizeof(UDP_HEADER));
    // FinalUdpHeader(send_buf + sizeof(IPHEADER), data_size + sizeof(UDP_HEADER));
 
    // ssize_t ret = sendto(_sockfd, send_buf, (data_size + sizeof(IPHEADER) + sizeof(UDP_HEADER)), 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
   EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node
    
   ssize_t ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); //wait for finish recv process

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc3_msoc_recv_data_from_mmcu_broadcast_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol
    
    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    uint8_t data_buf[100] = {0};
    size_t data_size = 0;
    std::shared_ptr<EincFrameV10> data_frame = std::make_shared<EincFrameV10>(); //heartbeat use V10 protocol

    data_frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[] = {0xaa, 0xbb, 0xcc, 0xdd};
    data_frame->fillPayload(payload, 4);
    data_frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame->_frame_size;
    memcpy(data_buf, data_frame->_frame_data, data_size);
    EXPECT_EQ(data_size, 24);

   
   EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node
    
   ssize_t ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); //wait for finish recv process

    deinitEincDataHandlerUdptrxPtrFirst();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestUplinkData, tc4_msoc_recv_data_from_mmcu_2_subframe_broadcast_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol
    
    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    uint8_t data_buf[1400 + 1] = {0x00};
    size_t data_size = 0;
    std::shared_ptr<EincFrameV10> data_frame = std::make_shared<EincFrameV10>(); //heartbeat use V10 protocol

    data_frame->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame->fillMultiFrameField(2, 0, 0xaa); //total 2, sub 0
    uint8_t payload[1380];
    memset(payload, 0xaa, sizeof(payload));
    data_frame->fillPayload(payload, 1380);
    data_frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame->_frame_size;
    memcpy(data_buf, data_frame->_frame_data, data_size);
    EXPECT_EQ(data_size, 1400);

    EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node
    
    //1st subframe
    ssize_t ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }

    //2nd subframe
    memset(data_buf, 0x00, sizeof(data_buf));
    std::shared_ptr<EincFrameV10> data_frame2 = std::make_shared<EincFrameV10>();
    data_frame2->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame2->fillMultiFrameField(2, 1, 0xaa); //total 2, sub 0
    uint8_t payload2[400];
    memset(payload2, 0xbb, sizeof(payload2));
    data_frame2->fillPayload(payload2, 400);
    data_frame2->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame2->_frame_size;
    memcpy(data_buf, data_frame2->_frame_data, data_size);
    EXPECT_EQ(data_size, 420);
    
    EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node

    ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }


    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); //wait for finish recv process

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestUplinkData, tc5_msoc_recv_data_from_mmcu_3_subframe_broadcast_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol
    
    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    uint8_t data_buf[1400 + 1] = {0x00};
    size_t data_size = 0;
    std::shared_ptr<EincFrameV10> data_frame = std::make_shared<EincFrameV10>(); //heartbeat use V10 protocol

    data_frame->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame->fillMultiFrameField(3, 0, 0xaa); //total 3, sub 0
    uint8_t payload[1380];
    memset(payload, 0xaa, sizeof(payload));
    data_frame->fillPayload(payload, 1380);
    data_frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame->_frame_size;
    memcpy(data_buf, data_frame->_frame_data, data_size);
    EXPECT_EQ(data_size, 1400);

    EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node
    
    //1st subframe
    ssize_t ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }

    //2nd subframe
    memset(data_buf, 0x00, sizeof(data_buf));
    std::shared_ptr<EincFrameV10> data_frame2 = std::make_shared<EincFrameV10>();
    data_frame2->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame2->fillMultiFrameField(3, 1, 0xaa); //total 3, sub 1
    uint8_t payload2[1380];
    memset(payload2, 0xbb, sizeof(payload2));
    data_frame2->fillPayload(payload2, 1380);
    data_frame2->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame2->_frame_size;
    memcpy(data_buf, data_frame2->_frame_data, data_size);
    EXPECT_EQ(data_size, 1400);
    
    EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node

    ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }

    //3nd subframe
    memset(data_buf, 0x00, sizeof(data_buf));
    std::shared_ptr<EincFrameV10> data_frame3 = std::make_shared<EincFrameV10>();
    data_frame3->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame3->fillMultiFrameField(3, 2, 0xaa); //total 3, sub 2
    uint8_t payload3[400];
    memset(payload3, 0xcc, sizeof(payload3));
    data_frame3->fillPayload(payload3, 400);
    data_frame3->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_SYSTEM_STATE]);
    data_size = data_frame3->_frame_size;
    memcpy(data_buf, data_frame3->_frame_data, data_size);
    EXPECT_EQ(data_size, 420);
    
    EincDataHandler::getInstance()->_aa_trx-> _ut_src_node = TARGET_NODE_MASTER_MCU; //set src node

    ret = sendto(_sockfd, data_buf, data_size, 0,(struct sockaddr*) &_dest_sockaddr,sizeof(struct sockaddr_in));
    if(ret  <  0)
    {
        std::cout << "Sendto failed, ret = " << ret << ", err = " << strerror(errno);
    }


    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); //wait for finish recv process

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestUplinkData, tc6_test_func_data_handler_1)
{
    uint8_t frame[100] = {0};
    int err_code = ERR_NONE;

    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendData(nullptr, TARGET_NODE_MASTER_MCU, frame, 22, err_code);
    EXPECT_EQ(ret, -1);

    std::shared_ptr<EincUdpTransceiver>  trans1 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::ASYNC);
    std::shared_ptr<EincFrameBase> data_frame1 = nullptr;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendData(trans1, TARGET_NODE_MASTER_MCU, data_frame1, err_code);
    EXPECT_EQ(ret, -1);

    std::shared_ptr<EincUdpTransceiver>  trans2 = nullptr;
    std::shared_ptr<EincFrameBase> data_frame2 = std::make_shared<EincFrameV10>();
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendData(trans2, TARGET_NODE_MASTER_MCU, data_frame2, err_code);
    EXPECT_EQ(ret, -1);
}

TEST_F(TestUplinkData, tc7_test_func_data_handler_2)
{
    int err_code = ERR_NONE;
    std::string src_ip = "127.0.0.1";
    uint16_t src_port = 50007;

    std::shared_ptr<EincUdpTransceiver>  trans1 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::SYNC);
    trans1->initSrv(src_ip, src_port);;
    std::shared_ptr<EincFrameBase> data_frame1 = std::make_shared<EincFrameV10>();
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans1, TARGET_NODE_MASTER_MCU, data_frame1, err_code);
    EXPECT_EQ(ret, -1);

    std::shared_ptr<EincUdpTransceiver>  trans2 = nullptr;
    std::shared_ptr<EincFrameBase> data_frame2 = std::make_shared<EincFrameV10>();
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans2, TARGET_NODE_MASTER_MCU, data_frame2, err_code);
    EXPECT_EQ(ret, -1);

    std::shared_ptr<EincUdpTransceiver>  trans3 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::SYNC);
    trans3->initSrv(src_ip, src_port);
    std::shared_ptr<EincFrameBase> data_frame3 = nullptr;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans3, TARGET_NODE_MASTER_MCU, data_frame3, err_code);
    EXPECT_EQ(ret, -1);
}

TEST_F(TestUplinkData, tc7_2_DataPassage_sendDataSync)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    int err_code = ERR_NONE;
    std::string src_ip = "127.0.0.1";
    uint16_t src_port = 34501;

    std::shared_ptr<EincUdpTransceiver>  trans1 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::SYNC);
    trans1->initSrv(src_ip, src_port);

    std::string target_ip = "127.0.0.1";
    uint16_t target_port = 34502;
    trans1->initTarget(TARGET_NODE_MASTER_MCU, target_ip, target_port);

    std::shared_ptr<EincFrameBase> data_frame1 = std::make_shared<EincFrameV10>();
    data_frame1->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame1->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 
    data_frame1->fillPayload(payload, 2);
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans1, TARGET_NODE_MASTER_MCU, data_frame1, err_code);
    EXPECT_EQ(ret, -1);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc7_3_DataPassage_sendDataSync)
{
    int err_code = ERR_NONE;
    std::string src_ip = "127.0.0.1";
    uint16_t src_port = 34501;

    std::shared_ptr<EincUdpTransceiver>  trans1 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::SYNC);
    trans1->initSrv(src_ip, src_port);

    std::string target_ip = "127.0.0.1";
    uint16_t target_port = 34502;
    trans1->initTarget(TARGET_NODE_MASTER_MCU, target_ip, target_port);

    std::shared_ptr<EincFrameBase> data_frame1 = std::make_shared<EincFrameV10>();
    data_frame1->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE); //not single data
    data_frame1->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 
    data_frame1->fillPayload(payload, 2);
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans1, TARGET_NODE_MASTER_MCU, data_frame1, err_code);
    EXPECT_EQ(ret, -1);
    EXPECT_EQ(err_code, ERR_INVALID_FRAME_TYPE);
}

TEST_F(TestUplinkData, tc7_4_DataPassage_sendDataSync)
{
    int err_code = ERR_NONE;
    std::string src_ip = "127.0.0.1";
    uint16_t src_port = 34501;

    std::shared_ptr<EincUdpTransceiver>  trans1 = std::make_shared<EincUdpTransceiver>(UdpTransceiverType::SYNC);
    trans1->initSrv(src_ip, src_port);

    std::string target_ip = "127.0.0.1";
    uint16_t target_port = 34502;
    trans1->initTarget(TARGET_NODE_MASTER_MCU, target_ip, target_port);

    std::shared_ptr<EincFrameBase> data_frame1 = std::make_shared<EincFrameV10>();
    data_frame1->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    data_frame1->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 
    data_frame1->fillPayload(payload, 2);

    std::thread th([&](){
        int cnt = 0;
        while(cnt < 4)
        {
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = true;
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]-> _cond_sync.notify_one();
           usleep(50000);
           cnt ++;
        }
    });
    th.detach();

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->sendDataSync(trans1, TARGET_NODE_MASTER_MCU, data_frame1, err_code);
    EXPECT_EQ(ret, 22);
    EXPECT_EQ(err_code, ERR_NONE);

    sleep(1); //wait for thread exit
}

TEST_F(TestUplinkData, tc8_test_func_data_handler_3)
{
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_last_sync_data_counter = 0x0101;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->recvSyncAck(0x01, 0x01, 0);
    EXPECT_EQ(EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack, true);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_negtive_ack = false;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->recvSyncAck(0x01, 0x01, 1); //result not OK
    EXPECT_EQ(EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_negtive_ack, true);
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_negtive_ack = false;

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->recvSyncAck(0x00, 0x01, 0);
    EXPECT_EQ(EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack, false);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    bool ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->waitSyncAck();
    EXPECT_EQ(ret, false);
    
    std::thread th([&](){
        int cnt = 0;
        while(cnt < 4)
        {
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = true;
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]-> _cond_sync.notify_one();
           usleep(50000);
           cnt ++;
        }
    });
    th.detach();
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->waitSyncAck();
    EXPECT_EQ(ret, true);

    uint8_t payload[22] = {0xaa};
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->broadMsg(0x99, TARGET_NODE_SLAVE_MCU, payload, 22, 0);
}

TEST_F(TestUplinkData, tc8_1_waitSyncAck_negtive_ack)
{
    std::thread th([&](){
        int cnt = 0;
        while(cnt < 4)
        {
           usleep(10000); //10ms
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = true;
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_negtive_ack = true; //negtive ACK  
           EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]-> _cond_sync.notify_one();
           
           cnt ++;
        }
    });
    th.detach();

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_recv_sync_ack = false;
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->waitSyncAck();
    EXPECT_EQ(ret, false);
}

TEST_F(TestUplinkData, tc9_test_func_data_handler_4)
{
    uint8_t data_buf[400];
    memset(data_buf, 0x0a, sizeof(data_buf));
    int ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->handleMultiframePayload(
                                                    false, CHAN_ID_SYSTEM_STATE, TARGET_NODE_SLAVE_MCU, data_buf, 400, 2, 3, 0x01, 0);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.recv_num_mask  = 0x02;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->handleMultiframePayload(
                                                    false, CHAN_ID_SYSTEM_STATE, TARGET_NODE_SLAVE_MCU, data_buf, 400, 2, 1, 0x01, 0);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.recv_num_mask  = 0x01;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 1;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->handleMultiframePayload(
                                                    false, CHAN_ID_SYSTEM_STATE, TARGET_NODE_SLAVE_MCU, data_buf, 400, 2, 1, 0x01, 0);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.recv_num_mask  = 0x00; //todo
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 2;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.sign = 0x0a;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->handleMultiframePayload(
                                                    false, CHAN_ID_SYSTEM_STATE, TARGET_NODE_SLAVE_MCU, data_buf, 400, 2, 0, 0x01, 0);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.recv_num_mask  = 0x00; //todo
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 2;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.sign = 0x0a;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.payload_size = 10000;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->handleMultiframePayload(
                                                    false, CHAN_ID_SYSTEM_STATE, TARGET_NODE_SLAVE_MCU, data_buf, 400, 2, 0, 0x0a, 0);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 1;
    ret = EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->allSubframeRecv();
    EXPECT_EQ(ret, false);
}

TEST_F(TestUplinkData, tc10_test_sendHeartbeat)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    uint8_t dest = TARGET_NODE_MASTER_MCU;
    // int ret = EincDataHandler::getInstance()->sendHeartbeat(dest, 0x01);
    // EXPECT_NE(ret, ERR_NONE);

    EincDataHandler::getInstance()->deinit();
    EXPECT_EQ(EincDataHandler::getInstance()->_aa_trx, nullptr);

    int ret = EincDataHandler::getInstance()->sendHeartbeat(dest, 0x01);
    EXPECT_NE(ret, ERR_NONE);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc11_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "00";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    uint8_t frame_data[22] = {0xaa};
    uint32_t frame_size = 22;
    uint8_t ch_id = CHAN_ID_SYSTEM_STATE;
    uint8_t msg_id = 0xaa;
    frame_data[8] = 0;
    frame_data[9] = 0;
    frame_data[10] = 0;
    frame_data[11] = 22; //set length
    int ret = EincDataHandler::getInstance()->handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame_data, frame_size, nullptr, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);

    ret = EincDataHandler::getInstance()->handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame_data, frame_size, 
                                                            (void*)EincDataHandler::getInstance()->_instance, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_FRAME_TYPE);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc12_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_LOOPBACK_TEST);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 

    frame->fillPayload(payload, 2);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 22;

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_LOOPBACK_TEST].support_e2e = true;

    _ut_crc32 = 1;

    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_CRC);

    _ut_crc32 = 0; //make crc check pass
    frame->_frame_data[1] = 30;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_FRAME_LEN);

    frame->_frame_data[1] = 22;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;

    frame->_frame_data[20] = 0xaa; //payload byte 0
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);//first E2E counter wiil be ignore

    frame->_frame_data[20] = 0xbb; //payload byte 0
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    frame->_frame_data[20] = 0xbb; //payload byte 0
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_CRC);
    
    _ut_crc32 = 0;
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc13_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 

    frame->fillPayload(payload, 2);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 22;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;
    
    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_EINC_INTERNAL].support_e2e = false;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    EincDataHandler::getInstance()->_first_uplink_frame[TARGET_NODE_MASTER_MCU - 1][CHAN_ID_SYSTEM_STATE - 1] = true;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE); //first E2E counter will be ignored

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = false;
    frame->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(2, 1, 0);
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 2; //set 1st subframe data length
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.sign = 0;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.payload_size = 1400;

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    _ut_crc32 = 0;
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc13_2_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 

    frame->fillPayload(payload, 2);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 22;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    //invalid channel ID for FRAME_TYPE_MULTI_DATA
    frame->fillEincHead(FRAME_TYPE_MULTI_DATA, 0x99); 
    frame->fillMultiFrameField(2, 1, 0);

    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_CH_ID);

    //make handleMultiframePayload failed
    frame->fillEincHead(FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(5, 1, 0); //invalid total frame number
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.total_num = 2; //set 1st subframe data length
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.sign = 0;
    EincDataHandler::_map_data_passage[CHAN_ID_SYSTEM_STATE]->_stored_multiframe.payload_size = 1400;

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_MULTI_FRAME);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc14_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    EincTask::getInstance()->init();

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_ACK, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 

    frame->fillPayload(payload, 2);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 22;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_FRAME_TYPE);

    _ut_crc32 = 0;
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc14_2_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, 0x98); //invalid ch_id
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[2] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac); 

    frame->fillPayload(payload, 2);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 22;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_CH_ID);

    _ut_crc32 = 0;
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc15_test_handleUplinkFrame)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol
    EincTask::getInstance()->init(); //will have influence on this and followed TC

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HANDSHAKE, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac);
    payload[2] = (uint8_t)(0xac); 
    payload[3] = (uint8_t)(0xac);  

    frame->fillPayload(payload, 4);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 24;
    frame->_frame_data[4] = 0xaa; //dataId
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xaa;
    frame->_frame_data[7] = 0x55;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    frame->fillEincHead((EincFrameTypeT)20, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_FRAME_TYPE);
    
    _ut_crc32 = 0;

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc16_test_handleUplinkFrameSync_v10)
{   
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HANDSHAKE, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac);
    payload[2] = (uint8_t)(0xac); 
    payload[3] = (uint8_t)(0xac);  

    frame->fillPayload(payload, 4);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 24;
    frame->_frame_data[4] = 0xbb; //dataId for sync
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xbb;
    frame->_frame_data[7] = 0x55;

    int ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , nullptr, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);

    EincDataHandler::getInstance()->_protocol_decided = false;
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol
    _ut_crc32 = 1;
    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_E2E_CHECK_CRC);
    
    _ut_crc32 = 0;
    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_SINGLE_DATA, CHAN_ID_EINC_INTERNAL);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);

    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_SINGLE_DATA, CHAN_ID_LOOPBACK_TEST);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE); 

    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_MULTI_DATA, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_FRAME_TYPE);

    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_ACK, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_FRAME_LEN);

    std::shared_ptr<EincFrameV10> frame_ack = std::make_shared<EincFrameV10>();
    frame_ack->fillEincHead(FRAME_TYPE_ACK, CHAN_ID_SYSTEM_STATE);
    frame_ack->fillMultiFrameField(1, 0, 0);
    memset(payload, 0x00, sizeof(payload));
    payload[0] = (uint8_t)(0x01);
    payload[1] = (uint8_t)(0x00);
    payload[2] = (uint8_t)(0x00);
    frame->fillPayload(payload, 3);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 23;
    frame->_frame_data[4] = 0xbb; //dataId for sync
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xbb;
    frame->_frame_data[7] = 0x55;
    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_ACK, CHAN_ID_SYSTEM_STATE);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE);
    
    _ut_crc32 = 1;
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_NONE); //ack counter failed shall not the return value of handleUplinkFrameSync

    frame->fillEincHead((EincFrameTypeT)FRAME_TYPE_ACK, 0x99);
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_CH_ID);

    _ut_crc32 = 0;
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc16_2_test_handleUplinkFrameSync_v10)
{   
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true;

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac);
    payload[2] = (uint8_t)(0xac); 
    payload[3] = (uint8_t)(0xac);  

    frame->fillPayload(payload, 4);
    frame->_frame_data[0] = 0x00;
    frame->_frame_data[1] = 0x02;
    frame->_frame_data[4] = 0xbb; //dataId for sync
    frame->_frame_data[5] = 0x55;
    frame->_frame_data[6] = 0xbb;
    frame->_frame_data[7] = 0x55;

    int ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_FRAME_LEN);

    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, 0x99);
    frame->_frame_data[1] = 24;
    ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_CH_ID);
}

TEST_F(TestUplinkData, tc17_test_handleUplinkFrameSync_v00)
{   
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "00";
    EincDataHandler::getInstance()->_protocol_decided = true;

    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    std::shared_ptr<EincFrameV00> frame = std::make_shared<EincFrameV00>();
    frame->fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    payload[0] = (uint8_t)(0xaa);
    payload[1] = (uint8_t)(0xac);
    payload[2] = (uint8_t)(0xac); 
    payload[3] = (uint8_t)(0xac);  

    frame->fillPayload(payload, 4);
   
    int ret = EincDataHandler::handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_FRAME_LEN);
}

TEST_F(TestUplinkData, tc18_EincDataHandler_checkChannel)
{
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";

    //Async
    auto iter = EincDataHandler::getInstance()->_map_e2e_handler.find(0x01);
    if(iter != EincDataHandler::getInstance()->_map_e2e_handler.end())
    {
        EincDataHandler::getInstance()->_map_e2e_handler.erase(iter);
    }
    bool ret = EincDataHandler::getInstance()->checkChannel(false, 0x01);
    EXPECT_EQ(ret, false);
    EincDataHandler::getInstance()->_map_e2e_handler.insert(
        std::pair<uint8_t, std::shared_ptr<E2eHandler>>(CHAN_ID_SYSTEM_STATE, std::make_shared<E2eHandler>(CHAN_ID_SYSTEM_STATE)));

    //Sync
    auto iter2 = EincDataHandler::getInstance()->_map_e2e_handler_sync.find(0x01);
    if(iter2 != EincDataHandler::getInstance()->_map_e2e_handler_sync.end())
    {
        EincDataHandler::getInstance()->_map_e2e_handler_sync.erase(iter2);
    }
    ret = EincDataHandler::getInstance()->checkChannel(true, 0x01);
    EXPECT_EQ(ret, false);
    EincDataHandler::getInstance()->_map_e2e_handler_sync.insert(
        std::pair<uint8_t, std::shared_ptr<E2eHandler>>(CHAN_ID_SYSTEM_STATE, std::make_shared<E2eHandler>(CHAN_ID_SYSTEM_STATE)));

    auto iter3 = EincDataHandler::getInstance()->_map_data_passage.find(0x07);
    if(iter3 != EincDataHandler::getInstance()->_map_data_passage.end())
    {
        EincDataHandler::getInstance()->_map_data_passage.erase(iter3);
    }
    ret = EincDataHandler::getInstance()->checkChannel(true, 0x07);
    EXPECT_EQ(ret, false);
    EincDataHandler::getInstance()->_map_data_passage.insert(
        std::pair<uint8_t, std::shared_ptr<DataPassage>>(CHAN_ID_SYSTEM_STATE, std::make_shared<DataPassage>(CHAN_ID_SW_UPDATE)));

    EincDataHandler::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc19_EincDataHandler_createUdpTransceiver)
{
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";

    EincConfig::getInstance()->deinit();
    EincDataHandler::getInstance()->createUdpTransceiver();
    EXPECT_EQ(EincDataHandler::getInstance()->_aa_trx->_map_target_sockaddr.size(), 0);

    NodeConfigT nodeconfig;
    nodeconfig.node_name = "MasterSoc";
    nodeconfig.node_ip = "127.0.0.1";
    nodeconfig.udp_aasync_srv_port = 34501;
    nodeconfig.udp_sssync_srv_port = 34503;
    EincConfig::getInstance()->_map_node_id_config[TARGET_NODE_MASTER_SOC] = nodeconfig;
    EincDataHandler::getInstance()->createUdpTransceiver();
    EXPECT_EQ(EincDataHandler::getInstance()->_ss_trx->_map_target_sockaddr.size(), 1);

    EincDataHandler::getInstance()->deinit();
}

TEST_F(TestUplinkData, tc20_EincDataHandler_checkFrameValidation)
{
    int ret = ERR_NONE;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;

    uint8_t frame_data[23];
    memset(frame_data, 0x0a, sizeof(frame_data));
    std::shared_ptr<EincFrameBase> recv_frame  = std::make_shared<EincFrameV10>(frame_data, 23);

    ret = EincDataHandler::getInstance()->checkFrameValidation(false, false, TARGET_NODE_INVALID, recv_frame, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_NODE);

    ret = EincDataHandler::getInstance()->checkFrameValidation(false, false, 0x05, recv_frame, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_INVALID_NODE);
}

TEST_F(TestUplinkData, tc21_EincDataHandler_firstUplinkFrameE2eCounerError)
{
    int ret = ERR_NONE;

    bool tmp = EincDataHandler::getInstance()->_first_uplink_frame_sync[TARGET_NODE_MASTER_MCU - 1][CHAN_ID_SYSTEM_STATE - 1];
    EincDataHandler::getInstance()->_first_uplink_frame_sync[TARGET_NODE_MASTER_MCU - 1][CHAN_ID_SYSTEM_STATE - 1] = true;
    ret = EincDataHandler::getInstance()->firstUplinkFrameE2eCounerError(ERR_E2E_CHECK_COUNTER, true, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(ret, true);

    ret = EincDataHandler::getInstance()->firstUplinkFrameE2eCounerError(ERR_E2E_CHECK_COUNTER, true, TARGET_NODE_INVALID, CHAN_ID_INVALID);
    EXPECT_EQ(ret, false);

    ret = EincDataHandler::getInstance()->firstUplinkFrameE2eCounerError(ERR_E2E_CHECK_COUNTER, true, TOTAL_CHANNEL_NUM, TOTAL_CHANNEL_NUM);
    EXPECT_EQ(ret, false);

    EincDataHandler::getInstance()->_first_uplink_frame_sync[TARGET_NODE_MASTER_MCU - 1][CHAN_ID_SYSTEM_STATE - 1] = tmp;
}
