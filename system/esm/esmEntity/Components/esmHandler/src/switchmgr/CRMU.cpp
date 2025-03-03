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
#include <string.h>
#include "CRMU.h"
#include "CNetif.h"
#include "CEsmEfuse.h"
#include "CEsm.h"
#include "CEsmUr.h"
#include "EsmDefinition.h"

using localEsm::CEsmDiag;
using localEsm::CEsmEfuse;
using localEsm::CEsmUr;
using localEsm::CRMU;
using localEsm::ReqIdRMUCode;
using localEsm::RMUHdr;
using localEsm::RMUFrame;
using localEsm::RegCmd;
using localEsm::SwitchRegInfo;
using localEsm::ICNetif;
using localEsm::ICRMU;

#define RMU_REQUEST_TYPE  12
#define MIN_RMU_REQUEST_DATA_LEN  2

CRMU::CRMU(ICNetif *ref)      /* PRQA S 4207 #RB_DEVIATION_PJ-W3_qac_4207 */
    : ICRMU{},
      mNetif(ref),    // PRQA S 4050
      mClientEfuse(nullptr),
      mClientDiag(nullptr),
      mClientUr(nullptr),
      mSwitchID(DEVICE_ID_NOT_SUPPORT),
      mSeqNum(0),
      mMIBCnt(0),
      mMtxTx(),
      mMtxSeqnumClient(),
      mMtxEnqueue(),
      mReqIdRMUHdrMapList(),
      SeqnumClientMapList(),
      mRMUFrameQ()
{
    static struct ReqIdRMUCode gReqIdRMUHdrList[] =
        {
        { GET_DEV_ID,       APP_NTOHS(MSG_RMU_GETID)},

        { GET_FW_VERSION,   APP_NTOHS(MSG_RMU_REG_CUSTOMER_INFO_READ)},
        { GET_BUILD_STR,    APP_NTOHS(MSG_RMU_REG_FW_VERSION_GET)},

        { UR_HANDSHAKE,     APP_NTOHS(MSG_RMU_CFG_FWD_HS)},
        { UR_DATA,          APP_NTOHS(MSG_RMU_CFG_FWD_DATA)},

        { RW_SWITCH_REG,    APP_NTOHS(MSG_RMU_RW_REGISTER)},

        { GET_EFUSE_INFO,   APP_NTOHS(MSG_RMU_RW_REGISTER)},

        { DUMP_ATU,         APP_NTOHS(MSG_RMU_RW_REGISTER)},
        { WRITE_ATU,        APP_NTOHS(MSG_RMU_RW_REGISTER)},
        { DUMP_MIB,         APP_NTOHS(MSG_RMU_RW_REGISTER)},
        { FLUSH_MIB,        APP_NTOHS(MSG_RMU_RW_REGISTER)},
        { GET_EHSM_STATE,   APP_NTOHS(MSG_RMU_PROVISION_STATUS)}
};

    static_cast<void>(sem_init(&mSemRMURx, 0, 0));

    mNetif->registerClient(static_cast<ICRMU *>(this));
 
    const uint8_t size_t = sizeof(gReqIdRMUHdrList) / sizeof(ReqIdRMUCode);

    RMUHdr rmu_hdr(0, 0, 0);
    for (uint8_t i = 0; i < size_t; i++)
    {
        rmu_hdr.set(gReqIdRMUHdrList[i].code, 0, 0);
        static_cast<void>(mReqIdRMUHdrMapList.insert(std::make_pair(gReqIdRMUHdrList[i].req_id, rmu_hdr)));
    }

    mSwitchIDFound = false;
}

void CRMU::registerClient(void* ref, uint8_t client_id)
{
    if (ESM_CLASS_ID_EFUSE == client_id)
    {
        mClientEfuse = static_cast<CEsmEfuse *>(static_cast<CEsmEfuse *>(ref));  /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */
    }
    else if (ESM_CLASS_ID_DIAG == client_id)
    {
        mClientDiag = static_cast<CEsmDiag *>(static_cast<CEsmDiag *>(ref));  /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */
    }
    else if (ESM_CLASS_ID_UR == client_id)
    {
        mClientUr = static_cast<CEsmUr *>(static_cast<CEsmUr *>(ref));  /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */
    }
    else
    {

    }
}



