/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "rtc-j6.h"

int rtc_fd = -1;
static char *rtc_dev = "/dev/rtc0";

int main(int argc, char **argv)
{
    int ret;
    struct rtc_time rtc_tm;
    struct rtc_binary_time rtc_bin_tm;
    struct timespec rtc_ts;

    if (access(rtc_dev, F_OK) == -1) {
        pr_err("Couldn't find %s device\n", rtc_dev);
        exit(-1);
    }

    rtc_fd = open(rtc_dev, O_RDONLY);
    if(rtc_fd == -1) {
        pr_err("Open %s device failed\n", rtc_dev);
        exit(-1);
    }

    /* Read rtc time */
    ret = ioctl(rtc_fd, RTC_RD_TIME, &rtc_tm);
    if (ret) {
        pr_err("Failed to read rtc time");
        exit(ret);
    }
    printf("RTC time: %d-%d-%d | W%d, %02d:%02d:%02d.\n",
			rtc_tm.tm_mday, rtc_tm.tm_mon + 1,
			rtc_tm.tm_year + 1900, rtc_tm.tm_wday,
			rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);

    /* Read bin Time */
    ret = ioctl(rtc_fd, RTC_RD_BINARY_TIME, &rtc_bin_tm);
    if (ret) {
        pr_err("Failed to read bin time");
        exit(ret);
    }
	printf("Bin time: %u-%u.\n",
			rtc_bin_tm.gesecond_value,
			rtc_bin_tm.ltsecond_value);

    ret = ioctl(rtc_fd, RTC_RD_TIMESPEC_TIME, &rtc_ts);
    if (ret) {
        pr_err("Failed to read bin time");
        exit(ret);
    }
	printf("Bin time: %lu-%lu.\n",
			rtc_ts.tv_sec,
			rtc_ts.tv_nsec);

    /* Write rtc time */
    ret = ioctl(rtc_fd, RTC_SET_TIME, &rtc_tm);
    if (ret) {
        pr_err("Failed to write rtc time");
        exit(ret);
    }

    /* Read snapshot Time */
    ret = ioctl(rtc_fd, RTC_RD_SNAPSHOT_TIME, &rtc_bin_tm);
    if (ret) {
        pr_err("Failed to read snapshot time");
        exit(ret);
    }
	printf("Snapshot time: %u-%u.\n",
			rtc_bin_tm.gesecond_value,
			rtc_bin_tm.ltsecond_value);

    ret = read(rtc_fd, &rtc_ts, sizeof(rtc_ts));
    if (ret < 0) {
        pr_err("Read rtc snapshort time failed\n");
        return ret;
    }
    printf("Snapshot time: %lu-%lu.\n",
           rtc_ts.tv_sec,
           rtc_ts.tv_nsec);

    /* Read the current alarm settings */
    ret = ioctl(rtc_fd, RTC_ALM_READ, &rtc_tm);
    if (ret) {
        pr_err("Failed to read rtc alarm");
        exit(ret);
    }
    printf("RTC current alarm time: %d-%d-%d | W%d, %02d:%02d:%02d.\n",
			rtc_tm.tm_mday, rtc_tm.tm_mon + 1,
			rtc_tm.tm_year + 1900, rtc_tm.tm_wday,
			rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);
    /* Read rtc time */
    ret = ioctl(rtc_fd, RTC_RD_TIME, &rtc_tm);
    if (ret) {
        pr_err("Failed to read rtc time");
        exit(ret);
    }
    /* Set the alarm to 10 sec in the future, and check for rollover */
    rtc_tm.tm_sec += 10;
    if (rtc_tm.tm_sec >= 60) {
        rtc_tm.tm_sec %= 60;
        rtc_tm.tm_min++;
    }
    if (rtc_tm.tm_min == 60) {
        rtc_tm.tm_min = 0;
        rtc_tm.tm_hour++;
    }
    if (rtc_tm.tm_hour == 24) {
        rtc_tm.tm_hour = 0;
    }
    printf("RTC set alarm time: %d-%d-%d | W%d, %02d:%02d:%02d.\n",
			rtc_tm.tm_mday, rtc_tm.tm_mon + 1,
			rtc_tm.tm_year + 1900, rtc_tm.tm_wday,
			rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);
    ret = ioctl(rtc_fd, RTC_ALM_SET, &rtc_tm);
    if (ret) {
        pr_err("Failed to set rtc alarm");
        exit(ret);
    }
    /* Read the current alarm settings */
    ret = ioctl(rtc_fd, RTC_ALM_READ, &rtc_tm);
    if (ret) {
        pr_err("Failed to read rtc alarm");
        exit(ret);
    }
    printf("RTC current alarm time: %d-%d-%d | W%d, %02d:%02d:%02d.\n",
			rtc_tm.tm_mday, rtc_tm.tm_mon + 1,
			rtc_tm.tm_year + 1900, rtc_tm.tm_wday,
			rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);

    close(rtc_fd);

    return 0;
}
