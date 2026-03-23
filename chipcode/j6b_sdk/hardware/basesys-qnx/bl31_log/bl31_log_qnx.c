/*************************************************************************
 *
 * Copyright(C) 2024-2025, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/poll.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <of_fdt.h>
#include <osal.h>
#include "qnx_cdev.h"
#include "bl31_log.h"
#include "bl31_version.h"
#include "bl31_log_utils_qnx.h"
#include <osal_log_ctx.h>

#include "sysfs.h"

struct bl31_smc_get_log_config_result {
    unsigned long status;
    unsigned long start;
    unsigned long size;
};

#define LOG_MODIFY_TIMEOUT  5000U
#define BL31_LOG_DEV	"bl31_log_dev"

#define LOG_HANDLE_SIZE sizeof(struct hobot_log_handle)

#define ATOMIC_INIT(i)	{ (i) }

static struct hobot_log_handle *g_log_handle = NULL;
static unsigned long g_log_buf_len = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static unsigned long g_log_mmap_base = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static unsigned long g_log_mmap_size = 0;
static osal_atomic_t hobot_log_dev_available = ATOMIC_INIT(1);

static struct proc_dir_entry *g_bl31_debug_proc_dir = NULL;
static struct proc_dir_entry *g_bl31_debug_proc_sync_time = NULL;
static struct proc_dir_entry *g_bl31_debug_proc_log = NULL;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct proc_dir_entry *g_bl31_debug_proc_version = NULL;
static struct hb_bl31_verion_t *bv = NULL;

static struct task_struct *log_debug_kthd = NULL;
static int debug = 0;
/* ms */
static unsigned int debug_step = 100;
/* bl31 log debug flags(default=0) */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(debug, int, 0644);
/* bl31 log step (default = 100 ms) */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(debug_step, int, 0644);
//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
osal_module_param_define(bl31_log, MODULE_PARAM(debug), MODULE_PARAM(debug_step));

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void bl31_log_write_rp(uint64_t rp)
{
    struct arm_smccc_res res;

    if (g_log_buf_len <= rp) {
        pr_err("Try write bl31 log handle rp 0x%lx out of range 0x%lx\n",
               rp, g_log_buf_len);
        return;
    }

    int ret;
    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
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

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }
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

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }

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

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }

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
    if(!osal_atomic_dec_and_test(&hobot_log_dev_available)) {
        osal_atomic_inc(&hobot_log_dev_available);
        return -EBUSY;
    }
    return 0;
}

