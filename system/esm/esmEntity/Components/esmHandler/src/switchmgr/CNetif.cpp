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
#include <sys/socket.h>
#ifdef ESM_SYS_QNX
#include <net/if_dl.h>
#include <ifaddrs.h>
#endif
#ifdef ESM_SYS_LINUX
#include <netpacket/packet.h>
#endif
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
    static pthread_t netif_tid = 0;

    mBpfBufLen  = 0;
    initMacAddr(ESM_ETH_IF);
    mEthHdr.ethertype = APP_NTOHS(RMU_ETHTYPE);
    mEthHdr.rsvd = APP_NTOHS(RMU_RSVD);
    static_cast<void>(openRawSocket());
    int32_t ret  = 0;
    ret = pthread_create(&netif_tid, nullptr, &threadFuncNetifRx, this);    /* PRQA S 0228 #RB_DEVIATION_PJ-W3_qac_0228 */
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to create netif thread\n")
    }

    ret = pthread_setname_np(netif_tid, "esm_netif_rx");
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to set name for netif thread: %d\n", ret)
    }
}


CNetif::~CNetif()
{
    pcap_close(mBpfd);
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
    std::array<char, PCAP_ERRBUF_SIZE> errbuf = { 0 };
    struct bpf_program  fp;
    std::array<char, 100> filterExp = { 0 };

    filterExp.fill('\0');
    snprintf(filterExp.data(), filterExp.max_size(), "ether dst %02x:%02x:%02x:%02x:%02x:%02x and ether proto 0x9101",
             mEthHdr.src[0], mEthHdr.src[1], mEthHdr.src[2], mEthHdr.src[3], mEthHdr.src[4], mEthHdr.src[5]);

    mBpfd = pcap_open_live(ESM_ETH_IF, 1500, 1, 5, errbuf.data());
    if (nullptr == mBpfd)
    {
        ESM_LOG_ERROR("Pcap open fail - %s", errbuf.data())
        return ESM_FAILURE;
    }
    if (pcap_compile(mBpfd, &fp, filterExp.data(), 1, 0) != 0)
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

    return ESM_SUCCESS;
}

/*get src and dst MAC Address
  @ifname : interface name
*/
void CNetif::initMacAddr(const char_t *ifname)
{
#ifdef ESM_SYS_QNX
    struct ifaddrs *ifaphead = nullptr;
    struct ifaddrs *ifap = nullptr;
    struct sockaddr_dl *sdl = nullptr;

    if (getifaddrs(&ifaphead) != 0)
    {
         ESM_LOG_ERROR("getifaddrs failed - %s", strerror(errno))    /* PRQA S 3224,4751 #RB_DEVIATION_PJ-W3_qac_3224 #RB_DEVIATION_PJ-W3_qac_4751 */
         return;
    }

    for (ifap = ifaphead; ifap != nullptr; ifap = ifap->ifa_next)   /* PRQA S 4295 #RB_DEVIATION_PJ-W3_qac_4295 */
    {
        if ((ifap->ifa_addr->sa_family == AF_LINK))
        {
            if (strcmp(ifap->ifa_name, ifname) == 0)    /* PRQA S 5017,2839 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_2839 */
            {
                sdl = reinterpret_cast<struct sockaddr_dl *>(ifap->ifa_addr);
                if (sdl != nullptr)
                {
                    static_cast<void>(memcpy(&mEthHdr.src[0], LLADDR(sdl), sdl->sdl_alen));    // PRQA S 5017,3080,2849,4884 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_certcppcm_3080 #RB_DEVIATION_PJ-W3_qac_2849 #RB_DEVIATION_PJ-W3_qac_4884

                    uint8_t *addr = reinterpret_cast<uint8_t *>(&mSrcMac4BH);
                    addr[3] = mEthHdr.src[0];
                    addr[2] = mEthHdr.src[1];
                    addr[1] = mEthHdr.src[2];
                    addr[0] = mEthHdr.src[3];

                    addr = reinterpret_cast<uint8_t*>(&mSrcMac2BL);
                    addr[1] = mEthHdr.src[4];
                    addr[0] = mEthHdr.src[5];
                    ESM_LOG_INFO("src addr - %02x:%02x:%02x:%02x:%02x:%02x", mEthHdr.src[0],mEthHdr.src[1],
                    mEthHdr.src[2], mEthHdr.src[3],mEthHdr.src[4],mEthHdr.src[5])
                }
                break;
            }
         }
      }

    freeifaddrs(ifaphead);

    mEthHdr.dst[0] = localEsm::SwitchMacAddr[0];
    mEthHdr.dst[1] = localEsm::SwitchMacAddr[1];
    mEthHdr.dst[2] = localEsm::SwitchMacAddr[2];
    mEthHdr.dst[3] = localEsm::SwitchMacAddr[3];
    mEthHdr.dst[4] = localEsm::SwitchMacAddr[4];
    mEthHdr.dst[5] = localEsm::SwitchMacAddr[5];
#endif

#ifdef ESM_SYS_LINUX
    struct ifreq ifr;
    int      sockfd = 0;
    int      ret    = 0;
    uint8_t *macPtr = nullptr;
    uint8_t  i      = 0;
    const char *errStr = nullptr;

    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sockfd < 0)
    {
        errStr = strerror(errno);
        ESM_LOG_ERROR("Init MAC socket create fail: %s", errStr)
        return;
    }

    strcpy(ifr.ifr_name, ifname);
    ret = ioctl(sockfd, SIOCGIFHWADDR, &ifr);
    if (ret < 0)
    {
        errStr = strerror(errno);
        ESM_LOG_ERROR("Ioctl get MAC fail: %s", errStr)
        close(sockfd);
        return;
    }

    macPtr = reinterpret_cast<unsigned char *>(&ifr.ifr_ifru.ifru_hwaddr.sa_data[0]);
    
    for (i = 0; i < 6; i++)
    {
        mEthHdr.src[i]  = macPtr[i];
        mEthHdr.dst[i]  = localEsm::SwitchMacAddr[i];
    }

    ESM_LOG_INFO("src addr - %02x:%02x:%02x:%02x:%02x:%02x", mEthHdr.src[0],mEthHdr.src[1],mEthHdr.src[2], mEthHdr.src[3],mEthHdr.src[4],mEthHdr.src[5])
    
    close(sockfd);
