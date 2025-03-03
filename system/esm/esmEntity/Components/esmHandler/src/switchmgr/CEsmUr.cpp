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

// PRQA S 1800 EOF

#include <string.h>
#include "CEsmUr.h"
#include "ICEsmUrIPC.h"
#include "CRMU.h"

using localEsm::CEsmUr;
using localEsm::UrCfg;
using localEsm::PartitionName;
using localEsm::SecName;
using localEsm::ImagePartitionInfo;
using localEsm::UrCfg;
using localEsm::UrRespCode;
using localEsm::ICRMU;

static pthread_t ur_tid;

CEsmUr::CEsmUr(ICEsmServer *IPCRef, ICRMU *CRMURef)   /* PRQA S 4207 #RB_DEVIATION_PJ-W3_qac_4207 */
    :   ICEsmUr{},
        mFwVersion("UNKNOWN"),
        mStateNow(STATE_SEC_PREPARE),
        mStateNext(STATE_SEC_PREPARE),
        mSecNow(SEC_FW),
        mSecNext(SEC_FW),
        mImageSize(0),
        mRespCode(RESPCODE_SUCCESS),
        mUrReqId(0),
        mServerIf(IPCRef),
        mRMUIf(CRMURef)
{
    mTotalChunks = 0;
    mImagePath = nullptr;
    mUrCode    = E_OK;
    mRespType  = 0;
    mPartition = PARTITION_PRI;
    mUrProgressCoid  = 0;
    mImage     =  nullptr;
    mPercent   = 0;
    static_cast<void>(memset(&mUrCfg, 0, sizeof(UrCfg)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    static_cast<void>(sem_init(&mSemUrack, 0, 0));

    mUrStatus.code         = E_OK;
    mUrStatus.percentage   = 0;
    mUrStatus.inProgress   = false;

    mRMUIf->registerClient(static_cast<void *>(this), ESM_CLASS_ID_UR);    /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */
    mServerIf->onRegister(static_cast<void *>(this), ESM_CLASS_ID_UR);     /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */
}


void CEsmUr::ReqBuildString()
{
    mUrReqId = GET_BUILD_STR;
    uint8_t payload[6] = { 0, 0, 0, 0, 0, 0 };
    
    mRMUIf->sendRMURequest(ESM_CLASS_ID_UR, mUrReqId, &payload[0], GET_FW_VER_REQ_LEN, RMU_CMD_NA, nullptr);

    waitAck();
}

void CEsmUr::parseBuildString(uint32_t *data)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    if (data != nullptr)
    {
        std::ostringstream oss("");
        uint8_t *const p = reinterpret_cast<uint8_t *>(data);
        for (int32_t i = BUILD_STRING_OFFSET; p[i] != 0x00; i++)
        {
            oss << std::hex << p[i];
        }
        ESM_LOG_INFO("%s: %s", __func__, oss.str().c_str())
    }
}

void CEsmUr::ReqFwVersion()
{
    mUrReqId = GET_FW_VERSION;
    uint8_t payload[GET_CRC_CONFIG_LEN] = { 0, 0, 0, 0 };

    mRMUIf->sendRMURequest(ESM_CLASS_ID_UR, mUrReqId, &payload[0], GET_CRC_CONFIG_LEN, RMU_CMD_NA, nullptr);

    waitAck();
}


void CEsmUr::parseFwVersion(uint32_t *data)
{
    if (data != nullptr)
    {
        std::ostringstream oss("");
        uint8_t *const p = reinterpret_cast<uint8_t *>(data);
        for(uint8_t i = 0; i < 32; i++)
        {
            oss << std::hex << p[i];
        }
        mFwVersion.clear();
        mFwVersion += oss.str();
    }
    ESM_LOG_INFO("Switch Fw Version: %s", mFwVersion.c_str())
}

std::string& CEsmUr::GetFwVersion()
{
    return mFwVersion;    /* PRQA S 4024 #RB_DEVIATION_PJ-W3_qac_4024 */
}

/* Rx Payload from RMU and process data
*/

void CEsmUr::processResp(uint32_t *data, uint16_t req_id)
{
    switch (req_id)
    {
        case GET_BUILD_STR:
        {
            parseBuildString(data);
            break;
        }
        case GET_FW_VERSION:
        {
            parseFwVersion(data);
            break;
        }
        case UR_HANDSHAKE:
        {
            mRespCode = parseHandshakeResp(data);
            if (mRespCode != RESPCODE_SUCCESS)
            {
                ESM_LOG_ERROR("UR_HANDSHAKE Resp FAILED %d ", mRespCode)
            }

            mRespType = UR_HANDSHAKE;
            break;
        }
        case UR_DATA:
        {
            mRespCode = parseDataResp(data);
            if (mRespCode != RESPCODE_SUCCESS)
            {
                ESM_LOG_ERROR("UR_DATA Response FAILED %d ", mRespCode)
            }

            mRespType = UR_DATA;
            break;
        }
        default:
        {
            ESM_LOG_ERROR("wrong ReqId: %X", req_id)
            break;
        }
    }

    notifyAck();
}

/* entry point of update requestor
@path: switch firmware image path
*/
void CEsmUr::triggerUr(const char_t *path)
{
    if (path != nullptr)
    {
        uint8_t len = 0;
        for (len = 0; path[len] != '\0'; len++)
        {
            ;
        }

        mImagePath = new char_t[len + 1];
        memcpy(mImagePath, path, len);
        mImagePath[len] = '\0';
    }

    mUrCode = validateImage();
    memset(&mUrStatus, 0, sizeof(mUrStatus));
    if (mUrCode != ESM_UR_SUCCESS)
    {
        ESM_LOG_ERROR("triggerUr Image Validation ERROR: %u ", mUrCode)
        mUrStatus.code = mUrCode;
    }
    else
    {
        mPartition = PARTITION_PRI;
        mTotalChunks = 0;
        mPercent = 0;
        mUrStatus.inProgress  = true;

        startUr();
    }
}


/* validating and extracting the message and call FWUpdate State Macine
*/
void CEsmUr::startUr()
{
    int32_t ret = 0;
    ret = pthread_create(&ur_tid, nullptr, &threadFuncUr, this);    /* PRQA S 0228 #RB_DEVIATION_PJ-W3_qac_0228 */
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to create ur thread\n")
    }

    ret = pthread_setname_np(ur_tid, "esm_ur");
    if (ret != 0) 
    {
        ESM_LOG_ERROR("Failed to set name for ur thread: %d\n", ret)
    }
}


