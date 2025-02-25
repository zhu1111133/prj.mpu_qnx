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

#include <cmath>
#include <string.h>
#include "CEsmDiag.h"
#include "CRMU.h"

using localEsm::CEsmDiag;
using localEsm::uStatCntReg;
using localEsm::SwitchRegInfo;
using localEsm::ICRMU;

CEsmDiag::CEsmDiag(ICEsmServer *ServerRef, ICRMU *CRMURef)  /* PRQA S 4207 #RB_DEVIATION_PJ-W3_qac_4207 */
    : ICEsmDiag{},
      mDiagData(0),
      mDiagRespTimeout(false),
      mATUFirstReq(false),
      mNumOfATUEntries(0),
      mATUCfgFailPortNo(0),
      mServerIf(ServerRef),
      mRMUIf(CRMURef)
      
{
    if(nullptr != mRMUIf)
    {
        mRMUIf->registerClient(static_cast<void *>(this),  ESM_CLASS_ID_DIAG);  /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */
    }

    mServerIf->onRegister(static_cast<void *>(this), ESM_CLASS_ID_DIAG);  /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */

    static_cast<void>(sem_init(&mSemDiagResp, 0, 0));
}


bool CEsmDiag::getSwitchATUTable()
{
    mATUFirstReq = true;
    mNumOfATUEntries = 0;

    if (!mDiagData.empty())
    {
        mDiagData.clear();
    }
    if (!mATUCfgFailPortNo.empty())
    {
        mATUCfgFailPortNo.clear();
    }
    
    if(mRMUIf->dumpATU(DUMP_ATU, ESM_CLASS_ID_DIAG, mATUFirstReq, 0) == ESM_SUCCESS)
    {
        waitRMUResp();
        return true;
    }
    else
    {
        return false;
    }
}




/*	

You could extend to a 32bts SMI driver, however you should be careful not to change the values in any reserved bits.
Those reserve/hide registers are for Marvell internally usage and should not be modified by customer.

write Operation:
Step 1 Do a read operation first to get higher 16 bits, store it to "value"
step 2 write lower 16 bits value to SMI_DATA (0x1)
step 3 use the value in step 1, and just change bit 16 and write it back to MNT_32BIT_EXT (0x10),
step 4 write command value to SMI_COMMAND (0x0) to execute write
*/

