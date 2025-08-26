//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/iomsg.h>
#include <sys/platform.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

#include "WatchdogDevice.h"
#define MAXTIMEWATCHDOG INT32_MAX

#ifdef __aarch64__
#define RWTCSRA(base)   *(volatile uint32_t *)((base) + 0x4)
#define RWTCNT(base)    *(volatile uint32_t *)((base) + 0x0)
uintptr_t base = 0;
size_t len = 0x1000;
#endif

// TODO:  slogf functions shall be wrapped with simplified MACROs or functions.

// creation of new thread for watchdog timer
// @return int32_t        success state of thread creation
static int32_t createWatchdogThread();

// thread for simulation of watchdog timer
static void *executeWatchdogThread(void *arg);

// update current watchdog timer
static void updateWatchdogTimer(void);

// WatchdogDevice structure has the current state of watchdog device.
typedef struct
{
    uint8_t flgEnable;
    uint8_t flgTimeout;
    int32_t timeRunningCurrent;
    int32_t timeSetTimeout;
    int32_t timeLeftTimeout;
    uint8_t flgTimerRegion;
    const char *wdgName_p;
} WatchdogDevice;

WatchdogDevice watchdog1;

// time data from monotonic clock
struct timespec timeStart, timeCurrent;

int32_t initializeWatchdog(const char *f_wdgName_p)
{
    watchdog1.flgEnable = 0U;
    watchdog1.flgTimeout = 0U;
    watchdog1.timeRunningCurrent = MAXTIMEWATCHDOG;
    watchdog1.timeSetTimeout = MAXTIMEWATCHDOG;
    watchdog1.timeLeftTimeout = MAXTIMEWATCHDOG;
    watchdog1.flgTimerRegion = 0U;
    watchdog1.wdgName_p = f_wdgName_p;
#ifdef __aarch64__
    base = mmap_device_io(len, 0xe6020000);
    if (base == MAP_DEVICE_FAILED) {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,"wdtkick: failed to map watchdog timer registers");
        return EXIT_FAILURE;
    }
#endif
    createWatchdogThread();
    return EOK;
}

int32_t enableWatchdog()
{
    if (watchdog1.flgEnable == 1)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: watchdog is already enabled.", watchdog1.wdgName_p);
    }
    else
    {
        watchdog1.flgEnable = 1;
#ifdef __aarch64__
        RWTCSRA(base) |= 0x80;
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Device %s: watchdog is enabled successfully.", watchdog1.wdgName_p);
#endif
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: watchdog is enabled successfully.", watchdog1.wdgName_p);
    }
    return EOK;
}

int32_t disableWatchdog()
{
    if (watchdog1.flgEnable == 0U)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: watchdog is already disabled.", watchdog1.wdgName_p);
    }
    else
    {
        watchdog1.flgEnable = 0U;
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: watchdog is successfully disabled.", watchdog1.wdgName_p);
    }
    return EOK;
}

int32_t setTimeOutWatchdog(int32_t f_timeOutms)
{
    if (watchdog1.flgEnable == 0U)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: watchdog is disabled.", watchdog1.wdgName_p);
        return EPERM;
    }
    if (f_timeOutms < 0)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: Out of range is detected for \
              timeout settings for watchdog.",
              watchdog1.wdgName_p);
        return EINVAL;
    }
    else
    {
        watchdog1.timeSetTimeout = f_timeOutms;
        watchdog1.timeRunningCurrent = f_timeOutms;
        watchdog1.timeLeftTimeout = f_timeOutms;
        watchdog1.flgTimeout = 0U;
        watchdog1.flgTimerRegion = 0U;
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: Timeout for watchdog is set to %d successfully.", watchdog1.wdgName_p, f_timeOutms);
        return EOK;
    }
}

int32_t getTimeOutWatchdog(int32_t *f_returnTimeOutms)
{
    *f_returnTimeOutms = watchdog1.timeSetTimeout;

    if (watchdog1.flgEnable == 0U)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: watchdog is disabled.", watchdog1.wdgName_p);
    }
    else
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: timeout = %d ms", watchdog1.wdgName_p, *f_returnTimeOutms);
    }
    return EOK;
}

int32_t getTimeLeftWatchdog(int32_t *f_returnTimeLeftms)
{
    *f_returnTimeLeftms = watchdog1.timeLeftTimeout;

    if (watchdog1.flgEnable == 0U)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: watchdog is disabled.", watchdog1.wdgName_p);
        return EPERM;
    }
    else
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: timeleft for watchdog = %d ms", watchdog1.wdgName_p, *f_returnTimeLeftms);
        return EOK;
    }
}

int32_t keepAliveWatchdog()
{
    if (watchdog1.flgEnable == 0U)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Virtual Device %s: watchdog is disabled.", watchdog1.wdgName_p);
        return EPERM;
    }
    else
    {
        watchdog1.timeRunningCurrent = watchdog1.timeSetTimeout;
        watchdog1.timeLeftTimeout = watchdog1.timeSetTimeout;
        watchdog1.flgTimerRegion = 0;
#ifdef __aarch64__
 		RWTCNT(base) = 0x5a5aFF00;
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Physical Virtual Device %s: Keep alive for watchdog", watchdog1.wdgName_p);
#else

        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: Keep alive for watchdog", watchdog1.wdgName_p);
#endif
        return EOK;
    }
}

