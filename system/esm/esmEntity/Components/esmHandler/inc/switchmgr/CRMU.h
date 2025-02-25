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

#ifndef CRMU_PROTO_H
#define CRMU_PROTO_H

#include <sstream>
#include <map>
#include <mutex>
#include <queue>
#include "ICRMU.h"
#include "ICNetif.h"
#include "CEsmDiag.h"
#include "CEsmUr.h"
#include "EsmDefinition.h"
#include "EthSwitchRegDefinition.h"
#include "ICEsmEfuse.h"

using localEsm::CEsmDiag;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::CEsmUr;         /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::SwitchRegInfo;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICEsmEfuse;      /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICNetif;        /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;          /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

#define RMU_HDR_LEN                        12u // Length of RMU Header (dsatag , length , request_format_and_pad, request_code)
#define RMU_CMD_LEN                        4u // RMU Command size 4 bytes

#define MAX_RMU_PAYLOAD                    368 //121

#define RMU_FMT_PAD_REQCODE_LEN             6

#define DSATAG_DEVICEID_BYTE                24

#define SWITCH_DEVID_BITS                   0x1F

/* request code definition */
#define MSG_RMU_GETID                       0x0000
#define MSG_RMU_RW_REGISTER                 0x2000

#define MSG_RMU_REG_CUSTOMER_INFO_READ      0xF278
#define MSG_RMU_REG_FW_VERSION_GET          0xF293
#define MSG_RMU_CFG_FWD_HS                  0xF430
#define MSG_RMU_CFG_FWD_DATA                0xF431
#define MSG_RMU_PROVISION_STATUS            0xF600

#define DSA_TAG_4TH_OCTET                        0x40u
#define DSA_TAG_3RD_OCTET                        0xFA    //  1 1 1 1  1 0 1 0 (0x3E + 1 0)
#define DSA_TAG_2ND_OCTET                        0xCF    //  1 1 0 0  0xF (priority = 110b = 6/* RMU response format. 0x0001 for all cmds */
#define RMU_RESP_FORMAT               0x0001
#define RMU_DATA_END                         0xFFFFFFFFu
#define ESM_RMU_PAYLOAD_END_LEN                     4
#define ESM_RMU_DSATAG_LEN                          4
#define ESM_RMU_FRAMELEN_LEN                        2
#define ESM_RMU_FRMT_PAD_LEN                        4
#define ESM_RMU_CMD_LEN                             2

class ICEsmEfuse;

/* TD-002369-01_Remote_Management_with_Firmware.pdf

   Supported Firmware Commands Application Note.

   RM is a method of accessing registers of switch via Ethernet frames.

   No Firmware:
   RMU is a hw engine that can process RMU frames.
   request code: 0x1000 - dump ATU (hw only, not supported by fw)
                 0x1020 - dump MIB (hw only, not supported by fw)

   With Firmware:
   RMU frames are processed by firmware.
   1) supporting some of existing hw RMU cmds. 
      request code: 0x0000 - GetID
                    0x2000 - read/write registers
   2) Adding new cmds:
      request code: 0xFxxx - only supported by firmware.
      



   *** Layer 2 Frame Format and DSA Portion ***

   1) RMU Request
      |Dst Addr |
      |Src Addr |
      |EtherType| -- 0x9101 for accessing fw (0x9100 for hw RMU)
   ---------------------------------------------------------------------------
      |Dsa Tag  | -- include Trg_Dev and Sequence Number
      |Len/Type | -- length of [format + pad + code + RMU payload data]
      |Format   | -- 0x0000 for GetID and 0x0001 for all other cmds
      |Pad      | -- 0x0000
      |Code     | -- request code, understood by fw
      |Data     | -- RMU payload.


   2) RMU Response
      |Dst Addr   |
      |Src Addr   |
      |EtherType  | -- 0x9101 for accessing fw (0x9100 for hw RMU)
  ----------------------------------------------------------------------------
      |Dsa Tag    | -- include Trg_Dev and Sequence Number
      |Len/Type   | -- length of [format + pad + code + RMU payload data]
      |Format     | -- 0x0001 all cmds
      |Product Num| -- 0xF13 for 88Q6113 (MSB 12bits) + chip revision (LSB 4bits)
      |Code       | -- response code, understood by fw
      |Data       | -- RMU payload.

   3) Error RMU Response
      ............
      |Product Num| -- 0xF13 for 88Q6113 (MSB 12bits) + chip revision (LSB 4bits)
      |0xFFFF     | -- response code
      |Req Format | -- copy request info to support requestor to analysis
      |Req Code   |



*/

namespace localEsm{

struct RMUHdr
{
    uint16_t RMU_req_code;
    uint8_t smi_dev;
    uint8_t smi_reg;

    RMUHdr(uint16_t code, uint8_t dev, uint8_t reg)
        : 
        RMU_req_code(code),
        smi_dev(dev),
        smi_reg(reg)
    {

    }