void CEsmDiag::parseSwitchATUTable(uint32_t *data)
{
    uint32_t ATU_data = 0;
    uint8_t addr[6];     /* PRQA S 2410 #RB_DEVIATION_PJ-W3_qac_2410 */
    uint8_t entry_state = 0;
    static const uint8_t portStaticATUCfgNum[SWITCH_PORT_NUM] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    static uint8_t portStaticATUNum[SWITCH_PORT_NUM];  /* PRQA S 2410 #RB_DEVIATION_PJ-W3_qac_2410 */

    if(mATUFirstReq)
    {
        static_cast<void>(memset(static_cast<void *>(portStaticATUNum), 0, sizeof(portStaticATUNum)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
        mATUFirstReq = false;

        ATU_data = (static_cast<uint16_t>(APP_NTOHL(data[9]))) & 0x7FFFu; // ignore bit15 LAG
        ATU_data |= static_cast<uint32_t>(APP_NTOHL(data[10]) << 16);
        addr[0] = static_cast<uint8_t>(APP_NTOHL(data[11]) >> 8);
        addr[1] = static_cast<uint8_t>(APP_NTOHL(data[11]));
        addr[2] = static_cast<uint8_t>(APP_NTOHL(data[12]) >> 8);
        addr[3] = static_cast<uint8_t>(APP_NTOHL(data[12]));
        addr[4] = static_cast<uint8_t>(APP_NTOHL(data[13]) >> 8);
        addr[5] = static_cast<uint8_t>(APP_NTOHL(data[13]));
    }
    else
    {
        ATU_data = (static_cast<uint16_t>(APP_NTOHL(data[5]))) & 0x7FFFu;
        ATU_data |= static_cast<uint32_t>(APP_NTOHL(data[6]) << 16);
        addr[0] = static_cast<uint8_t>(APP_NTOHL(data[7]) >> 8);
        addr[1] = static_cast<uint8_t>(APP_NTOHL(data[7]));
        addr[2] = static_cast<uint8_t>(APP_NTOHL(data[8]) >> 8);
        addr[3] = static_cast<uint8_t>(APP_NTOHL(data[8]));
        addr[4] = static_cast<uint8_t>(APP_NTOHL(data[9]) >> 8);
        addr[5] = static_cast<uint8_t>(APP_NTOHL(data[9]));
    }

    //Evaluates entry states (4 bits) in ATU_DATA.  0 - End; non-zero - More
    entry_state = static_cast<uint8_t>(ATU_data & 0x000F);
    if(entry_state == 0)
    {
        updateDiagResult(true);

        ESM_LOG_INFO("[ATU] Entry total number = %d", mNumOfATUEntries)

        for (uint8_t i = 1; i < SWITCH_PORT_NUM; i++)
        {
            if (portStaticATUNum[i] < portStaticATUCfgNum[i])
            {
                mATUCfgFailPortNo.push_back(i);
                ESM_LOG_ERROR("[ATU] Port %u (%u/%u) ATU cfg loading Fail!!!", i, portStaticATUNum[i], portStaticATUCfgNum[i])
            }
        }
        notifyRMUResp();
    }
    else
    {
        if((entry_state == 0x0E) || ((entry_state == 0x07) && ((addr[0] & 0x01) != 0))) // unicast & multicast
        {
            uint16_t port_vector = 0;
            uint16_t i           = 0;
            uint16_t j           = 0;
            uint64_t tmp         = 0;

            /* bit16   PortVec[11]
               bit15   LAG (Link Address Aggregation Mapped Address
               bit14:4 port vector.  bit4 stands for Switch CPU port
            */
   
            ATU_data = ATU_data >> 4; // bit14:4 is port vector, ignore bit4. bit16 -> port11
            //ESM_LOG_INFO("ATU_data = 0x%08x", ATU_data)

            for(i = 1; i < SWITCH_PORT_NUM; i++) //88Q6113 total port number is 11. i start from 1 to ignore bit4, which is CPU port
            {                
                if(((ATU_data >> i) & 0x01) != 0)
                {
                    mNumOfATUEntries++;

                    port_vector = static_cast<uint16_t>((i == SWITCH_PORT_NO_MAX) ? (i - 1) : i); // ignore LAG bit
                    tmp  = port_vector;
                    for(j = 0; j < 6; j++)    /* PRQA S 4687 #RB_DEVIATION_PJ-W3_qac_4687 */
                    {
                        tmp  = (tmp << 8) | (addr[j]);
                    }
                    mDiagData.push_back(tmp);

                    ESM_LOG_INFO("[ATU] MAC = %02x:%02x:%02x:%02x:%02x:%02x, port_vector = %d", \
                                 addr[0], addr[1], addr[2], addr[3], addr[4], addr[5], port_vector)    // PRQA S 1800
                    
                    if (port_vector <= SWITCH_PORT_NO_MAX)
                    {
                        portStaticATUNum[port_vector]++;
                    }
                }
            }
        }
		
        if(mRMUIf->dumpATU(DUMP_ATU, ESM_CLASS_ID_DIAG, mATUFirstReq, 0) != ESM_SUCCESS)
        {
            updateDiagResult(false); // RMU frame of continue reading ATU Table is not sent successfully.
            notifyRMUResp();
        }
    }
}

/*
    ATU loading failure repair, Enable ATU learning
*/
void CEsmDiag::ATUCfgLoadFailRepair(void)
{
    SwitchRegInfo regInfo = { 0, 0, 0, 0 };

    for (const uint8_t portNo : mATUCfgFailPortNo)
    {
        ESM_LOG_INFO("[ATU] Enable port %u ATU leaning", portNo) 

        regInfo.reg_op      = RMU_REG_W;
        regInfo.smi_addr    = portNo;
        regInfo.reg_addr    = 0x19;
        regInfo.reg_value   = 0;
        triggerDiag(reinterpret_cast<uint8_t *>(&regInfo));
        if (regInfo.reg_value != 0)
        {
            ESM_LOG_ERROR("[ATU] Enable port %u ATU leaning fail, retry", portNo)
            regInfo.reg_value   = 0;
            triggerDiag(reinterpret_cast<uint8_t *>(&regInfo));
        }
    }
}

bool CEsmDiag::getSwitchMIBInfo(uint8_t* buf)
{
    const bool    rw = buf[0];
    const uint8_t port = buf[1];
    uint8_t ret = ESM_SUCCESS;

    ESM_LOG_INFO("rw = %d, port = %d", static_cast<int32_t>(rw), port)
    if(rw)
    {
        ret = mRMUIf->dumpMIBInfo(ESM_CLASS_ID_DIAG, DUMP_MIB, port, true);
    }
    else
    {
        ret = mRMUIf->dumpMIBInfo(ESM_CLASS_ID_DIAG, FLUSH_MIB, port, false);
    }

    waitRMUResp();
    return  (ret == ESM_SUCCESS);
}

void CEsmDiag::parseSwitchMIBInfo(uint32_t *data)
{
    uStatCntReg temp[6];     // PRQA S 2410

    if (!mDiagData.empty())
    {
        mDiagData.clear();
    }
    // NumOfReceivedFrames = InUnicast + InBroadcasts + InMulticasts + InPause
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[5]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[6]));

    temp[1].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[9]));
    temp[1].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[10]));

    temp[2].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[13]));
    temp[2].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[14]));

    temp[3].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[17]));
    temp[3].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[18]));

    ESM_LOG_INFO( "InUnicast = %u, InBroadcasts = %u, InMulticasts = %u InPause = %u", temp[0].u32val, temp[1].u32val, temp[2].u32val, temp[3].u32val)
    mDiagData.push_back(temp[0].u32val);
    mDiagData.push_back(temp[1].u32val);
    mDiagData.push_back(temp[2].u32val);
    mDiagData.push_back(temp[3].u32val);

    // NumOfDroppedFrames = InUndersize + InFragments + InOversize + InJabber + InRxErr + InFCSErr
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[21]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[22]));

    temp[1].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[25]));
    temp[1].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[26]));

    temp[2].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[29]));
    temp[2].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[30]));

    temp[3].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[33]));
    temp[3].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[34]));

    temp[4].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[37]));
    temp[4].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[38]));

    temp[5].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[41]));
    temp[5].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[42]));

    ESM_LOG_INFO( "InUndersize = %u, InFragments = %u, InOversize = %u, InJabber = %u, InRxErr = %u, InFCSErr = %u", \
                  temp[0].u32val, temp[1].u32val, temp[2].u32val, temp[3].u32val, temp[4].u32val, temp[5].u32val)    // PRQA S 1800
    mDiagData.push_back(temp[0].u32val);
    mDiagData.push_back(temp[1].u32val);
    mDiagData.push_back(temp[2].u32val);
    mDiagData.push_back(temp[3].u32val);
    mDiagData.push_back(temp[4].u32val);
    mDiagData.push_back(temp[5].u32val);

    // NumOfReceivedFramesDropped = InDiscards + InFiltered
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[45]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[46]));

    temp[1].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[49]));
    temp[1].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[50]));

    ESM_LOG_INFO( "InDiscards = %u, InFiltered = %u", temp[0].u32val, temp[1].u32val)
    mDiagData.push_back(temp[0].u32val);
    mDiagData.push_back(temp[1].u32val);

    // NumOfSentFrames = OutUnicast + OutBroadcasts + OutMulticasts + OutPause
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[53]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[54]));

    temp[1].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[57]));
    temp[1].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[58]));

    temp[2].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[61]));
    temp[2].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[62]));

    temp[3].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[65]));
    temp[3].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[66]));

    ESM_LOG_INFO( "OutUnicast = %u, OutBroadcasts = %u, OutMulticasts = %u OutPause = %u", temp[0].u32val, temp[1].u32val, temp[2].u32val, temp[3].u32val)
    mDiagData.push_back(temp[0].u32val);
    mDiagData.push_back(temp[1].u32val);
    mDiagData.push_back(temp[2].u32val);
    mDiagData.push_back(temp[3].u32val);

    // NumOfSentFramesFailed = OutFCSErr
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[69]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[70]));
    ESM_LOG_INFO( "OutFCSErr = %u", temp[0].u32val)
    mDiagData.push_back(temp[0].u32val);

    // NumOfSentBytes = OutOctetsLo + OutOctetsHi
    temp[0].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[73]));
    temp[0].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[74]));

    temp[1].Splits.H16_Byte3_2 = static_cast<uint16_t>(APP_NTOHL(data[77]));
    temp[1].Splits.L16_Byte1_0 = static_cast<uint16_t>(APP_NTOHL(data[78]));
    ESM_LOG_INFO( "OutOctetsLo = %u, OutOctetsHi = %u", temp[0].u32val, temp[1].u32val)
    mDiagData.push_back(temp[0].u32val);
    mDiagData.push_back(temp[1].u32val);

    notifyRMUResp();
}


