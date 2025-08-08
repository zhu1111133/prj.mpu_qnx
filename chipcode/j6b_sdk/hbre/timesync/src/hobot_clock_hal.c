/**
 * @file hobot_clock_hal.c
 *
 * Copyright (C) 2023, Horizon, all rights reserved. 
*/

#define LOG_TAG "ClockHAL"

#include <math.h>
#include <errno.h>
#include <unistd.h>
#include <limits.h>
#include <time.h>
#include <poll.h>
#include <signal.h>
#include <string.h>
#include <fcntl.h>
#include <logging.h>
#ifdef __linux__
#include <sys/time.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <sys/timex.h>
#include <linux/types.h>
#include <linux/pps.h>
#include <linux/ptp_clock.h>
#include <sys/stat.h>
#endif
#ifdef __QNX__
#include "pps.h"
#include "rtc.h"
#include "ptp_clock.h"
#endif
#ifdef PCIE
#include <hb_pcie.h>
#endif
#include "hobot_clock_hal.h"

static long realtime_hz;
static long realtime_nominal_tick;

#undef  BITS_PER_LONG
#define BITS_PER_LONG   (sizeof(long)*8U)
#define MAX_PPB_32  32767999    /* 2^31 - 1 / 65.536 */

#ifdef __QNX__
#undef  FD_TO_CLOCKID
#define FD_TO_CLOCKID(fd) (fd)
#undef  CLOCKID_TO_FD
#define CLOCKID_TO_FD(clkid) (clkid)
#endif

static __inline int time_pps_destroy(pps_handle_t handle)
{
    return close(handle);
}

static __inline int time_pps_create(int fd, pps_handle_t *handle)
{
    int ret;
    struct pps_kparams para;

    if (NULL == handle) {
        errno = EINVAL;
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = ioctl(fd, PPS_GETPARAMS, &para);
    if (ret) {
        errno = EOPNOTSUPP;
        return -1;
    }

    *handle = fd;

    return 0;
}

static __inline int time_pps_getcap(pps_handle_t handle, int *mode)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    return ioctl(handle, PPS_GETCAP, mode);
}

static __inline int time_pps_setparams(pps_handle_t handle, const pps_params_t *para)
{
    struct pps_kparams __para = {};

     __para.api_version = para->api_version;
     __para.mode = para->mode;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
     __para.assert_off_tu.sec = para->assert_off_tu.tspec.tv_sec;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
     __para.assert_off_tu.nsec = para->assert_off_tu.tspec.tv_nsec;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
     __para.clear_off_tu.sec = para->clear_off_tu.tspec.tv_sec;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
     __para.clear_off_tu.nsec = para->clear_off_tu.tspec.tv_nsec;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    return ioctl(handle, PPS_SETPARAMS, &__para);
}

static __inline int time_pps_getparams(pps_handle_t handle, pps_params_t *para)
{
    int ret;
    struct pps_kparams __para = {};

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = ioctl(handle, PPS_GETPARAMS, &__para);

    para->api_version = __para.api_version;
    para->mode = __para.mode;
    para->assert_off_tu.tspec.tv_sec = __para.assert_off_tu.sec;
    para->assert_off_tu.tspec.tv_nsec = __para.assert_off_tu.nsec;
    para->clear_off_tu.tspec.tv_sec = __para.clear_off_tu.sec;
    para->clear_off_tu.tspec.tv_nsec = __para.clear_off_tu.nsec;

    return ret;
  }

static __inline int time_pps_fetch(pps_handle_t handle, const int tsformat, \
                                   pps_info_t *ppsinfobuf,\
                                   const struct timespec *timeout)
{
    int ret;
    struct pps_fdata __fdata = {};

    if (tsformat != (const int)PPS_TSFMT_TSPEC) {
        errno = EINVAL;
        return -1;
    }

    if (timeout != NULL) {
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        __fdata.timeout.sec = timeout->tv_sec;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        __fdata.timeout.nsec = timeout->tv_nsec;
    } else
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        __fdata.timeout.flags = PPS_TIME_INVALID;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = ioctl(handle, PPS_FETCH, &__fdata);

    ppsinfobuf->assert_sequence = __fdata.info.assert_sequence;
    ppsinfobuf->clear_sequence = __fdata.info.clear_sequence;
    ppsinfobuf->assert_tu.tspec.tv_sec = __fdata.info.assert_tu.sec;
    ppsinfobuf->assert_tu.tspec.tv_nsec = __fdata.info.assert_tu.nsec;
    ppsinfobuf->clear_tu.tspec.tv_sec = __fdata.info.clear_tu.sec;
    ppsinfobuf->clear_tu.tspec.tv_nsec = __fdata.info.clear_tu.nsec;
    ppsinfobuf->current_mode = __fdata.info.current_mode;

    return ret;
}