/* host a state machine so as to work with ACK mechanism in FW update

1) After a RMU request the state machine shall be put to ACK_WAIT for the RMU response.
2) Once the response is received the State machine shall be put to next operation state
3) Event mechanism using a semaphore can be used to notify when a response received from switch.

*/
void* CEsmUr::threadFuncUr(void *args)
{
    CEsmUr *const po = static_cast<CEsmUr *>(args);   // PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103
    if (po == nullptr)
    {
        return nullptr;
    }

    while (po->mPartition != PARTITION_END)
    {
        po->mStateNext = STATE_SEC_PREPARE;
        po->mStateNow  = STATE_SEC_PREPARE;
        po->mSecNext   = SEC_FW;
        po->mSecNow    = SEC_FW;

        while (po->mStateNow != STATE_INVALID && po->mStateNow != STATE_COMPLETE)
        {
            switch (po->mStateNext)
            {
                case STATE_SEC_PREPARE:
                {
                    switch (po->mSecNext)
                    {
                        case SEC_FW:
                        {
                            po->mSecNext = SEC_CFG;
                            break;
                        }
                        case SEC_CFG:
                        {
                            po->mSecNow = SEC_CFG;
                            po->mSecNext = SEC_PIE;
                            break;
                        }
                        case SEC_PIE:
                        {
                            po->mSecNow = SEC_PIE;
                            po->mSecNext = SEC_TIM;
                            break;
                        }
                        case SEC_TIM:
                        {
                            po->mSecNow = SEC_TIM;
                            po->mSecNext = SEC_END;
                            break;
                        }
                        case SEC_END:
                        {
                            po->mSecNow =  SEC_END;
                            po->mStateNow =  STATE_COMPLETE;
                            if (po->mPartition == PARTITION_PRI)
                            {
                                po->mPartition = PARTITION_2ND;
                            }
                            else if (po->mPartition == PARTITION_2ND)
                            {
                                po->mPartition = PARTITION_END;
                            }
                            else  // QAC 4070
                            {
                                ;
                            }
                            break;
                        }
                        default:
                        {
                           break;
                        }
                    }

                    if (po->mSecNow != SEC_END)
                    {
                        po->resetUrCfg(); // Resetting SwitchfwupdateCfg for each section update
                        if (ESM_UR_SUCCESS == po->prepareSec(po->mPartition, po->mSecNow))
                        {
                            po->mStateNext = STATE_SEC_READY;
                        }
                        else
                        {
                            po->mUrCode =  ESM_UR_SECTION_PREPARE_FAILED;
                            po->mStateNow = STATE_INVALID;
                        }
                    }
                }
                    break;
						
                case STATE_SEC_READY:
                {
                    po->handleSecReady();
                    break;
                }
                case STATE_DATA_SEND:
                {
                    po->handleDataSending();
                    break;
                }
                case STATE_ACK_WAIT:
                {
                    po->handleACKWait();
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }

    pthread_detach(ur_tid);
    return nullptr;
}

UrRespCode CEsmUr::validateImage()
{
    UrRespCode ret = ESM_UR_SUCCESS;
    
    mImage = fopen(mImagePath, "r");
    if (nullptr == mImage)
    {
        ESM_LOG_ERROR("%s is not found!", mImagePath)
        ret = ESM_UR_FILE_NOT_FOUND;
    }
    else
    {
        if (0 != fseek(mImage, 0, SEEK_END)) // seek to end of the file to get size
        {
            ret = UR_FILE_OPERATION_ERROR;
        }
        else
        {
            mImageSize = static_cast<uint32_t>(static_cast<uint32_t>(ftell(mImage)) / ONE_KB);

            if (mImageSize != SWITCH_IMAGE_SIZE_KB)
            {
                ESM_LOG_ERROR("Switch Image File size is NOT MATCHED")
                ret = EN_ESM_FW_UPDATE_FILE_SIZE_ERROR;
            }
        }
    }

    return ret;
}



/* Handling Section ready State in FW State Machine
*/
void CEsmUr::handleSecReady()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    mStateNow = STATE_SEC_READY;

    const UrRespCode ret = sendHandshake();
    if (ret == ESM_UR_SUCCESS)
    {
        mStateNext = STATE_ACK_WAIT;
    }
    else
    {
        mUrCode = ret;
        mStateNow = STATE_INVALID;
    }
}

/****************************************************************************
 * Description   :  Handling Data Transfer State in FW State Machine
 *****************************************************************************/
void CEsmUr::handleDataSending()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    mStateNow = STATE_DATA_SEND;

    //fprintf(stderr, "[esm_test]:chunksCnt = %d, chunksSent = %d \n",mUrCfg.chunksCnt,mUrCfg.chunksSent);

    if (mUrCfg.chunksSent < mUrCfg.chunksCnt)
    {
        const UrRespCode ret = sendDataChunk();
        if (ret == E_OK)
        {
            mUrCfg.chunksSent++;
            mStateNext = STATE_ACK_WAIT;
        }
        else
        {
            mUrCode = ret;
            mStateNow = STATE_INVALID;
        }
    }
    else
    {
        mStateNext = STATE_SEC_PREPARE;
    }
}

/* handle ACK wait State
*/
void CEsmUr::handleACKWait()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    mStateNow = STATE_ACK_WAIT;
    if (waitAck())
    {
        switch (mRespType)
        {
            case UR_HANDSHAKE:
            {
                if (mRespCode == RESPCODE_SUCCESS)
                {
                    mStateNext = STATE_DATA_SEND;
                    mTotalChunks++;
                }
                else
                {
                    mStateNow = STATE_INVALID;
                    mUrCode = static_cast<UrRespCode>(mRespCode);
                }
                break;
            }
            case UR_DATA:
            {
                if (mRespCode == RESPCODE_SUCCESS)
                {
                    mStateNext = STATE_DATA_SEND;
                    mTotalChunks++;
                }
                else
                {
                    mStateNow = STATE_INVALID;
                    mUrCode = static_cast<UrRespCode>(mRespCode);
                }
                break;
            }
            default:
            {
                mStateNow = STATE_INVALID;
                break;
            }
        }

        updateProgress();
        // TO DO : checking Receieved ACK Type(HS / DATA)and Transition to Next State
     }
}