void *CRMU::threadFuncRmuRx(void *args)
{
    CRMU *const po = static_cast<CRMU *>(args);    /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */
    if (nullptr == po)
    {
        ESM_LOG_CRITICAL("%s arg is nullptr", __func__)
        return nullptr;
    }

    while(true)
    {
        if(po->waitResp())
        {
            while(po->mRMUFrameQ.empty() == false)
            {
                static_cast<void>(memset(&(po->mRMUFrameResp), 0, sizeof(po->mRMUFrameResp)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

                ESM_CRITICAL_SECTION_START(po->mMtxEnqueue)
                static_cast<void>(memcpy(reinterpret_cast<uint8_t *>(&(po->mRMUFrameResp)), reinterpret_cast<uint8_t *>(&(po->mRMUFrameQ.front())), sizeof(po->mRMUFrameResp)));    /* PRQA S 5017,3030 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_certcppcm_3030 */
                ESM_CRITICAL_SECTION_END

                po->processRxData();
		 
                ESM_CRITICAL_SECTION_START(po->mMtxEnqueue)
                po->mRMUFrameQ.pop();
                ESM_CRITICAL_SECTION_END
            }
        }
    }
}


bool CRMU::init()
{
    static pthread_t rmu_rx_tid = 0;
    int32_t ret = 0;

    ret = pthread_create(&rmu_rx_tid, nullptr, &threadFuncRmuRx, this);    /* PRQA S 0228,4741 #RB_DEVIATION_PJ-W3_qac_0228 #RB_DEVIATION_PJ-W3_qac_4741 */
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to create rmu rx thread: %d\n", ret)
    }

    ret = pthread_setname_np(rmu_rx_tid, "esm_rmu_rx");
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to set name for rmu rx thread: %d\n", ret)
    }

    return true;
}