/**
 * set phc pps
 *
 * @param[in] fd: phc file desprictor
 * @param[in] enable: enable flag
 *
 * @ return 0 on success, other return is failure
 */
static int32_t set_phc_pps(int32_t fd, int32_t enable)
{
    int32_t ret = 0;
    struct timespec ts;
    struct ptp_perout_request perout_request;

    (void *)memset(&perout_request, 0, sizeof(perout_request));
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
#ifdef __linux__
    ret = clock_gettime(FD_TO_CLOCKID(fd), &ts);
#endif
#ifdef __QNX__
    ret = ioctl(fd, PTP_CLOCK_GETTIME, &ts);
#endif
    if (ret < 0) {
        pr_err("Failed to get time.\n");
    }
    perout_request.index = 0;
    perout_request.start.sec = ts.tv_sec + 1;
    perout_request.start.nsec = 0;

    if (enable)
    {
        perout_request.period.sec = 1;
        perout_request.period.nsec = 0;
    }
    else
    {
        perout_request.period.sec = 0;
        perout_request.period.nsec = 0;
    }
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_12_2_violation:SUPPRESS] */
    ret = ioctl(fd, PTP_PEROUT_REQUEST, &perout_request);
    if (ret < 0)
        return ret;
    return 0;
}

/**
 * set phc snapshot source
 *
 * @param[in] phcfd: phc file descriptor
 * @param[in] pps_source: pps source @see timesyncSnapshotSource
 *
 * @ return 0 on success, other return is failure
 */
static int32_t phc_set_snapshot_source(int32_t phcfd, enum timesyncSnapshotSource pps_source)
{
    struct ptp_extts_request extts;
    int32_t ret = 0;
    const uint32_t phc_pps_source[5] = {0,2,3,4,10};
    (void *)memset(&extts, 0, sizeof(extts));
    extts.index = phc_pps_source[(uint32_t)pps_source];
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    extts.flags = PTP_ENABLE_FEATURE;
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_12_2_violation:SUPPRESS] */
    ret = ioctl(phcfd, PTP_EXTTS_REQUEST, &extts);
    if (ret < 0)
        return -1;
    return 0;
}

/**
 * tune kernel clock
 *
 * @param[in] id: A clock ID which support phc and sys
 * @param[in] tx: kernel clock oscillator
 *
 * @ return 0 on success, other return is failure
 */

/*static inline long clock_adjtime(clockid_t id, struct timex *tx)
{
        return syscall(__NR_clock_adjtime, id, tx);
}
*/

/**
 * set clock frequency offset
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[in] freq: The frequency offset in parts per billion (ppb)
 *
 * @ return 0 on success, other return is failure
 */
#ifdef __linux__
static int32_t clockadj_set_freq(clockid_t clkid, double freq)
{
    struct timex tx;
    (void *)memset(&tx, 0, sizeof(tx));

    /* With system clock set also the tick length. */
    if (clkid == CLOCK_REALTIME && realtime_nominal_tick != 0)
    {
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        tx.modes |= ADJ_TICK;
        tx.tick = (long)(round(freq / 1e3 / realtime_hz)) + realtime_nominal_tick;
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        freq -= (double)(1e3 * realtime_hz * (tx.tick - realtime_nominal_tick));
    }

    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    tx.modes |= ADJ_FREQUENCY;
    /* coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] */
    tx.freq = freq * 65.536;
    if (clock_adjtime(clkid, &tx) < 0)
        return -1;
    return 0;
}
#endif
#ifdef __QNX__
static double systime_freq;
static int32_t clockadj_set_freq(clockid_t clkid, double freq)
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
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        tx.modes |= ADJ_FREQUENCY;
        /* coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] */
        tx.freq = freq * 65.536;
        if (ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_ADJTIME, &tx))
            return -1;
    }

    return 0;
}
#endif

