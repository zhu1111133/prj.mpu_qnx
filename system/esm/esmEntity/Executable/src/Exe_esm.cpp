/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
#include "ara/core/initialization.h"     // QAC 1012
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include "ara/runtime.h"

#include "esmHandler.h"
#include "esmLog.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <fcntl.h>

using localEsm::esmHandler;
using localEsm::esmHandlerDiagIf;

extern int32_t SwitchMgrStart();
#ifndef UNITTEST
int32_t main(void)
{
    try {
    const std::string APP_NAME{"/ESM"}; // unique identifier

    EsmLogInit();

    // Initalize adaptive AUTOSAR middleware components
    const ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        const ara::core::ErrorCode ec{rt.Error()};
        ESM_LOG_E() << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }
    
    const ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

    ESM_LOG_I() << "main: Create instance";

    static_cast<void>(esmHandler::getInstance());

    // Report running state of the executable as running
    const auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (ret)
    {
        ESM_LOG_I() << "[EXM] Successfully reported execution state RUNNING";
    }
    else
    {
        ESM_LOG_E() << "[EXM] Could not report execution state RUNNING";
    }

    esmHandler::getInstance().mDiagIf.EnableComChannel();
    static_cast<void>(SwitchMgrStart());
    static_cast<void>(ara::core::Deinitialize());
    
    }
    catch (...) {
        ESM_LOG_E() << "ESM fault";     /* PRQA S 4038 #RB_DEVIATION_PJ-W3_qac_4038 */
    }

    return 0;
}
#endif
void esmHandlerDiagIf::EnableComChannel()
{
    struct sockaddr_in localAddr;
    int32_t            ret             = 0;
    static pthread_t   EsmCycTimer_tid = 0;
    
    // Create a UDP socket for communication with MCU
    mcuComSocketId = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(mcuComSocketId < 0)
    {
        ESM_LOG_E() << "Mcu com socket open fail";
        return ;
    }
    const int32_t reuse = 1;
    static_cast<void>(setsockopt(mcuComSocketId, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int32_t)));
    
    static_cast<void>(memset(&localAddr, 0, sizeof(localAddr)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    localAddr.sin_family        = AF_INET;
    localAddr.sin_addr.s_addr   = inet_addr(ESM_MCU_COM_LOCAL_IP);
    localAddr.sin_port          = htons(ESM_MCU_COM_LOCAL_PORT);
    static_cast<void>(bind(mcuComSocketId, reinterpret_cast<const struct sockaddr*>(&localAddr), sizeof(localAddr)));  /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */

    static_cast<void>(fcntl(mcuComSocketId, F_SETFL, O_NONBLOCK));   /* PRQA S 3600 #RB_DEVIATION_PJ-W3_qac_3600 */

    // Create a UDP socket for switch keepalive
    localEsm::esmHandlerDiagIf::swKeepAliveSocketId = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(swKeepAliveSocketId < 0)
    {
        ESM_LOG_E() << "Switch keepalive socket open fail";
        return ;
    }
    static_cast<void>(setsockopt(swKeepAliveSocketId, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int32_t)));

    static_cast<void>(memset(&localAddr, 0, sizeof(localAddr)));    /* PRQA S 5017 #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    localAddr.sin_family        = AF_INET;
    localAddr.sin_addr.s_addr   = inet_addr(ESM_MCU_COM_LOCAL_IP);
    localAddr.sin_port          = htons(ESM_SW_KEEPALIVE_LOCAL_PORT);
    static_cast<void>(bind(swKeepAliveSocketId, reinterpret_cast<const struct sockaddr*>(&localAddr), sizeof(localAddr)));  /* PRQA S 3030 #RB_DEVIATION_PJ-W3_qac_3030 */

    static_cast<void>(fcntl(swKeepAliveSocketId, F_SETFL, O_NONBLOCK));   /* PRQA S 3600 #RB_DEVIATION_PJ-W3_qac_3600 */

    ret = pthread_create(&EsmCycTimer_tid, nullptr, (void* (*)(void*))(&TickCycTimerThread), nullptr);    /* PRQA S 0228,3080 #RB_DEVIATION_PJ-W3_qac_0228 #RB_DEVIATION_PJ-W3_qac_3080 */
    if(ret != 0)
    {
        ESM_LOG_E() << "Tick cyc timer create fail " << ret;
    }

    ret = pthread_setname_np(EsmCycTimer_tid, "esm_CycTimer");
    if (ret != 0) 
    {
        ESM_LOG_E() << "Failed to set name for esm_CycTimer thread: " << ret;
    }
}