bool CRMU::getSwitchDevID()
{
    mSwitchIDFound = false;

    for(uint8_t i = 0; i <= MAX_DEVICE_ID_SUPPORT; i++) // just retry here
    {
        if (mSwitchIDFound != true)
        {
            static_cast<void>(memset(&mRMUFrameReq, 0, sizeof(RMUFrame)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

            mRMUFrameReq.dsatag = htonl(setDsaTag(SWITCH_TARGET_DEVICE_ID));
            mRMUFrameReq.len = APP_NTOHS(RMU_FMT_PAD_REQCODE_LEN);
            mRMUFrameReq.format_pad = APP_NTOHL(0x00000000);
            mRMUFrameReq.code = MSG_RMU_GETID;

            static_cast<void>(mapSeqnumWithClient(ESM_CLASS_ID_EFUSE, GET_DEV_ID));

            if (sendData(reinterpret_cast<uint8_t*>(&mRMUFrameReq), RMU_HDR_LEN) != ESM_SUCCESS)
            {
                ESM_LOG_ERROR("%s send data failed", __func__)
            }

            static_cast<void>(usleep(20000));
        }
    }


    if (mSwitchIDFound != true)
    {
        ESM_LOG_ERROR("%s failed", __func__)
    }
    else
    {
        /* flush Request Response Map Table.
           Fix bug: Ur is suspend sometimes due to map table not cleared correctly. */
        ESM_LOG_INFO("Switch ID received and Clearing Map Table")
        ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)
        SeqnumClientMapList.clear();
        ESM_CRITICAL_SECTION_END
    }

    return mSwitchIDFound;
}




/* Store Switch Device ID in member variable
*/
void CRMU::parseSwitchDevID()
{
    const uint8_t resp_dsatag = static_cast<uint8_t>((APP_NTOHL(mRMUFrameResp.dsatag) >> DSATAG_DEVICEID_BYTE) & BYTE_HEX);

    mSwitchID = resp_dsatag & static_cast<uint8_t>(SWITCH_DEVID_BITS);   /* PRQA S 3010 #RB_DEVIATION_PJ-W3_qac_3010 */

    ESM_LOG_INFO("Switch Device ID is %d (parsed from RMU GetID response)", mSwitchID)
}





/* called by ESM Client class to send the request to RMU adapter
   @req_id   - Request ID to be processed
   @class_id  - Client Class ID
   @Payload - Payload to be sent to Switch
   @Payloadlen - Length of Payload
   @ReqPayload - Request Payload is to be sent to switch or not
*/
uint8_t CRMU::sendRMURequest(uint8_t classid, uint16_t reqid, uint8_t *data, uint16_t data_len, uint8_t cmd, SwitchRegInfo *reginfo)
{
    uint8_t ret = ESM_SUCCESS;
    ESM_CRITICAL_SECTION_START(mMtxTx)
    cmd = cmd;
    if ((data != nullptr) && (data_len >= MIN_RMU_REQUEST_DATA_LEN))
    {
        uint16_t total_len = 0;

        static_cast<void>(memset(&mRMUFrameReq, 0, sizeof(RMUFrame)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

        mRMUFrameReq.dsatag = htonl(setDsaTag(mSwitchID));
        mRMUFrameReq.format_pad = APP_NTOHL(0x00010000);    /* PRQA S 2920 #RB_DEVIATION_PJ-W3_qac_2920 */
        static_cast<void>(setRMUReqCode(mRMUFrameReq.code, reqid));

        static_cast<void>(mapSeqnumWithClient(classid, reqid));  //Map Sequence num with client class

        if ((reqid & (1 << RMU_REQUEST_TYPE)) != 0)  /* HW RMU Request */
        {
            uint16_t cmd_cnt = 0;

            if(reginfo == nullptr)
            {
                ESM_LOG_ERROR("No switch register information!!!")
                return ESM_FAILURE;
            }
            else
            {
                ESM_LOG_INFO("dev_addr = 0x%04x, reg_addr = 0x%04x", reginfo->smi_addr, reginfo->reg_addr)
            }
            mRMUFrameReq.data[cmd_cnt] = setRegCmd(reginfo->reg_op, static_cast<uint8_t>(reginfo->smi_addr), static_cast<uint8_t>(reginfo->reg_addr), reginfo->reg_value);  /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
            cmd_cnt++;
            mRMUFrameReq.data[cmd_cnt] = RMU_DATA_END;
            cmd_cnt++;

            total_len = static_cast<uint16_t>(RMU_HDR_LEN + (cmd_cnt * RMU_CMD_LEN)); // RMU Header + RMU Payload (Number of RMU Commands) length

            mRMUFrameReq.len = static_cast<uint16_t>(APP_NTOHS(static_cast<uint16_t>((cmd_cnt * RMU_CMD_LEN) + RMU_FMT_PAD_REQCODE_LEN)));   // PRQA S 3135
        }
        else
        {
            mRMUFrameReq.len = static_cast<uint16_t>APP_NTOHS(static_cast<uint16_t>(RMU_FMT_PAD_REQCODE_LEN + (UR_HANDSHAKE == reqid?12:data_len)));     // PRQA S 3135
            if (data_len > sizeof(mRMUFrameReq.data))
            {
                ESM_LOG_ERROR("RMU send data(%u) too long", data_len)

                return ESM_FAILURE;
            }
            static_cast<void>(memcpy(static_cast<void *>(mRMUFrameReq.data), static_cast<void *>(data), data_len));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
	
            total_len = static_cast<uint16_t>(data_len + RMU_HDR_LEN);
        }

        ret = sendData(reinterpret_cast<uint8_t *>(&mRMUFrameReq), total_len);

        if (ret != ESM_SUCCESS)
        {
            ESM_LOG_ERROR("%s err: %d", __func__, ret)
        }
    }
    else
    {
        ret = 0;
    }
    ESM_CRITICAL_SECTION_END

    return ret;
}

/* Steps for Reading an ATU entry for a certain FID, From MARVELL Function Spec  */
uint8_t CRMU::dumpATU(uint16_t reqid, uint8_t classid, bool firstreq, uint64_t macaddr)
{
    uint8_t ret = ESM_SUCCESS;
    bool    inertRet = false;
    uint8_t cnt = 0;
    std::map<uint16_t, RMUHdr>::iterator it;

    static_cast<void>(memset(&mRMUFrameReq, 0, sizeof(RMUFrame)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

    mRMUFrameReq.dsatag = htonl(setDsaTag(mSwitchID));

    it = mReqIdRMUHdrMapList.find(reqid);
    if (it != mReqIdRMUHdrMapList.end())
    {
        ClientInfo client_info(classid, reqid);
        if (firstreq)
        {
            ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)
            inertRet = SeqnumClientMapList.insert(std::make_pair(mSeqNum, client_info)).second;
            ESM_CRITICAL_SECTION_END
        }
        else
        {
            inertRet = SeqnumClientMapList.insert(std::make_pair(mSeqNum, client_info)).second;
        }
        if (false == inertRet)
        {
            ESM_LOG_ERROR("Sequence number, ClassID and ReqID mapping failed!")
            return ESM_ERR_REQID;
        }
    }

    mRMUFrameReq.format_pad = APP_NTOHL(0x00010000);    /* PRQA S 2920 #RB_DEVIATION_PJ-W3_qac_2920 */
    static_cast<void>(setRMUReqCode(mRMUFrameReq.code, reqid));

    //Perfrom an RMU Request 'WAIT_0' on operation bit 15 in ATU_OP
    mRMUFrameReq.data[cnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_ATU_OP, 0x0F00);   /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
    cnt++;
    if(macaddr== 0) // Read
    {
        if(firstreq)
        {
            //Write 0xFFFF into ATU_MAC_ADDR_BYTES0_1, ATU_MAC_ADDR_BYTES2_3, ATU_MAC_ADDR_BYTES4_5
            mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES0_1, 0xFFFF);
            cnt++;
            mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES2_3, 0xFFFF);
            cnt++;
            mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES4_5, 0xFFFF);
            cnt++;

            //Write 8-bit FID to ATU_FID
            mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_FID, 0x0001);
            cnt++;
        }

        //Write ATU_GET_NEXT_ENTRY to bit 12 and set start operation bit 15 of ATU_OP
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_OP, 0xC000);
        cnt++;

        //Perform an RMU Request 'WAIT_0' on operation bit 15 in ATU_OP
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_ATU_OP, 0x0F00);
        cnt++;

        //Read ATU_OP back to retrieve returned information e.g. for MAC address priority value
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_OP, 0x0000);
        cnt++;

        //Read ATU_FID back to retrieve returned FID information
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_FID, 0x0000);
        cnt++;

        //Read ATU_DATA back to retrieve port vector and entry state
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_DATA, 0x0000);
        cnt++;
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_MGMT_EXTENSION, 0x0000);
        cnt++;
        //Read ATU_MAC_ADDR_BYTESx_x which contain MAC address of next valid MAC address entry
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES0_1, 0x0000);
        cnt++;
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES2_3, 0x0000);
        cnt++;
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_R, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES4_5, 0x0000);
        cnt++;
    }
    else
    {
        //Write MAC Address into ATU_MAC_ADDR_BYTES0_1, ATU_MAC_ADDR_BYTES2_3, ATU_MAC_ADDR_BYTES4_5
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES0_1, static_cast<uint16_t>(macaddr>> 48));
        cnt++;
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES2_3, static_cast<uint16_t>(macaddr>> 32));
        cnt++;
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_MAC_ADDR_BYTES4_5, static_cast<uint16_t>(macaddr>> 16));
        cnt++;

        //Write 8-bit FID to ATU_FID
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_FID, 0x0001);
        cnt++;

        //Write ATU_DATA (Set input PortVector(12:4) = portNum, and EntryState(3:0) = 0xE (Static entry))
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_DATA, static_cast<uint16_t>(0x000E) | static_cast<uint16_t>((static_cast<uint16_t>(0x0001)) << (4 + macaddr)));    /* PRQA S 3010 #RB_DEVIATION_PJ-W3_qac_3010 */
        cnt++;

        //Write 'Load an Entry' to bit 14:12 (= 3) and set start operation bit 15 of ATU_OP
        mRMUFrameReq.data[cnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_ATU_OP, 0xB000);
        cnt++;
    }

    mRMUFrameReq.data[cnt] = RMU_DATA_END;
    cnt++;
    // len of RMU format, ReqID, cmd
    mRMUFrameReq.len = APP_NTOHS(static_cast<uint16_t>((cnt * RMU_CMD_LEN) + RMU_FMT_PAD_REQCODE_LEN)); // PRQA S 3133, 3135

    ret = sendData(reinterpret_cast<uint8_t *>(&mRMUFrameReq), static_cast<uint32_t>(RMU_HDR_LEN + ((static_cast<uint32_t>(cnt)) * RMU_CMD_LEN))); // RMU Header + RMU Payload (Number of RMU Commands) length

    if (ret != ESM_SUCCESS)
    {
        ESM_LOG_ERROR("error = %d", ret)
    }

    return ret;
}


