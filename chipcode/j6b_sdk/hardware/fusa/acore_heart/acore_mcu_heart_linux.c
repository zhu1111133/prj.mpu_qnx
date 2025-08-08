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
