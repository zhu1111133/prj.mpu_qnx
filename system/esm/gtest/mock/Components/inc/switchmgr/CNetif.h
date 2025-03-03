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

#ifndef _CNET_IF_H_
#define _CNET_IF_H_

#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>
#include <cstdio>   /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
//==#include <sys/ioctl.h>
//==#include <net/if_dl.h>
//==#include <net/bpf.h>
#include <net/if.h>

#include <mutex>

#include "EsmDefinition.h"
#include "ICNetif.h"

#define private public

using localEsm::ICNetif;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;     /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

#define RMU_ETHTYPE                    0x9101u
#define RMU_ETHTYPE_LEN                2

#define RMU_RSVD                       0x0000
#define RMU_RSVD_LEN                   2

#define ETHERTYPE_FILTER               RMU_ETHTYPE

#define BPF_DEVICE_MAX_COUNT           8

#define ETH_MTU_SIZE                   1500

//unicast MAC Address of Ethernet Switch (88Q6113)
#define SWITCH_MAC_ADDR0               0x01
#define SWITCH_MAC_ADDR1               0x50
#define SWITCH_MAC_ADDR2               0x43
#define SWITCH_MAC_ADDR3               0x00
#define SWITCH_MAC_ADDR4               0x00
#define SWITCH_MAC_ADDR5               0x03

class ICRMU;

namespace localEsm{

typedef struct
{
    uint8_t dst[ETH_MAC_LEN];
    uint8_t src[ETH_MAC_LEN];
    uint16_t ethertype;
    uint16_t rsvd;
}__attribute__ ((__packed__)) ethhdr_t;

//struct bpf_hdr
typedef	long  time_t;
typedef	long  suseconds_t;

struct timeval_mock {
	time_t		tv_sec;		/* seconds */
	suseconds_t	tv_usec;	/* and microseconds */
};

struct bpf_hdr {
	struct timeval_mock	bh_tstamp;	/* time stamp */
	uint32_t	bh_caplen;	/* length of captured portion */
	uint32_t	bh_datalen;	/* original length of packet */
	uint16_t	bh_hdrlen;	/* length of bpf header (this struct
					   plus alignment padding) */
};

typedef struct bpf_hdr tBPFHdr;

class CNetif: public ICNetif
{
public:
    CNetif();
    ~CNetif() override;    // PRQA S 0204
    CNetif & operator = (const CNetif &)    /* PRQA S 4072 #RB_DEVIATION_PJ-W3_qac_4072 */
    {
        return *this;
    }

    void registerClient(ICRMU *ref) override;
    int32_t sendData(uint8_t *buf, uint32_t len) override;

private:
    ICRMU *mEsmRMUProto;
    //struct bpf_program mBpfFilter;
    ethhdr_t mEthHdr;
    uint8_t mTxBuf[ETH_MTU_SIZE];  // buffer for sending frames. size of this buffer needs to checked
    static void *threadFuncNetifRx(void *args);
    int32_t mBpfd;
    uint32_t mBpfBufLen;
    void parseFrame(const uint8_t *packet, uint32_t size);
    void ethernet_protocol_callback(unsigned char *arg,const struct pcap_pkthdr *pktHeaher,const unsigned char *packet);
    uint32_t mSrcMac4BH;  //Ethernet Source MAC 4Bytes from MSB
    uint16_t mSrcMac2BL;  //Ethernet Source MAC 2Bytes of LSB

    std::mutex mMtxNetif;

    int32_t openRawSocket();
    void initMacAddr(const char_t *);
    bool initBpfFilter();

    CNetif(const CNetif&)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
      //copy constructor
    }
};

}

#endif /* _CNET_IF_H_ */