void CRMU::setMIBRegCmd(uint16_t regval)
{
    mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_REG_W,  DEV_GLB1, REG_STAT_OP, regval);  /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
    mMIBCnt++;
    mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_STAT_OP, 0x0F00);  /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
    mMIBCnt++;
    mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_REG_R,  DEV_GLB1, REG_STAT_CNT_BYTES3_2, 0x0000);  /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
    mMIBCnt++;
    mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_REG_R,  DEV_GLB1, REG_STAT_CNT_BYTES1_0, 0x0000);
    mMIBCnt++;
}


/* DUMP MIB INFO via RMU Frames, From MARVELL Function Spec  */
uint8_t CRMU::dumpMIBInfo(uint8_t classid, uint16_t reqid, uint8_t port, bool rw)
{
    uint8_t ret = ESM_SUCCESS;
    bool    inertRet = false;
    mMIBCnt = 0;
    std::map<uint16_t, RMUHdr>::iterator it;

    static_cast<void>(memset(&mRMUFrameReq, 0, sizeof(RMUFrame)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

    mRMUFrameReq.dsatag = htonl(setDsaTag(mSwitchID));

    it = mReqIdRMUHdrMapList.find(reqid);
    if (it != mReqIdRMUHdrMapList.end())
    {
        ClientInfo client_info(classid, reqid);
        ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)
        inertRet = SeqnumClientMapList.insert(std::make_pair(mSeqNum, client_info)).second;
        ESM_CRITICAL_SECTION_END
        if (false == inertRet)
        {
            ESM_LOG_ERROR(":Sequence number, ClassID and ReqID mapping failed!")
            return ESM_ERR_REQID;
        }
    }
    mRMUFrameReq.format_pad = APP_NTOHL(0x00010000);    /* PRQA S 2920 #RB_DEVIATION_PJ-W3_qac_2920 */
    static_cast<void>(setRMUReqCode(mRMUFrameReq.code, reqid));

    // 1. Perform an RMU request 'WAIT_0' on bit15 in STAT_OP
    mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_STAT_OP, 0x0F00);  /* PRQA S 3803 #RB_DEVIATION_PJ-W3_qac_3803 */
    mMIBCnt++;

    if(rw)
    {
        /*--------------------------- Cache Operation ---------------------------*/
        // 2. Select the port to be cached by writing value in STAT_OP = (1 << 15)|(5 << 12)|((port_no + 1) << 5)
        mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_STAT_OP, (static_cast<uint16_t>(0xD000) | static_cast<uint16_t>((static_cast<uint16_t>(port + 1)) << 5)));   /* PRQA S 3010,3133 #RB_DEVIATION_PJ-W3_qac_3010 #RB_DEVIATION_PJ-W3_qac_3133 */
        mMIBCnt++;

        // 3. Perform an RMU request 'WAIT_0' on bit15 in STAT_OP
        mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_STAT_OP, 0x0F00);
        mMIBCnt++;

        /*--------------------------- Counter Read --------------------------- */
        // 4. Address bank and register offset for the next MIB counter in STAT_OP = (1 << 15)|(4 << 12)|(bank << 10)|(register offset)
        // 5. Perform an RMU request 'WAIT_0' on bit15 in STAT_OP
        // 6. Read STATS_COUNTER_REGISTER_BYTES3&2, 1&0 to store the data

        // NumOfReceivedFrames = InUnicast(Bank0, Pointer 0x04) + InBroadcasts(Bank 0, Pointer 0x06) + InMulticasts (Bank0, Pointer 0x07) + InPause (Bank0, Pointer 0x16)
        setMIBRegCmd(0xC004); // InUnicast
        setMIBRegCmd(0xC006); // InBroadcasts
        setMIBRegCmd(0xC007); // InMulticasts
        setMIBRegCmd(0xC016); // InPause

        // NumOfDroppedFrames = InUndersize(0, 0x18) + InFragments(0, 0x19) + InOversize(0, 0x1A) + InJabber(0, 0x1B) + InRxErr(0,0x1C) + InFCSErr(0,0x1D)
        setMIBRegCmd(0xC018); // InUndersize
        setMIBRegCmd(0xC019); // InFragments
        setMIBRegCmd(0xC01A); // InOversize
        setMIBRegCmd(0xC01B); // InJabber
        setMIBRegCmd(0xC01C); // InRxErr
        setMIBRegCmd(0xC01D); // InFCSErr

        // NumOfReceivedFramesDropped = InDiscards(1, 0x00. due to lack of buffer memory) + InFiltered(1, 0x01. due to policy filtering rules)
        setMIBRegCmd(0xC400); // InDiscards
        setMIBRegCmd(0xC401); // InFiltered

        // NumOfSentFrames = OutUnicast(0, 0x10) + OutBroadcasts(0, 0x13) + OutMulticasts(0, 0x12) + OutPause(0, 0x15)
        setMIBRegCmd(0xC010); // OutUnicast
        setMIBRegCmd(0xC013); // OutBroadcasts
        setMIBRegCmd(0xC012); // OutMulticasts
        setMIBRegCmd(0xC015); // OutPause

        // NumOfSentFramesFailed = OutFCSErr(0, 0x03)
        setMIBRegCmd(0xC003); // OutFCSErr

        // NumOfSentBytes = OutOctetsLo(0, 0x0E) + OutOctetsHi(0, 0x0F)
        setMIBRegCmd(0xC00E); // OutOctetsLo
        setMIBRegCmd(0xC00F); // OutOctetsHi
    }
    else
    {
        // Clear Statistics per port: (1 << 15)|(2 << 12)|((port_no + 1) << 5); Clear ALL Ports: (1 << 15)|(1 << 12)
        //mRMUFrameReq.rmu_payload[mMIBCnt++] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_STAT_OP, 0xA000|((Port+1)<<5));
        /* Clear all ports, 20201201, after align with Diag team. */
        mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_REG_W, DEV_GLB1, REG_STAT_OP, 0x9000);
        mMIBCnt++;
        mRMUFrameReq.data[mMIBCnt] = setRegCmd(RMU_WAIT_0, DEV_GLB1, REG_STAT_OP, 0x0F00);
        mMIBCnt++;
    }

    mRMUFrameReq.data[mMIBCnt] = RMU_DATA_END;
    mMIBCnt++;
    // len of RMU format, ReqID, cmd
    mRMUFrameReq.len = APP_NTOHS(static_cast<uint16_t>((mMIBCnt * RMU_CMD_LEN) + RMU_FMT_PAD_REQCODE_LEN)); // PRQA S 3133, 3135

    ret = sendData(reinterpret_cast<uint8_t *>(&mRMUFrameReq), static_cast<uint32_t>(RMU_HDR_LEN + (static_cast<uint32_t>(mMIBCnt) * RMU_CMD_LEN))); // RMU Header + RMU Payload (Number of RMU Commands) length

    if (ret != ESM_SUCCESS)
    {
        ESM_LOG_ERROR("CRMU:: Error=%d", ret)
    }

    return ret;
}



