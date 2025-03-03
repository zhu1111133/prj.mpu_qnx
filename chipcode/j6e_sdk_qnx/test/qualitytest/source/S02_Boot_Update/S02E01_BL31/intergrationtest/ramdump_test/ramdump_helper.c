#include <linux/init.h>
#include <linux/module.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/arm-smccc.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include "../include/j6x_ipi.h"

#define MAX_DEV 2
#define MAXDATALEN 30
#define RAMDUMP_HELPER_NAME  "ramdump_helper"
#define HB_IPI_MAX_CORES 64
#define HB_IPI_MAX_REGS  140

static int ramdump_helper_open(struct inode *inode, struct file *file);
static int ramdump_helper_release(struct inode *inode, struct file *file);
static long ramdump_helper_ioctl(struct file *file, unsigned int cmd, unsigned long arg);
static ssize_t ramdump_helper_read(struct file *file, char __user *buf, size_t count, loff_t *offset);
static ssize_t ramdump_helper_write(struct file *file, const char __user *buf, size_t count, loff_t *offset);

static const struct file_operations ramdump_helper_fops = {
    .owner      = THIS_MODULE,
    .open       = ramdump_helper_open,
    .release    = ramdump_helper_release,
    .unlocked_ioctl = ramdump_helper_ioctl,
    .read       = ramdump_helper_read,
    .write       = ramdump_helper_write
};

struct ramdump_device_data {
    struct cdev cdev;
};

static int dev_major = 0;
static int dev_minor = 0;
static struct class *ramdump_helper_class = NULL;
static struct ramdump_device_data ramdump_helper_data;

static int ramdump_helper_uevent(struct device *dev, struct kobj_uevent_env *env)
{
    add_uevent_var(env, "DEVMODE=%#o", 0666);
    return 0;
}

static int __init ramdump_helper_init(void)
{
    dev_t devno = 0;

    if (alloc_chrdev_region(&devno, 0, MAX_DEV, "ramdump_helper")) {
        pr_err("ramdump_helper: unable to allocate chrdev region\n");
        return -EFAULT;
	}

    dev_major = MAJOR(devno);
	dev_minor = MINOR(devno);

    ramdump_helper_class = class_create(THIS_MODULE, "ramdump_helper");
    if (IS_ERR(ramdump_helper_class)) {
		pr_err("class_create failed for ramdump_helper\n");
		goto err_chrdev_unreg;
	}

    ramdump_helper_class->dev_uevent = ramdump_helper_uevent;


	cdev_init(&ramdump_helper_data.cdev, &ramdump_helper_fops);
	ramdump_helper_data.cdev.owner = THIS_MODULE;

    if (cdev_add(&ramdump_helper_data.cdev, devno, 1)) {
        pr_err("Add ramdump cdev failed\n");
        goto err_class_destr;
    }

	device_create(ramdump_helper_class, NULL, devno, NULL, RAMDUMP_HELPER_NAME);
    goto exit;

err_class_destr:
	class_destroy(ramdump_helper_class);
err_chrdev_unreg:
	unregister_chrdev_region(MKDEV(dev_major, 0), MINORMASK);
exit:
    return 0;
}

static void __exit ramdump_helper_exit(void)
{
	device_destroy(ramdump_helper_class, MKDEV(dev_major, 0));

    class_unregister(ramdump_helper_class);
    class_destroy(ramdump_helper_class);

    unregister_chrdev_region(MKDEV(dev_major, 0), MINORMASK);
}

static int ramdump_helper_open(struct inode *inode, struct file *file)
{
    pr_info("ramdump_helper: Device open\n");
    return 0;
}

static int ramdump_helper_release(struct inode *inode, struct file *file)
{
    pr_info("ramdump_helper: Device close\n");
    return 0;
}

static long ramdump_helper_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    pr_info("ramdump_helper: Device ioctl\n");
    return 0;
}

static ssize_t ramdump_helper_read(struct file *file, char __user *buf, size_t count, loff_t *offset)
{
	uintptr_t *cpu_context_buf;
	int cpu_context_buf_idx = 0;
	struct arm_smccc_res res;
	unsigned long sip_version;
	int cpu, reg;
	size_t cpu_context_size;
    int ret = count;

	cpu_context_buf = kzalloc(HB_IPI_MAX_CORES * HB_IPI_MAX_REGS *sizeof(cpu_context_buf[0]), GFP_KERNEL);
	if (!cpu_context_buf) {
        ret = -ENOMEM;
        goto err;
    }

	arm_smccc_smc(HB_SIP_IPI, HB_SIP_IPI_VERSION, 0x0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_info("Don't support cpu context dump, skip it %lu\n", res.a0);
		ret = -ENOSYS;
		goto free_buf;
	}
	sip_version = res.a1;

	pr_info("sip ipi version:  %lx\n", res.a1);

	// arm_smccc_smc(HB_SIP_IPI, HB_SIP_IPI_TRIGER_CORE_CONTEXT, sip_version, 0x0, 0, 0, 0, 0, &res);

	for (cpu = 0; cpu < HB_IPI_MAX_CORES; cpu++) {
		for (reg = 0; reg < HB_IPI_MAX_REGS; reg++) {
			arm_smccc_smc(HB_SIP_IPI, HB_SIP_IPI_GET_CORE_CONTEXT, cpu, reg, 0, 0, 0, 0, &res);
			if (res.a0 != 0) {
				break;
			}
			cpu_context_buf[cpu_context_buf_idx] = res.a2 & 0xffffffff;
			cpu_context_buf[cpu_context_buf_idx] <<= 32;
			cpu_context_buf[cpu_context_buf_idx] += res.a1 & 0xffffffff;
			cpu_context_buf_idx++;
		}
	}
	arm_smccc_smc(HB_SIP_IPI, HB_SIP_IPI_CLEAR_CORE_CONTEXT, sip_version, 0x0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_info("Failed to clear core contexts withs tatus %lu\n", res.a0);
	}

	cpu_context_size = cpu_context_buf_idx * sizeof(cpu_context_buf[0]);
	if (count > cpu_context_size) {
        count = cpu_context_size;
    }

	if (copy_to_user(buf, cpu_context_buf, count))
        ret = -EFAULT;

free_buf:
	kfree(cpu_context_buf);
err:
    return ret;
}

static ssize_t ramdump_helper_write(struct file *file, const char __user *buf, size_t count, loff_t *offset)
{
    size_t maxdatalen = MAXDATALEN - 1, ncopied;
    uint8_t databuf[MAXDATALEN];

    pr_info("Writing device: %d\n", MINOR(file->f_path.dentry->d_inode->i_rdev));

    maxdatalen = min(count, maxdatalen);

    ncopied = copy_from_user(databuf, buf, maxdatalen);

    if (ncopied == 0) {
        pr_info("Copied %zd bytes from the user\n", maxdatalen);
    } else {
        pr_info("Could't copy %zd bytes from the user\n", ncopied);
    }

    databuf[maxdatalen] = 0;

    pr_info("Data from the user: %s\n", databuf);

    return count;
}

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Lianghong Liu <lianghong01.liu@horizon.cc>");

module_init(ramdump_helper_init);
module_exit(ramdump_helper_exit);
