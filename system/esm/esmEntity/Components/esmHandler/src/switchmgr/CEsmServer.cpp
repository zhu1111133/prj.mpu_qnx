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

#include "CEsmServer.h"
#include "CEsm.h"
#include "CEsmUr.h"

using localEsm::CEsmDiag;
using localEsm::CEsmUr;
using localEsm::EsmMsg;

CEsmServer::CEsmServer()
    : mEsmDiag(nullptr)
{
    ;
}

/* registration during startup, called from clients. */
void CEsmServer::onRegister(void *ref, uint8_t classid)
{
    if(ESM_CLASS_ID_DIAG == classid)
    {
        mEsmDiag = static_cast<CEsmDiag *>(static_cast<CEsmDiag *>(ref));   /* PRQA S 3085,3103 #RB_DEVIATION_PJ-W3_qac_3085 #RB_DEVIATION_PJ-W3_qac_3103 */
    }
    else
    {
        ;
    }
}

CEsmServer* CEsmServer::getInstance()
{
    static CEsmServer mEsmServer;

    return &mEsmServer;
}



