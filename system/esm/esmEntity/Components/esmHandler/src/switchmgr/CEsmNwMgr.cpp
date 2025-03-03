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
#include "esmHandler.h"
#include "CEsmNwMgr.h"
#include "CEsm.h"
#include "ICRMU.h"
#include "CEsmUr.h"
#include "CEsmEfuse.h"
#include "EsmDefinition.h"
#include "CEsmServer.h"

using localEsm::esmHandler;
using localEsm::CEsmNwMgr;
using localEsm::eNwState;

// PRQA S 1800 ++
CEsmNwMgr::CEsmNwMgr(CEsm* esm)    /* PRQA S 4207 #RB_DEVIATION_PJ-W3_qac_4207 */
    : mNwState(E_NW_STATE_INVALID),
      mLcmSigState(E_NW_STATE_INVALID),  // PRQA S 4050
      mMtxNwState(),
      mEsmRef(esm)
{
    static_cast<void>(sem_init(&mSemWaitLcm, 0, 0));

}

/**************************************************************************************
 * checkNetifStatus()
 * check RMU interface if link up
 * 
 * 
**************************************************************************************/
#define NETIF_STATUS_CHECK_RETRY_MAX           10
bool CEsmNwMgr::checkNetifStatus(void)    /* PRQA S 4212 #RB_DEVIATION_PJ-W3_qac_4212 */
{
    uint8_t  wait_cnt = 0;
    int32_t  ioRet    = 0;
    char_t  *errStr   = nullptr;
    uint32_t cpLen    = 0;

    /* Check if the interface is up before binding using the standard IOCTL */
    const int32_t sk_temp = socket(AF_INET, SOCK_STREAM, 0);
    if (sk_temp < 0)
    {
        errStr  = strerror(errno);    /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */
        ESM_LOG_ERROR("Socket open failed - %s ", errStr)  /* PRQA S 4751 #RB_DEVIATION_PJ-W3_qac_4751 */
        return false;
    }

    struct ifreq ifr;
    static_cast<void>(memset(&ifr, 0, sizeof(struct ifreq)));  /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    if (sizeof(ifr.ifr_name) > sizeof(ESM_ETH_IF))
    {
        cpLen  = sizeof(ESM_ETH_IF);
    }
    else
    {
        cpLen  = sizeof(ifr.ifr_name) - 1;    /* PRQA S 2880 #RB_DEVIATION_PJ-W3_qac_2880 */
    }
    static_cast<void>(strncpy(static_cast<char_t *>(ifr.ifr_name), static_cast<const char_t *>(ESM_ETH_IF), cpLen));

    // First check if the interface is up (also proves that the interface exists!)
    for(wait_cnt = 0; wait_cnt < NETIF_STATUS_CHECK_RETRY_MAX; wait_cnt++)
    {
        ioRet = ioctl(sk_temp, SIOCGIFFLAGS, &ifr);  /* PRQA S 2855,3135,2427,3080 #RB_DEVIATION_PJ-W3_qac_2855 #RB_DEVIATION_PJ-W3_qac_3135 #RB_DEVIATION_PJ-W3_qac_2427 #RB_DEVIATION_PJ-W3_qac_3080*/
        if(ioRet != 0)
        {
            errStr  = strerror(errno);    /* PRQA S 3224 #RB_DEVIATION_PJ-W3_qac_3224 */
            ESM_LOG_ERROR("Checking interface: SIOCGIFFLAGS failed: %s", errStr)  /* PRQA S 4751 #RB_DEVIATION_PJ-W3_qac_4751 */
        }

        if((static_cast<uint32_t>(ifr.ifr_flags) & static_cast<uint32_t>(IFF_UP)) == 0)
        {
            static_cast<void>(usleep(100000));    // sleep 100ms
        }
        else
        {
            break;
        }
    }

    static_cast<void>(close(sk_temp));

    if(wait_cnt >= NETIF_STATUS_CHECK_RETRY_MAX)
    {
        ESM_LOG_ERROR("Error! After waiting 5s, Interface is still down")
        return false;
    }
    else
    {
        ESM_LOG_INFO("Network Interface is up. wait_cnt = %d", wait_cnt)
        return true;
    }
}

