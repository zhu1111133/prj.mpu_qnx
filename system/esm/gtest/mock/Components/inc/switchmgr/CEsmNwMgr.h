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

#ifndef _CESM_NWMGR_H_
#define _CESM_NWMGR_H_

#include <thread>
#include <semaphore.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <netinet/in.h>
#include <sys/ioctl.h>
#include <net/if.h>
//==#include <net/if_dl.h>
//==#include <net/bpf.h>
#include <mutex>
#define private public

#ifdef UNITTEST
extern int esm_count;
#if esm_count > 0
    #undef ESM_ETH_IF
    #define ESM_ETH_IF "testtesttesttesttest"
#endif
#endif

class CEsm;

namespace localEsm{

enum eNwState : uint8_t
{
    E_NW_STATE_INIT,
    E_NW_STATE_ON,
    E_NW_STATE_IDLE,
    E_NW_STATE_WAIT_OFF,
    E_NW_STATE_OFF,
    E_NW_STATE_EXIT,
    E_NW_STATE_INVALID
};

class ICEsmNwMgr
{
public:
    virtual ~ICEsmNwMgr() = default;
    virtual bool threadNwStateMachine( ) = 0;
    virtual void listenLcmState(eNwState state) = 0;
};

class CEsmNwMgr: public ICEsmNwMgr
{
public:
    explicit CEsmNwMgr(CEsm*);
    ~CEsmNwMgr() = default;
    CEsmNwMgr & operator = (const CEsmNwMgr &t);
    bool threadNwStateMachine( );
    void listenLcmState(eNwState lcm_state);
   
private:
    eNwState mNwState;
    eNwState mLcmSigState; // system state from LCM module...

    sem_t mSemWaitLcm;
    std::mutex mMtxNwState;

    CEsm* mEsmRef;

    bool checkNetifStatus(void);
    void broadcastNwState(eNwState);
    void handleNwInit(void);
    void handleNwOn(void) const;
    void handleNwIdle(void);
    void handleNwWaitOff(void);
    void handleNwOff(void);

    CEsmNwMgr(const CEsmNwMgr&)    /* PRQA S 1724 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
        //copy constructor
    }
};

}

#endif /* _CESM_NWMGR_H_ */
