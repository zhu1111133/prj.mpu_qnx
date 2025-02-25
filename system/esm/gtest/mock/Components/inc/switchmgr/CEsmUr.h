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

#ifndef _CESM_UR_H_
#define _CESM_UR_H_

#include "CEsmNwMgr.h"
#include "EsmIPCDefinition.h"
#include "ICRMU.h"
#define private public

using localEsm::urStatus;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::UrRespCode;  /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class ICEsmServer;
class ICRMU;

#define ONE_KB                         1024
#define SWITCH_IMAGE_SIZE_KB           1280 // Switch FW image file size in KBs

/*----------- Flash Image Layout of Atlas -------*/
#define ESM_PRIMARY_TIM_SEC_OFFSET               0x010000
#define ESM_PRIMARY_TIM_SEC_IMGSIZE              0x02000

#define ESM_PRIMARY_FW_SEC_OFFSET                0x030000
#define ESM_PRIMARY_FW_SEC_IMGSIZE               0x7d000

#define ESM_PRIMARY_CFG_SEC_OFFSET               0x0B0000
#define ESM_PRIMARY_CFG_SEC_IMGSIZE              0x50000

#define ESM_PRIMARY_PIE_SEC_OFFSET               0x012000
#define ESM_PRIMARY_PIE_SEC_IMGSIZE              0x1E000

#define ESM_SECONDARY_TIM_SEC_OFFSET             0x100000
#define ESM_SECONDARY_TIM_SEC_IMGSIZE            0x02000

#define ESM_SECONDARY_FW_SEC_OFFSET              0x120000
#define ESM_SECONDARY_FW_SEC_IMGSIZE             0x7d000

#define ESM_SECONDARY_CFG_SEC_OFFSET             0x1A0000
#define ESM_SECONDARY_CFG_SEC_IMGSIZE            0x50000

#define ESM_SECONDARY_PIE_SEC_OFFSET             0x102000
#define ESM_SECONDARY_PIE_SEC_IMGSIZE            0x1E000
/*---------------------- End ------------------- */


#define IMAGETYPE_SEC_FW                    1
#define IMAGETYPE_SEC_CFG                   2
#define IMAGETYPE_SEC_PTIM                  3
#define IMAGETYPE_SEC_STIM                  4
#define IMAGETYPE_SEC_PIE                   5


#define UR_ETH_CHUNK_SIZE              1024 //1472
#define UR_HEADER_SIZE                 28

#define UR_PERCENTAGE_5                5
#define UR_PERCENTAGE_50               50
#define UR_PERCENTAGE_100              100

#define RMU_PROVISION_STATUS_LEN       144

#define SEC_SIZE_FW                    0x40000   // 256kB
#define SEC_SIZE_CFG                   0x40000   // 256kB
#define SEC_SIZE_TIM                   0x4000    // 16kB

#define CHUNKS_SEC_FW                  (SEC_SIZE_FW  / UR_ETH_CHUNK_SIZE + (SEC_SIZE_FW%UR_ETH_CHUNK_SIZE?1:0))  /* adding 1 for decimal number */
#define CHUNKS_SEC_CFG                 (SEC_SIZE_CFG / UR_ETH_CHUNK_SIZE + (SEC_SIZE_CFG%UR_ETH_CHUNK_SIZE?1:0))  /* adding 1 for decimal number */
#define CHUNKS_SEC_TIM                 (SEC_SIZE_TIM / UR_ETH_CHUNK_SIZE + (SEC_SIZE_TIM%UR_ETH_CHUNK_SIZE?1:0))  /* adding 1 for decimal number */


#define MAX_NO_OF_PARTITION            2
#define HS_REQ_PER_PARTITION           3



/* 1st section: TIM
   2nd section: fw image
   3rd section: config data
*/
#define MAX_NO_OF_SECTION              4

// (SEC_SIZE_FW + SEC_SIZE_CFG + SEC_SIZE_TIM) + 3 HS Request + Size of RMU Header for each Frame
#define TOTAL_CHUNKS_PER_PARTITION     531 // (HS_REQ_PER_PARTITION + CHUNKS_SEC_FW + CHUNKS_SEC_CFG + CHUNKS_SEC_TIM)
#define TOTAL_CHUNKS_ALL_PARTITION     1062 // (TOTAL_CHUNKS_PER_PARTITION * MAX_NO_OF_PARTITION)   // 750



/* Firmware version string length in bytes*/
#define FW_VER_STR_LEN                 16  //check the correct value and update it in central place if needed
#define GET_FW_VER_REQ_LEN             6
#define BUILD_STRING_OFFSET            6   // Table 16

#define GET_CRC_CONFIG_LEN             4
#define CRC_CONFIG_STR_LEN             9  //(GET_CRC_CONFIG_LEN * 2 + 1) //length of the CRC String

