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

// PRQA S 3135,1800 EOF
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netpacket/packet.h>
#include <net/if.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <string.h>
#include "CNetif.h"
#include "ICRMU.h"

using localEsm::CNetif;
using localEsm::ethhdr_t;
using localEsm::ICRMU;

//unicast MAC Address of Ethernet Switch
namespace localEsm{
static uint8_t SwitchMacAddr[6] = { 0x01, 0x50, 0x43, 0x00, 0x00, 0x03 };
}

CNetif::CNetif()
    : ICNetif{},    /* PRQA S 4050 #RB_DEVIATION_PJ-W3_qac_4050 */
      mEsmRMUProto(nullptr)
{
    static pthread_t netif_tid;

    mBpfBufLen  = 0;
    /*
    initMacAddr(ESM_ETH_IF);
    mEthHdr.ethertype = APP_NTOHS(RMU_ETHTYPE);
    mEthHdr.rsvd = APP_NTOHS(RMU_RSVD);
    static_cast<void>(openRawSocket());
    int32_t ret;
    ret = pthread_create(&netif_tid, nullptr, &threadFuncNetifRx, this);    // PRQA S 0228 #RB_DEVIATION_PJ-W3_qac_0228
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to create netif thread\n")
    }

    ret = pthread_setname_np(netif_tid, "esm_netif_rx");
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to set name for netif thread: %d\n", ret)
    }
    */
}


CNetif::~CNetif()
{
    //pcap_close(mBpfd);
}


void CNetif::registerClient(ICRMU *ref)
{
    if (ref != nullptr)
    {
        mEsmRMUProto = static_cast<ICRMU *>(ref);
    }
}


// socket option: SO_ATTACH_FILTER
int32_t CNetif::openRawSocket()
{
	/*
    char                errbuf[PCAP_ERRBUF_SIZE];
    struct bpf_program  fp;
    char                filterExp[100];

    memset(filterExp, 0, sizeof(filterExp));
    snprintf(filterExp, sizeof(filterExp), "ether dst %02x:%02x:%02x:%02x:%02x:%02x and ether proto 0x9101",
             mEthHdr.src[0], mEthHdr.src[1], mEthHdr.src[2], mEthHdr.src[3], mEthHdr.src[4], mEthHdr.src[5]);

    mBpfd = pcap_open_live(ESM_ETH_IF, 1500, 1, 5, errbuf);
    if (nullptr == mBpfd)
    {
        ESM_LOG_ERROR("Pcap open fail - %s", errbuf)
        return ESM_FAILURE;
    }
    if (pcap_compile(mBpfd, &fp, filterExp, 1, 0) != 0)
    {
        pcap_close(mBpfd);
        ESM_LOG_ERROR("Pcap compile fail - %s", pcap_geterr(mBpfd))
        return ESM_FAILURE;
    }
    if (pcap_setfilter(mBpfd, &fp) != 0)
    {
        pcap_close(mBpfd);
        ESM_LOG_ERROR("Pcap set filter fail - %s", pcap_geterr(mBpfd))
        return ESM_FAILURE;
    }
*/
    return ESM_SUCCESS;
}

/*get src and dst MAC Address
  @ifname : interface name
*/
void CNetif::initMacAddr(const char_t *ifname)
{
    struct ifreq ifr;
    int      sockfd;
    int      ret;
    uint8_t *macPtr;
    uint8_t  i = 0;
/*
    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sockfd < 0)
    {
        ESM_LOG_ERROR("Init MAC socket create fail: %s", strerror(errno))
        return;
    }

    strcpy(ifr.ifr_name, ifname);
    ret = ioctl(sockfd, SIOCGIFHWADDR, &ifr);
    if (ret < 0)
    {
        ESM_LOG_ERROR("Ioctl get MAC fail: %s", strerror(errno))
        close(sockfd);
        return;
    }

    macPtr = (unsigned char  *)&ifr.ifr_ifru.ifru_hwaddr.sa_data[0];
    
    for (i = 0; i < 6; i++)
    {
        mEthHdr.src[i]  = macPtr[i];
        mEthHdr.dst[i]  = localEsm::SwitchMacAddr[i];
    }

    ESM_LOG_INFO("src addr - %02x:%02x:%02x:%02x:%02x:%02x", mEthHdr.src[0],mEthHdr.src[1],mEthHdr.src[2], mEthHdr.src[3],mEthHdr.src[4],mEthHdr.src[5])
    
    close(sockfd);
    */
}

// parse ethernet frame header and notify to RMU class

void CNetif::parseFrame(const uint8_t *packet, uint32_t size)    //PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724
{

	/*
    ESM_CRITICAL_SECTION_START(mMtxNetif)
    const uint8_t *buf;    // PRQA S 3030,3705 #RB_DEVIATION_PJ-W3_qac_3030 #RB_DEVIATION_PJ-W3_qac_3705

    ethhdr_t ethhdr;
    static_cast<void>(memcpy(&ethhdr, packet, sizeof(ethhdr_t)));    // PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017
    if (APP_NTOHS(ethhdr.ethertype) == static_cast<uint16_t>(RMU_ETHTYPE))
    {
        buf = packet + sizeof(ethhdr_t);    // PRQA S 3705 #RB_DEVIATION_PJ-W3_qac_3705
        mEsmRMUProto->enqueueRxFrame(buf, static_cast<uint32_t>(size - sizeof(ethhdr_t)));  // enqueue the rx frame without Ethernet header and notify
    }
    else 
    {
        ESM_LOG_ERROR("non-RMU packet is received!")
    }
    ESM_CRITICAL_SECTION_END
    */
}

void *CNetif::threadFuncNetifRx(void *args)
{
	/*
    CNetif *po = (CNetif *)(args);

    pcap_loop(po->mBpfd, -1, ethernet_protocol_callback, (u_char *)args);

    ESM_LOG_ERROR("Pcap loop return - %s", pcap_geterr(po->mBpfd))
*/
    return nullptr;
}
/* Rx thread
   @args:  class instance
*/
void CNetif::ethernet_protocol_callback(unsigned char *arg,const struct pcap_pkthdr *pktHeaher,const unsigned char *packet)
{
    CNetif *po = (CNetif *)(arg);
/*
    if(packet != nullptr)
    {
        ESM_LOG_INFO("Pcap recv len %d", pktHeaher->len);
        if(pktHeaher->len >= sizeof(ethhdr_t))
        {
            po->parseFrame(packet, pktHeaher->len);
        }
    }
    */
}

/* Sending buffer over raw socket.
   @buf : buffer
   @len : length of buffer
   @da  : destination MAC address
*/
int32_t CNetif::sendData(uint8_t *buf, uint32_t len)
{
	/*
    if (buf != nullptr)
    {
        static_cast<void>(memset(static_cast<void *>(mTxBuf), 0, sizeof(mTxBuf)));    // PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017
        static_cast<void>(memcpy(static_cast<void *>(mTxBuf), &mEthHdr, sizeof(mEthHdr)));    //PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017
        static_cast<void>(memcpy(mTxBuf + sizeof(mEthHdr), buf, len));    // PRQA S 5017,3705 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_3705

        if (pcap_sendpacket(mBpfd, mTxBuf, len + sizeof(mEthHdr)) != 0)
        {
            ESM_LOG_ERROR("RMU pcap send fail - %s", pcap_geterr(mBpfd))    // PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224
            return ESM_FAILURE;
        }
    }
*/
    return ESM_SUCCESS;
}