void CEsmDiag::parseSwitchReg(uint32_t *data)
{
    mSwitchRegInfo->reg_value = static_cast<uint16_t>(APP_NTOHL(data[0]));
    ESM_LOG_INFO("reg_value = 0x%04x, 0x%08x", mSwitchRegInfo->reg_value, data[0])
    notifyRMUResp();
}


void CEsmDiag::processResp(uint32_t *data, uint16_t reqid)
{
    switch (reqid)
    {
        case RW_SWITCH_REG:
        {
            parseSwitchReg(data);
            break;
        }
        case DUMP_ATU:
        {
            parseSwitchATUTable(data);
            break;
        }
        case WRITE_ATU:
        {
            updateDiagResult(true); // feedback positvie result, without payload.
            break;
        }
        case DUMP_MIB:
        {
            parseSwitchMIBInfo(data);
            break;
        }
        case FLUSH_MIB:
        {
            updateDiagResult(true); // feedback positvie result, without payload.
            break;
        }
        default:
        {
            break;
        }
    }
}


void CEsmDiag::triggerDiag(uint8_t *buf)
{
    if (!mDiagData.empty())
    {
        mDiagData.clear();
    }

    uint8_t payload[4] = {0};

    mSwitchRegInfo = reinterpret_cast<SwitchRegInfo *>(buf);    /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */
    
    static_cast<void>(mRMUIf->sendRMURequest(ESM_CLASS_ID_DIAG, RW_SWITCH_REG, &payload[0], 2, RMU_CMD_NA, mSwitchRegInfo));
    waitRMUResp();
}



void CEsmDiag::updateDiagResult(bool result) const
{
    if(!mDiagRespTimeout)
    {
        result = result;
    }
}

bool CEsmDiag::handleDiagTimeout()
{
    return true;
}

void CEsmDiag::notifyRMUResp(void)
{
    static_cast<void>(sem_post(&mSemDiagResp));
}

void CEsmDiag::waitRMUResp(void)
{
    static_cast<void>(sem_wait(&mSemDiagResp));
}



