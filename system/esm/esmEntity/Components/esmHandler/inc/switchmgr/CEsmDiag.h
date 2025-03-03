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

#ifndef CESM_DIAG_H
#define CESM_DIAG_H

#include "ICRMU.h"
#include "EsmIPCDefinition.h"
#include "ICEsmUrIPC.h"

using localEsm::SwitchRegInfo;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;            /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class ICRMU;
class ICEsmServer;

#define SWITCH_PORT_NUM           10
#define SWITCH_PORT_NO_MAX        9

namespace localEsm{

typedef std::vector<uint64_t> EsmDiagData;

typedef struct 
{
    uint16_t L16_Byte1_0;
    uint16_t H16_Byte3_2;
}Splits_t;

typedef union uStatisticCounterReg  /* PRQA S 2176 #RB_DEVIATION_PJ-W3_qac_2176 */
{
    Splits_t Splits;
    uint32_t u32val;
}uStatCntReg;

class ICEsmDiag
{
public:
    virtual ~ICEsmDiag() = default;
    virtual void processResp(uint32_t *, uint16_t) = 0;

    virtual void triggerDiag(uint8_t *) = 0;
   
    virtual bool handleDiagTimeout() = 0;
};

class CEsmDiag : public ICEsmDiag
{
public:
    CEsmDiag(ICEsmServer *ServerRef, ICRMU *CRMURef);
    ~CEsmDiag() override = default;      // PRQA S 0204
    void triggerDiag(uint8_t *buf) override;
    void processResp(uint32_t *data, uint16_t reqid) override;
    bool handleDiagTimeout() override;

    bool getSwitchATUTable();
    bool getSwitchMIBInfo(uint8_t *buf);
    void ATUCfgLoadFailRepair(void);

    EsmDiagData mDiagData;
    CEsmDiag & operator = (const CEsmDiag &) = delete;
private:
    sem_t mSemDiagResp;
    bool mDiagRespTimeout;
    
    bool mATUFirstReq;
    uint8_t mNumOfATUEntries;
    std::vector<uint8_t> mATUCfgFailPortNo;

    SwitchRegInfo *mSwitchRegInfo;
    ICEsmServer *mServerIf;
    ICRMU *mRMUIf;

    void waitRMUResp(void);
    void notifyRMUResp(void);

    void parseSwitchReg(uint32_t* data);

    void parseSwitchATUTable(uint32_t *data);
    
    void parseSwitchMIBInfo(uint32_t *data);

    void updateDiagResult(bool result) const;
};

}

#endif
