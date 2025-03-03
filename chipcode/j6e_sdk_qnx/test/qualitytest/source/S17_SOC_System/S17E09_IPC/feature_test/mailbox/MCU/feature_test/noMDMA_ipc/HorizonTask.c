#include "OsMinusConfig.h"
#include "IKernel.h"
#include "Os_Cfg.h"
#include "Target.h"
#include "Shell_Port.h"
#include "ipc_func.h"

extern volatile uint32 Task_Counter_au32[20];

TASK(Task_Ipcf_softirq) {

}

TASK(Task_scmi_QM) {

}

TASK(Task_1000ms_Core0) {
    Task_Counter_au32[10]++;
    TerminateTask();
}

TASK(Task_100ms_Core0) {
    Task_Counter_au32[9]++;
    TerminateTask();
}

TASK(Task_50ms_Core0) {
    Task_Counter_au32[8]++;
    TerminateTask();
}

TASK(Task_25ms_Core0) {
    Task_Counter_au32[7]++;
    TerminateTask();
}

TASK(Task_20ms_Core0) {
    Task_Counter_au32[6]++;
    TerminateTask();
}

TASK(Task_10ms_Core0) {
    Task_Counter_au32[5]++;
#ifdef SHELL_ENABLE
    Shell_Handler();
#endif
    TerminateTask();
}

TASK(Task_5ms_Core0) {
    Task_Counter_au32[4]++;
    TerminateTask();
}

TASK(Task_2ms_Core0) {
    Task_Counter_au32[3]++;
    TerminateTask();
}

TASK(Task_1ms_Core0) {
    Task_Counter_au32[2]++;
    TerminateTask();
}

TASK(Task_Mon) {

}

TASK(Task_Ecu_StartUp) {
    Task_Counter_au32[1]++;
    StartScheduleTableRel(Rte_ScheduleTable, (TickType)10u);
    TerminateTask();
}

TASK(Task_Ipc_Send_By_Instance0){
    Ipc_Send_Func(instanceId0, chanId, 1024, 1);
}
TASK(Task_Ipc_Send_By_Instance1){
    Ipc_Send_Func(instanceId1, chanId, 1024, 1);
}
TASK(Task_Ipc_Send_By_Instance2){
   Ipc_Send_Func(instanceId2, chanId, 1024, 1);
}
TASK(Task_Ipc_Send_By_Instance3){
    Ipc_Send_Func(instanceId3, chanId, 1024, 1);
}
TASK(Task_Ipc_Send_By_Instance0_chan0){
    Ipc_Send_By_chan(instanceId,  0, 512);
}
TASK(Task_Ipc_Send_By_Instance0_chan1){
    Ipc_Send_By_chan(instanceId,  1, 240);
}
TASK(Task_Ipc_Send_By_Instance0_chan2){
    Ipc_Send_By_chan(instanceId,  2, 1024);
}
TASK(Task_Ipc_Send_By_Instance0_chan3){
    Ipc_Send_By_chan(instanceId,  3, 2048);
}
TASK(Task_Ipc_Send_By_Instance0_chan4){
    Ipc_Send_By_chan(instanceId,  4, 10);
}
TASK(Task_Ipc_Send_By_Instance0_chan5){
    Ipc_Send_By_chan(instanceId,  5, 1024);
}
TASK(Task_Ipc_Send_By_Instance0_chan6){
    Ipc_Send_By_chan(instanceId,  6, 1024);
}
TASK(Task_Ipc_Send_By_Instance0_chan7){
   Ipc_Send_By_chan(instanceId,  7, 1024);
}
TASK(Task_Ipc_Send_By_Instance0_chan8){
   Ipc_Send_By_chan(instanceId,  8, 1024);
}
TASK(Task_Ipc_Send_By_Instance0_chan9){
    Ipc_Send_By_chan(instanceId,  9, 1024);
}

TASK(Task_Ipc_ReleaseBuf){
    Std_ReturnType RetVal = E_OK;
    RetVal = Ipc_OpenInstance(instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_CheckRemoteCoreReady(instanceId);
        if(RetVal == E_OK)
        {
            LOG(INFO, "Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    Ipc_ReleaseBuffs(Instance, ChanId, buf);

}