/*  Network State Machine
*/
bool CEsmNwMgr::threadNwStateMachine( )
{
    static_cast<void>(pthread_setname_np(pthread_self(), "esm_main"));
    { 
        std::lock_guard<std::mutex> const lockGuard(mMtxNwState);
        mNwState = E_NW_STATE_INIT; 
    }
    while(E_NW_STATE_INVALID != mNwState)
    {
        switch (mNwState)
        {
            case E_NW_STATE_INIT:
            {
                ESM_LOG_INFO("--> Network Init")
                handleNwInit();
                break;
            }
            case E_NW_STATE_ON:
            {
                ESM_LOG_INFO("--> Network On")
                handleNwOn();
                { 
                    std::lock_guard<std::mutex> const lockGuard(mMtxNwState);
                    mNwState = E_NW_STATE_IDLE; 
                }
                break;
            }
            case E_NW_STATE_IDLE:
            {
                ESM_LOG_INFO("--> Network Idle")
                handleNwIdle();
                break;
            }
            case E_NW_STATE_EXIT:
            {
                ESM_LOG_INFO("--> Network EXIT")
                return true;
            }
            default:
            {
                ESM_LOG_INFO("--> Network Invalid")
                mNwState = E_NW_STATE_INVALID;
                break;
            }
        }
    }

    return false;
}


void CEsmNwMgr::handleNwInit(void)
{
    bool ret = checkNetifStatus(); /* if Interface is UP and only once its called */
    if (true == ret)
    {
        static_cast<void>(sem_init(&mSemWaitLcm, 0, 0));

        ret= mEsmRef->mEsmRMUIf->init();
        if (true == ret)
        {
            const bool find_switch = mEsmRef->mEsmRMUIf->getSwitchDevID();
            if (find_switch)
            {
                mEsmRef->mEsmUrIf->ReqBuildString();
                mEsmRef->mEsmUrIf->ReqFwVersion();
                static_cast<void>(CEsmServer::getInstance()->mEsmDiag->getSwitchATUTable());
                esmHandler::getInstance().OfferEsmService();
                { 
                    std::lock_guard<std::mutex> const lockGuard(mMtxNwState);
                    mNwState = E_NW_STATE_ON; 
                }
            }
            else
            {
                { 
                    std::lock_guard<std::mutex> const lockGuard(mMtxNwState);
                    mNwState = E_NW_STATE_INVALID; 
                }
            }
        }
        else
        {
            { 
                std::lock_guard<std::mutex> const lockGuard(mMtxNwState);
                mNwState = E_NW_STATE_INVALID; 
            }
        }
    }
}

void CEsmNwMgr::handleNwOn(void) const
{
    // Switch eHSM State
    mEsmRef->mEsmEfuse->ReqFWeHSMState();
}

void CEsmNwMgr::handleNwIdle(void)
{
    //CEsmServer::getInstance()->mEsmDiag->ATUCfgLoadFailRepair();
    ESM_LOG_INFO("Waiting for status changed from LCM ...")
    static_cast<void>(sem_wait(&mSemWaitLcm));  /* block on waiting status change from LCM */

    ESM_LOG_INFO("Susd status changed to: %u", static_cast<uint32_t>(mLcmSigState))
    switch (mLcmSigState)   /* PRQA S 4018 #RB_DEVIATION_PJ-W3_qac_4018 */
    {
        case E_NW_STATE_EXIT:
        {
            mNwState = E_NW_STATE_EXIT;
            break;
        }
        default:
        {
            mNwState = E_NW_STATE_IDLE;
            break;
        }
    }
}

void CEsmNwMgr::listenLcmState(eNwState lcm_state)
{
    ESM_LOG_INFO("Lcm State %d", static_cast<uint32_t>(lcm_state))
    mLcmSigState = lcm_state;
    static_cast<void>(sem_post(&mSemWaitLcm));
}

// PRQA S 1800 --
