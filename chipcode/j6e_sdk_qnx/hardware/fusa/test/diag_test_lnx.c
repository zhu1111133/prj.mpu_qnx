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
static int32_t diag_test_res_init(void)
{
    struct cdev  *p_cdev = &diag_test_cdev;
    int32_t diag_dev_ver[2] = {1, 1};
    int32_t ret;
    dev_t devno;

    diag_test_major = 0;
    osal_pr_info("diag test init enter\n");
    ret = alloc_chrdev_region(&devno, 0, 1, "diag test tool");
    if (ret < 0) {
        osal_pr_err("[%s, %d] alloc chrdev diag test failed ret = %d",
            __func__, __LINE__, ret);
        return ret;
    }
    diag_test_major = MAJOR(devno);
    cdev_init(p_cdev, &diag_test_fops);
    p_cdev->owner = THIS_MODULE;
    ret = cdev_add(p_cdev, devno, 1);
    if (0 != ret) {
        osal_pr_err("[%s, %d] cdev_add failed, ret = %d", __func__, __LINE__, ret);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    g_diag_test_class = class_create(THIS_MODULE, "diag_test_dev");
    if (IS_ERR(g_diag_test_class)) {
        osal_pr_err("[%s:%d] class_create error\n", __func__, __LINE__);
        ret = PTR_ERR(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    g_diag_device = device_create(g_diag_test_class, NULL,
        MKDEV(diag_test_major, 0), NULL, "diag_test_dev");
    if (IS_ERR(g_diag_device)) {
        osal_pr_err("[%s:%d] device create error\n", __func__, __LINE__);
        ret = PTR_ERR(g_diag_device);
        class_destroy(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    if (sysfs_create_file(&g_diag_device->kobj, &diag_attr.attr) != 0) {
        osal_pr_err("[%s,%d]sysfs file create fail\n", __func__, __LINE__);
        device_destroy(g_diag_test_class, (dev_t)MKDEV(diag_test_major, 0));
        class_destroy(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return -4;
    }
    clear_workqueue = create_workqueue("clear_workqueue");
    handle_workqueue = create_workqueue("handle_workqueue");
    INIT_WORK(&clear_work, clear_work_handler);
    INIT_WORK(&handle_work, handle_work_handler);
#define TETS_FCHM_INFO_NUM 100
    test_kfifo_buffer = osal_kmalloc(TETS_FCHM_INFO_NUM * sizeof(struct fchm_info),
        OSAL_KMALLOC_KERNEL);
    if (test_kfifo_buffer == NULL) {
        osal_pr_err("test_kfifo_buffer allocate fail\n");
        return -1;
    }
    kfifo_init(&test_fchm_kfifo, test_kfifo_buffer, TETS_FCHM_INFO_NUM *
        sizeof(struct fchm_info));
    osal_pr_info("diag test [ver:%d.%d] init done\n", diag_dev_ver[0], diag_dev_ver[1]);
    return 0;
}

static int32_t __init diag_test_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_test_driver);
    if (ret !=0) {
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }

    return ret;
}



static int32_t diag_test_remove(struct platform_device *pdev)
{
    device_destroy(g_diag_test_class, MKDEV(diag_test_major, 0));
    class_destroy(g_diag_test_class);
    cdev_del(&diag_test_cdev);
    unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
    osal_pr_err("diag_test_init remove succ\n");
    return 0;
}

static int32_t diag_test_suspend(struct device *dev)
{
    return 0;
}

static int32_t diag_test_resume(struct device *dev)
{
    return 0;
}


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
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }

    return ret;
}



static void __exit diag_test_exit(void)
{
    platform_driver_unregister(&diag_test_driver);
}
