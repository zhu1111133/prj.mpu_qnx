/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hb_apbtimer.h"

int apbtimer_fd = -1;
static char *apbtimer_dev = "/dev/counter0";

int main(int argc, char **argv)
{
    int ret;
    fd_set rfds;
    struct timeval tv;
    timerconfig_t config;
    struct __kernel_old_timeval timeval;

    if (access(apbtimer_dev, F_OK) == -1) {
        pr_err("Couldn't find %s device\n", apbtimer_dev);
        exit(-1);
    }

    apbtimer_fd = open(apbtimer_dev, O_RDONLY);
    if(apbtimer_fd == -1) {
        pr_err("Open %s device failed\n", apbtimer_dev);
        exit(-1);
    }

    /* start apbtimer */
    pr_info("Start apbtimer test\n");
    config.running_mode = 0;
    config.interrupt_mode = 1;
    config.timeval.tv_sec = 10;
    config.timeval.tv_usec = 0;
    ret = ioctl(apbtimer_fd, START_COUNTER, &config);
    if (ret) {
        pr_err("Failed to start apbtime\n");
        exit(ret);
    }
    
    ret = ioctl(apbtimer_fd, GET_ELAPSEDTIME, &timeval);
    if (ret) {
        pr_err("Failed to get elapsed time\n");
        exit(ret);
    }
    pr_info("Elapsed time: tv_sec=%ld tv_usec=%ld\n", timeval.tv_sec, timeval.tv_usec);

    ret = ioctl(apbtimer_fd, GET_REMAININGTIME, &timeval);
    if (ret) {
        pr_err("Failed to get remaining time\n");
        exit(ret);
    }
    pr_info("Remaining time: tv_sec=%ld tv_usec=%ld\n", timeval.tv_sec, timeval.tv_usec);

    FD_ZERO(&rfds);
    FD_SET(apbtimer_fd, &rfds);
    ret = select(apbtimer_fd + 1, &rfds, NULL, NULL, NULL);   /*wait for timeout */
    if (ret != 0 && ret != -1) {
        pr_info("Timed out waiting for the apbtimer\n");
    }

    /* Start and stop apbtimer */
    pr_info("Start and stop apbtimer test\n");
    ret = ioctl(apbtimer_fd, START_COUNTER, &config);
    if (ret) {
        pr_err("Failed to start apbtime\n");
        exit(ret);
    }

    ret = ioctl(apbtimer_fd, STOP_COUNTER, &config);
    if (ret) {
        pr_err("Failed to stop apbtime\n");
        exit(ret);
    }

    tv.tv_sec = 10;
    tv.tv_usec = 0;
    ret = select(apbtimer_fd + 1, &rfds, NULL, NULL, &tv);   /*wait for timeout */
    if (ret == 0) {
        pr_info("Not waiting for the apbtimer timeout, select timeout\n");
    }

    /* Start apbtimer and disable irq */
    pr_info("Start and disable irq apbtimer test\n");
    config.interrupt_mode = 0;
    ret = ioctl(apbtimer_fd, START_COUNTER, &config);
    if (ret) {
        pr_err("Failed to start apbtime\n");
        exit(ret);
    }

    tv.tv_sec = 10;
    tv.tv_usec = 0;
    ret = select(apbtimer_fd + 1, &rfds, NULL, NULL, &tv);   /*wait for timeout */
    if (ret == 0) {
        pr_info("Not waiting for the apbtimer timeout, select timeout\n");
    }

    close(apbtimer_fd);

    return 0;
}