static int bl31_log_release(struct inode *node, struct file *filp)
{
    osal_atomic_inc(&hobot_log_dev_available);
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t bl31_log_copy_to_user(char *buf, size_t data_ops, size_t log_len)
{
    ssize_t ret = 0;

    if (data_ops + log_len >= g_log_buf_len) {
        pr_verbose("data_ops %ld, log_len %ld\n", data_ops, g_log_buf_len - data_ops);
        ret = (ssize_t) osal_copy_to_app(buf, &g_log_handle->log_buf[data_ops], g_log_buf_len - data_ops);
        if (ret) {
            pr_verbose("copy data to user failed \n");
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
            goto err;
        }
        pr_verbose("data_ops 0, log_len %ld\n", log_len + data_ops - g_log_buf_len);
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        ret = (ssize_t) osal_copy_to_app(buf + g_log_buf_len - data_ops, &g_log_handle->log_buf[0],  log_len + data_ops - g_log_buf_len);
    } else {
        pr_verbose("data_ops %ld, log_len %ld\n", data_ops, log_len);
        ret = (ssize_t) osal_copy_to_app(buf, &g_log_handle->log_buf[data_ops], log_len);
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
    pr_verbose("data_ops %ld, rp %ld, wp %ld, log_len %ld\n", data_ops, rp, wp, rest_log_len);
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t bl31_log_read(struct file *filp, char __user *buf, size_t size, loff_t *off)
{
    ssize_t ret = 0;
    struct arm_smccc_res res;
    uint32_t cnt = 1;
    size_t rp = 0, wp = 0;

    /* clear user buf before write */
    memset(buf, 0, size);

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

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }
    do {
        arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_HANDLE_FREEZE, 0, 0, 0, 0, 0, 0, &res);
        if (res.a0 == 0UL)
            break;

        osal_msleep(cnt);
        cnt *= 2U;
    } while(res.a0 != 0UL && cnt <= LOG_MODIFY_TIMEOUT);

    if (cnt > LOG_MODIFY_TIMEOUT) {
        pr_err("Lock bl31 log handle failed\n");
        return -ENOENT;
    }

    pr_verbose("size %ld, rp %ld, wp %ld\n", size, rp, wp);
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

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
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
    int ret;
    union {
        struct arm_smccc_res smccc;
        struct bl31_smc_get_log_config_result result;
    } res;

    if (debug_step <= 0U || debug_step > 5000U) {
        debug_step = 100U;
    }

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }

    while (!kthread_should_stop()) {
        arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_DEBUG, count++, 0, 0, 0, 0, 0, &res.smccc);
        if (res.result.status != 0U) {
            pr_err("hobot log debug thread failed\n");
            return -ENOENT;
        }
        osal_msleep(debug_step);
    }
    pr_err("I'll never come back !\n");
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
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

    if(osal_copy_from_app(data, buf, count)) {
        pr_err("copy data from user failed !\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    int ret;
    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void bl31_log_memcpy(struct seq_file* m, size_t log_len, size_t rp)
{
    size_t count = 0;
    char buf[256];

    memset(buf, 0, 256);

    while(log_len) {
        count = min(log_len, 255UL);
        log_len -= count;

        if(rp + count < g_log_buf_len) {
            pr_verbose("data_ops %ld, log_len %ld\n", rp, count);

            memcpy(buf, &g_log_handle->log_buf[rp], count);
        } else {
            pr_verbose("data_ops %ld, log_len %ld\n", rp, g_log_buf_len - rp);
            memcpy(buf, &g_log_handle->log_buf[rp], g_log_buf_len - rp);
            pr_verbose("data_ops 0, log_len %ld\n", count + rp - g_log_buf_len);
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

    pr_verbose("used_rp %ld, wp %ld, log_len %ld\n", used_rp, wp, calc_log_len(used_rp, wp));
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int bl31_version_init(void)
{
    struct arm_smccc_res res;
    phys_addr_t phys_addr;
    int ret;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    bv = bl31_log_kzalloc_pmc(sizeof(bv[0]), (uint32_t) GFP_KERNEL);
    if (bv == NULL) {
        pr_err("Alloc bl31 version mem failed!\n");
        return -EBUSY;
    }

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        kfree(bv);
        return -EINVAL;
    }

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    phys_addr = virt_to_phys((uint64_t) bv);
    arm_smccc_smc(HB_SIP_VERSION_CONTROL, HB_SIP_CMD_VERSION_GET, phys_addr,
                0x0, 0x0, 0x0, 0x0, 0x0, &res);
    if (res.a0) {
        pr_err("%s: bl31 version get failed, res %ld\n", __func__, res.a0);
        kfree(bv);
        return (int) res.a0;
    }

    g_bl31_debug_proc_version = proc_create("version", (umode_t)00444, \
                                            g_bl31_debug_proc_dir, \
                                            &bl31_version_fops);
    if(NULL == g_bl31_debug_proc_version) {
            pr_err("create bl31 verison file failed !\n");
            kfree(bv);
            return -EINVAL;
    }

    return 0;
}

// static void bl31_version_exit(void)
// {
//         proc_remove(g_bl31_debug_proc_version);
// }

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

    log_debug_kthd = kthread_run(log_debug_kthread, NULL, "bl31 log debug_kthd");
    if (IS_ERR(log_debug_kthd)) {
        pr_err("create bl31 log thread failed !\n");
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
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
        proc_remove(g_bl31_debug_proc_dir);
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    ret = bl31_version_init();
    if (ret < 0) {
        pr_err("bl31 verison init failed !\n");
        proc_remove(g_bl31_debug_proc_dir);
        log_debug_exit();
        ret = -EINVAL;
    }

exit:
    return ret;
}

// static void bl31_debug_exit(void)
// {
//     log_debug_exit();
//     bl31_version_exit();
//     proc_remove(g_bl31_debug_proc_dir);
// }

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int bl31_log_init(void)
{
    union {
        struct arm_smccc_res smccc;
        struct bl31_smc_get_log_config_result result;
    } res;
    int ret = 0;
    void *va;

    arm_smccc_smc(HB_SIP_LOG_CONTROL, HB_SIP_CMD_LOG_CONFIG, 0, 0, 0, 0, 0, 0, &res.smccc);
    if (res.result.status != 0UL) {
        pr_err("hobot log service not available\n");
        ret = -ENOENT;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    g_log_buf_len = res.result.size - LOG_HANDLE_SIZE;
    g_log_mmap_base = res.result.start;
    g_log_mmap_size = res.result.size;

    pr_info("bl31 log start: %lx, size: %lx\n", g_log_mmap_base, g_log_mmap_size);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    va = mmap_device_memory(0, g_log_mmap_size, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, g_log_mmap_base);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    if (va == MAP_FAILED) {
        pr_err("hobot log memory ioremap failed !\n");
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
        goto exit;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    g_log_handle = (struct hobot_log_handle *)va;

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
    munmap_device_memory((void *)g_log_handle, g_log_mmap_size);

exit:
    return ret;
}

// static void bl31_log_exit(void)
// {
//     bl31_debug_exit();
//     munmap_device_memory((void *)g_log_handle, g_log_mmap_size);
//     misc_deregister(&misc_bl31_dev);
//     g_log_handle = NULL;
// }


int main(int argc, char **argv)
{
    int ret = 0;

    ret = bl31_log_priv_enable();
    if (ret) {
        pr_err("bl31 log enter prv failed!\n");
        return -EINVAL;
    }

    ret = bl31_log_init();
    if (ret) {
        pr_err("bl31 log init failed!\n");
    } else {
        pr_info("bl31 log init success!\n");
    }

    osal_module_param_init(bl31_log);

    while(1) {
        osal_msleep(1000);
    }

    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
