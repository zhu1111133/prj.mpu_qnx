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
#include <sys/socket.h>
#include <sys/time.h>  /* PRQA S 5186 #RB_DEVIATION_PJ-W3_ascm_5186 */
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <cerrno>
#include "esmLog.h"
#include "EsmShellCmd.h"
#include "EsmDefinition.h"

using localEsm::esmShellCmdPing;

/***************************************************************************************
 * Summary: Create ICMP socket
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
int32_t esmShellCmdPing::IcmpSocket(const char_t *rmAddr)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    int32_t        sockfd  = 0;
    int32_t        recvBuf = 1500;
    struct timeval timeout = { 0, 500000 };
    struct sockaddr_in serv_addr;
    
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);

    if (sockfd < 0)
    {
        ESM_LOG_E() << "Create icmp socket failed";
        return -1;
    }

    static_cast<void>(memset(&serv_addr, 0, sizeof(serv_addr)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(rmAddr);
    serv_addr.sin_port = APP_HTONS(1234);
	
    if(connect(sockfd, reinterpret_cast<struct sockaddr *>(&serv_addr), sizeof(struct sockaddr_in)) != 0)    /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */
    {
        ESM_LOG_E() << "Connect ip" << rmAddr << "error.";
        static_cast<void>(close(sockfd));
        return -1;
    }
    
    if(setsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, static_cast<void *>(&recvBuf), sizeof(recvBuf))!=0)
    {
        ESM_LOG_E() << "Setsockopt SO_RCVBUF error";
        static_cast<void>(close(sockfd));
        return -1;
    }

    //set recv timeout
    if(setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, static_cast<void *>(&timeout), sizeof(struct timeval))!=0)
    {
        ESM_LOG_E() << "Setsockopt SO_RCVTIMEO error";
        static_cast<void>(close(sockfd));
        return -1;
    }

    //set send timeout
    if(setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, static_cast<void *>(&timeout), sizeof(struct timeval))!=0)
    {
        ESM_LOG_E() << "Setsockopt SO_SNDTIMEO error";
        static_cast<void>(close(sockfd));
        return -1;
    }
   
    return sockfd;
}

/***************************************************************************************
 * Summary: Send ping request
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
int32_t esmShellCmdPing::IcmpSendPingReq(int32_t socket, const void *usrData, uint32_t usrDataLen)
{
    uint32_t        packetsize = 0;
    uint16_t        checksum   = 0;
    int32_t         ret        = 0;
    char_t *const pkg_buffer         = new char_t[ICMP_BUF_SIZE]();
    
    if (nullptr == pkg_buffer)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return -1;
    }

    packetsize  = IcmpPingReqPack(static_cast<void *>(pkg_buffer), usrData, usrDataLen);
    checksum    = IcmpGetChecksum(reinterpret_cast<uint16_t *>(pkg_buffer), packetsize);

    (reinterpret_cast<struct icmp*>(pkg_buffer))->icmp_cksum = checksum;    /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */
    ret = static_cast<int32_t>(send(socket, static_cast<const void *>(pkg_buffer), packetsize, 0));

    if (ret < 0)
    {
        ESM_LOG_E() << "Icmp send fail, errno=" << errno;   /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */

        delete [] pkg_buffer;
        return -1;
    }

    delete [] pkg_buffer;

    return 0;
}

/***************************************************************************************
 * Summary: Recive ping response
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
int32_t esmShellCmdPing::IcmpRcvPingRsp(int32_t socket, void *rcvBuf, uint32_t bufLen)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    int32_t   ret      = 0;
    socklen_t fromlen  = 0;
    struct sockaddr_in from_addr;	

    static_cast<void>(memset(&from_addr,0,sizeof(struct sockaddr_in)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    fromlen = sizeof(struct sockaddr_in);

    ret = static_cast<int32_t>(recvfrom(socket, rcvBuf, bufLen, 0, reinterpret_cast<struct sockaddr *>(&from_addr), &fromlen));    /* PRQA S 3030,4126 #RB_DEVIATION_PJ-W3_qac_3030 #RB_DEVIATION_PJ-W3_qac_4126 */
    if (ret < 0)
    {
        if (EINTR == errno)    /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */
        {
            ESM_LOG_E() << "ping recv timeout";
        }
        else 
        {
            ESM_LOG_E() << "ping recv fail, errno=" << errno;    /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */
        }

        return -1;
    }

    return ret;
}

/***************************************************************************************
 * Summary: Parse ping response packet
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
int32_t esmShellCmdPing::IcmpPingRspUnpack(char_t *buf, int32_t len)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    int32_t iphdrlen = 0;
    struct  ip * ip = nullptr;
    struct  icmp * icmp = nullptr;
 
    ip          = reinterpret_cast<struct ip *>(buf);    /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */
    iphdrlen    = ip->ip_hl << 2;
    icmp        = reinterpret_cast<struct icmp *>(buf + iphdrlen);    /* PRQA S 3030,3705 #RB_DEVIATION_PJ-W3_qac_3030 #RB_DEVIATION_PJ-W3_qac_3705 */
    len        -= iphdrlen;

    if (len < 8)
    {
        ESM_LOG_E() << "ICMP packet length is less than 8";
        return - 1;
    }

    if (icmp->icmp_type != ICMP_ECHOREPLY) 
    {
        return - 1;
    }

    return 0;
}

