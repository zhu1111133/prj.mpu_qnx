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
#include "hobot_clock_hal.h"

int main(void)
{
    timesyncClock rtc_clock;
    uint32_t rtc_cur_ms = 0;
    struct timespec rtc_current_time;
    int ret;

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    printf("PPS open clock id %d type %d fd %d ret %d\n", CLOCK_EXRTC_32768_ID, rtc_clock.type, rtc_clock.fd, ret);

    while(1)
    {
        ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time);
        rtc_cur_ms = rtc_current_time.tv_sec * 1000 + (rtc_current_time.tv_nsec + 999999) / 1000000;
        printf("PPS rtc cur %u ms ret %d\n", rtc_cur_ms, ret);
        usleep(100000);
    }

    return 0;
}