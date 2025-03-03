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

#ifndef CNET_IF_H
#define CNET_IF_H

#include <fcntl.h>
#include <cstdlib>
#include <cerrno>
#include <cstdio>   /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <pcap.h>
#include <mutex>

#include "EsmDefinition.h"
#include "ICNetif.h"

using localEsm::ICNetif;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;     /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

#define RMU_ETHTYPE                    0x9101u
#define RMU_ETHTYPE_LEN                2

#define RMU_RSVD                       0x0000
#define RMU_RSVD_LEN                   2

#define ETHERTYPE_FILTER               RMU_ETHTYPE

#define BPF_DEVICE_MAX_COUNT           8

#define ETH_MTU_SIZE                   1500

class ICRMU;

namespace localEsm{

typedef struct
{
    uint8_t dst[ETH_MAC_LEN];
    uint8_t src[ETH_MAC_LEN];
    uint16_t ethertype;
    uint16_t rsvd;
}__attribute__ ((__packed__)) ethhdr_t;

class CNetif: public ICNetif
{
public:
    CNetif();
    ~CNetif() override;    // PRQA S 0204
    CNetif & operator = (const CNetif &) = delete;

    void registerClient(ICRMU *ref) override;
    int32_t sendData(uint8_t *buf, uint32_t len) override;

private:
    ICRMU *mEsmRMUProto;
    //struct bpf_program mBpfFilter;
    ethhdr_t mEthHdr;
    uint8_t mTxBuf[ETH_MTU_SIZE];  // buffer for sending frames. size of this buffer needs to checked
    static void ethernet_protocol_callback(unsigned char *arg,const struct pcap_pkthdr *pktHeaher,const unsigned char *packet);
    static void *threadFuncNetifRx(void *args);
    pcap_t *mBpfd;
    uint32_t mBpfBufLen;
    void parseFrame(const uint8_t *packet, uint32_t size);

    uint32_t mSrcMac4BH;  //Ethernet Source MAC 4Bytes from MSB
    uint16_t mSrcMac2BL;  //Ethernet Source MAC 2Bytes of LSB

    std::mutex mMtxNetif;

    int32_t openRawSocket();
    void initMacAddr(const char_t *);

    CNetif(const CNetif& cp_netif)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    : mTxBuf {0}
    {
        mEsmRMUProto = cp_netif.mEsmRMUProto;
        mEthHdr      = cp_netif.mEthHdr;
        mBpfd        = cp_netif.mBpfd;
        mBpfBufLen   = cp_netif.mBpfBufLen;
        mSrcMac4BH   = cp_netif.mSrcMac4BH;
        mSrcMac2BL   = cp_netif.mSrcMac2BL;
    }
};

}

#endif /* CNET_IF_H */