/**
 * step clock time
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[in] step: The time step in nanoseconds
 *
 * @ return 0 on success, other return is failure
 */
#ifdef __linux__
static int32_t clockadj_step(clockid_t clkid, int64_t step)
{
    struct timex tx;
    int64_t sign = 1;
    if (step < 0)
    {
        sign = -1;
        step *= -1;
    }
    (void *)memset(&tx, 0, sizeof(tx));
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    tx.modes = ADJ_SETOFFSET | ADJ_NANO;
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    tx.time.tv_sec = (long)(sign * (step / NS_PER_SEC));
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    tx.time.tv_usec = (long)(sign * (step % NS_PER_SEC));

    /*
     * The value of a timeval is the sum of its fields, but the
     * field tv_usec must always be non-negative.
     */
    if (tx.time.tv_usec < 0)
    {
        tx.time.tv_sec -= 1;
        tx.time.tv_usec += 1000000000;
    }
    if (clock_adjtime(clkid, &tx) < 0) {
        pr_err("failed to step clock\n");
        return HB_TSYNC_ERR_SET_PARAM;
    }
    return 0;
}
#endif
#ifdef __QNX__
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t clockadj_step(clockid_t clkid, int64_t step)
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
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    ts.tv_sec = (long)(sign * (step / NS_PER_SEC));
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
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
#endif

/**
 * Mark the system clock as synchronized to let the kernel synchronize
 */
#ifdef __linux__
static void sysclk_set_sync(void)
{
    clockid_t clkid = CLOCK_REALTIME;
    struct timex tx;
    (void *)memset(&tx, 0, sizeof(tx));
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    tx.modes = ADJ_STATUS | ADJ_MAXERROR;
    //tx.status = realtime_leap_bit;
    if (clock_adjtime(clkid, &tx) < 0)
        pr_err("failed to set clock status and maximum error\n");
}
#endif
#ifdef __QNX__
static void sysclk_set_sync(void)
{
    /* TODO */
}
#endif

/**
 * get rtc snapshot time
 *
 * @param[in] fd: rtc file descriptor
 * @param[in] rtc_freq: rtc frequency. Support value: 32000/32768
 * @param[out] snapshot: snapshot time
 *
 * @ return 0 on success, other return is failure
 */
/* coverity[HIS_metric_violation:SUPPRESS] */
static int32_t get_rtc_snapshot(int32_t fd, struct timespec *snapshot)
{
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = read(fd, snapshot, sizeof(struct timespec));
    if (ret < 0) {
        pr_err("read rtc snapshort time failed\n");
        return ret;
    }
    return 0;
}

static int32_t get_rtc_current_time(int32_t fd, struct timespec *current_time)
{
#ifdef __linux__
    clockid_t clkid;
#endif
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
#ifdef __linux__
    clkid = FD_TO_CLOCKID(fd);
    ret = clock_gettime(clkid, current_time);
#endif
#ifdef __QNX__
    ret = ioctl(fd, RTC_RD_TIMESPEC_TIME, current_time);
#endif
    if (ret < 0) {
        pr_err("read rtc current time failed\n");
        return ret;
    }
    return 0;
}

/**
 * open phc device
 *
 * @param[in] phc: phc name. Device name /dev/ptp0、/dev/ptp1
 *
 * @ return fd, less than 0 is failure
 */
static int32_t phc_open(const char *phc)
{
#ifdef __linux__
    clockid_t clkid;
#endif
    struct timespec ts;
    struct timex tx;
    int32_t fd;

    (void *)memset(&tx, 0, sizeof(tx));

    fd = open(phc, O_RDWR);
    if (fd < 0)
        return -1;

#ifdef __linux__
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    clkid = FD_TO_CLOCKID(fd);
    /* check if clkid is valid */
    if (clock_gettime(clkid, &ts)) {
        (void)close(fd);
        return HB_TSYNC_ERR_GET_PARAM;
    }
    if (clock_adjtime(clkid, &tx)) {
        (void)close(fd);
        return HB_TSYNC_ERR_SET_PARAM;
    }
#endif
#ifdef __QNX__
    if (ioctl(fd, PTP_CLOCK_GETTIME, &ts)) {
        (void)close(fd);
        return HB_TSYNC_ERR_GET_PARAM;
    }
    if (ioctl(fd, PTP_CLOCK_ADJTIME, &tx)) {
        (void)close(fd);
        return HB_TSYNC_ERR_SET_PARAM;
    }
#endif

    return fd;
}

