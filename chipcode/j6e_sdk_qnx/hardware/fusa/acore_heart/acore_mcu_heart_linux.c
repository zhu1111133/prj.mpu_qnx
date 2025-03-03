#include "acore_mcu_heart.h"
#include "../../mailbox/ipc/common/hb_ipc_interface.h"


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern struct atomic_notifier_head panic_notifier_list;
static struct notifier_block heart_panic_blk;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct notifier_block heart_stop_blk;
static struct dentry *debug_heart = NULL;

extern int32_t heart_send;
static int acore_mcu_status_show(void *data, u64 *val)
{
    return 0;
}

static int acore_mcu_heart_stop_send(void *data, u64 val)
{
    heart_send = A_M_HEART_NOT_ALLOW_SEND;
    osal_pr_warn("[%s, %d]warn! stop acore to mcu heartbeat send!\n", __func__, __LINE__);
    return 0;
}

static int acore_mcu_heart_restart_send(void *data, u64 val)
{
    heart_send = A_M_HEART_ALLOW_SEND;
    osal_pr_warn("[%s, %d]warn! restart acore to mcu heartbeat send!\n", __func__, __LINE__);
    return 0;
}



static void acore_mcu_heart_debug_deinit(void)
{
    debugfs_remove_recursive(debug_heart);
}


static int32_t acore_mcu_heart_remove(struct platform_device *pdev)
{
    struct heart_msg h_msg = {0};

    acore_mcu_heart_debug_deinit();
    h_msg.heart_state = HEARTBEAT_STOP;
    acore_mcu_heart_ipc_send(&h_msg);
    return 0;
}

static int32_t acore_mcu_heart_suspend(struct device *dev)
{
    struct heart_msg h_msg = {0};

    //send suspend to mcu
    h_msg.heart_state = HEARTBEAT_SUSPEND;
    acore_mcu_heart_ipc_send(&h_msg);
    osal_pr_info("(acore rcore heart)suspend success\n");
    return 0;
}

static int32_t acore_mcu_heart_resume(struct device *dev)
{
    struct heart_msg h_msg = {0};

    //send suspend to mcu
    h_msg.heart_state = HEARTBEAT_RESUME;
    acore_mcu_heart_ipc_send(&h_msg);
    osal_pr_info("(acore rcore heart)resume success\n");
    return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(status_attribute, acore_mcu_status_show, NULL, "%llu\n");
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(stop_attribute, NULL, acore_mcu_heart_stop_send, "%llu\n");
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(restart_attribute, NULL, acore_mcu_heart_restart_send, "%llu\n");

static int32_t acore_mcu_heart_debug_init(void)
{
    debug_heart = debugfs_create_dir("AM_heart", NULL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_status", 0644, debug_heart, NULL, &status_attribute);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_stop", 0644, debug_heart, NULL, &stop_attribute);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_restart", 0644, debug_heart, NULL, &restart_attribute);
    osal_pr_info("[%s, %d]acore_mcu_heart_debug_init successfully\n", __func__, __LINE__);
    return 0;
}


static const struct of_device_id of_acore_mcu_heart_match[] = {
    { .compatible = "hobot,acore_mcu_heart", },
    { /* sentinel */ }
};

static const struct dev_pm_ops acore_mcu_heart_pm_ops = {
    .suspend        = acore_mcu_heart_suspend,
    .resume         = acore_mcu_heart_resume,
};

MODULE_DEVICE_TABLE(of, of_acore_mcu_heart_match);
static struct platform_driver acore_mcu_heart_driver = {
    .probe            = acore_mcu_heart_probe,
    .remove           = acore_mcu_heart_remove,
    .driver = {
        .name        = "acore_mcu_heart",
        .of_match_table = of_acore_mcu_heart_match,
        .pm = &acore_mcu_heart_pm_ops,
    },
};

module_platform_driver(acore_mcu_heart_driver);
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