#endif

}

/* parse ethernet frame header and notify to RMU class
*/
void CNetif::parseFrame(const uint8_t *packet, uint32_t size)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    ESM_CRITICAL_SECTION_START(mMtxNetif)
    const uint8_t *buf = nullptr;    /* PRQA S 3030,3705 #RB_DEVIATION_PJ-W3_qac_3030 #RB_DEVIATION_PJ-W3_qac_3705 */

    ethhdr_t ethhdr = { {0}, {0}, 0, 0 };
    static_cast<void>(memcpy(&ethhdr, packet, sizeof(ethhdr_t)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    if (APP_NTOHS(ethhdr.ethertype) == static_cast<uint16_t>(RMU_ETHTYPE))
    {
        buf = packet + sizeof(ethhdr_t);    /* PRQA S 3705 #RB_DEVIATION_PJ-W3_qac_3705 */
        mEsmRMUProto->enqueueRxFrame(buf, static_cast<uint32_t>(size - sizeof(ethhdr_t)));  // enqueue the rx frame without Ethernet header and notify
    }
    else 
    {
        ESM_LOG_ERROR("non-RMU packet is received!")
    }
    ESM_CRITICAL_SECTION_END
}

void *CNetif::threadFuncNetifRx(void *args)
{
    CNetif *const po = static_cast<CNetif *>(args);    /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */

    pcap_loop(po->mBpfd, -1, &ethernet_protocol_callback, static_cast<u_char *>(args));

    ESM_LOG_ERROR("Pcap loop return - %s", pcap_geterr(po->mBpfd))

    return nullptr;
}
/* Rx thread
   @args:  class instance
*/
void CNetif::ethernet_protocol_callback(unsigned char *arg,const struct pcap_pkthdr *pktHeaher,const unsigned char *packet)
{
    CNetif *const po = reinterpret_cast<CNetif *>(arg);    /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */

    if ((nullptr == arg) || (nullptr == pktHeaher))
    {
        ESM_LOG_ERROR("Pcap callback func parameter err!!!")
        return;
    }

    if(packet != nullptr)
    {
        if(pktHeaher->len >= sizeof(ethhdr_t))
        {
            po->parseFrame(packet, pktHeaher->len);
        }
    }
}

/* Sending buffer over raw socket.
   @buf : buffer
   @len : length of buffer
   @da  : destination MAC address
*/
int32_t CNetif::sendData(uint8_t *buf, uint32_t len)
{
    if (buf != nullptr)
    {
        static_cast<void>(memset(static_cast<void *>(mTxBuf), 0, sizeof(mTxBuf)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
        static_cast<void>(memcpy(static_cast<void *>(mTxBuf), &mEthHdr, sizeof(mEthHdr)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
        static_cast<void>(memcpy(mTxBuf + sizeof(mEthHdr), buf, len));    /* PRQA S 5017,3705 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_3705 */

        if (pcap_sendpacket(mBpfd, mTxBuf, static_cast<int>(len + sizeof(mEthHdr))) != 0)
        {
            ESM_LOG_ERROR("RMU pcap send fail - %s", pcap_geterr(mBpfd))    /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */
            return ESM_FAILURE;
        }
    }
    return ESM_SUCCESS;
}

