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

#ifndef CESM_NWMGR_H
#define CESM_NWMGR_H

#include <thread>
#include <semaphore.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <mutex> 
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <net/if.h>

class CEsm;

namespace localEsm{

extern "C"
{
enum eNwState : uint8_t
{
    E_NW_STATE_INIT,
    E_NW_STATE_ON,
    E_NW_STATE_IDLE,
    E_NW_STATE_EXIT,
    E_NW_STATE_INVALID
};
}

class CEsmNwMgr
{
public:
    explicit CEsmNwMgr(CEsm*);
    ~CEsmNwMgr() = default;
    CEsmNwMgr & operator = (const CEsmNwMgr &) = delete;
    bool threadNwStateMachine( );
    void listenLcmState(eNwState lcm_state);
   
private:
    eNwState mNwState;
    eNwState mLcmSigState; // system state from LCM module...

    sem_t mSemWaitLcm;
    std::mutex mMtxNwState;

    CEsm* mEsmRef;

    bool checkNetifStatus(void);
    void handleNwInit(void);
    void handleNwOn(void) const;
    void handleNwIdle(void);

    CEsmNwMgr(const CEsmNwMgr& cp_esmNwMgr)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
        mNwState      = E_NW_STATE_INVALID;
        mLcmSigState  = E_NW_STATE_INVALID;
        static_cast<void>(sem_init(&mSemWaitLcm, 0, 0));
        mEsmRef       = cp_esmNwMgr.mEsmRef;
    }
};

}

#endif /* CESM_NWMGR_H */
