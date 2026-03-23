//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifdef __QNX__

#define LOG_TAG "ClockHAL"

#include <logging.h>
#include "ptp_clock.h"
#include "hobot_clock_hal.h"

extern long realtime_hz;
extern long realtime_nominal_tick;

#undef  CLOCKID_TO_FD
#define CLOCKID_TO_FD(clkid) (clkid)

/**
 * set clock frequency offset
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[in] freq: The frequency offset in parts per billion (ppb)
 *
 * @ return 0 on success, other return is failure
 */
static double systime_freq;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
int32_t clockadj_set_freq(clockid_t clkid, double freq)
{
    struct timex tx;
    (void *)memset(&tx, 0, sizeof(tx));

    if (clkid == CLOCK_REALTIME) {
        struct _clockadjust clockadj;
        struct _clockperiod period;
        /*
         * adjfreq simulation for QNX: correct clock by x ns per tick over clock adjust interval,
         * to make it equal adj ns per second. Makes sense only if intervals are regular.
         */
        if (ClockPeriod (CLOCK_REALTIME, NULL, &period, 0) < 0) {
            return -1;
        }
        /* adjust clock for the duration of 0.9 clock update period in ticks (so we're done before the next) */
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
        clockadj.tick_count = (uint32_t)(0.9 * (double)NS_PER_SEC / ((double)period.nsec + 0.0));

        /* scale adjustment per second to adjustment per single tick */
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
        clockadj.tick_nsec_inc = (int32_t)(freq / (double)clockadj.tick_count);
        clockadj.tick_count *= 2U;
        if (ClockAdjust(CLOCK_REALTIME, &clockadj, NULL) < 0) {
            return -1;
        }
        systime_freq = freq;
    } else {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        tx.modes |= ADJ_FREQUENCY;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        tx.freq = freq * 65.536;
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_ADJTIME, &tx))
            return -1;
    }

    return 0;
}

/**
 * step clock time
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[in] step: The time step in nanoseconds
 *
 * @ return 0 on success, other return is failure
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
int32_t clockadj_step(clockid_t clkid, int64_t step)
{
    struct timespec ts;
    struct timespec stime;
    int64_t sign = 1;
    if (step < 0)
    {
        sign = -1;
        step *= -1;
    }
    (void *)memset(&ts, 0, sizeof(ts));
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ts.tv_sec = (long)(sign * (step / NS_PER_SEC));
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ts.tv_nsec = (long)(sign * (step % NS_PER_SEC));

    /*
     * The value of a timeval is the sum of its fields, but the
     * field tv_usec must always be non-negative.
     */
    if (ts.tv_nsec < 0)
    {
        ts.tv_sec -= 1;
        ts.tv_nsec += 1000000000;
    }

    if (clkid == CLOCK_REALTIME) {
        if (clock_gettime(CLOCK_REALTIME, &stime) == -1) {
            pr_err("failed to getclock\n");
            return -1;
        }

        stime.tv_sec += ts.tv_sec;
        stime.tv_nsec += ts.tv_nsec;
        if (stime.tv_nsec >= NS_PER_SEC) {
            int64_t sec, nsec;
            sec = stime.tv_nsec / NS_PER_SEC;
            nsec = stime.tv_nsec % NS_PER_SEC;
            stime.tv_sec += sec;
            stime.tv_nsec = nsec;
        }
        if (clock_settime(CLOCK_REALTIME, &stime) == -1) {
            pr_err( "failed to setclock\n");
            return -1;
        }
    } else {
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_GETTIME, &stime)) {
            pr_err("failed to get ptp time\n");
            return -1;
        }

        stime.tv_sec += ts.tv_sec;
        stime.tv_nsec += ts.tv_nsec;
        if (stime.tv_nsec >= NS_PER_SEC) {
            int64_t sec, nsec;
            sec = stime.tv_nsec / NS_PER_SEC;
            nsec = stime.tv_nsec % NS_PER_SEC;
            stime.tv_sec += sec;
            stime.tv_nsec = nsec;
        }
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_SETTIME, &stime)) {
            pr_err("failed to set ptp time\n");
            return -1;
        }
    }

    return 0;
}

/**
 * Mark the system clock as synchronized to let the kernel synchronize
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
void sysclk_set_sync(void)
{
    /* TODO */
}

/**
 * get clock frequency
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[out] freq: The frequency offset in parts per billion (ppb)
 *
 * @ return 0 on success, other return is failure
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
int32_t clockadj_get_freq(clockid_t clkid, double *freq)
{
    double f = 0.0;
    struct timex tx;
    (void *)memset(&tx, 0, sizeof(tx));

    if (clkid == CLOCK_REALTIME) {
        f = systime_freq;
    } else {
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_ADJTIME, &tx)) {
            return HB_TSYNC_ERR_SET_PARAM;
        } else {
            f = (double)(tx.freq) / 65.536;
        }
    }

    *freq = f;
    return 0;
}

/**
 * get max frequency of clock
 *
 * @param[in] clkid: A clock id which support sys
 *
 * @return The maximum frequency adjustment in parts per billion (ppb)
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_02
int32_t clockadj_max_freq(clockid_t clkid)
{
    int32_t f = 0;
    struct timex tx;

    (void *)memset(&tx, 0, sizeof(tx));

    if (clkid == CLOCK_REALTIME) {
        if (realtime_nominal_tick != 0 && 2 * f >= (int32_t)1000 * (int32_t)realtime_hz)
            f = (int32_t)(realtime_nominal_tick / 10 * 1000 * realtime_hz);
    } else {
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_ADJTIME, &tx))
            pr_err("Failed to read out the clock maximum adjustment\n");
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        f = (int32_t)((double)(tx.tolerance) / 65.536);
    }

    if (f == 0)
        f = 500000;

    return f;
}
#endif