/* enqueue parsed data from Raw Socket
*/
void CRMU::enqueueRxFrame(const uint8_t *buf, uint32_t len)
{
    if(buf != nullptr)
    {
        RMUFrame rmu_frame = { 0, 0, 0, 0, {0} };
        if (len > sizeof(rmu_frame))
        {
            ESM_LOG_ERROR("RMU rx frame(%u) too long!!!", len)
            return;
        }
        static_cast<void>(memcpy(&rmu_frame, buf, len));    /* PRQA S 5017,2849,4884 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_2849 #RB_DEVIATION_PJ-W3_qac_4884 */

        ESM_CRITICAL_SECTION_START(mMtxEnqueue)
        mRMUFrameQ.push(rmu_frame);
        ESM_CRITICAL_SECTION_END

        static_cast<void>(sem_post(&mSemRMURx));
    }
}

bool CRMU::waitResp()
{
    static_cast<void>(sem_wait(&mSemRMURx));
    return true;
}


/* 
*/
bool CRMU::mapSeqnumWithClient(uint8_t classid, uint16_t reqid)
{
    //Map the ReqID from Client class to Reqest/Response code of the Switch
    std::map<uint16_t, RMUHdr>::iterator it;
    bool bstatus = false;

    it = mReqIdRMUHdrMapList.find(reqid);
    if(it != mReqIdRMUHdrMapList.end())
    {
        ClientInfo client_info(classid, reqid);

        ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)
        if (SeqnumClientMapList.insert(std::make_pair(mSeqNum, client_info)).second == false)
        {
            ESM_LOG_ERROR("Error: seq num %d already exists and is mapped to classID %d, ReqID 0x%x",\
                          mSeqNum, client_info.ClassID, client_info.ReqID)    // PRQA S 1800
        }
        ESM_CRITICAL_SECTION_END
         
        bstatus = true;
    }

    return bstatus;
}