/* initializing configuration structure for specified section
*/
UrRespCode CEsmUr::prepareSec(PartitionName part, SecName sec)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static const ImagePartitionInfo gPartitionInfo[MAX_NO_OF_PARTITION] = {
        { PARTITION_PRI,
            {
                { SEC_FW,  {ESM_PRIMARY_FW_SEC_OFFSET, ESM_PRIMARY_FW_SEC_IMGSIZE, IMAGETYPE_SEC_FW } },
                { SEC_CFG, {ESM_PRIMARY_CFG_SEC_OFFSET,ESM_PRIMARY_CFG_SEC_IMGSIZE,IMAGETYPE_SEC_CFG } },
                { SEC_PIE, {ESM_PRIMARY_PIE_SEC_OFFSET,ESM_PRIMARY_PIE_SEC_IMGSIZE,IMAGETYPE_SEC_PIE } },
                { SEC_TIM, {ESM_PRIMARY_TIM_SEC_OFFSET,ESM_PRIMARY_TIM_SEC_IMGSIZE,IMAGETYPE_SEC_PTIM } }
            }
        },

        { PARTITION_2ND,
            {
                { SEC_FW,  {ESM_SECONDARY_FW_SEC_OFFSET,ESM_SECONDARY_FW_SEC_IMGSIZE,IMAGETYPE_SEC_FW } },
                { SEC_CFG, {ESM_SECONDARY_CFG_SEC_OFFSET,ESM_SECONDARY_CFG_SEC_IMGSIZE,IMAGETYPE_SEC_CFG } },
                { SEC_PIE, {ESM_SECONDARY_PIE_SEC_OFFSET,ESM_SECONDARY_PIE_SEC_IMGSIZE,IMAGETYPE_SEC_PIE } },
                { SEC_TIM, {ESM_SECONDARY_TIM_SEC_OFFSET,ESM_SECONDARY_TIM_SEC_IMGSIZE,IMAGETYPE_SEC_STIM } }
            }
        }
    };

    if ((part >= MAX_NO_OF_PARTITION) || (sec >= MAX_NO_OF_SECTION))
    {
        return ESM_UR_ERROR;
    }

    mUrCfg.imageOffset = gPartitionInfo[part].sec[sec].hsInfo.imageStartOffset;
    mUrCfg.imageSize   = gPartitionInfo[part].sec[sec].hsInfo.imageSize;
               
    mUrCfg.chunkSize   = UR_ETH_CHUNK_SIZE;
    mUrCfg.headerSize  = UR_HEADER_SIZE;

    mUrCfg.imageType   = gPartitionInfo[part].sec[sec].hsInfo.imageType;
    mUrCfg.chunksCnt   = static_cast<uint16_t>(mUrCfg.imageSize / mUrCfg.chunkSize);
    if ((mUrCfg.imageSize % mUrCfg.chunkSize) != 0)
    {
        mUrCfg.chunksCnt++;
    }

    mUrCfg.chunksSent = 0; // Number of TotalChunkstransferred is Zero during Init

    if ((0 != fseek(mImage, 0, SEEK_SET)) || (0 != fseek(mImage, mUrCfg.imageOffset, SEEK_SET)))
    {
        mUrCode = UR_FILE_OPERATION_ERROR;
        return ESM_UR_ERROR;
    }

    mUrCfg.imageBuf = new char_t[static_cast<uint32_t>(mUrCfg.chunksCnt * (2 + mUrCfg.chunkSize))];
    if (nullptr == mUrCfg.imageBuf)
    {
        mUrCode = UR_MEM_ALLOC_FAILURE;
        return ESM_UR_ERROR;
    }
    else
    {
        if (fread(mUrCfg.imageBuf, 1, mUrCfg.imageSize, mImage) != mUrCfg.imageSize)
        {
            mUrCode = UR_FILE_READ_ERROR;
            updateProgress();
            return ESM_UR_ERROR;
        }
    }

    return ESM_UR_SUCCESS;
}