/**
 * get clock frequency
 *
 * @param[in] clkid: A clock id which support phc and sys
 * @param[out] freq: The frequency offset in parts per billion (ppb)
 *
 * @ return 0 on success, other return is failure
 */
#ifdef __linux__
static int32_t clockadj_get_freq(clockid_t clkid, double *freq)
{
    double f = 0.0;
    struct timex tx;
    (void *)memset(&tx, 0, sizeof(tx));
    if (clock_adjtime(clkid, &tx) < 0) {
        return HB_TSYNC_ERR_SET_PARAM;
    } else {
        f = (double)(tx.freq) / 65.536;
        if (clkid == CLOCK_REALTIME && realtime_nominal_tick != 0 && tx.tick != 0)
            /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
            f += 1e3 * realtime_hz * (tx.tick - realtime_nominal_tick);
    }
    *freq = f;
    return 0;
}
#endif
#ifdef __QNX__
static int32_t clockadj_get_freq(clockid_t clkid, double *freq)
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
#endif

/**
 * get max frequency of clock
 *
 * @param[in] clkid: A clock id which support sys
 *
 * @return The maximum frequency adjustment in parts per billion (ppb)
 */
#ifdef __linux__
static int32_t clockadj_max_freq(clockid_t clkid)
{
    int32_t f = 0;
    struct timex tx;

    (void *)memset(&tx, 0, sizeof(tx));
    if (clock_adjtime(clkid, &tx) < 0)
        pr_err("Failed to read out the clock maximum adjustment\n");

    /* coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    f = tx.tolerance / 65.536;
    if (f == 0)
        f = 500000;

    /* The kernel allows the tick length to be adjusted up to 10%. But use
     * it only if the overall frequency of the clock can be adjusted
     * continuously with the tick and freq fields (i.e. hz <= 1000).
     */
    /* coverity[misra_c_2012_rule_10_7_violation:SUPPRESS] */
    if (clkid == CLOCK_REALTIME && (realtime_nominal_tick != 0 && 2 * f >=
            1000 * realtime_hz))
        f = (int32_t)(realtime_nominal_tick / 10 * 1000 * realtime_hz);

    return f;
}
#endif
#ifdef __QNX__
static int32_t clockadj_max_freq(clockid_t clkid)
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

/**
 * get phc clock max frequency
 *
 * @param[in] clkid: A clock id which support phc
 *
 * @ return The maximum frequency adjustment in parts per billion (ppb)
 */
static int32_t phc_max_adj(clockid_t clkid) {
    int32_t max;
    int32_t err;
    struct ptp_clock_caps caps;

    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
    /* coverity[misra_c_2012_rule_12_2_violation:SUPPRESS] */
    err = ioctl(CLOCKID_TO_FD(clkid), PTP_CLOCK_GETCAPS, &caps);
    if (err)
        return 0;

    max = caps.max_adj;

    /* coverity[misra_c_2012_rule_14_3_violation:SUPPRESS] */
    if (BITS_PER_LONG == (uint32_t)32 && max > MAX_PPB_32)
        max = (int32_t)MAX_PPB_32;

    return max;
}

static void clockcheck_set_freq(clockid_t clkid, double *freq) {
        double current_freq = *freq;
    int32_t max_freq = 0;

    if (clkid == CLOCK_REALTIME)
        max_freq = clockadj_max_freq(clkid);
    else
        max_freq = phc_max_adj(clkid);

    if (fabs(current_freq) > (double)max_freq) {
        if (current_freq > (double)0)
            *freq = (double)max_freq;
        if (current_freq < (double)0)
            *freq = (double)-max_freq;
    }
}

/**
 * clock init
 *
 * @param[in] clkid: A clock id which support in sys
 */
static void clockadj_init(clockid_t clkid) {
#ifdef _SC_CLK_TCK
    realtime_hz = sysconf(_SC_CLK_TCK);
    if (realtime_hz > 0) {
        realtime_nominal_tick = 
            (1000000 + realtime_hz / 2) / realtime_hz;
    }
#endif
}

