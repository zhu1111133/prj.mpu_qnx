#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/poll.h>
#include <linux/eventpoll.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/time.h>
#include <linux/param.h>
#include <linux/random.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kfifo.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/hobot_diag_api.h>
#include <linux/of.h>

static const struct dev_pm_ops diag_test_pm_ops = {
    .suspend           = diag_test_suspend,
    .resume            = diag_test_resume,
};

static struct platform_driver diag_test_driver = {
    .driver = {
        .name        = "diag_test",
        .of_match_table    = of_dev_match,
        .pm = &diag_test_pm_ops,
    },
    .probe            = diag_test_probe,
    .remove            = diag_test_remove,
};

static int32_t __init diag_test_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_test_driver);
    if (ret !=0) {
        pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }

    return ret;
}

static void __exit diag_test_exit(void)
{
    platform_driver_unregister(&diag_test_driver);
}
