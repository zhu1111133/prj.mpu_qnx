#include <linux/io.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/sizes.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>

#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>


static struct class *g_regmap_dev_class = NULL;
static int32_t hobot_regmap_dev_major;
static struct cdev hobot_regmap_dev_cdev;

int32_t  hobot_fusa_regmap_init(void)
{
    struct cdev  *p_cdev = &hobot_regmap_dev_cdev;
    struct device *g_regmap_dev;
    dev_t devno = 0;
    int32_t ret;

    hobot_regmap_dev_major = 0;
    ret = alloc_chrdev_region(&devno, 0, 1, "hobot_regmap_dev");
    if (ret) {
        osal_pr_err("Error %d while alloc chrdev diag dev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto alloc_chrdev_error;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    hobot_regmap_dev_major = MAJOR(devno);
    cdev_init(p_cdev, &hobot_regmap_dev_fops);
    p_cdev->owner = THIS_MODULE;
    ret = cdev_add(p_cdev, devno, 1);
    if (0 != ret) {
        osal_pr_err("Error %d while adding example hobot_regmap cdev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto cdev_add_error;
    }
    g_regmap_dev_class = class_create(THIS_MODULE, "hobot_regmap");
    if (IS_ERR(g_regmap_dev_class)) {
        osal_pr_err("[%s:%d] class_create error\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        ret = PTR_ERR(g_regmap_dev_class);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto class_create_error;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    g_regmap_dev = device_create(g_regmap_dev_class, NULL, MKDEV(hobot_regmap_dev_major, 0), NULL, "hb_regmap");
    if (IS_ERR(g_regmap_dev)) {
        osal_pr_err("[%s] device create error\n", __func__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        ret = PTR_ERR(g_regmap_dev);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto device_create_error;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    osal_spin_init(&g_regmap_spinlock);
    osal_mutex_init(&g_regmap_ioctl_mutex);
    osal_pr_info("hobot fusa regmap init done\n");
    return 0;

device_create_error:
    class_destroy(g_regmap_dev_class);
class_create_error:
    cdev_del(&hobot_regmap_dev_cdev);
cdev_add_error:
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    unregister_chrdev_region(MKDEV(hobot_regmap_dev_major, 0), 1);
alloc_chrdev_error:
    return ret;
}




//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hobot_regmap_dev_release(void)
{
    osal_pr_info("hobot fusa regmap exit\n");
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    device_destroy(g_regmap_dev_class, MKDEV(hobot_regmap_dev_major, 0));
    class_destroy(g_regmap_dev_class);
    cdev_del(&hobot_regmap_dev_cdev);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    unregister_chrdev_region(MKDEV(hobot_regmap_dev_major, 0), 1);
}

static int32_t hobot_fusa_regmap_remove(struct platform_device *pdev)
{
    hobot_regmap_dev_release();
    return 0;
}

static int32_t hobot_fusa_regmap_suspend(struct device *dev)
{

    osal_pr_info("hobot_fusa_regmap_suspend successfully\n");
    return 0;
}

static int32_t hobot_fusa_regmap_resume(struct device *dev)
{
    osal_pr_info("hobot_fusa_regmap_resume successfully\n");
    return 0;
}

static const struct of_device_id of_dev_match[] = {
    { .compatible = "hobot,hobot_fusa_regmap" },
    { /* sentinel */ }
};
static const struct dev_pm_ops hobot_fusa_regmap_pm_ops = {
    .suspend           = hobot_fusa_regmap_suspend,
    .resume            = hobot_fusa_regmap_resume,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct platform_driver hobot_fusa_dev_driver = {
    .driver = {
        .name        = "hobot_fusa_regmap",
        .of_match_table    = of_dev_match,
        .pm = &hobot_fusa_regmap_pm_ops,
    },
    .probe             = hobot_fusa_regmap_probe,
    .remove            = hobot_fusa_regmap_remove,
};

static int32_t __init hobot_regmap_dev_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&hobot_fusa_dev_driver);
    if (ret !=0) {
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }
    return ret;
}

static void __exit hobot_regmap_dev_exit(void)
{
    platform_driver_unregister(&hobot_fusa_dev_driver);
}


//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_init(hobot_regmap_dev_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(hobot_regmap_dev_exit);