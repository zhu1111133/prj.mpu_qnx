/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "timesync_sample.h"

int is_running = 1;

void usage(char *progname) {
    (void)fprintf(stderr,
        "\nusage: %s [options]\n\n"
        "   -s      -s 0: do not sync system time, -s 1: sync system time\n"
        "   -S      set step threshold\n"
        "   -e      -e 1: adjust frequncy, -e 0: do not adjust frequncy\n"
        "   -l      set log level. default 11. range: ALOG[0-5] stdout[10-15]\n"
        "   -m      set max frequency\n"
        "   -G      gps timesync\n"
        "   -P      set pps source\n"
        "   -d      do not lock phc time\n"
        "   -D      do not lock sys time\n"
        "   -r      rtc timesync\n"
        "   -b      sync mcu stbm time to linux sys clock\n"
        "   -a      ap timesync\n"
        "   -p      set ptp id. -p 0: ptp0, -p 1: ptp1\n"
        "   -w      set max offset value(ns) for warning.default 1ms\n"
        "   -h      help message\n"
        "\n",
        progname);
}

void sigint_handler(int sig) {
    if (sig == SIGINT){
        is_running = 0;
    }
}

int main(int argc, char *argv[]) {
    int ret;
    int opt;
    char *optstring = (char *)"Ddbhram:l:S:w:s:e:p:P:G";
    uint8_t loglevel = 15;

    timesyncClock rtc_clock;

    struct timespec rtc_ts;
    struct timespec rtc_current_time;
    struct timespec rxtime;

    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
        case 'S':
            break;
        case 'r':
            break;
        case 'd':
            break;
        case 'b':
            break;
        case 'D':
            break;
        case 'a':
            break;
        case 'G':
            break;
        case 'P':
            break;
        case 's':
            break;
        case 'p':
            break;
        case 'e':
            break;
        case 'm':
            break;
        case 'w':
            break;
        case 'l':
            loglevel = atoi(optarg);
            if ((loglevel <= 5) || (loglevel >= 10 && loglevel <= 15))
                setenv(LOGLEVEL_ENV, optarg, 1);
            else
                pr_err("Invalid loglevel %d. Using default 11.\n", loglevel);
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        }
    }

    signal(SIGINT, sigint_handler);

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed\n");
        goto exit1;
    }
    pr_info("Open rtc clock  succeed\n");


    while (is_running) {
        pr_info("************************************************\n");
        clock_gettime(CLOCK_MONOTONIC, &rxtime);
        pr_info("System monotonic time: second = %ld, nanosecond = %ld\n",
                rxtime.tv_sec,
                rxtime.tv_nsec);
        usleep(200000);
        memset(&rtc_ts, 0, sizeof(rtc_ts));
        ret = timesyncGetClockSnapshotTime(&rtc_clock, &rtc_ts);
        if (ret < 0) {
            pr_err("Get rtc clock snapshot time failed\n");
            goto exit2;
        }
        pr_info("rtc snapshot: sec = %ld, nsec = %ld\n", rtc_ts.tv_sec, rtc_ts.tv_nsec);

        ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time);
        if (ret < 0) {
            pr_err("Get rtc clock current time failed\n");
            goto exit2;
        }

        pr_info("rtc: sec = %ld, nsec = %ld\n", rtc_current_time.tv_sec, rtc_current_time.tv_nsec);

    }

    timesyncCloseClock(&rtc_clock);
    return 0;
exit1:
    return -1;
exit2:
    timesyncCloseClock(&rtc_clock);
    return -1;
}
