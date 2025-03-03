#include "unity.h"
//#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "getopt.h"
#include "ipc_cfg.h"
#include "common/ipc_func.h"


static struct mailbox_args {
    const char* casename;
    uint32 instanceId;
    uint32 chanId;
    uint32 size;
    uint32 send_num;
    uint32 mode;
}cmd_args;

void setUp_unity(void)
{

}
void tearDown_unity(void)
{

}
void test_mdma_recv()
{
    Ipc_TestInit(cmd_args.mode);
    Ipc_Mdma_Recv_Func(cmd_args.instanceId, cmd_args.chanId,cmd_args.size);
}
void test_mdma_oneInstance()
{
    Ipc_TestInit(cmd_args.mode);
    Ipc_Mdma_Send_Func(cmd_args.instanceId, cmd_args.chanId, cmd_args.size, cmd_args.send_num);
}
void test_mdma_smallData_bigData_randSend()
{
    Ipc_TestInit(cmd_args.mode);
    Ipc_Mdma_Send_Func(cmd_args.instanceId, cmd_args.chanId, 0, 1);
}
void test_mdma_bigData()
{
    Ipc_TestInit(cmd_args.mode);
    Ipc_Mdma_Send_Func(cmd_args.instanceId, cmd_args.chanId, 4096, 1);
}
void test_twoInterface_cross(){

    Ipc_TestInit(cmd_args.mode);

    uint8 send_buf[4096] = {0};
    Std_ReturnType RetVal = E_OK;
    uint32 flag = 1;
    uint64 CFG_BUF_SIZE = 1024;
    RetVal = Ipc_MDMA_OpenInstance(cmd_args.instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_MDMA_CheckRemoteCoreReady(cmd_args.instanceId);
        if(RetVal == E_OK)
        {
            printf("Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    RetVal = Ipc_MDMA_TryGetHwResorce(cmd_args.instanceId, cmd_args.chanId, cmd_args.size);
    if (RetVal == E_OK)
    {
        for (uint32 i = 0; i < cmd_args.send_num; i++)
        {
            if (cmd_args.size == 0 )
            {
                flag = 0;
                size = rand();
                while (1)
                {
                    if (size > CFG_BUF_SIZE)
                    {
                        size = rand();
                    }else{
                        break;
                    }
                }

            }
            if (cmd_args.size < CFG_BUF_SIZE)
            {
                RetVal = Ipc_AcquireBuffs(cmd_args.instanceId, cmd_args.chanId, cmd_args.size, &send_buf);
                TEST_ASSERT_EQUAL(E_NOT_OK, RetVal);
                for (uint32 i = 0; i < size; i++)
                {
                    send_buf[i] = rand();
                }
                uint32 crc_result = crc32(&send_buf[1], size-1);
                send_buf[0] = crc_result;
                RetVal = Ipc_SendMsg(cmd_args.instanceId, cmd_args.chanId, cmd_args.size, send_buf, 0);
                TEST_ASSERT_EQUAL(E_OK, RetVal);
                if (flag == 0)
                {
                    size = 0;
                }
            }
        }
        EXPECT_EQ(hb_ipc_close_instance(cmd_args.instanceId), 0);
    }
}

/*task func */
void test_mdma_fourTask_fourInstance()
{
    Ipc_TestInit(cmd_args.mode);
    ActivateTask(Os_const_tasks0[30]);
    ActivateTask(Os_const_tasks0[31]);
    ActivateTask(Os_const_tasks0[32]);
    ActivateTask(Os_const_tasks0[33]);
}
void test_mdma_oneInstance_tenTask_tenChan()
{
    Ipc_TestInit(cmd_args.mode);
    Std_ReturnType RetVal = E_OK;
    RetVal = RetVal = Ipc_MDMA_OpenInstance(instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_MDMA_CheckRemoteCoreReady(instanceId);
        if(RetVal == E_OK)
        {
            LOG(INFO, "Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    RetVal = Ipc_MDMA_TryGetHwResorce(instanceId, chanId, size);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    ActivateTask(Os_const_tasks0[34]);
    ActivateTask(Os_const_tasks0[35]);
    ActivateTask(Os_const_tasks0[36]);
    ActivateTask(Os_const_tasks0[37]);
    ActivateTask(Os_const_tasks0[38]);
    ActivateTask(Os_const_tasks0[39]);
    ActivateTask(Os_const_tasks0[40]);
    ActivateTask(Os_const_tasks0[41]);
    ActivateTask(Os_const_tasks0[42]);
    ActivateTask(Os_const_tasks0[43]);
    RetVal = Ipc_CloseInstance(instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
}
void test_mdma_sync_timeout()
{
/*对端未收到要怎么构造测试代码？*/
}
void test_oneInstance_twoOStwoTask_twoChan()
{
    Ipc_TestInit(cmd_args.mode);
    /*为了验证instance使用过程中，别的地方不能使用*/
    ActivateTask(Os_const_tasks0[43]);
    ActivateTask(Os_const_tasks0[30]);
}
void test_twoTask_oneChan_send_recv()
{
    Ipc_TestInit(cmd_args.mode);
    ActivateTask(Os_const_tasks0[44]);
    ActivateTask(Os_const_tasks0[30]);
}
void test_twoTask_twoInterface_twoinstance(){
    Ipc_TestInit(cmd_args.mode);
    ActivateTask(Os_const_tasks0[14]);
    ActivateTask(Os_const_tasks0[30]);
}

int test_mcu_mailbox(int argc, char *argv[])
{
    UNITY_BEGIN();
    int opt;
    while ((opt = getopt(argc, argv, "a:b:c:m:")) != -1) {
        switch (opt) {
            case 'a':
                cmd_args.casename = optarg;
                break;
            case 'b':
                cmd_args.instanceId = atoi(optarg);
                break;
            case 'c':
                cmd_args.chanId = atoi(optarg);
                break;
            case 'm':
                cmd_args.mode = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s [-a casename] [-b instance_id] [-c chan_id] \n", argv[0]);
                break;
        }
    }
    if (cmd_args.casename != NULL) {
         if (strcmp(cmd_args.casename, "test_mdma_oneInstance") == 0) {
            RUN_TEST(test_mdma_oneInstance);
        } else if (strcmp(cmd_args.casename, "test_mdma_smallData_bigData_randSend") == 0) {
            RUN_TEST(test_mdma_smallData_bigData_randSend);
        } else if (strcmp(cmd_args.casename, "test_mdma_bigData") == 0) {
            RUN_TEST(test_mdma_bigData);
        } else if (strcmp(cmd_args.casename, "test_twoInterface_cross") == 0) {
            RUN_TEST(test_twoInterface_cross);
        } else if (strcmp(cmd_args.casename, "test_mdma_fourTask_fourInstance") == 0) {
            RUN_TEST(test_mdma_fourTask_fourInstance);
        } else if (strcmp(cmd_args.casename, "test_mdma_oneInstance_tenTask_tenChan") == 0) {
            RUN_TEST(test_mdma_oneInstance_tenTask_tenChan);
        } else if (strcmp(cmd_args.casename, "test_oneInstance_twoOStwoTask_twoChan") == 0) {
            RUN_TEST(test_oneInstance_twoOStwoTask_twoChan);
        } else if (strcmp(cmd_args.casename, "test_twoTask_oneChan_send_recv") == 0) {
            RUN_TEST(test_twoTask_oneChan_send_recv);
        } else if (strcmp(cmd_args.casename, "test_twoTask_twoInterface_twoinstance") == 0) {
            RUN_TEST(test_twoTask_twoInterface_twoinstance);
        } else if (strcmp(cmd_args.casename, "test_mdma_recv") == 0) {
            RUN_TEST(test_mdma_recv);
        }        else {
            printf("Unknown casename specified\n");
        }
    } else {
        printf("No casename specified\n");
    }
    UNITY_END();
    return UNITY_END();
}

SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0)|SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN),
test_mcu_mailbox, test_mcu_mailbox, test mcu_mailbox);
