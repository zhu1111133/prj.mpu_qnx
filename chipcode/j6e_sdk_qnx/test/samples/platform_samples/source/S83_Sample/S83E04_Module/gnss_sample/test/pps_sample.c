#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>
#include <string.h>
#include <logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <pthread.h>
#include <errno.h>
#include "hobot_clock_hal.h"
// #include "hb_ipcf_hal.h"
// #include "ipcf_hal_errno.h"

#define MAX_PPS_PATH 60
#define PPS_NAME "pps_sync1"

static bool is_running = true; // temporarily set to true

/*find pps path with pps name*/
int find_pps_path(char *pps_path, const char *pps_find_name) {
    int fd;
    int ret;
    char current_pps_name[MAX_PPS_PATH];

    if ((pps_path == NULL) || (pps_find_name == NULL)) {
        return -EINVAL;
    }

    for (int i = 0; i < 5; i++) {
        memset(current_pps_name, 0, sizeof(current_pps_name));
        memset(pps_path, 0, MAX_PPS_PATH);

        snprintf(pps_path, MAX_PPS_PATH, "/sys/class/pps/pps%d/name", i);

        fd = open(pps_path, O_RDONLY);
        if (fd < 0) {
            printf("open pps_path failed\n");
            return -1;
        }

        ret = read(fd, current_pps_name, sizeof(current_pps_name));
        if (ret < 0) {
            close(fd);
            printf("read pps_name error\n");
            return -1;
        }

        if (strstr(current_pps_name, pps_find_name) != NULL) {
            snprintf(pps_path, MAX_PPS_PATH, "/dev/pps%d", i);
            close(fd);
            return 0;
        }

        close(fd);
    }

    close(fd);
    return -1;
}

static __inline int time_pps_fetch(pps_handle_t handle, const int tsformat, \
                                   pps_info_t *ppsinfobuf,\
                                   const struct timespec *timeout)
{
    int ret;
    struct pps_fdata __fdata = {};

    if (tsformat != PPS_TSFMT_TSPEC) {
        errno = EINVAL;
        return -1;
    }

    if (timeout) {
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

uint32_t TIME_GET(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + (ts.tv_nsec + 999999) / 1000000);
}

uint32_t TIME_GET_REAL(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + (ts.tv_nsec + 999999) / 1000000);
}

void *pps_thread(void*)
{
    char pps_path[MAX_PPS_PATH] = {0};
    int ret;
    timesyncPPS hb_pps;
    pps_info_t infobuf;
    uint32_t time_pps_now_ms = 0;
    uint32_t time_pps_last_ms = 0;
    struct timespec timeout;

    /* find pps path */
    ret = find_pps_path(pps_path, PPS_NAME);
    if (ret < 0)
    {
        printf("Find pps path failed\n");
        exit(1);
    }
    printf("Find pps path:%s succeed\n", pps_path);

    /* open pps device */
    ret = timesyncOpenPPS(pps_path, &hb_pps);
    if (ret < 0)
    {
        printf("Open pps %s failed\n", pps_path);
        exit(1);
    }
    printf("Open pps:%s succeed\n", pps_path);

    /* temporarily set timeout to 105ms, you can change according to your need */
    timeout.tv_sec = 0;
    timeout.tv_nsec = 105000000;

    while (is_running)
    {
        printf("************************************************\n");
        time_pps_last_ms = infobuf.assert_timestamp.tv_sec * 1000 + (infobuf.assert_timestamp.tv_nsec + 999999) / 1000000;
        printf("PPS before, time monotonic %u realtime %u\n", TIME_GET(), TIME_GET_REAL());
        /* wait for pps timepulse interrupt */
        ret = time_pps_fetch(hb_pps.handle, PPS_TSFMT_TSPEC, &infobuf, &timeout);
        if (ret < 0)
        {
            /* maybe reach timeout or something wrong happens */
            printf("Fetch pps info failed\n");
            exit(1);
        }

        /* pps timepulse interrupt triggered, do something */
        {
            printf("PPS received, time monotonic %u realtime %u\n", TIME_GET(), TIME_GET_REAL());
            time_pps_now_ms = infobuf.assert_timestamp.tv_sec * 1000 + (infobuf.assert_timestamp.tv_nsec + 999999) / 1000000;
            printf("PPS fetch infobuf time: second = %ld, nanosecond = %ld, millisecond = %u, gap %u ms\n",
                    infobuf.assert_timestamp.tv_sec,
                    infobuf.assert_timestamp.tv_nsec,
                    time_pps_now_ms,
                    (time_pps_now_ms - time_pps_last_ms));
        }
    }

    timesyncClosePPS(&hb_pps);
    return NULL;
}

int main(void)
{
    int ret, pps_source = 2 /* PPS1 source */;
    uint32_t rtc_cur_ms = 0, rtc_pps_ms = 0;
    struct timespec rtc_pps_trigger_time_ms;
    struct timespec rtc_current_time_ms;
    timesyncClock rtc_clock;
    // pthread_t pps_worker;

    /* First method to get pps trigger time */
    /* Pay attention that this method will make thread sleep to wait the PPS signal interrupt
    ret = pthread_create(&pps_worker, NULL, pps_thread, NULL);
	if (ret)
    {
		printf("failed to create pps worker thread: %s\n", strerror(ret));
		return -1;
	}
    */

    /* Second method to get pps trigger time */
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0)
    {
        printf("Open rtc clock failed. ret = %d\n", ret);
        goto exit;
    }

    /* This function will 100% return -1 cause the behavior, that rtc clock is set as the pps1 trigger timing source, is configured in R core */
    /* The belonging function call is just a remind */
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)pps_source);
    if (ret < 0)
    {
        // must go into there
    }

    while (is_running)
    {
        printf("************************************************\n");
        memset(&rtc_current_time_ms, 0, sizeof(rtc_current_time_ms));
        memset(&rtc_pps_trigger_time_ms, 0, sizeof(rtc_pps_trigger_time_ms));

        /* Get RTC current time for reference */
        ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time_ms);
        if (ret < 0)
        {
            pr_err("Get rtc clock current time failed\n");
            goto exit;
        }
        rtc_cur_ms = rtc_current_time_ms.tv_sec * 1000 + (rtc_current_time_ms.tv_nsec + 999999) / 1000000;
        printf("rtc current time %u ms\n", rtc_cur_ms);

        /* Get RTC snapshot time, which is the time last pps triggered */
        ret = timesyncGetClockSnapshotTime(&rtc_clock, &rtc_pps_trigger_time_ms);
        if (ret < 0)
        {
            pr_err("Get rtc clock snapshot time failed\n");
            goto exit;
        }
        rtc_pps_ms = rtc_pps_trigger_time_ms.tv_sec * 1000 + (rtc_pps_trigger_time_ms.tv_nsec + 999999) / 1000000;
        printf("rtc pps trigger time %u ms\n", rtc_pps_ms);
        usleep(50000);
    }

    timesyncCloseClock(&rtc_clock);
    return 0;

exit:
    timesyncCloseClock(&rtc_clock);
    return -1;
}