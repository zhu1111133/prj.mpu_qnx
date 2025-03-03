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

#ifndef CESM_SERVER_H
#define CESM_SERVER_H


#include "EsmIPCDefinition.h"

#include "CEsmUr.h"
#include "CEsmDiag.h"
#include "ICEsmUrIPC.h"

using localEsm::CEsmDiag;     /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::CEsmUr;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::EsmMsg;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CEsmDiag;
class CEsmUr;
class ICEsmServer;
class CEsmServer;


/* This class is used for communication with rtos app and android components,
* Ethernet Switch diagnosis / Fw Update will call this server's interface.*/

class CEsmServer : public ICEsmServer
{
public:
    CEsmServer( );
    ~CEsmServer( ) = default;

    static CEsmServer* getInstance();
    void onRegister(void *ref, uint8_t) override;
    CEsmDiag* mEsmDiag;
    CEsmServer & operator = (const CEsmServer &) = delete;
private:

};

#endif /* ESM_SERVER_H */