/* Processing Rx RMU Response Payload , parsing RMU payload.
   Passing respecitve requested client class handler table
*/
void CRMU::processRxData()
{
    std::map<uint8_t, ClientInfo>::iterator it;
    bool bfound = false;
    ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)

    //checking Rx Pay load response code ReqID and Class ID table list and calling respective client classes
    for (it = SeqnumClientMapList.begin(); it != SeqnumClientMapList.end(); ++it)   /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qac_4297 */
    {
        // Another condition check to be added to compare Request Frame and Response Frame Sequence number

        if ((it->first) == (static_cast<uint8_t>(APP_NTOHL(mRMUFrameResp.dsatag)) & BYTE_HEX))
        {
            if (it->second.ClassID == ESM_CLASS_ID_UR)
            {
                mClientUr->processResp(&mRMUFrameResp.data[0], it->second.ReqID);
                bfound = true;
                break;
            }
            else if(it->second.ClassID == ESM_CLASS_ID_DIAG)
            {
                mClientDiag->processResp(&mRMUFrameResp.data[0], it->second.ReqID);

                bfound = true;
                break;
            }
            else if (it->second.ClassID == ESM_CLASS_ID_EFUSE)
            {
                mClientEfuse->processResp(&mRMUFrameResp.data[0], it->second.ReqID);

                bfound = true;
  
                if ((APP_HTONS(static_cast<uint32_t>(mRMUFrameResp.code)) == MSG_RMU_GETID) &&
                    (APP_HTONS(mRMUFrameResp.format_pad) == RMU_RESP_FORMAT) &&
                    (it->second.ReqID == GET_DEV_ID))
                {
                    parseSwitchDevID();
                    mSwitchIDFound = true;
                    //SeqnumClientMapList.clear();
                    bfound = false;
                }

                break;
            }
            else
            {
               ESM_LOG_ERROR("Response Code is not mapped with Class ID is not mapped ")
            }
         }
    }

    if(bfound == true)
    {
        static_cast<void>(SeqnumClientMapList.erase(it));

        ESM_LOG_DEBUG1("Delete Sequence Num %d from Handler Table", it->first)

        bfound = false;
    }
    else
    {

    }
    ESM_CRITICAL_SECTION_END
}

