#include "unity.h"
//#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "getopt.h"
#include "ipc_cfg.h"
#include "ipc_func.h"

#define CPU_MCU_SHM_CTL		(0x23218000)
static struct mailbox_args {
    const char* casename;
    uint32 instance_id;
    uint32 chan_id;
    uint32 mode;
}cmd_args;
void setUp_unity(void)
{
    Ipc_TestInit(cmd_args.mode);
}

void tearDown_unity(void)
{

}
//以下几个是MCU作从接收CPU发送来的消息
void test_Irq_recv()
{
    /*接收Acore发送的数据, muc use interrupt*/ /*case57_59_60_62_63_65_66_67_69_70_71_72_74*/
    Remote_Ipc_Recv_Func(cmd_args.instance_id);
}
void test_noIrq_recv()
{
    /*接收Acore发送的数据, mcu no interrupt*/ /*test_case58_61_64_68_73_75*/
    //Ipc_ShmCfgInstances[0].RecvIrqUsed = false;
    Remote_Ipc_Poll_Recv_Func(cmd_args.instance_id);
}
void test_10channel()
{
    /*需要EB配置一个instance包含10个channel*/
    /*接收Acore一个mailbox，10个channel发送过来的数据*/
    Ipcf_ShmCfgChannel0[0].Managed.RxCallback = ChanRxCallback_check10chan;
    Remote_Ipc_Recv_Func(Ipc_ShmCfgInstances[cmd_args.instance_id].Ipc_InstanceId);
}
void test_callback_dalay()
{
    /*需要eb中设置一个callback中加了延时的instance*/
    Remote_Ipc_Recv_Func(cmd_args.instance_id);
}
void test_mcuClose_before_acoreSend()
{
    uint8 *Buf = NULL;
    Std_ReturnType RetVal = E_OK;
    RetVal = Ipc_OpenInstance(cmd_args.instance_id);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_CheckRemoteCoreReady(cmd_args.instance_id);
        if(RetVal == E_OK)
        {
            LOG(INFO, "Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    while (1)
    {
        if(CPU_MCU_SHM_CTL == 1)
        {
            Ipc_CloseInstance(cmd_args.instance_id);
            break;
        }
    }

}
//以下是MCU作主发送，CPU作从接收
void test_bigdata_send()
{
    Ipc_Send_Func(cmd_args.instance_id, cmd_args.chan_id, 1024, 1);
}
void test_bigData_smallData_send()
{
    Ipc_Send_Func(cmd_args.instance_id, cmd_args.chan_id, 0, 10);
}
void test_bigdata_loop_send()
{
    Ipc_Send_Func(cmd_args.instance_id, cmd_args.chan_id, 1024, 10);
}
void test_fourInstance_send()
{
    ActivateTask(Os_const_tasks0[13]);
    ActivateTask(Os_const_tasks0[14]);
    ActivateTask(Os_const_tasks0[15]);
    ActivateTask(Os_const_tasks0[16]);
}
void test_oneInstance_tenchan_send()
{
    Std_ReturnType RetVal = E_OK;
    RetVal = Ipc_OpenInstance(cmd_args.instance_id);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_CheckRemoteCoreReady(cmd_args.instance_id);
        if(RetVal == E_OK)
        {
            LOG(INFO, "Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    ActivateTask(Os_const_tasks0[17]);
    ActivateTask(Os_const_tasks0[18]);
    ActivateTask(Os_const_tasks0[19]);
    ActivateTask(Os_const_tasks0[20]);
    ActivateTask(Os_const_tasks0[21]);
    ActivateTask(Os_const_tasks0[22]);
    ActivateTask(Os_const_tasks0[23]);
    ActivateTask(Os_const_tasks0[24]);
    ActivateTask(Os_const_tasks0[25]);
    ActivateTask(Os_const_tasks0[26]);
    EXPECT_EQ(hb_ipc_close_instance(cmd_args.instance_id), 0);
}
void test_oneTaskReleaseBuf_oneTasknormalIPC()
{

    //正常通信的task
    ActivateTask(Os_const_tasks0[0]);
    //释放buf的task
    ActivateTask(Os_const_tasks0[14]);
}
//以下是单MCU,单镜像测试case
void open_close_max_instance_test()
{

    /*打开mcu上最多数量的instance， 使用MCU上的mailbox*/
    Std_ReturnType RetVal = E_OK;
    for(int i = 0; i < IPC_MAX_INSTANCE_NUM; i++)
    {
		RetVal = Ipc_OpenInstance(Ipc_ShmCfgInstances[i].Ipc_InstanceId);
	}
	for (int i = 0; i < IPC_MAX_INSTANCE_NUM; i++)
	{
		RetVal = Ipc_CloseInstance(Ipc_ShmCfgInstances[i].Ipc_InstanceId);
	}
}
int test_mcu_mailbox(int argc, char *argv[])
{
    UNITY_BEGIN();
    int opt;
    while ((opt = getopt(argc, argv, "a:b:c:")) != -1) {
        switch (opt) {
            case 'a':
                cmd_args.casename = optarg;
                break;
            case 'b':
                cmd_args.instance_id = atoi(optarg);
                break;
            case 'c':
                cmd_args.chan_id = atoi(optarg);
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
        if (strcmp(cmd_args.casename, "test_Irq_recv") == 0) {
            RUN_TEST(test_Irq_recv);
        } else if (strcmp(cmd_args.casename, "test_noIrq_recv") == 0) {
            RUN_TEST(test_noIrq_recv);
        } else if (strcmp(cmd_args.casename, "test_10channel") == 0) {
            RUN_TEST(test_10channel);
        } else if (strcmp(cmd_args.casename, "test_callback_dalay") == 0) {
            RUN_TEST(test_callback_dalay);
        } else if (strcmp(cmd_args.casename, "test_mcuClose_before_acoreSend") == 0) {
            RUN_TEST(test_mcuClose_before_acoreSend);
        } else if (strcmp(cmd_args.casename, "test_bigData_smallData_send") == 0) {
            RUN_TEST(test_bigData_smallData_send);
        } else if (strcmp(cmd_args.casename, "test_oneInstance_tenchan_send") == 0) {
            RUN_TEST(test_oneInstance_tenchan_send);
        } else if (strcmp(cmd_args.casename, "test_oneTaskReleaseBuf_oneTasknormalIPC") == 0) {
            RUN_TEST(test_oneTaskReleaseBuf_oneTasknormalIPC);
        } else if (strcmp(cmd_args.casename, "open_close_max_instance_test") == 0) {
            RUN_TEST(open_close_max_instance_test);
        } else {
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
