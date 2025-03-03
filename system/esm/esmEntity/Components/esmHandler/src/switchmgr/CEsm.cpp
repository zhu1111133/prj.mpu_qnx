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

// PRQA S 3036 EOF

#include <cstdio>    /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */

#include "CEsm.h"
#include "CNetif.h"
#include "CEsmEfuse.h"
#include "CRMU.h"
#include "CEsmServer.h"

using localEsm::CEsmDiag;
using localEsm::CEsmEfuse;
using localEsm::CEsmNwMgr;
using localEsm::eNwState;
using localEsm::CEsmUr;
using localEsm::CNetif;
using localEsm::CRMU;
using localEsm::ICNetif;

CEsm& CEsm::getInstance()
{
    static CEsm sInstance;    /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qac_2328 */
    return sInstance;
}


/* Initializing ESM internal Client handler Classes
*/
bool CEsm::init()
{
    bool     ret   = false;
    ICNetif *NetIf = nullptr;

    NetIf = new CNetif;
    if (nullptr == NetIf)
    {
        ESM_LOG_CRITICAL("CNetif memory alloc fail !!!")
        return false;
    }

    mEsmRMUIf = new CRMU(NetIf);
    if (nullptr == mEsmRMUIf)
    {
        ESM_LOG_CRITICAL("CRMU memory alloc fail !!!")
        return false;
    }

    mEsmEfuse = new CEsmEfuse(mEsmRMUIf);
    if (nullptr == mEsmEfuse)
    {
        ESM_LOG_CRITICAL("CEsmEfuse memory alloc fail !!!")
        return false;
    }

    mEsmNwMgr = new CEsmNwMgr(this);
    if (nullptr == mEsmNwMgr)
    {
        ESM_LOG_CRITICAL("CEsmNwMgr memory alloc fail !!!")
        return false;
    }

    CEsmServer *const server = CEsmServer::getInstance();

    mEsmDiagIf = new CEsmDiag(server, mEsmRMUIf);
    if (nullptr == mEsmDiagIf)
    {
        ESM_LOG_CRITICAL("CEsmDiag memory alloc fail !!!")
        return false;
    }

    mEsmUrIf = new CEsmUr(server, mEsmRMUIf);
    if (nullptr == mEsmUrIf)
    {
        ESM_LOG_CRITICAL("CEsmUr memory alloc fail !!!")
        return false;
    }
    
    ret = mEsmNwMgr->threadNwStateMachine();
    if (true != ret)
    {
        ESM_LOG_CRITICAL("Failure in  Network State Machine")
    }

    return ret;
}

void CEsm::EsmExit()
{
    mEsmNwMgr->listenLcmState(localEsm::E_NW_STATE_EXIT);
}

int32_t SwitchMgrStart()
{
    try
    {
        if (true != CEsm::getInstance().init())
        {
            ESM_LOG_ERROR("Failed to Init ESM")
        }
    }
    catch (const std::exception& e)
    {
        ESM_LOG_CRITICAL("Ethernet Switch Manager :: Exception catched")
    }

    return 0;
}