/* sending Handshake Request to prepare section
*/
UrRespCode CEsmUr::sendHandshake()
{
    UrRespCode ret = E_OK;
    uint8_t hs_req[32] = { 0 };
    static_cast<void>(memset(static_cast<void *>(hs_req), 0, sizeof(hs_req)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    hs_req[0] = static_cast<uint8_t>(mUrCfg.chunkSize >> SHIFT_8_BITS & BYTE_HEX); // Framing HandShake Request with required fields
    hs_req[1] = static_cast<uint8_t>(mUrCfg.chunkSize & BYTE_HEX);
    hs_req[2] = static_cast<uint8_t>(mUrCfg.imageSize >> SHIFT_24_BITS & BYTE_HEX);
    hs_req[3] = static_cast<uint8_t>(mUrCfg.imageSize >> SHIFT_16_BITS & BYTE_HEX);
    hs_req[4] = static_cast<uint8_t>(mUrCfg.imageSize >> SHIFT_8_BITS & BYTE_HEX);
    hs_req[5] = static_cast<uint8_t>(mUrCfg.imageSize & BYTE_HEX);
    hs_req[6] = static_cast<uint8_t>(mUrCfg.headerSize >> SHIFT_8_BITS & BYTE_HEX);
    hs_req[7] = static_cast<uint8_t>(mUrCfg.headerSize & BYTE_HEX);
    hs_req[8] = static_cast<uint8_t>(mUrCfg.imageType);
    hs_req[9] = 0;
    hs_req[10] = 0;
    hs_req[11] = 1;
    mUrReqId = UR_HANDSHAKE;

    const uint8_t result = mRMUIf->sendRMURequest(ESM_CLASS_ID_UR, mUrReqId, &hs_req[0], sizeof(hs_req), RMU_CMD_NA, nullptr);
    if (result != ESM_SUCCESS)
    {
        ret = ESM_UR_SEND_RMU_ERROR;
    }

    return ret;
}


/* parse responseCode from handshake response frame
@data: RMU data (payload) in the response frame
*/
uint16_t CEsmUr::parseHandshakeResp(uint32_t *data)    /* PRQA S 4212,1724 #RB_DEVIATION_PJ-W3_qac_4212 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    const uint16_t resp_code =   static_cast<uint16_t>(APP_NTOHS(data[0] & TWO_BYTE_HEX));
    //uint16_t window_size = (uint16_t)APP_NTOHS((data[0] >> SHIFT_16_BITS) & TWO_BYTE_HEX);

    return resp_code;
}

/* transfer FW Image Chunk to Switch
   1.Calculate the size of the chunk from overall pay load
   2.Calculate number of iteration required based on the maximum size that can be sent in a single frame
   3.Handle the remaining chunk as last frame to be sent
*/
UrRespCode CEsmUr::sendDataChunk()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    UrRespCode ret = E_OK;
    if (mUrCfg.imageBuf != nullptr)
    {
        uint8_t data[UR_ETH_CHUNK_SIZE + 1] = { 0 };  // to be checked for dynamic memory allocation

        const uint16_t size = static_cast<uint16_t>(std::min(static_cast<uint32_t>(mUrCfg.chunkSize), mUrCfg.imageSize - (mUrCfg.chunksSent * mUrCfg.chunkSize)));

        static_cast<void>(memcpy(static_cast<void *>(data), static_cast<const void *>(mUrCfg.imageBuf + mUrCfg.chunksSent * UR_ETH_CHUNK_SIZE), size));   /* PRQA S 5017,3705 #RB_DEVIATION_PJ-W3_certcppcm_5017 #RB_DEVIATION_PJ-W3_qac_3705 */
        mUrReqId = UR_DATA;

        const uint8_t result = mRMUIf->sendRMURequest(ESM_CLASS_ID_UR, mUrReqId, &data[0], size, RMU_CMD_NA, nullptr);
        if (result != ESM_SUCCESS)
        {
            ret = E_NOK;
            mUrCode = ESM_UR_SEND_RMU_ERROR;
        }
    }
    return ret;
}


/*
*/
uint16_t CEsmUr::parseDataResp(uint32_t *data)    /* PRQA S 4212,1724 #RB_DEVIATION_PJ-W3_qac_4212 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    const uint16_t resp_code = static_cast<uint16_t>(APP_NTOHS(data[0] & TWO_BYTE_HEX));

    if (resp_code != 0)
    {
        ESM_LOG_ERROR("Received Response code Error %d ", resp_code)
    }

    return resp_code;
}

/*
*/
void CEsmUr::updateProgress()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    bool update = true;

    if (static_cast<bool>(mTotalChunks != TOTAL_CHUNKS_PER_PARTITION) && static_cast<bool>(mTotalChunks != TOTAL_CHUNKS_ALL_PARTITION))
    {
        if ((mTotalChunks % 30) == 0)
        {
            mPercent = static_cast<uint8_t>((static_cast<uint32_t>(mTotalChunks) * 100u) / (static_cast<uint32_t>(TOTAL_CHUNKS_ALL_PARTITION)));    
        }
        else
        {
            update = false;
        }
    }
    else
    {
        if (static_cast<bool>(mTotalChunks == TOTAL_CHUNKS_ALL_PARTITION))
        {
            mPercent = UR_PERCENTAGE_100;
            // may need to wait for reboot;
        }
        else
        {
            mPercent = UR_PERCENTAGE_50;
        }
    }

    if (update || (mUrCode != ESM_UR_SUCCESS))
    {
        ESM_LOG_INFO("FW update percentage: %d%%", mPercent)
        cout << "FW update percentage: " << static_cast<uint32_t>(mPercent) << "%" <<endl;
    }

    mUrStatus.percentage = mPercent;
    mUrStatus.code = mUrCode;
    if((mPercent == UR_PERCENTAGE_100) || (mUrCode != ESM_UR_SUCCESS))
    {
        clearUrData();
        mPartition = PARTITION_END;  // force state machine to quit

        mUrStatus.inProgress  = false;
    }
}