/****************************************************************************
 * Description   :  Find the Refernce ClassID from the table and Clear the entry
 *
 * Parameters    :  ClassID
*/
bool CRMU::clearMapOnTimeout(uint8_t classid, uint16_t reqid)
{
    bool ret = false;
    std::map<uint8_t, ClientInfo>::iterator it;
    ESM_CRITICAL_SECTION_START(mMtxSeqnumClient)
    for (it = SeqnumClientMapList.begin(); it != SeqnumClientMapList.end(); ++it)  /* PRQA S 4297 #RB_DEVIATION_PJ-W3_qac_4297 */
    {
        if ((it->second.ClassID == classid) && (static_cast<uint16_t>(it->second.ReqID) == reqid))
        {
            static_cast<void>(SeqnumClientMapList.erase(it));
            ret = true;

            ESM_LOG_INFO("CRMU:: :%d %d %d ", it->second.ClassID, it->second.ReqID, it->first)

            break;
        }
    }
    ESM_CRITICAL_SECTION_END

    return ret;
}



/* Build RMU Protocol DSA TAG
 * Return:  RMU Protocol DSA TAG
 *****************************************************************************/
uint32_t CRMU::setDsaTag(uint8_t dev_id)
{
   //Set the dsa tag sequence field to RMU frame structure bit 0...7
   /*
    * Byte 0x40
    *      01......  : Tag ID
    *      ..0.....  : Reserved
    *      ...00000  : Target Device
    * Byte 0xFA
    *      11111...  : Reserved
    *      .....01.  : Code HI
    *      .......0  : Reserved
    * Byte 0xCF
    *      110.....  : Priority
    *      ...0....  : Code LO
    *      ....1111  : Reserved
    * Byte 0x01
    *      00000001  : Sequence number can be any value mainly to identify
    *                  the request and corresponding response by switch FW
    */

   /*Logic to be implemented to build DSA Tag during RunTime */
   uint32_t dsatag = 0;
   dsatag = static_cast<uint32_t>((DSA_TAG_4TH_OCTET | static_cast<uint32_t>(dev_id)) << SHIFT_24_BITS);
   dsatag |= DSA_TAG_3RD_OCTET << SHIFT_16_BITS;
   dsatag |= DSA_TAG_2ND_OCTET << SHIFT_8_BITS;
   mSeqNum++;
   dsatag |= mSeqNum; // Sequence Number should be in critical section

   return dsatag;
}

