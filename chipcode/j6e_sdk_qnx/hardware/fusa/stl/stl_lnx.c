#include <linux/module.h>
#include <linux/init.h>
#include <linux/hobot_diag.h>
#include <linux/io.h>
#include <linux/bits.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>

static int32_t stl_common_remove(struct platform_device *pdev)
{
    osal_pr_info("stl_common_remove: do nothing.\n");
    return 0;
}

static int32_t stl_resume(struct device *dev)
{
    return 0;
}

static int32_t stl_suspend(struct device *dev)
{
    return 0;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,stl-common-driver" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops stl_pm_ops = {
    .suspend           = stl_suspend,
    .resume            = stl_resume,
};

static struct platform_driver stl_common_driver = {
    .driver = {
        .name              = "hobot,stl-common-driver",
        .of_match_table    = of_match,
        .pm = &stl_pm_ops,
    },
    .probe             = stl_common_probe,
    .remove            = stl_common_remove,
};
module_platform_driver(stl_common_driver);