/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "rtc-j6.h"
#ifdef __QNX__
#if 0
#include <regmap.h>
#include "irq_router.h"
#endif
#include "hobot_diag.h"
#endif

uint32_t j6_rtc_binary_time_read(struct j6_rtc_dev *dev, struct rtc_binary_time *bin_tm);
void rtc_time64_to_tm(time64_t time, struct rtc_time *tm);
int rtc_valid_tm(struct rtc_time *tm);
time64_t rtc_tm_to_time64(struct rtc_time *tm);
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
#ifdef __linux__
static struct device *g_dev = NULL;
static dev_t hrtc_devt;
static DEFINE_IDA(hrtc_clocks_map);
#endif

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Read snapshot time of RTC
 *
 * @param[in] dev: The pointer of struct j6_rtc_dev
 * @param[in] tm: The snapshot time read from the RTC
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],   ## violation reason SYSSW_V_8.7_02
int32_t j6_rtc_snapshot_time_read(struct j6_rtc_dev *dev, struct rtc_binary_time *bin_tm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = dev;

    bin_tm->gesecond_value = j6_rtc_reg_read(rtc_dev, J6_RTC_BIN_TIME_SNAP_GESECOND);
    bin_tm->ltsecond_value = j6_rtc_reg_read(rtc_dev, J6_RTC_BIN_TIME_SNAP_LTSECOND);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    bin_tm->gesecond_value = (bin_tm->gesecond_value << 16u) | (bin_tm->ltsecond_value >> 16u);
#endif
    bin_tm->ltsecond_value = bin_tm->ltsecond_value & 0xffffu;

    return 0;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Read the RTC time
 *
 * @param[in] dev: The pointer of struct j6_rtc_dev
 * @param[in] tm: The time read from the RTC
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t j6_rtc_read_time(struct j6_rtc_dev *dev, struct rtc_time *rtc_tm)
{
    struct rtc_binary_time bin_tm;

    j6_rtc_binary_time_read(dev, &bin_tm);

    rtc_time64_to_tm((time64_t)bin_tm.gesecond_value, rtc_tm);

    return (int32_t)rtc_valid_tm(rtc_tm);
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Read the RTC time
 *
 * @param[in] dev: The pointer of struct j6_rtc_dev
 * @param[in] tm: The time read from the RTC
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],   ## violation reason SYSSW_V_8.7_02
uint32_t j6_rtc_binary_time_read(struct j6_rtc_dev *dev, struct rtc_binary_time *bin_tm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = dev;
    uint8_t retry_count = RETRY_COUNT;
    uint32_t gesecond_tmp;

    while(retry_count)
    {
        bin_tm->gesecond_value = j6_rtc_reg_read(rtc_dev, J6_RTC_BIN_CUR_TIME_GESECOND);
        bin_tm->ltsecond_value = j6_rtc_reg_read(rtc_dev, J6_RTC_BIN_CUR_TIME_LTSECOND);
        gesecond_tmp = j6_rtc_reg_read(rtc_dev, J6_RTC_BIN_CUR_TIME_GESECOND);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
        if((gesecond_tmp & 0xffffu) == (bin_tm->gesecond_value & 0xffffu))
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
        if(gesecond_tmp == bin_tm->gesecond_value)
#endif
        {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
            bin_tm->gesecond_value = (bin_tm->gesecond_value << 16u) | (bin_tm->ltsecond_value >> 16u);
#endif
            bin_tm->ltsecond_value = bin_tm->ltsecond_value & 0xffffu;
            break;
        }
        retry_count--;
    }

    if (retry_count == 0u)
    {
        pr_err("J6_rtc_binary_time_read error\n");
    }

    return rtc_dev->period;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Set the RTC time
 *
 * @param[in] dev: The pointer of struct j6_rtc_dev
 * @param[in] tm: The time to be set to the RTC
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t j6_rtc_set_time(struct j6_rtc_dev *dev, struct rtc_time *rtc_tm)
{
#if 0
    pr_info("Warning : Disable Acore from setting RTC time!!!\n");
#endif
    return 0;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Read alarm from register, and fill struct rtc_wkalrm
 *
 * @param[in] dev: The pointer of struct j6_rtc_dev
 * @param[out] alrm: Alarm time read from RTC
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t j6_rtc_read_alarm(struct j6_rtc_dev *dev, struct rtc_wkalrm *alrm)
{
#if 0
    struct rtc_time *alarm_tm = &alrm->time;
    time64_t rtc_alarm_time;
    int32_t ret;
    uint32_t second;
    uint32_t nanosecond;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = dev;

    if (rtc_dev->map == NULL)
    {
        pr_err("Rtc_dev regmap is not init.\r\n");
        return -1;
    }

    ret = regmap_read(rtc_dev->map, J6_MCU_RTC_ALARM_GESECOND, &second);
    if (ret) {
        pr_err("Regmap read from 0x%x failed, ret %d\n",
                J6_MCU_RTC_ALARM_GESECOND, ret);
        return ret;
    }

    ret = regmap_read(rtc_dev->map, J6_MCU_RTC_ALARM_LTSECOND, &nanosecond);
    if (ret) {
        pr_err("Regmap read from 0x%x failed, ret %d\n",
                J6_MCU_RTC_ALARM_LTSECOND, ret);
        return ret;
    }

    rtc_alarm_time = (time64_t)second;

    rtc_time64_to_tm(rtc_alarm_time, alarm_tm);

    return rtc_valid_tm(alarm_tm);
#endif
    return 0;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Using struct rtc_wkalrm to fill register
 *
 * @param[in] dev: the pointer of struct j6_rtc_dev
 * @param[in] alrm: The alarm time to be set to RTC
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t j6_rtc_set_alarm(struct j6_rtc_dev *dev, struct rtc_wkalrm *alrm)
{
#if 0
    time64_t tm_64;
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = dev;

    tm_64 = rtc_tm_to_time64(&alrm->time);

    ret = regmap_write(rtc_dev->map, J6_MCU_RTC_ALARM_GESECOND, (uint32_t)tm_64);
    if (ret) {
        return ret;
    }

    ret = regmap_write(rtc_dev->map, J6_MCU_RTC_ALARM_LTSECOND, (uint32_t)0);
    if (ret) {
        return ret;
    }
#endif

    return 0;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Enable or disable rtc alarm irq, depends on param "enabled"
 *
 * @param[in] dev: the pointer of struct j6_rtc_dev
 * @param[in] enabled: decides wheather disable or enable rtc alarm irq
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t j6_rtc_alarm_irq_enable(struct j6_rtc_dev *dev, uint enabled)
{
#if 0
    static _Bool IsRtcIrqEnable = true;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = dev;

    if (enabled != 0u) {
        if (IsRtcIrqEnable == false) {
            osal_enable_irq(rtc_dev->irq);
            IsRtcIrqEnable = true;
        }
    } else {
        if (IsRtcIrqEnable == true) {
            osal_disable_irq(rtc_dev->irq);
            IsRtcIrqEnable = false;
        }
    }
#endif

    return 0;
}

#ifdef __linux__
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct rtc_class_ops j6_rtc_ops = {
    .read_time = j6_rtc_read_time,
    .set_time = j6_rtc_set_time,
    .read_alarm = j6_rtc_read_alarm,
    .set_alarm = j6_rtc_set_alarm,
    .alarm_irq_enable = j6_rtc_alarm_irq_enable,
};
#endif

#ifdef __QNX__
static int32_t hobot_rtc_open(struct inode *inodep, struct file *filp)
{
    struct j6_rtc_dev *rtc = NULL;

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    rtc = container_of(inodep->i_cdev, j6_rtc_dev_t, _cdev);
    filp->private_data = (void *)rtc;

    return 0;
}

static int32_t hobot_rtc_close(struct inode *inodep, struct file *filp)
{
    return 0;
}

static int32_t hobot_get_rtc_timespec(struct j6_rtc_dev *dev, struct timespec *rtc_bin_time)
{
    struct rtc_binary_time bin_time;
    int64_t tmp_ltsecond_value;
    int64_t tmp_period;
    uint32_t rtc_period;

    rtc_period = j6_rtc_binary_time_read(dev, &bin_time);

    rtc_bin_time->tv_sec = (time64_t)bin_time.gesecond_value;
    tmp_ltsecond_value = (int64_t)bin_time.ltsecond_value;
    tmp_period = (int64_t)rtc_period;
    rtc_bin_time->tv_nsec = tmp_ltsecond_value * tmp_period;

    return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static long hobot_rtc_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
    int32_t ret = 0;
    struct rtc_time tm;
    struct rtc_wkalrm alarm = {0};
    struct rtc_binary_time bin_tm;
    struct timespec timespec;
    struct rtc_shm shm;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc = (struct j6_rtc_dev *)filp->private_data;

    //osal_mutex_lock(&rtc->lock);

    switch (cmd) {
    case RTC_ALM_READ:
        ret = j6_rtc_read_alarm(rtc, &alarm);
        if (ret) {
            pr_err("Failed to read rtc alarm\n");
            return ret;
        }
        //osal_mutex_unlock(&rtc->lock);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_to_user((void __user *)args, (void *)&alarm.time, sizeof(tm));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
	    break;

	case RTC_ALM_SET:
        //osal_mutex_unlock(&rtc->lock);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_from_user((void *)&alarm.time, (void __user *)args, sizeof(tm));
        if (ret) {
            pr_err("Failed to copy from app\n");
        }

        alarm.enabled = 0;
        alarm.pending = 0;
        alarm.time.tm_wday = -1;
        alarm.time.tm_yday = -1;
        alarm.time.tm_isdst = -1;

        /* RTC_ALM_SET alarms may be up to 24 hours in the future.
         * Rather than expecting every RTC to implement "don't care"
         * for day/month/year fields, just force the alarm to have
         * the right values for those fields.
         *
         * RTC_WKALM_SET should be used instead.  Not only does it
         * eliminate the need for a separate RTC_AIE_ON call, it
         * doesn't have the "alarm 23:59:59 in the future" race.
         *
         * NOTE:  some legacy code may have used invalid fields as
         * wildcards, exposing hardware "periodic alarm" capabilities.
         * Not supported here.
         */
        {
            time64_t now, then;

            ret = j6_rtc_read_time(rtc, &tm);
            if (ret < 0)
                break;
            now = rtc_tm_to_time64(&tm);

            alarm.time.tm_mday = tm.tm_mday;
            alarm.time.tm_mon = tm.tm_mon;
            alarm.time.tm_year = tm.tm_year;
            ret  = rtc_valid_tm(&alarm.time);
            if (ret < 0)
                break;
            then = rtc_tm_to_time64(&alarm.time);

            /* alarm may need to wrap into tomorrow */
            if (then < now) {
                rtc_time64_to_tm(now + 24 * 60 * 60, &tm);
                alarm.time.tm_mday = tm.tm_mday;
                alarm.time.tm_mon = tm.tm_mon;
                alarm.time.tm_year = tm.tm_year;
            } else {
                rtc_time64_to_tm(then, &alarm.time);
            }
        }

        //osal_mutex_lock(&rtc->lock);
        ret = j6_rtc_set_alarm(rtc, &alarm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to set rtc alarm\n");
            return ret;
        }
        break;

	case RTC_RD_TIME:
	    ret = j6_rtc_read_time(rtc, &tm);
        if (ret) {
            pr_err("Failed to read rtc time\n");
            return ret;
        }
        //osal_mutex_unlock(&rtc->lock);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_to_user((void __user *)args, (void *)&tm, sizeof(tm));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
	    break;

	case RTC_SET_TIME:
        //osal_mutex_unlock(&rtc->lock);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_from_user((void *)&tm, (void __user *)args, sizeof(tm));
        if (ret) {
            pr_err("Failed to copy from app\n");
        }
        //osal_mutex_lock(&rtc->lock);
	    ret = j6_rtc_set_time(rtc, &tm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to set rtc time\n");
            return ret;
        }
	    break;

	case RTC_AIE_ON:
	    ret = j6_rtc_alarm_irq_enable(rtc, 1);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to enable or disable rtc alarm irq\n");
            return ret;
        }
	    break;

	case RTC_AIE_OFF:
	    ret = j6_rtc_alarm_irq_enable(rtc, 0);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to enable or disable rtc alarm irq\n");
            return ret;
        }
	    break;

    case RTC_WKALM_SET:
        //osal_mutex_unlock(&rtc->lock);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_from_user((void *)&alarm, (void __user *)args, sizeof(alarm));
        if (ret) {
            pr_err("Failed to copy from app\n");
            return ret;
        }
        //osal_mutex_lock(&rtc->lock);
	    ret = j6_rtc_set_alarm(rtc, &alarm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to set rtc alarm\n");
            return ret;
        }
	    break;

    case RTC_WKALM_RD:
	    ret = j6_rtc_read_alarm(rtc, &alarm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to read rtc alarm\n");
            return ret;
        }
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
        ret = copy_to_user((void __user *)args, (void *)&alarm, sizeof(alarm));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
	    break;

	case RTC_RD_BINARY_TIME:
	    (void)j6_rtc_binary_time_read(rtc, &bin_tm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret < 0) {
            pr_err("Failed to read rtc binary time\n");
            return ret;
        }
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_to_user((void __user *)args, (void *)&bin_tm, sizeof(bin_tm));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
	    break;

    case RTC_RD_SNAPSHOT_TIME:
        ret = j6_rtc_snapshot_time_read(rtc, &bin_tm);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to read rtc snapshot time\n");
            return ret;
        }
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_to_user((void __user *)args, (void *)&bin_tm, sizeof(bin_tm));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
        break;

    case RTC_RD_TIMESPEC_TIME:
        ret = hobot_get_rtc_timespec(rtc, &timespec);
        //osal_mutex_unlock(&rtc->lock);
        if (ret) {
            pr_err("Failed to read rtc timespec time\n");
            return ret;
        }
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_to_user((void __user *)args, (void *)&timespec, sizeof(timespec));
        if (ret) {
		    pr_err("Failed to copy to app\n");
            return ret;
        }
        break;

    case RTC_MMAP_MUNMAP_SHM:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ret = copy_from_user((void *)&shm, (void __user *)args, sizeof(shm));
        if (ret) {
            pr_err("Failed to copy from app\n");
            return ret;
        }
        if (shm.is_mmap) {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            shm.vaddr = mmap_peer(shm.pid, NULL, 0x1000, PROT_NOCACHE|PROT_READ,
                                    MAP_SHARED|MAP_PHYS,
                                    NOFD,
                                    (off_t)rtc->res->start);
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
            if (shm.vaddr == MAP_FAILED) {
                pr_err("Failed to mmap_peer errno=%d\n", errno);
                return -EFAULT;
            }
            shm.period = rtc->period;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
            ret = copy_to_user((void __user *)args, (void *)&shm, sizeof(shm));
            if (ret) {
                pr_err("Failed to copy to app\n");
                return ret;
            }
        } else {
            munmap_peer(shm.pid, shm.vaddr, 0x1000);
        }
        break;

	default:
        //osal_mutex_unlock(&rtc->lock);
	    pr_err("Ioctl error cmd %d\n", cmd);
		return -EFAULT;
	}

	return ret;
}

static long hobot_rtc_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return hobot_rtc_ioctl(filp, cmd, args);
}

static ssize_t hobot_rtc_read(struct file *filp, char *buf, size_t cnt, loff_t *data)
{
    int64_t tmp_ltsecond_value;
    int64_t tmp_period;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = (struct j6_rtc_dev *)filp->private_data;
    struct timespec rtc_bin_time;
    struct rtc_binary_time bin_time;
    struct device *g_dev;

    j6_rtc_snapshot_time_read(rtc_dev, &bin_time);

    rtc_bin_time.tv_sec = (int64_t)bin_time.gesecond_value;
    tmp_ltsecond_value = (int64_t)bin_time.ltsecond_value;
    tmp_period = (int64_t)rtc_dev->period;
    rtc_bin_time.tv_nsec = tmp_ltsecond_value * tmp_period;

    if (copy_to_user((void __user *)buf, (void *)&rtc_bin_time, sizeof(struct timespec)))
    {
        dev_err(g_dev, "hrtc_read error.\n");
        return -EFAULT;
    }

    return (ssize_t)sizeof(struct timespec);
}

/* rtc file operations */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hobot_rtc_open,
	.release = hobot_rtc_close,
	.read = hobot_rtc_read,
	.unlocked_ioctl = hobot_rtc_unlocked_ioctl,
	.compat_ioctl = hobot_rtc_ioctl,
};
#endif

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief RTC interrupt service function
 *
 * @param[in] data: The data required by the interrupt service function
 *
 * @retval: irqreturn_t
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
static irqreturn_t j6_rtc_irq_handle(int32_t irq, void *data)
{
    int32_t ret;

    ret = hobot_irq_router_check_sw_interrupt_status(ROUTER_CPUSYS_ENUM, 0, 4);
    if (ret != 1) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        diag_send_event_software(ModuleId_Rtc0, EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
    }

    ret = hobot_irq_router_clear_sw_interrupt(ROUTER_CPUSYS_ENUM, 0, 4);
    if (ret) {
        pr_err("Rtc clear interrupt failed\n");
        return IRQ_NONE;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    return IRQ_HANDLED;
}
#endif

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Get platform resource for J6 RTC
 *
 * @param[in] pdev: The pointer of struct platform_device
 * @param[in] rtc_dev: The pointer of struct j6_rtc_dev
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t j6_rtc_get_platform_resource(struct platform_device *pdev, struct j6_rtc_dev *rtc_dev)
{
#if 0
    int32_t ret;
    int32_t irqnum;
#endif
    struct resource *res;

    rtc_dev->res = res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (NULL == res) {
        dev_warn(&pdev->dev, "Can't get io mem resource.\n");
        return -ENODEV;
    }

#ifdef __linux__
    rtc_dev->rtc_base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
#endif
#ifdef __QNX__
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    rtc_dev->rtc_base = (void *)mmap_device_io(res->end - res->start, (uint64_t)res->start);
#endif
    if (IS_ERR(rtc_dev->rtc_base))
    {
        pr_warn("Can't get io resource.\n");
        return (int32_t)PTR_ERR(rtc_dev->rtc_base);
    }

    platform_set_drvdata(pdev, (void*)rtc_dev);

#if 0
    irqnum = platform_get_irq(pdev, 0);
    if(irqnum < 0)
    {
        pr_err("Platform_get_irq error %d\n", irqnum);
    }
    rtc_dev->irq = (uint32_t)irqnum;

#ifdef __linux__
    ret = devm_request_irq(&pdev->dev, (uint32_t)irqnum, j6_rtc_irq_handle, IRQF_TRIGGER_HIGH, "vrtc", (void*)(&pdev->dev));
#endif
#ifdef __QNX__
	ret = qnx_drv_start_irqthread(rtc_dev->irq, pdev->name, j6_rtc_irq_handle, (void*)(&pdev->dev));
#endif
    if (ret) {
        dev_err(&pdev->dev, "Request irq failed\n");
    }
#endif

    return 0;
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Probe function for J6 RTC
 *
 * @param[in] pdev: the pointer of struct platform_device
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
int32_t j6_rtc_probe(struct platform_device *pdev)
{
    int32_t ret;
    struct j6_rtc_dev *rtc_dev;
    uint32_t freq = 0u;
    const struct device_node *np = pdev->dev.of_node;
#ifdef __linux__
    static struct class *hrtc_class;
    struct ptp_clock *hrtc;
    int32_t err = 0, index;
    uint32_t major;
#endif

    ret = of_property_read_u32(np, "clock-frequency", &freq);
    if (ret != 0) {
        pr_err("Failed to get clock-frequency.\n");
        return ret;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    rtc_dev = (struct j6_rtc_dev *)malloc(sizeof(*rtc_dev));;
    if (NULL == rtc_dev) {
        pr_err("Can't get mem resource.\n");
        return -ENOMEM;
    }
    memset((void *)rtc_dev, 0, sizeof(*rtc_dev));

    ret = j6_rtc_get_platform_resource(pdev, rtc_dev);
    if (ret != 0) {
        pr_err("Get platform resource failed.\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto free_rtc;
    }

#ifdef __linux__
    g_dev = &(pdev->dev);
#endif

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
    rtc_dev->period = DIV_ROUND_CLOSEST(NS_PER_SEC, (uint32_t)freq);
    pr_info("Rtc period = %d\r\n", rtc_dev->period);

#if 0
    rtc_dev->map = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0u);
    //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
    if (IS_ERR_OR_NULL(rtc_dev->map)) {
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
        dev_err(&pdev->dev, "%pOF: failed to get regmap with status %ld\n", np, PTR_ERR(rtc_dev->map));
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
        ret = (int32_t)PTR_ERR(rtc_dev->map);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto free_rtc;
    }
#endif

#ifdef __linux__
    /*Posix RTC creat start.*/
    hrtc_class = class_create(THIS_MODULE, "hrtc");
    if (IS_ERR(hrtc_class)) {
        dev_err(&pdev->dev, "hrtc: failed to allocate class\n");
        ret = -EPERM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto free_rtc;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    err = alloc_chrdev_region(&hrtc_devt, 0u, (uint32_t)(MINORMASK + 1u), "hrtc");
    if (err < 0) {
        dev_err(&pdev->dev, "hrtc: failed to allocate device region\n");
        ret = -EPERM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto alloc_chrdev_err;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    hrtc = (struct ptp_clock *)devm_kzalloc(&pdev->dev, sizeof(struct ptp_clock), GFP_KERNEL);
    if (hrtc == NULL) {
        dev_err(&pdev->dev, "hrtc kzalloc error\r\n");
        ret = -EPERM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto alloc_hrtc_err;
    }

    rtc_dev->posix_rtc = hrtc;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    index = ida_simple_get(&hrtc_clocks_map, 0u, (uint32_t)(MINORMASK + 1u), GFP_KERNEL);
    if (index < (int32_t)0) {
        dev_err(&pdev->dev, "hrtc ida_alloc_max failed.\r\n");
        ret = -EPERM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto ida_get_err;
    }

    major = MAJOR(hrtc_devt);
    hrtc->clock.ops = rtc_clock_ops;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    hrtc->devid = MKDEV(major, (uint32_t)index);
    hrtc->index = index;

    /* Initialize a new device of our class in our clock structure. */
    device_initialize(&hrtc->dev);
    hrtc->dev.devt = hrtc->devid;
    hrtc->dev.class = hrtc_class;
    hrtc->dev.parent = &pdev->dev;
    hrtc->dev.groups = hrtc->pin_attr_groups;
    dev_set_drvdata(&hrtc->dev, hrtc);
    dev_set_name(&hrtc->dev, "hrtc%d", hrtc->index);

    /* Create a posix clock and link it to the device. */
    err = posix_clock_register(&hrtc->clock, &hrtc->dev);
    if (err) {
        put_device(&hrtc->dev);
        dev_err(&pdev->dev, "failed to create posix clock\n");
        ret = (int32_t)(-EPERM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto hrtc_register_err;
    }
    /*Posix RTC creat end.*/

    rtc_dev->rtc = devm_rtc_device_register(&pdev->dev, RTC_NAME,
            &j6_rtc_ops, THIS_MODULE);
    if (IS_ERR((void*)rtc_dev->rtc)) {
        dev_err(&pdev->dev, "can't register rtc device.\n");
        ret = (int)PTR_ERR((void*)rtc_dev->rtc);
        return ret;
    }
#endif

#ifdef __QNX__
	ret =  qnx_drv_register_ops_unlocked(&rtc_dev->_cdev, "rtc0", 0, &fops);
	if (ret) {
		pr_err("Failed register char device rtc");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_rtc;
	}
    osal_mutex_init(&rtc_dev->lock);
#endif

    return 0;

#ifdef __linux__
hrtc_register_err:
    ida_simple_remove(&hrtc_clocks_map, (uint32_t)index);
ida_get_err:
    devm_kfree(&pdev->dev, (void *)hrtc);
alloc_hrtc_err:
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    unregister_chrdev_region(hrtc_devt, MINORMASK + 1u);
alloc_chrdev_err:
    class_destroy(hrtc_class);
#endif
free_rtc:
#ifdef __linux__
    devm_kfree(&pdev->dev, (void *)rtc_dev);
#endif
#ifdef __QNX__
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(rtc_dev);
#endif

    return ret;

}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Uninstalling RTC driver
 *
 * @param[in] pdev: The pointer of struct platform_device
 *
 * @retval 0: success
 * @retval !0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.1.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],   ## violation reason SYSSW_V_8.7_02
int32_t j6_rtc_remove(struct platform_device *pdev)
{
    struct j6_rtc_dev *rtc_dev;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    rtc_dev = (struct j6_rtc_dev *)platform_get_drvdata(pdev);

#ifdef __linux__
    posix_clock_unregister(&rtc_dev->posix_rtc->clock);
    ida_simple_remove(&hrtc_clocks_map, (uint32_t)rtc_dev->posix_rtc->index);
    devm_kfree(&pdev->dev, (void *)rtc_dev->posix_rtc);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    unregister_chrdev_region(hrtc_devt, MINORMASK + 1u);
    class_destroy(rtc_dev->posix_rtc->dev.class);
    devm_kfree(&pdev->dev, (void *)rtc_dev);
#endif
#ifdef __QNX__
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(rtc_dev);
#endif

    pr_info("j6 rtc remove.\n");

    return 0;
}