namespace localEsm{

typedef enum : uint8_t
{
   STATE_SEC_PREPARE,            //  Initialization state
   STATE_SEC_READY,       //  Sending HS Request to prepare section Ready state
   STATE_DATA_SEND,    //  Data Transfer state
   STATE_ACK_WAIT,        //  ACK Wait state
   STATE_COMPLETE,        //  Complete state
   STATE_INVALID
} eFwUpdateState;

typedef enum : uint8_t
{
   PARTITION_PRI = 0,
   PARTITION_2ND,
   PARTITION_END

} PartitionName;

typedef enum : uint8_t
{
   SEC_FW,
   SEC_CFG,
   SEC_TIM,
   SEC_PIE,
   SEC_END
} SecName;


typedef struct
{
    char *imageBuf;     //  read from file using the offset and copy it to the buffer pointer updateimgageBuffers
    uint32_t imageOffset;  //  based on the image type i.e Firmware/configuration/PTIM/STIM

/* Table 47: 0xF430 MSG_RMU_CFG_FWD_HS Request */
    uint16_t chunkSize;         //  calculated dynamically but cannot exceed 1500 (MTU size)
    uint32_t imageSize;         //  size of Firmware/configuration/PTIM/STIM
    uint16_t headerSize;        //  Header size of RMU request fixed 28 bytes
    uint8_t imageType;          //  Firmware/configuration/PTIM/STIM
//#ifdef SWITCH_88Q6113
    uint8_t keyIdx;
    uint16_t maxWindowSize;
//#endif
/*-----------------------------------------------*/


    uint16_t chunksCnt;         //  Total number of chunks
    uint16_t chunksSent; //  Total number of chunks transferred
} UrCfg;



typedef struct
{
   uint32_t imageStartOffset;     //  based on the image type i.e Firmware/configuration/PTIM/STIM
   uint32_t imageSize;            //  size of Firmware/configuration/PTIM/STIM
   uint8_t  imageType;             //  Firmware/configuration/PTIM/STIM
} SecHsInfo;

typedef struct 
{
   SecName section;
   SecHsInfo hsInfo;
} SecInfo ;

typedef struct
{
   uint8_t partition;
   SecInfo sec[MAX_NO_OF_SECTION];
} ImagePartitionInfo;

class ICEsmUr
{
public:
    virtual ~ICEsmUr() = default;
    virtual void processResp(uint32_t *, uint16_t) = 0;
    virtual bool handleTimeout(uint16_t) = 0;
    virtual void ReqBuildString() = 0;
    virtual void ReqFwVersion() = 0;
    virtual std::string& GetFwVersion() = 0;
    virtual urStatus GetUpdateState() = 0;
    virtual void triggerUr(const char *) = 0;
   
    // virtual bool handleUrTimeout() = 0;
};

class CEsmUr: public ICEsmUr
{
public:
    CEsmUr(ICEsmServer *, ICRMU *);
    ~CEsmUr() override = default;    // PRQA S 0204

    CEsmUr & operator = (const CEsmUr &)    /* PRQA S 4072 #RB_DEVIATION_PJ-W3_qac_4072 */
    {
        return *this;
    }

    void processResp(uint32_t *data, uint16_t req_id) override;
    void ReqBuildString() override;
    void parseBuildString(uint32_t *data);
	void ReqFwVersion() override;
    std::string& GetFwVersion() override;
    void parseFwVersion(uint32_t *data);
    void triggerUr(const char_t *path) override;
    //bool handleUrTimeout() override;

    bool handleTimeout(uint16_t reqid) override;
    UrRespCode validateImage();
    void startUr();
    urStatus GetUpdateState() override;
private:
    UrRespCode prepareSec(PartitionName part, SecName sec);
    UrRespCode sendHandshake();
    UrRespCode sendDataChunk();
    uint16_t parseHandshakeResp(uint32_t *data);
    uint16_t parseDataResp(uint32_t *data);
    static void *threadFuncUr(void*);
    void handleSecReady();
    void handleDataSending();
    void handleACKWait();
    void updateProgress();

    void notifyAck();
    bool waitAck();

    void resetUrCfg();
    void clearUrData();
    CEsmUr(const CEsmUr&)  /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
        //copy constructor
    }

    std::string mFwVersion;

    eFwUpdateState mStateNow;
    eFwUpdateState mStateNext;
    PartitionName mPartition;
    SecName mSecNow;
    SecName mSecNext;

    urStatus mUrStatus;

    
    char_t *mImagePath;
    FILE *mImage;

    uint32_t mImageSize;
    UrCfg mUrCfg;

    uint16_t mRespType;
    uint16_t mRespCode;
    
    UrRespCode mUrCode;
    uint16_t mTotalChunks;
    uint8_t mPercent;
	
    uint16_t mUrReqId;

    int32_t mUrProgressCoid;

    sem_t mSemUrack;
    ICEsmServer * mServerIf;
    ICRMU *mRMUIf;
};

}

#endif // !defined(_CESM_UR_H_)