static int32_t createWatchdogThread()
{
    pthread_attr_t pattr;
    struct sched_param param;

    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1)
    {
        perror("ThreadCtl");
        return (!EOK);
    }

    pthread_attr_init(&pattr);
    pthread_attr_setschedpolicy(&pattr, SCHED_RR);
    // TODO:  Priority is to be revised based on VRTE loading
    param.sched_priority = 10;
    pthread_attr_setschedparam(&pattr, &param);
    pthread_attr_setinheritsched(&pattr, PTHREAD_EXPLICIT_SCHED);

    if (pthread_create(NULL, &pattr, (void *)executeWatchdogThread, NULL) != EOK)
    {
        perror("pthread_create() failed");
        return (-1);
    }

    return (EOK);
}

static void *executeWatchdogThread(void *arg)
{
    (void)arg;
    slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Watchdog Virtual Device %s: Watchdog timer thread is created.", watchdog1.wdgName_p);

    while (1)
    {
        if ((watchdog1.flgEnable == 1U) && (watchdog1.flgTimeout == 0U))
        {
            updateWatchdogTimer();
        }

        if (watchdog1.timeRunningCurrent > 10)
        {
            // 5 ms delay
            usleep(5000);
        }
        else
        {
            // 0.5 ms delay
            usleep(500);
        }
    }
    return NULL;
}

static void updateWatchdogTimer()
{
    uint8_t flgClockTimerError = 0U;

    // detect start time when watchdog starts
    if ((watchdog1.timeSetTimeout == watchdog1.timeRunningCurrent) && (watchdog1.flgTimerRegion == 0))
    {
        watchdog1.flgTimerRegion = 1U;

        if (clock_gettime(CLOCK_MONOTONIC, &timeStart) == 0)
        {
            int64_t timeTempMilliSec;
            // calculate start time in ms
            timeTempMilliSec = ((timeStart.tv_sec * 1000) + (timeStart.tv_nsec / 1000000));
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
                  "Watchdog Virtual Device %s: watchdog timer started with %d at %ld ms",
                  watchdog1.wdgName_p, watchdog1.timeRunningCurrent, timeTempMilliSec);
        }
        else
        {
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "Watchdog Virtual Device  %s: clock time error", watchdog1.wdgName_p);
            flgClockTimerError = 1U;
        }
    }
    // log message for 50 % of watchdog timeout
    else if ((watchdog1.timeRunningCurrent <= (watchdog1.timeSetTimeout / 2)) && (watchdog1.flgTimerRegion == 1))
    {
        watchdog1.flgTimerRegion = 2;
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Virtual Device %s: 50 %% of watchdog timer (%d) has elapsed.", watchdog1.wdgName_p, watchdog1.timeRunningCurrent);
    }

    // get current time
    if (clock_gettime(CLOCK_MONOTONIC, &timeCurrent) != 0)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "Watchdog Virtual Device %s: clock time error", watchdog1.wdgName_p);
        flgClockTimerError = 1U;
    }

    // if monotonic clock works, calculate watchdog timer.  Otherwise reset watchdog timer.
    if (flgClockTimerError == 0U)
    {
        int64_t timeDiffMilliSec;
        int32_t timeDiffMilliSecLimd, timeTemp;

        // Calculate the time difference between current time and start time (in ms)
        timeDiffMilliSec = (((timeCurrent.tv_sec - timeStart.tv_sec) * 1000) +
                            ((timeCurrent.tv_nsec - timeStart.tv_nsec) / 1000000));
        timeDiffMilliSecLimd = (int32_t)(timeDiffMilliSec > INT32_MAX ? INT32_MAX : timeDiffMilliSec < 0 ? 0
                                                                                                         : timeDiffMilliSec);

        timeTemp = (watchdog1.timeSetTimeout - timeDiffMilliSecLimd);
        watchdog1.timeRunningCurrent = (timeTemp < 0 ? 0 : timeTemp);

        // check if watchdog timer expires
        if (watchdog1.timeRunningCurrent == 0)
        {
            watchdog1.flgTimeout = 1;
            watchdog1.timeLeftTimeout = 0;
            watchdog1.flgTimerRegion = 0;

            int64_t timeTempMilliSec, timeExecMilliSec;
            // calculate end time in ms
            timeTempMilliSec = ((timeCurrent.tv_sec * 1000) + (timeCurrent.tv_nsec / 1000000));
            // calculate watchdog execution time in ms
            timeExecMilliSec = (((timeCurrent.tv_sec - timeStart.tv_sec) * 1000) +
                                ((timeCurrent.tv_nsec - timeStart.tv_nsec) / 1000000));
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
                  "Watchdog Virtual Device %s: watchdog expired at %ld ms with watchdog duration = %ld ms.",
                  watchdog1.wdgName_p, timeTempMilliSec, timeExecMilliSec);
        }
    }
    else
    {
        watchdog1.timeRunningCurrent = watchdog1.timeSetTimeout;
    }

    watchdog1.timeLeftTimeout = watchdog1.timeRunningCurrent;
}
