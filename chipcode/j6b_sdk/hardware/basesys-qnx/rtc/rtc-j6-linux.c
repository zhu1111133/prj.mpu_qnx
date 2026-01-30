/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "rtc-j6.h"

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Provides an interface for other modules to obtain RTC time
 *
 * @param[in] rtc_bin_time: Obtained RTC time
 *
 * @return : None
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
extern uint32_t j6_rtc_binary_time_read(struct j6_rtc_dev *dev, struct rtc_binary_time *bin_tm);
void hobot_get_rtc_bintime(struct timespec64 *rtc_bin_time)
{
    struct rtc_binary_time bin_time;
    int64_t tmp_ltsecond_value;
    int64_t tmp_period;
    uint32_t rtc_period;

    if (g_dev == NULL)
    {
        pr_err("Rtc is not available.\n");
        rtc_bin_time->tv_sec = 0;
        rtc_bin_time->tv_nsec = 0;
        return ;
    }

    rtc_period = j6_rtc_binary_time_read(g_dev, &bin_time);

    rtc_bin_time->tv_sec = (time64_t)bin_time.gesecond_value;
    tmp_ltsecond_value = (int64_t)bin_time.ltsecond_value;
    tmp_period = (int64_t)rtc_period;
    rtc_bin_time->tv_nsec = tmp_ltsecond_value * tmp_period;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_get_rtc_bintime);

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Open hrtc.
 *
 * @param[in] pdev: the pointer of struct posix_clock.
 * @param[in] fmode: RTC device opening permissions.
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
static int32_t hrtc_open(struct posix_clock *pc, fmode_t fmode)
{
    return 0;
}

extern int32_t j6_rtc_snapshot_time_read(struct j6_rtc_dev *dev, struct rtc_binary_time *bin_tm);
static ssize_t hrtc_read(struct posix_clock *pc,
         uint rdflags, char __user *buf, size_t cnt)
{
    int64_t tmp_ltsecond_value;
    int64_t tmp_period;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct j6_rtc_dev *rtc_dev = (struct j6_rtc_dev *)dev_get_drvdata(g_dev);
    struct timespec64 rtc_bin_time;
    struct rtc_binary_time bin_time;

    j6_rtc_snapshot_time_read(g_dev, &bin_time);

    rtc_bin_time.tv_sec = (int64_t)bin_time.gesecond_value;
    tmp_ltsecond_value = (int64_t)bin_time.ltsecond_value;
    tmp_period = (int64_t)rtc_dev->period;
    rtc_bin_time.tv_nsec = tmp_ltsecond_value * tmp_period;

    if (copy_to_user(buf, &rtc_bin_time, sizeof(struct timespec64)))
    {
        dev_err(g_dev, "hrtc_read error.\n");
        return -EFAULT;
    }

    return (ssize_t)sizeof(struct timespec64);
}

/**
 * @NO{S17E07C01U}
 * @ASIL{B}
 * @brief Get RTC time.
 *
 * @param[in] pdev: the pointer of struct posix_clock
 * @param[out] tp: the pointer of rtc time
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
static int32_t rtc_clock_gettime(struct posix_clock *pc, struct timespec64 *tp)
{
    hobot_get_rtc_bintime(tp);
    return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct posix_clock_operations rtc_clock_ops = {
    .owner        = THIS_MODULE,
    .clock_adjtime    = NULL,
    .clock_gettime    = rtc_clock_gettime,
    .clock_getres    = NULL,
    .clock_settime    = NULL,
    .ioctl        = NULL,
    .open        = hrtc_open,
    .poll        = NULL,
    .read        = hrtc_read,
};

static const struct of_device_id j6_rtc_of_match[] = {
    { .compatible = "hobot,j6-rtc" },
    {}
};
MODULE_DEVICE_TABLE(of, j6_rtc_of_match);    /* PRQA S 0605 */

extern int32_t j6_rtc_probe(struct platform_device *pdev);
extern int32_t j6_rtc_remove(struct platform_device *pdev);
static struct platform_driver j6_rtc_driver = {
    .probe = j6_rtc_probe,
    .remove = j6_rtc_remove,
    .driver =
    {
        .name = KBUILD_MODNAME,
        .of_match_table = j6_rtc_of_match,
    },
};

module_platform_driver(j6_rtc_driver);        /* PRQA S 0605,0307 */

MODULE_DESCRIPTION("Hobot J6 RTC driver");
MODULE_AUTHOR("Horizon Inc.");
MODULE_LICENSE("GPL v2");