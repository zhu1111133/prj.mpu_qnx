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

#ifndef _CESM_SERVER_H
#define _CESM_SERVER_H


#include "EsmIPCDefinition.h"

#include "CEsmUr.h"
#include "CEsmDiag.h"
#include "ICEsmUrIPC.h"

using localEsm::ICEsmDiag;     /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICEsmUr;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::EsmMsg;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class ICEsmDiag;
class ICEsmUr;
class ICEsmServer;
class CEsmServer;

typedef int name_attach_t;
/* This class is used for communication with rtos app and android components,
* Ethernet Switch diagnosis / Fw Update will call this server's interface.*/

class CEsmServer : public ICEsmServer
{
public:
    CEsmServer( );
    ~CEsmServer( ) = default;

    static CEsmServer* getInstance();
    void onRegister(void *ref, uint8_t) override;
    //void reply(uint16_t, void *) override;
   // void handleUrTimeout();
    ICEsmDiag* mEsmDiag;
    CEsmServer & operator = (const CEsmServer &)
    {
        return *this;
    }
private:
    static CEsmServer*  mEsmServer;
    static void *threadFuncServer(void *arg);

    name_attach_t *mEsmAttach;

    ICEsmUr* mEsmUr;
};

#endif /* ESM_SERVER_H */

