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

#ifndef CESM_H
#define CESM_H


#include "CEsmNwMgr.h"
#include <mutex>
#include "CEsmEfuse.h"
#include "ICRMU.h"
#include "CEsmUr.h"
#include "CEsmDiag.h"

using localEsm::ICEsmDiag;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::CEsmEfuse;     /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::CEsmNwMgr;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICEsmUr;      /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;        /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

/**
 * CEsm(ESM) shall expose interface to the external world so that
 * other stakeholders like Diagnostics, Software Update, Engineering Mode, LCM can
 * use them to send and receive messages with ESM.
 *
 */

class CEsmEfuse;
class ICRMU;
class ICEsmDiag;
class ICEsmUr;

class CEsm
{
public:
    static CEsm& getInstance();
    CEsm() = default;
    ~CEsm() = default;
    
    bool init();
    void EsmExit();
    CEsmEfuse *mEsmEfuse;
    ICRMU *mEsmRMUIf;
    ICEsmDiag *mEsmDiagIf;
    ICEsmUr *mEsmUrIf;
    
    CEsm & operator = (const CEsm &) = delete;
    
private:
    
    CEsmNwMgr *mEsmNwMgr;
};

#endif