/* build RMU command
   @cmd
   @dev  : SMI device address
   @reg  : SMI register address
   @data : data to write or read
 * Return Value  : RMU command
*/
uint32_t CRMU::setRegCmd(uint8_t cmd, uint8_t dev, uint8_t reg, uint16_t regval)
{
    RegCmd reg_cmd = { 0 };
    uint32_t regWrVal = 0;
    uint32_t Action   = 0;

    //reg_cmd.Bits.SmiDev = dev;
    //reg_cmd.Bits.SmiReg = reg;
    //reg_cmd.Bits.RegVal = regval;
    //reg_cmd.Bits.OpCode = cmd;

    switch(cmd)
    {
        case RMU_REG_W:
        case RMU_REG_R: 
        {
            //reg_cmd.Bits.Action = 0;
            Action = 0;
            break;
        }
        case RMU_WAIT_0:
        case RMU_WAIT_1:
        {
            //reg_cmd.Bits.Action = 1;
            Action = 1;
            break;
        }
        default:
        {
            reg_cmd.value32 = 0;
            break;
        }
    }

    regWrVal        = (Action << 28) | (static_cast<uint32_t>(cmd) << 26) | (static_cast<uint32_t>(dev) << 21) | (static_cast<uint32_t>(reg) << 16) | regval;
    reg_cmd.value32 = regWrVal;

    return APP_NTOHL(reg_cmd.value32);
}



/* get request ID RMU Frame Format,Pad and reqcode details
@req_id : Request ID
@req_code  : RMU Request Code
Return :  found or not
*/
bool CRMU::setRMUReqCode(uint16_t &req_code, uint16_t req_id)
{
    bool ret = false;

    std::map<uint16_t, RMUHdr>::iterator it;
    
    it = mReqIdRMUHdrMapList.find(req_id);
    if (it != mReqIdRMUHdrMapList.end())
    {
        req_code = it->second.RMU_req_code;
        ret = true;
    }

    return ret;
}