    void set(uint16_t code, uint8_t dev, uint8_t reg)
    {
        RMU_req_code = code;
        smi_dev = dev;
        smi_reg = reg;
    }
};

typedef std::map<uint16_t, RMUHdr> ReqIdRMUHdrMap;

/* Structure to maintain request format_and_pad , req code , SMI dev address,
 SMI reg offset details with respect to Request ID */
#pragma pack (1)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */
struct ReqIdRMUCode
{
   uint16_t req_id;
   uint16_t code;
};
#pragma pack (0)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */

#pragma pack (1)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */
typedef struct RMUFrame
{
   uint32_t dsatag;
   uint16_t len;
   uint32_t format_pad;
   uint16_t code;
   uint32_t data[MAX_RMU_PAYLOAD];
} RMUFrame;
#pragma pack (0)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */

/*Union is for framing RMU Command
 * Action : 0000
 * OpCode : Read / Write
 * SmiDev : SMI Device Address
 * SmiReg : SMI Register offset address
 */

typedef struct
{
    uint32_t RegVal :16;
    uint32_t SmiReg :5;
    uint32_t SmiDev :5;
    uint32_t OpCode :2;
    uint32_t Action :4;
}Bits_t;

union RegCmd  /* PRQA S 2176 #RB_DEVIATION_PJ-W3_qac_2176 */
{
    uint32_t value32;

    #pragma pack (1)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */
    Bits_t Bits;
    #pragma pack (0)    /* PRQA S 1040 #RB_DEVIATION_PJ-W3_qac_1040 */
};

class CRMU: public ICRMU    /* PRQA S 2111 #RB_DEVIATION_PJ-W3_qac_2111 */
{
public:
    explicit CRMU(ICNetif*);
    CRMU & operator = (const CRMU &) = delete;
    bool init() override;
    void registerClient(void *, uint8_t) override;
    bool getSwitchDevID() override;

    void enqueueRxFrame(const uint8_t *buf, uint32_t len) override;
    
    uint8_t sendRMURequest(uint8_t classid, uint16_t reqid, uint8_t *data, uint16_t data_len, uint8_t cmd, SwitchRegInfo *reginfo) override;
    uint8_t dumpATU(uint16_t reqid, uint8_t classid, bool firstreq, uint64_t macaddr) override;
    uint8_t dumpMIBInfo(uint8_t classid, uint16_t reqid, uint8_t port, bool rw) override;

    uint32_t setRegCmd(uint8_t cmd, uint8_t dev, uint8_t reg, uint16_t regval) override;

    bool clearMapOnTimeout(uint8_t classid, uint16_t reqid) override;

private:
    ICNetif *mNetif;
    ICEsmEfuse *mClientEfuse;
    CEsmDiag *mClientDiag;
    CEsmUr *mClientUr;
    
    uint8_t mSwitchID;
    uint8_t mSeqNum;

    uint8_t mMIBCnt;
    std::mutex mMtxTx;
    std::mutex mMtxSeqnumClient;
    std::mutex mMtxEnqueue;
    
    bool mSwitchIDFound;
    struct ClientInfo
    {
        uint8_t  ClassID;
        uint16_t ReqID;
        ClientInfo(uint8_t classid, uint16_t reqid) : ClassID(classid), ReqID(reqid) { }
    };

    typedef std::map<uint8_t, ClientInfo> SeqnumClientMap;
    ReqIdRMUHdrMap mReqIdRMUHdrMapList;
    SeqnumClientMap SeqnumClientMapList;
    sem_t mSemRMURx;

    RMUFrame mRMUFrameReq;
    RMUFrame mRMUFrameResp;
   
    std::queue<RMUFrame> mRMUFrameQ;

    bool waitResp();
    bool mapSeqnumWithClient(uint8_t classid, uint16_t reqid);
    void processRxData( );
 
    static void *threadFuncRmuRx(void *);

    void parseSwitchDevID(void);
    uint32_t setDsaTag(uint8_t dev_id);

    bool setRMUReqCode(uint16_t &, uint16_t);

    void setMIBRegCmd(uint16_t regval);


    uint8_t sendData(uint8_t *buf, uint32_t len)
	{
		return static_cast<uint8_t>(mNetif->sendData(buf, len));
	}

    ~CRMU() override = default;     // PRQA S 0204

    CRMU(const CRMU& cp_crmu)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
        mNetif         = cp_crmu.mNetif;
        mClientEfuse   = nullptr;
        mClientDiag    = nullptr;
        mClientUr      = nullptr;
        mSwitchID      = 0;
        mSeqNum        = 0;
        mMIBCnt        = 0;
        mSwitchIDFound = false;
        static_cast<void>(sem_init(&mSemRMURx, 0, 0));
        mRMUFrameReq   = cp_crmu.mRMUFrameReq;
        mRMUFrameResp  = cp_crmu.mRMUFrameResp;
    }
};

}

#endif /* CRMU_PROTO_H */
