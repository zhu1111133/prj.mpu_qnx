/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/
#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/arm-smccc.h>
#include <linux/compiler.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "bl31_log.h"
#include "bl31_version.h"

struct bl31_smc_get_log_config_result {
    unsigned long status;
    unsigned long start;
    unsigned long size;
};

#define LOG_MODIFY_TIMEOUT  5000U
#define BL31_LOG_DEV	"bl31_log_dev"

#define LOG_HANDLE_SIZE sizeof(struct hobot_log_handle)

static struct hobot_log_handle *g_log_handle = NULL;
static unsigned long g_log_buf_len = 0;
static atomic_t hobot_log_dev_available = ATOMIC_INIT(1);

static struct proc_dir_entry *g_bl31_debug_proc_dir = NULL;
static struct proc_dir_entry *g_bl31_debug_proc_sync_time = NULL;
static struct proc_dir_entry *g_bl31_debug_proc_log = NULL;
static struct proc_dir_entry *g_bl31_debug_proc_version = NULL;
static struct hb_bl31_verion_t *bv = NULL;

static struct task_struct *log_debug_kthd = NULL;
static int debug = 0;
/* ms */
static unsigned int debug_step = 100;
module_param(debug, int, S_IRUSR|S_IWUSR);
MODULE_PARM_DESC(debug, "bl31 log debug flags(default=0)");
module_param(debug_step, uint, S_IRUSR|S_IWUSR);
MODULE_PARM_DESC(debug_step, "bl31 log step (default = 100 ms)");

static void bl31_log_write_rp(uint64_t rp)
{
    struct arm_smccc_res res;

    if (g_log_buf_len <= rp) {
        pr_err("Try write bl31 log handle rp 0x%llx out of range 0x%lx\n",
               rp, g_log_buf_len);
        return;
    }

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_RP_SET, rp, 0, 0, 0, 0, 0, &res);
    if (res.a0 != 0UL) {
        pr_err("Write bl31 log handle rp failed, ret %lx\n", res.a0);
    }
}

static int bl31_log_read_rp(size_t *rp)
{
    int ret = 0;
    struct arm_smccc_res res;

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_RP_GET, 0, 0, 0, 0, 0, 0, &res);
    if (res.a0 != 0UL) {
        pr_err("Get bl31 log handle rp failed, ret %lx\n", res.a0);
        ret = (int) res.a0;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    *rp = res.a1;

exit:
    return ret;
}

static int bl31_log_read_uesd_rp(size_t *used_rp)
{
    int ret = 0;
    struct arm_smccc_res res;

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_USED_RP_GET, 0, 0, 0, 0, 0, 0, &res);
    if (res.a0 != 0UL) {
        pr_err("Get bl31 log handle used_rp failed, ret %lx\n", res.a0);
        ret = (int) res.a0;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    *used_rp = res.a1;

exit:
    return ret;
}

static int bl31_log_read_wp(size_t *wp)
{
    int ret = 0;
    struct arm_smccc_res res;

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_WP_GET, 0, 0, 0, 0, 0, 0, &res);
    if (res.a0 != 0UL) {
        pr_err("Get bl31 log handle wp failed, ret %lx\n", res.a0);
        ret = (int) res.a0;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    *wp = res.a1;

exit:
    return ret;
}

static int bl31_log_handle_check(void)
{
    int ret = 0;
    size_t rp = 0, wp = 0;

    if(NULL == g_log_handle || 0U == g_log_buf_len) {
        pr_err("bl31 log handle is not inited \n");
        return -EINVAL;
    }

    ret = bl31_log_read_rp(&rp);
    if (ret < 0)
        return -EINVAL;

    ret = bl31_log_read_wp(&wp);
    if (ret < 0)
        return -EINVAL;

    if(rp >= g_log_buf_len || wp >= g_log_buf_len) {
        pr_err("bl31 log handle rp 0x%lx or wp 0x%lx out of range!\n", rp, wp);
        return -EINVAL;
    }

    return 0;
}

static int bl31_log_open(struct inode *node, struct file *filp)
{
    if(!atomic_dec_and_test(&hobot_log_dev_available)) {
        atomic_inc(&hobot_log_dev_available);
        return -EBUSY;
    }
    return 0;
}

static int bl31_log_release(struct inode *node, struct file *filp)
{
    atomic_inc(&hobot_log_dev_available);
    return 0;
}

static loff_t bl31_log_llseek(struct file *filp, loff_t off, int where)
{
    return 0;
}