/**
 * get phc snapshot source time
 *
 * @param[in] phcfd: phc file descriptor
 * @param[out] snapshot: timespec of snapshot
 *
 * @ return 0 on success, other return is failure
 */
/* coverity[HIS_metric_violation:SUPPRESS] */
static int32_t get_phc_snapshot(int32_t phcfd, struct timespec *snapshot)
{
    int32_t ret = 0;
    struct ptp_extts_event event = {0};
    struct ptp_extts_event last_event = {0};
    struct pollfd pfd = {0};
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    pfd.events = POLLIN | POLLPRI;
    pfd.fd = phcfd;
    int32_t cnt;
    while (1) {
        cnt = poll(&pfd, 1, 200);
        if (cnt < 0) {
            if (EINTR == errno)
                continue;
            else
                break;
        } else if (cnt == 0) {
            last_event = event;
            break;
        } else
        {
            //do nothing
        }

        /* coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] */
        ret = read(phcfd, &event, sizeof(event));
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        if (ret != sizeof(event)) {
            pr_err("Failed to get_phc_snapshot\n");
            return HB_TSYNC_ERR_GET_PARAM;
        }
        last_event = event;
    }

    snapshot->tv_sec = last_event.t.sec;
        snapshot->tv_nsec = (int64_t)last_event.t.nsec;
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
/* coverity[HIS_metric_violation:SUPPRESS] */
int32_t timesyncOpenClock(enum timesynClockID clock_id, timesyncClock *hb_clock)
{
    int32_t ret = 0;
    int32_t fd;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (clock_id) {
    case CLOCK_SYS_ID:
        hb_clock->type = CLOCK_SYS;
        clockadj_init(CLOCK_REALTIME);
        hb_clock->fd = 0;
        break;
    case CLOCK_PHC0_ID:
        hb_clock->type = CLOCK_PHC;
        fd = phc_open("/dev/ptp0");
        hb_clock->fd = fd;
        break;
    case CLOCK_PHC1_ID:
        hb_clock->type = CLOCK_PHC;
        fd = phc_open("/dev/ptp1");
        hb_clock->fd = fd;
        break;
#ifdef PCIE
    case CLOCK_PCIE0_ID:
    case CLOCK_PCIE1_ID:
        hb_clock->type = CLOCK_PCIE;
        hb_clock->fd = 2;
        break;
#endif
    case CLOCK_EXRTC_32000_ID:
    case CLOCK_EXRTC_32768_ID:
        if (clock_id == CLOCK_EXRTC_32000_ID)
            hb_clock->type = CLOCK_EXRTC_32000;
        else
            hb_clock->type = CLOCK_EXRTC_32768;
        fd = open("/dev/rtc0", O_RDWR);
        if (fd < 0) {
            pr_err("Open rtc failed, ret:%d\n", fd);
            return HB_TSYNC_ERR_OPEN_DEV;
        }
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_12_2_violation:SUPPRESS] */
        hb_clock->fd = fd;
        break;
    default:
        pr_err("Unsupport clock id(%d)\n", clock_id);
        hb_clock->fd = -1;
        ret = HB_TSYNC_ERR_UNSUPPORT_ID;
        break;
    }

    if (hb_clock->fd < 0) {
        pr_err("Open clock failed\n");
        ret = HB_TSYNC_ERR_OPEN_DEV;
    }
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t timesyncGetCurrentTime(const timesyncClock *hb_clock, struct timespec *ts)
{
#ifdef __linux__
    clockid_t clkid;
#endif
    int32_t ret = 0;

    if (NULL == hb_clock || NULL == ts)
    {
        pr_err("clock or timespec is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type) {
    case CLOCK_SYS:
        ret = clock_gettime(CLOCK_REALTIME, ts);
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
#ifdef __linux__
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        ret = clock_gettime(clkid, ts);
#endif
#ifdef __QNX__
        ret = ioctl(hb_clock->fd, PTP_CLOCK_GETTIME, ts);
#endif
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        hb_pcie_time_get_local(hb_clock->fd, ts);
        break;
#endif
    case CLOCK_EXRTC_32000:
        ret = get_rtc_current_time(hb_clock->fd, ts);
        break;
    case CLOCK_EXRTC_32768:
        ret = get_rtc_current_time(hb_clock->fd, ts);
        break;
    default:
        pr_err("Unsupport clock type (%d)\n", hb_clock->type);
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    }
    if (ret < 0)
        pr_err("Failed to get current time.\n");
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t timesyncSetCurrentTime(const timesyncClock *hb_clock, const struct timespec *ts)
{
    int32_t ret = 0;
#ifdef __linux__
    clockid_t clkid;
#endif

    if (NULL == hb_clock || NULL == ts)
    {
        pr_err("clock or timespec is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        ret = clock_settime(CLOCK_REALTIME, ts);
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
#ifdef __linux__
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        ret = clock_settime(clkid, ts);
#endif
#ifdef __QNX__
        ret = ioctl(hb_clock->fd, PTP_CLOCK_SETTIME, ts);
#endif
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        ret = hb_pcie_time_set_local(hb_clock->fd, (struct timespec *)ts);
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    default:
        pr_err("Unsupport clock type (%d)\n", hb_clock->type);
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    }

    if (ret < 0)
        pr_err("Failed to set current time.\n");
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncAdjClockTime(const timesyncClock *hb_clock, int64_t step)
{
    int32_t ret = 0;
    clockid_t clkid;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

#ifdef PCIE
    struct timespec source_time, pcie_time;

    pcie_time.tv_sec=0;
    pcie_time.tv_nsec=0;
    source_time.tv_sec= pcie_time.tv_sec+ step / 1000000000;
    source_time.tv_nsec = pcie_time.tv_nsec % 1000000000;
#endif
    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
        //coverity[misra_c_2012_directive_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.09_01
        ret = clockadj_step(CLOCK_REALTIME, step);
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
        ret = clockadj_step(clkid, step);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        ret = hb_pcie_time_sync(hb_clock->fd, &source_time, &pcie_time);
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
    default:
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    }

    if (ret < 0)
        pr_err("Failed to adjust clock\n");
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncSetClockFreq(const timesyncClock *hb_clock, double freq)
{
    int32_t ret = 0;
    clockid_t clkid;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        clockcheck_set_freq(CLOCK_REALTIME, &freq);
        ret = clockadj_set_freq(CLOCK_REALTIME, freq);
        //coverity[misra_c_2012_directive_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.09_01
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
        //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
		sysclk_set_sync();
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        clockcheck_set_freq(clkid, &freq);
        ret = clockadj_set_freq(clkid, freq);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
    {
        pr_err("Failed to set clock freq.\n");
        return ret;
    }
    return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncGetClockFreq(const timesyncClock *hb_clock, double *freq)
{
    int32_t ret = 0;
    clockid_t clkid;

    if (NULL == hb_clock || NULL == freq)
    {
        pr_err("clock or freq is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }
    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        ret = clockadj_get_freq(CLOCK_REALTIME, freq);
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        ret = clockadj_get_freq(clkid, freq);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        ret = 0;
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
        pr_err("Failed to get clock freq.\n");
    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncGetMaxClockFreq(const timesyncClock *hb_clock)
{
    int32_t f;
    clockid_t clkid;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        f = clockadj_max_freq(CLOCK_REALTIME);
        break;
    case CLOCK_PHC:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        clkid = FD_TO_CLOCKID(hb_clock->fd);
        f = phc_max_adj(clkid);
        break;
    case CLOCK_PCIE:
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
    default:
        f = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support get max freq of type(%d)\n", hb_clock->type);
        break;
    }

    /*if max freq is 0, return -1 for error notification*/
    return (f > 0)? f: -1;
}

/* coverity[HIS_metric_violation:SUPPRESS] */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncGetClockSnapshotTime(const timesyncClock *hb_clock, struct timespec *snapshot)
{
    int32_t ret = 0;

    if (NULL == hb_clock || NULL == snapshot)
    {
        pr_err("clock or timespec is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type) {
    case CLOCK_SYS:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d) to get snapshot time\n", hb_clock->type);
        break;
    case CLOCK_PHC: 
        //coverity[misra_c_2012_directive_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.08_01
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        ret = get_phc_snapshot(hb_clock->fd, snapshot);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        ret = hb_pcie_time_get_snapshot(hb_clock->fd, snapshot);
        break;
#endif
    case CLOCK_EXRTC_32000:
        ret = get_rtc_snapshot(hb_clock->fd, snapshot);
        break;
    case CLOCK_EXRTC_32768:
        ret = get_rtc_snapshot(hb_clock->fd, snapshot);
        break;
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
        pr_err("Failed to get snapshot clock\n");
    return ret;
}

/* coverity[HIS_metric_violation:SUPPRESS] */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncSetClockSnapshotSource(const timesyncClock *hb_clock, enum timesyncSnapshotSource pps_source) {
    int32_t ret = 0;

    if (NULL == hb_clock)
    {
        pr_err("Clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    if ((pps_source >= SNAPSHOT_SOURCE_RESERVED) || (pps_source < SNAPSHOT_SOURCE_RTC))
    {
        pr_err("Invalid pps source para %d!\n", pps_source);
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type) {
    case CLOCK_SYS:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d) to set snapshot source\n", hb_clock->type);
        break;
    case CLOCK_PHC:
        ret = phc_set_snapshot_source(hb_clock->fd, pps_source);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        ret = hb_pcie_time_set_pps_source(hb_clock->fd, pps_source);
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
        pr_err("Failed to set clock snapshot source\n");
    return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncClockGeneratePPS(const timesyncClock * hb_clock, int32_t enable)
{
    int32_t ret = 0;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
                pr_err("Not support clock type(%d) to generate pps\n", hb_clock->type);
        break;
    case CLOCK_PHC:
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
        ret = set_phc_pps(hb_clock->fd, enable);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        if(enable)
            ret = hb_pcie_time_pps_enable(hb_clock->fd);
        else
            ret = hb_pcie_time_pps_disable(hb_clock->fd);
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
        pr_err("Failed to generate pps\n");
    return ret;
}

/* coverity[HIS_metric_violation:SUPPRESS] */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncCloseClock(const timesyncClock *hb_clock)
{
    int32_t ret = 0;

    if (NULL == hb_clock)
    {
        pr_err("clock is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type) {
    case CLOCK_SYS:
        ret = 0;
        break;
    case CLOCK_PHC:
        ret = close(hb_clock->fd);
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] */
        /* coverity[misra_c_2012_rule_12_2_violation:SUPPRESS] */
        ret = close(hb_clock->fd);
        break;
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        pr_err("Not support clock type(%d)\n", hb_clock->type);
        break;
    }

    if (ret < 0)
        pr_err("Failed to close clock.\n");
    return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncGetClockCapability(const timesyncClock *hb_clock, timesynCapability *clock_cap)
{
    int32_t ret = 0;

    if (NULL == hb_clock || NULL == clock_cap)
    {
        pr_err("clock or timesynCapability is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    switch (hb_clock->type)
    {
    case CLOCK_SYS:
        clock_cap->get_current_time = true;
        clock_cap->set_current_time = true;
        clock_cap->adj_clock_time = true;
        clock_cap->set_clock_freq = true;
        clock_cap->get_clock_freq = true;
        clock_cap->get_max_clock_freq = true;
        clock_cap->set_clock_snapshot_source = false;
        clock_cap->generate_pps = false;
        clock_cap->get_snapshort_time = false;
        break;
    case CLOCK_PHC:
        clock_cap->get_current_time = true;
        clock_cap->set_current_time = true;
        clock_cap->adj_clock_time = true;
        clock_cap->set_clock_freq = true;
        clock_cap->get_clock_freq = true;
        clock_cap->get_max_clock_freq = true;
        clock_cap->set_clock_snapshot_source = true;
        clock_cap->generate_pps = true;
        clock_cap->get_snapshort_time = true;
        break;
#ifdef PCIE
    case CLOCK_PCIE:
        clock_cap->get_current_time = true;
        clock_cap->set_current_time = true;
        clock_cap->adj_clock_time = true;
        clock_cap->set_clock_freq = false;
        clock_cap->get_clock_freq = false;
        clock_cap->get_max_clock_freq = false;
        clock_cap->set_clock_snapshot_source = true;
        clock_cap->generate_pps = true;
        clock_cap->get_snapshort_time = true;
        break;
#endif
    case CLOCK_EXRTC_32000:
    case CLOCK_EXRTC_32768:
        clock_cap->get_current_time = true;
        clock_cap->set_current_time = false;
        clock_cap->adj_clock_time = false;
        clock_cap->set_clock_freq = false;
        clock_cap->get_clock_freq = false;
        clock_cap->get_max_clock_freq = false;
        clock_cap->set_clock_snapshot_source = false;
        clock_cap->generate_pps = false;
        clock_cap->get_snapshort_time = true;
        break;
    default:
        ret = HB_TSYNC_ERR_UNSUPPORT_TYPE;
        break;
    }
    if (ret < 0)
        pr_err("Failed to get clock capability\n");
    return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t timesyncOpenPPS(const char *path, timesyncPPS *hb_pps)
{
    pps_params_t params;
    int32_t ret = 0;
    struct timespec offset_assert = {0, 0};

    if (NULL == hb_pps || NULL == path)
    {
        pr_err("pps or path is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    pps_handle_t *handle = &hb_pps->handle;
    static int32_t avail_mode;

    /* Try to find the source by using the supplied "path" name */
    ret = open(path, O_RDWR);
    if (ret < 0)
    {
        pr_err("Faile to open(%s)\n", path);
        return HB_TSYNC_ERR_OPEN_DEV;
    }

    /* Open the PPS source (and check the file descriptor) */
    errno = 0;
    ret = time_pps_create(ret, handle);
    if (errno != 0) {
        pr_err("time_pps_create failed, errno:%d\n", errno);
    }

    if (ret < 0)
    {
        pr_err("Failed to exec time_pps_create.\n");
        return HB_TSYNC_ERR_OPEN_DEV;
    }

    /* Find out what features are supported */
    ret = time_pps_getcap(*handle, &avail_mode);
    if (ret < 0)
    {
        return HB_TSYNC_ERR_GET_CAP;
    }
    hb_pps->avail_mode = &avail_mode;

    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    if ((avail_mode & (int32_t)PPS_CAPTUREASSERT) == 0)
    {
        return HB_TSYNC_ERR_GET_CAP;
    }

    /* Capture assert timestamps */
    ret = time_pps_getparams(*handle, &params);
    if (ret < 0)
    {
        return HB_TSYNC_ERR_GET_PARAM;
    }
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    params.mode |= (int)PPS_CAPTUREASSERT;
    /* Override any previous offset if possible */
    /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
    if ((avail_mode & (int32_t)PPS_OFFSETASSERT) != 0)
    {
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        params.mode |= (int)PPS_OFFSETASSERT;
        params.assert_offset = offset_assert;
    }
    ret = time_pps_setparams(*handle, &params);
    if (ret < 0)
    {
        return HB_TSYNC_ERR_SET_PARAM;
    }
    return 0;
}

/* coverity[HIS_metric_violation:SUPPRESS] */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncFetchPPS(const timesyncPPS *hb_pps, pps_info_t *infobuf)
{
    struct timespec timeout;
    int32_t ret = 0;
    if (NULL == hb_pps || NULL == infobuf)
    {
        pr_err("pps or pps_info is NULL!\n");
        return HB_TSYNC_ERR_PTR_NULL;
    }

    pps_handle_t handle = hb_pps->handle;
    int32_t *avail_mode = hb_pps->avail_mode;
    /* create a zero-valued timeout */
    timeout.tv_sec = 1;
    timeout.tv_nsec = 200000000;

    while (1) {
        /* coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] */
        if (*avail_mode & (int32_t)PPS_CANWAIT) /* waits for the next event */ {
            errno = 0;	
            ret = time_pps_fetch(handle, (const int)PPS_TSFMT_TSPEC, infobuf, &timeout);
            if(errno != 0)
                pr_err("Failed to timesyncFetchPPS.\n");
        } else {
            (void)sleep(1);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
        //coverity[misra_c_2012_directive_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.08_01
            errno = 0;
            ret = time_pps_fetch(handle, (const int)PPS_TSFMT_TSPEC, infobuf, &timeout);
            if(errno != 0)
                pr_err("Failed to timesyncFetchPPS.\n");
        }
        if (ret < 0) {
            if (ret == -EINTR)
                continue;
            return HB_TSYNC_ERR_FETCH_PPS;
        }
        break;
    }
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t timesyncClosePPS(const timesyncPPS *hb_pps) {
    if (NULL == hb_pps)
    {
        pr_err("pps is NULL!\n");
        return -1;
    }

    return close(hb_pps->handle);
}