/***************************************************************************************
 * Summary: Build ping request packet
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
uint32_t esmShellCmdPing::IcmpPingReqPack(void *reqBuf,const void *usrData, uint32_t usrDataLen)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    uint32_t     reqLen = 0;
    struct icmp  icmpInfo;

    if (nullptr == reqBuf)
    {
        ESM_LOG_E() << "Req buffer null!!!";
        return 0;
    }
    icmpInfo.icmp_type     = ICMP_ECHO;
    icmpInfo.icmp_code     = 0;
    icmpInfo.icmp_cksum    = 0;
    icmpInfo.icmp_seq      = APP_HTONS(0);
    icmpInfo.icmp_id       = 0xff00;

    static_cast<void>(gettimeofday(reinterpret_cast<struct timeval *>(&icmpInfo.icmp_data), nullptr)); /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */  // fix QAC 1024
    static_cast<void>(memcpy(reqBuf, &icmpInfo, sizeof(struct icmp)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    reqLen += static_cast<uint32_t>(sizeof(struct icmp));
 
    if ((usrData != nullptr) && (usrDataLen > 0))
    {
        if ((usrDataLen + reqLen) > ICMP_BUF_SIZE)
        {
            usrDataLen  = ICMP_BUF_SIZE - reqLen;
            ESM_LOG_W() << "Ping req user data " << usrDataLen << "too long!";
        }
        static_cast<void>(memcpy(static_cast<void *>(static_cast<uint8_t *>(reqBuf) + reqLen), usrData, usrDataLen));   /* PRQA S 5017,3705 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_3705 */
        reqLen += usrDataLen;
    }
 
    return reqLen;
}

/***************************************************************************************
 * Summary: Get icmp packet checksum
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
uint16_t esmShellCmdPing::IcmpGetChecksum(uint16_t *data, uint32_t len)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    uint32_t  nleft   = len;
    uint32_t  sum     = 0;
    uint16_t  *w      = data;
    uint16_t  answer  = 0;
    uint8_t  *leftAnswer = nullptr;
    uint8_t  *leftW      = nullptr;

    while (nleft > 1)
    {
        sum += *w;
        w++;
        nleft -= 2;
    }
 
    leftW       = reinterpret_cast<uint8_t *>(w);
    leftAnswer  = reinterpret_cast<uint8_t *>(&answer);
    if (nleft == 1)
    {
        *leftAnswer = *leftW;
        sum += *leftAnswer;
    }
 
    sum     = (sum >> 16) + (sum & 0xffff);
    sum     += (sum >> 16);
    answer  = static_cast<uint16_t>(~sum);
    
    return answer;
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
esmShellCmdPing& esmShellCmdPing::getInstance()
{
    static esmShellCmdPing esmShellCmdPingInstance;

    return esmShellCmdPingInstance;
}
 
/***************************************************************************************
 * Summary: ping main function
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
#define PING_USER_DATA_LEN        64u
int32_t esmShellCmdPing::EsmShell_ping(const char_t *rmAddr)
{
    char_t *pkg_buffer  = nullptr;
    char_t *pingUsrData = nullptr;
    int32_t icmpSocket  = -1;
    int32_t rv          = 0;
    int32_t n           = 0;

    pkg_buffer = new char_t[ICMP_BUF_SIZE]();
    if (nullptr == pkg_buffer)
    {
        ESM_LOG_E() << "Memory alloc fail!";
        return -1;
    }

    pingUsrData = new char_t[PING_USER_DATA_LEN]();
    if (nullptr == pingUsrData)
    {
        delete [] pkg_buffer;
        ESM_LOG_E() << "Memory alloc fail!";
        return -1;
    }

    icmpSocket = IcmpSocket(rmAddr);
    if (icmpSocket < 0)
    {
        delete [] pkg_buffer;
        delete [] pingUsrData;
        return -1;
    }
    
    static_cast<void>(memset(static_cast<void *>(pingUsrData), 0, PING_USER_DATA_LEN));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    rv = IcmpSendPingReq(icmpSocket, static_cast<const void *>(pingUsrData), PING_USER_DATA_LEN);
    if (rv < 0)
    {
        delete [] pkg_buffer;
        delete [] pingUsrData;
        static_cast<void>(close(icmpSocket));
        return -1;
    }

    n = IcmpRcvPingRsp(icmpSocket, static_cast<void *>(pkg_buffer), ICMP_BUF_SIZE);
    
    static_cast<void>(close(icmpSocket));

    if (n > 0)
    {
        if(IcmpPingRspUnpack(static_cast<char_t *>(pkg_buffer), n)==0)
        {
            delete [] pkg_buffer;
            delete [] pingUsrData;
            return 0;
        }
    }

    delete [] pkg_buffer;
    delete [] pingUsrData;
    return - 1;
}



/************************************************************************************************
 *                                        End Of File
*************************************************************************************************/