static size_t calc_log_len(size_t rp, size_t wp)
{
    size_t log_len = 0UL;

    if (rp < wp) {
       log_len = wp - rp - 1UL;
    } else {
        log_len = g_log_buf_len - rp - 1UL + wp;
    }

    return log_len;
}

static ssize_t bl31_log_copy_to_user(char *buf, size_t data_ops, size_t log_len)
{
    ssize_t ret = 0;

    if (data_ops + log_len >= g_log_buf_len) {
        ret = (ssize_t) copy_to_user(buf, &g_log_handle->log_buf[data_ops], g_log_buf_len - data_ops);
        if (ret) {
            pr_err("copy data to user failed \n");
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
            goto err;
        }
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        ret = (ssize_t) copy_to_user(buf + g_log_buf_len - data_ops, &g_log_handle->log_buf[0],  log_len + data_ops - g_log_buf_len);
    } else {
        ret = (ssize_t) copy_to_user(buf, &g_log_handle->log_buf[data_ops], log_len);
    }

err:
    return ret;
}

static ssize_t bl31_get_log(char __user *buf, size_t len, size_t rp, size_t wp)
{
    ssize_t ret = 0;
    size_t data_ops = 0;
    size_t log_len = 0, rest_log_len;
    char *ptr = buf;

    log_len = min(calc_log_len(rp, wp), len);
    data_ops = (rp + 1UL) % g_log_buf_len;

    rest_log_len = log_len;
    ret = bl31_log_copy_to_user(ptr, data_ops, rest_log_len);
    if (ret) {
        pr_err("copy data to user failed \n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto err;
    }

    ret = (ssize_t) log_len;

    bl31_log_write_rp((rp + log_len) % g_log_buf_len);
    wmb();

err:
    return ret;
}

static ssize_t bl31_log_read(struct file *filp, char __user *buf, size_t size, loff_t *off)
{
    ssize_t ret = 0;
    struct arm_smccc_res res;
    uint32_t cnt = 1;
    size_t rp = 0, wp = 0;

    if(bl31_log_handle_check()) {
        pr_err("bl31 dev not inited !\n");
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    ret = (ssize_t) bl31_log_read_rp(&rp);
    if (ret < 0)
        return -EINVAL;

    ret = (ssize_t) bl31_log_read_wp(&wp);
    if (ret < 0)
        return -EINVAL;

    /* log buf empty */
    if (rp + 1UL == wp) {
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    do {
        arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_HANDLE_FREEZE, 0, 0, 0, 0, 0, 0, &res);
        if (res.a0 == 0UL)
            break;

        msleep(cnt);
        cnt *= 2U;
    } while(res.a0 != 0UL && cnt <= LOG_MODIFY_TIMEOUT);

    if (cnt > LOG_MODIFY_TIMEOUT) {
        pr_err("Lock bl31 log handle failed\n");
        return -ENOENT;
    }

    ret = bl31_get_log(buf, size, rp, wp);

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_HANDLE_UNFREEZE, 0, 0, 0, 0, 0, 0, &res);
    if (res.a0) {
        ret = -ENOENT;
        pr_err("Unlock bl31 log handle failed\n");
    }

exit:
    return ret;
}

static struct file_operations bl31_dev_fops = {
    .owner			= THIS_MODULE,
    .open           = bl31_log_open,
    .llseek         = bl31_log_llseek,
    .read           = bl31_log_read,
    .release        = bl31_log_release,
};


static struct miscdevice misc_bl31_dev = {
    .minor			= MISC_DYNAMIC_MINOR,
    .name			= BL31_LOG_DEV,
    .fops			= &bl31_dev_fops,
};

// static int32_t bl31_log_debug_option_setup(char *opt)
// {
//     int val = 0;
//     if (kstrtoint(opt, 10, &val)) {
//         return -EINVAL;
//     }

//     if (val) {
//         debug = 1;
//     }
//     return 0;
// }
// __setup("bl31_log_debug=", bl31_log_debug_option_setup);

static int log_debug_kthread(void *data)
{
    unsigned long count = 0;
    union {
        struct arm_smccc_res smccc;
        struct bl31_smc_get_log_config_result result;
    } res;

    if (debug_step <= 0U || debug_step > 5000U) {
        debug_step = 100U;
    }

    while (!kthread_should_stop()) {
        arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_DEBUG, count++, 0, 0, 0, 0, 0, &res.smccc);
        if (res.result.status != 0U) {
            pr_info("hobot log debug thread failed\n");
            return -ENOENT;
        }
        msleep(debug_step);
    }
    pr_info("I'll never come back !\n");
    return 0;
}