urStatus CEsmUr::GetUpdateState()
{
    return mUrStatus;
}

/* Waits on Ack Received and semaphore wait
*/
bool CEsmUr::waitAck()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static_cast<void>(sem_wait(&mSemUrack));
    return true;
}

/*Set the flag when the data is received
*/
void CEsmUr::notifyAck()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    static_cast<void>(sem_post(&mSemUrack));
}

/*clear All structures used in FW Update
*/
void CEsmUr::clearUrData()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    if (mUrCfg.imageBuf != nullptr)
    {
        delete[] mUrCfg.imageBuf;
        mUrCfg.imageBuf = nullptr;
    }
    static_cast<void>(memset(&mUrCfg, 0, sizeof(UrCfg)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */

    if (mImagePath != nullptr)
    {
        delete[] mImagePath;
        mImagePath = nullptr;
    }

    mImage = nullptr;
    mImageSize = 0;
}

/* reset configuration structure used for Updating Section
*/
void CEsmUr::resetUrCfg()    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
{
    if (mUrCfg.imageBuf != nullptr)
    {
        delete[] mUrCfg.imageBuf;
        mUrCfg.imageBuf = nullptr;
    }
    static_cast<void>(memset(&mUrCfg, 0, sizeof(UrCfg)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
}

/* Pass the classID to RMUProtocol adapter to delete the reference from the Map
*/
bool CEsmUr::handleTimeout(uint16_t reqid)
{
    ESM_LOG_INFO("%s", __func__)
    return mRMUIf->clearMapOnTimeout(ESM_CLASS_ID_UR, reqid);// Pass the Class Reference to RMU Adaptor
}