static int log_sync_time_show(struct seq_file *m, void *v)
{
    seq_printf(m, "usage: echo -n time(s) timezone > /proc/bl31_debug/sync_time\n");
    return 0;
}

static int log_sync_time_open(struct inode *bl31_log_inode, struct file *bl31_log_file)
{
    return single_open(bl31_log_file, log_sync_time_show, NULL);
}

static ssize_t log_sync_time_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_ops)
{
    char data[12];
    unsigned long sync_time = 0;
    union {
        struct arm_smccc_res smccc;
        unsigned long status;
    } res;

    memset(data, 0, 12);
    /* uint32_t data len in dec */
    if(count > 10UL) {
        pr_err("input str too long !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    if(copy_from_user(data, buf, count)) {
        pr_err("copy data from user failed !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    sync_time = simple_strtoul(data, NULL, 10);
    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_SYNC_TIME, sync_time, 0, 0, 0, 0, 0, &res.smccc);
    if(res.status != 0UL) {
        pr_err("sync bl31 log time failed !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

exit:
    return (ssize_t)count;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct proc_ops log_sync_time_fops = {
    .proc_open = log_sync_time_open,
    .proc_read = seq_read,
    .proc_write = log_sync_time_write,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static void bl31_log_memcpy(struct seq_file* m, size_t log_len, size_t rp)
{
    size_t count = 0;
    char buf[256];

    memset(buf, 0, 256);

    while(log_len) {
        count = min(log_len, 255UL);
        log_len -= count;

        if(rp + count < g_log_buf_len) {
            memcpy(buf, &g_log_handle->log_buf[rp], count);
        } else {
            memcpy(buf, &g_log_handle->log_buf[rp], g_log_buf_len - rp);
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            memcpy(buf + g_log_buf_len - rp, &g_log_handle->log_buf[0], count + rp - g_log_buf_len);
        }
        buf[count] = '\0';
        seq_printf(m, "%s", buf);
        rp += count;
        rp %= g_log_buf_len;
    }
}

static int log_bl31_show(struct seq_file *m, void *v)
{
    size_t used_rp = 0, wp = 0;
    int ret = 0;

    ret = bl31_log_read_uesd_rp(&used_rp);
    if (ret < 0)
        return -EINVAL;

    ret = bl31_log_read_wp(&wp);
    if (ret < 0)
        return -EINVAL;

    if (used_rp + 1UL == wp) {
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    bl31_log_memcpy(m, calc_log_len(used_rp, wp), (used_rp + 1UL) % g_log_buf_len);

exit:
    return 0;
}

static int log_bl31_open(struct inode *bl31_log_inode, struct file *bl31_log_file)
{
    return single_open(bl31_log_file, log_bl31_show, NULL);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct proc_ops log_bl31_fops = {
    .proc_open = log_bl31_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int bl31_version_show(struct seq_file *m, void *v)
{
        seq_printf(m, "%s, ", bv->version);
        seq_printf(m, "%s\n", bv->build_msg);
        return 0;
}

static int bl31_version_open(struct inode *bv_inode, struct file *bv_file)
{
        return single_open(bv_file, bl31_version_show, NULL);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct proc_ops bl31_version_fops = {
        .proc_open = bl31_version_open,
        .proc_read = seq_read,
        .proc_lseek = seq_lseek,
        .proc_release = single_release,
};

static int bl31_version_init(void)
{
    struct arm_smccc_res res;
    phys_addr_t phys_addr;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    bv = kzalloc(sizeof(bv[0]), (uint32_t) GFP_KERNEL);

    phys_addr = virt_to_phys(bv);
    arm_smccc_smc(HB_SIP_VERSION_CONTROL, HB_SIP_CMD_VERSION_GET, phys_addr,
                0x0, 0x0, 0x0, 0x0, 0x0, &res);
    if (res.a0) {
        pr_err("%s: bl31 version get failed, res %ld\n", __func__, res.a0);
        return (int) res.a0;
    }

    g_bl31_debug_proc_version = proc_create("version", (umode_t)00444, \
                                            g_bl31_debug_proc_dir, \
                                            &bl31_version_fops);
    if(NULL == g_bl31_debug_proc_version) {
            pr_err("create bl31 verison file failed !\n");
            return -EINVAL;
    }

    return 0;
}

static void bl31_version_exit(void)
{
        proc_remove(g_bl31_debug_proc_version);
}

static int log_proc_init(void)
{
    g_bl31_debug_proc_sync_time = proc_create("sync_time", (umode_t)00666, \
                                              g_bl31_debug_proc_dir, \
                                              &log_sync_time_fops);
    if(NULL == g_bl31_debug_proc_sync_time) {
        pr_err("create sync_time file failed !\n");
        return -EINVAL;
    }

    g_bl31_debug_proc_log = proc_create("log", (umode_t)00444,
                                        g_bl31_debug_proc_dir, &log_bl31_fops);
    if(NULL == g_bl31_debug_proc_log) {
        pr_err("create log file failed !\n");
        proc_remove(g_bl31_debug_proc_sync_time);
        return -EINVAL;
    }

    return 0;
}

static void log_proc_exit(void)
{
    proc_remove(g_bl31_debug_proc_log);
    proc_remove(g_bl31_debug_proc_sync_time);
}

static int log_debug_init(void)
{
    int ret = 0;

    ret = log_proc_init();
    if(ret < 0) {
        pr_err("bl31 log proc init failed !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    if (debug == 0) {
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    log_debug_kthd = kthread_run(log_debug_kthread, NULL, "%s",\
                                 "bl31 log debug_kthd");
    if (IS_ERR(log_debug_kthd)) {
        pr_info("create bl31 log thread failed !\n");
        log_proc_exit();
        ret = -EINVAL;
    }

exit:
    return ret;
}

static void log_debug_exit(void)
{
    log_proc_exit();
    if (debug) {
        kthread_stop(log_debug_kthd);
    }
}

static int bl31_debug_init(void)
{
    int ret = 0;

    g_bl31_debug_proc_dir = proc_mkdir("bl31_debug", NULL);
    if(NULL == g_bl31_debug_proc_dir) {
        pr_err("create debug proc dir failed !\n");
        return -EINVAL;
    }

    ret = log_debug_init();
    if (ret < 0) {
        pr_err("log debug init failed !\n");
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    ret = bl31_version_init();
    if (ret < 0) {
        pr_err("bl31 verison init failed !\n");
        ret = -EINVAL;
    }

exit:
    return ret;
}

static void bl31_debug_exit(void)
{
    log_debug_exit();
    bl31_version_exit();
    proc_remove(g_bl31_debug_proc_dir);
}

static int __init bl31_log_init(void)
{
    union {
        struct arm_smccc_res smccc;
        struct bl31_smc_get_log_config_result result;
    } res;
    int ret = 0;

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_CONFIG, 0, 0, 0, 0, 0, 0, &res.smccc);
    if (res.result.status != 0UL) {
        pr_info("hobot log service not available\n");
        ret = -ENOENT;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    g_log_buf_len = res.result.size - LOG_HANDLE_SIZE;

    pr_info("bl31 log start: %lx, size: %lx\n", res.result.start, res.result.size);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    g_log_handle = (struct hobot_log_handle *)memremap(res.result.start, res.result.size, MEMREMAP_WB);
    if (NULL == g_log_handle) {
        pr_err("hobot log memory ioremap failed !\n");
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    pr_info("rp: %x, wp: %x, len: %lx\n", g_log_handle->rp,
        g_log_handle->wp, g_log_buf_len);

    ret = misc_register(&misc_bl31_dev);
    if (ret < 0) {
        pr_err("register bl31 log dev failed!\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto err_register_log_dev;
    }

    ret = bl31_debug_init();
    if (ret < 0) {
        pr_err("bl31 debug init failed !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto err_register_log_dev;
    }

    pr_info("bl31 dev init successfully !\n");
    //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
    goto exit;

err_register_log_dev:
    misc_deregister(&misc_bl31_dev);

exit:
    return ret;
}

static void __exit bl31_log_exit(void)
{
    bl31_debug_exit();
    misc_deregister(&misc_bl31_dev);
    memunmap(g_log_handle);
    g_log_handle = NULL;
}


int main(int argc, char **argv)
{
	s32 ret;
	struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device_sysfs("boardinfo", NULL, boardinfo_probe, "/sys/class/boardinfo");
    if (pdev) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("Can not find boardinfo device\n");
	}

	while (1) {
		osal_msleep(1000);
	}

    return 0;
}

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_init(bl31_log_init);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(bl31_log_exit);
MODULE_AUTHOR("horizon");
MODULE_DESCRIPTION("BL31 log driver");
MODULE_VERSION("1.0");
MODULE_LICENSE("GPL v2");
#endif
