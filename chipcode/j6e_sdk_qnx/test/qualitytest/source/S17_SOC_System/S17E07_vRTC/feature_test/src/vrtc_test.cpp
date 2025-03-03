/*
 *Copyright:Horizon Robotic
 *@Date:2023/11/30
 *@Author:shujing.wang
 *@Description: test vRTC
 */

#include <gtest/gtest.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <time.h>
#include <sys/syscall.h>
#include <sys/ioctl.h>
#include <linux/rtc.h>
#include <getopt.h>
#include <stdbool.h>
#include <errno.h>
#include <signal.h>

#define RTC_TM_SNAPSHOT_READ _IOW('p', 0x1f, struct rtc_wkalrm)
#define TAG "RTC"
#define SECONDS_OF_YEAR 365 * 24 * 60 * 60UL
#define SECONDS_OF_DAY 24 * 60 * 60UL

#define CLOCKFD 3
#define FD_TO_CLOCKID(fd) ((clockid_t)((((unsigned int)~fd) << 3) | CLOCKFD))
#define CLOCKID_TO_FD(clk) ((unsigned int)~((clk) >> 3))

namespace Vrtc_test
{
    class VrtcTestFunc : public testing::Test
    {
    protected:
        VrtcTestFunc()
        {
            printf("Setup Vrtc test case\r\n");
        }
        ~VrtcTestFunc()
        {
            printf("Tear down Vrtc test case\r\n");
        }
    };
    int rtc_fd;
    int hrtc_fd;
    int ret;
    struct tm rtc_set_time = {0};
    struct tm rtc_read_time = {0};
    struct tm tmp_time = {0};
    struct tm rtc_set_alarm = {0};
    struct tm rtc_read_alarm = {0};
    struct tm cur_time = {0};
    struct rtc_time alarm_time_set, alarm_time_read;
    struct rtc_wkalrm wkalrm_set, wkalrm_read;
    int timeoffset = 0;
    volatile sig_atomic_t alarm_triggered = 0;

    static void rtc_signal_handler(int signum)
    {
        printf("Alarm signal received.\n");
    }

    void timespec_to_tm(struct timespec ts, struct tm *tm_result)
    {
        time_t t = ts.tv_sec;
        *tm_result = *localtime(&t);
        tm_result->tm_hour -= 8;
    }

    int open_rtc_dev(void)
    {
        rtc_fd = open("/dev/rtc0", O_RDWR);
        hrtc_fd = open("/dev/hrtc0", O_RDWR);
        if (rtc_fd == -1)
        {
            printf("Failed to open /dev/rtc0, result=%d\n", rtc_fd);
            return -1;
        }
        if (hrtc_fd == -1)
        {
            printf("Failed to open /dev/hrtc0, result=%d\n", rtc_fd);
            return -1;
        }
        printf("open rtc dev success\n");
        return 0;
    }

    void close_rtc_dev(void)
    {
        close(rtc_fd);
        close(hrtc_fd);
    }

    int open_aie(void)
    {
        ret = ioctl(rtc_fd, RTC_IRQP_SET, 1);
        if (ret == -1)
        {
            printf("Failed to irq period, result=%d\n", rtc_fd);
            return -1;
        }
        ret = ioctl(rtc_fd, RTC_AIE_ON, 0);
        if (ret == -1)
        {
            printf("Failed to open irq, result=%d\n", rtc_fd);
            return -1;
        }
        return 0;
    }

    int close_aie(void)
    {
        ret = ioctl(rtc_fd, RTC_AIE_OFF, 0);
        if (ret == -1)
        {
            printf("Failed to close irq, result=%d\n", rtc_fd);
            return -1;
        }
        return 0;
    }

    void print_time(struct tm readtime)
    {
        printf("read time is %d-%d-%d, %02d-%02d-%02d \r\n",
               readtime.tm_sec, readtime.tm_min, readtime.tm_hour,
               readtime.tm_mday, readtime.tm_mon + 1, readtime.tm_year + 1900);
    }

    void print_alarm_time(struct rtc_time readalarm)
    {
        printf("alarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
               readalarm.tm_sec, readalarm.tm_min, readalarm.tm_hour,
               readalarm.tm_mday, readalarm.tm_mon + 1, readalarm.tm_year + 1900);
    }

    int read_rtc_time_posix(void)
    {
        clockid_t clkid;
        struct timespec ts;
        clkid = FD_TO_CLOCKID(hrtc_fd);
        if (clock_gettime(clkid, &ts))
        {
            close(hrtc_fd);
            return -1;
        }
        printf("time = %ld:%ld\n", ts.tv_sec, ts.tv_nsec);
        timespec_to_tm(ts, &rtc_read_time);
        print_time(rtc_read_time);

        read(hrtc_fd, &ts, sizeof(struct timespec));
        printf("time = %ld:%ld\n", ts.tv_sec, ts.tv_nsec);
        timespec_to_tm(ts, &rtc_read_time);
        print_time(rtc_read_time);
        return 0;
    }

    int read_rtc_time(void)
    {
        int ret = 0;
        ret = ioctl(rtc_fd, RTC_RD_TIME, &rtc_read_time);
        if (ret != 0)
        {
            printf("Failed to read time, error=%s\n", strerror(errno));
            return ret;
        }
        print_time(rtc_read_time);
        return ret;
    }

    int read_alarm_time(void)
    {
        int ret = 0;
        ret = ioctl(rtc_fd, RTC_ALM_READ, &alarm_time_read);
        if (ret == -1)
        {
            printf("Failed to read alarm time, error=%s\r\n", strerror(errno));
            return ret;
        }
        printf("read alarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
               alarm_time_read.tm_sec, alarm_time_read.tm_min, alarm_time_read.tm_hour,
               alarm_time_read.tm_year + 1900, alarm_time_read.tm_mon + 1, alarm_time_read.tm_mday);
        return ret;
    }

    int compare_alarm_time(struct rtc_time time1, struct rtc_time time2)
    {
        if (time1.tm_sec != time2.tm_sec)
        {
            return 1;
        }
        if (time1.tm_min != time2.tm_min)
        {
            return 1;
        }
        if (time1.tm_hour != time2.tm_hour)
        {
            return 1;
        }
        if (time1.tm_mday != time2.tm_mday)
        {
            return 1;
        }
        if (time1.tm_mon != time2.tm_mon)
        {
            return 1;
        }
        if (time1.tm_year != time2.tm_year)
        {
            return 1;
        }
        return 0;
    }

    int clear_alarm(void)
    {
        alarm_time_set.tm_sec = 0;
        alarm_time_set.tm_min = 0;
        alarm_time_set.tm_hour = 0;
        alarm_time_set.tm_mday = 0;
        alarm_time_set.tm_mon = 0;
        alarm_time_set.tm_year = 70;
        alarm_time_set.tm_wday = 0;
        alarm_time_set.tm_yday = 0;
        alarm_time_set.tm_isdst = -1;

        if (ioctl(rtc_fd, RTC_ALM_SET, &alarm_time_set) == -1)
        {
            printf("Failed to set RTC alarm\n");
            close(rtc_fd);
            return 1;
        }
        return 0;
    }

    int set_alarm_time(int32_t seconds)
    {
        EXPECT_EQ(read_rtc_time_posix(), 0);

        long days = seconds / (24 * 3600);
        seconds %= (24 * 3600);
        long hours = seconds / 3600;
        seconds %= 3600;
        long minutes = seconds / 60;
        long sec = seconds % 60;
        
        // 增加秒数
        rtc_read_time.tm_sec += sec;
        if (rtc_read_time.tm_sec >= 60) {
            rtc_read_time.tm_sec -= 60;
            minutes++;
        }
        alarm_time_set.tm_sec = rtc_read_time.tm_sec;

        rtc_read_time.tm_min += minutes;
        if (rtc_read_time.tm_min >= 60) {
            rtc_read_time.tm_min -= 60;
            hours++;
        }
        alarm_time_set.tm_min = rtc_read_time.tm_min;

        rtc_read_time.tm_hour += hours;
        if (rtc_read_time.tm_hour >= 24) {
            rtc_read_time.tm_hour -= 24;
            days++;
        }
        alarm_time_set.tm_hour = rtc_read_time.tm_hour;
        alarm_time_set.tm_mday = rtc_read_time.tm_mday + days;
        alarm_time_set.tm_mon = rtc_read_time.tm_mon;
        alarm_time_set.tm_year = rtc_read_time.tm_year;
        alarm_time_set.tm_wday = rtc_read_time.tm_wday;
        alarm_time_set.tm_yday = rtc_read_time.tm_yday;


        // printf("set alarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
        //        alarm_time_set.tm_sec, alarm_time_set.tm_min, alarm_time_set.tm_hour,
        //        alarm_time_set.tm_year + 1900, alarm_time_set.tm_mon + 1, alarm_time_set.tm_mday);
        if (ioctl(rtc_fd, RTC_ALM_SET, &alarm_time_set) == -1)
        {
            printf("Failed to set RTC alarm\n");
            close(rtc_fd);
            return 1;
        }
        printf("RTC alarm set successfully\n");
        printf("set alarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
               alarm_time_set.tm_sec, alarm_time_set.tm_min, alarm_time_set.tm_hour,
               alarm_time_set.tm_year + 1900, alarm_time_set.tm_mon + 1, alarm_time_set.tm_mday);
        return 0;
    }


    int set_wkalm_alarm_time(int32_t seconds)
    {
        EXPECT_EQ(read_rtc_time_posix(), 0);
        long days = seconds / (24 * 3600);
        seconds %= (24 * 3600);
        long hours = seconds / 3600;
        seconds %= 3600;
        long minutes = seconds / 60;
        long sec = seconds % 60;
        
        // 增加秒数
        wkalrm_set.time.tm_sec += sec;
        if (rtc_read_time.tm_sec >= 60) {
            rtc_read_time.tm_sec -= 60;
            minutes++;
        }
        wkalrm_set.time.tm_sec = rtc_read_time.tm_sec;

        rtc_read_time.tm_min += minutes;
        if (rtc_read_time.tm_min >= 60) {
            rtc_read_time.tm_min -= 60;
            hours++;
        }
        wkalrm_set.time.tm_min = rtc_read_time.tm_min;

        rtc_read_time.tm_hour += hours;
        if (rtc_read_time.tm_hour >= 24) {
            rtc_read_time.tm_hour -= 24;
            days++;
        }
        wkalrm_set.time.tm_hour = rtc_read_time.tm_hour;
        wkalrm_set.time.tm_mday = rtc_read_time.tm_mday + days;
        wkalrm_set.time.tm_mon = rtc_read_time.tm_mon;
        wkalrm_set.time.tm_year = rtc_read_time.tm_year;
        wkalrm_set.time.tm_wday = rtc_read_time.tm_wday;
        wkalrm_set.time.tm_yday = rtc_read_time.tm_yday;
        wkalrm_set.enabled = 1;

        printf("set wkalarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
               rtc_read_time.tm_sec, rtc_read_time.tm_min, rtc_read_time.tm_hour,
               rtc_read_time.tm_year + 1900, rtc_read_time.tm_mon + 1, rtc_read_time.tm_mday);

        if (ioctl(rtc_fd, RTC_WKALM_SET, &wkalrm_set) == -1)
        {
            printf("Failed to set wk alarm\n");
            close(rtc_fd);
            return 1;
        }
        printf("RTC wkalarm set successfully\n");
        printf("set wkalarm time is %d-%d-%d, %02d-%02d-%02d \r\n",
               wkalrm_set.time.tm_sec, wkalrm_set.time.tm_min, wkalrm_set.time.tm_hour,
               wkalrm_set.time.tm_year + 1900, wkalrm_set.time.tm_mon + 1, wkalrm_set.time.tm_mday);
        return 0;
    }

    TEST_F(VrtcTestFunc, test_read_rtc_time)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_rtc_time(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_read_rtc_time_posix)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_rtc_time_posix(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_1s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_alarm_time(), 0);
        EXPECT_EQ(set_alarm_time(1), 0);
        EXPECT_EQ(read_alarm_time(), 0);
        EXPECT_EQ(open_aie(), 0);
        EXPECT_EQ(compare_alarm_time(alarm_time_set, alarm_time_read), 0);
        sleep(2); 
        EXPECT_EQ(close_aie(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_close_aie)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(close_aie(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        struct sigaction sa;
        sa.sa_handler = rtc_signal_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;
        if (sigaction(SIGALRM, &sa, NULL) == -1)
        {
            perror("Failed to set signal handler for SIGALRM");
        }

        EXPECT_EQ(set_alarm_time(5), 0);
        EXPECT_EQ(open_aie(), 0);
        while (!alarm_triggered)
        {
            sleep(1);
        }
        unsigned long buf;
        read (rtc_fd, &buf, sizeof(buf));
        printf("rtc alarm triggered\r\n");
        EXPECT_EQ(close_aie(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_wk)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        
        struct sigaction sa;
        sa.sa_handler = rtc_signal_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;
        if (sigaction(SIGALRM, &sa, NULL) == -1)
        {
            perror("Failed to set signal handler for SIGALRM");
        }

        EXPECT_EQ(set_alarm_time(5), 0);
        EXPECT_EQ(open_aie(), 0);
        while (1)
        {
            pause();
        }
        printf("rtc alarm triggered\r\n");
        EXPECT_EQ(close_aie(), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_near_one_day)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_alarm_time(),0);
        EXPECT_EQ(set_alarm_time(86399),0);
        EXPECT_EQ(read_alarm_time(),0);
        EXPECT_EQ(open_aie(), 0);
        sleep(60);
        EXPECT_EQ(compare_alarm_time(alarm_time_set, alarm_time_read),0);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_one_day)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(open_aie(), 0);
        EXPECT_EQ(read_alarm_time(),0);
        EXPECT_EQ(set_alarm_time(86400),0);
        EXPECT_EQ(read_alarm_time(),0);
        sleep(60);
        EXPECT_EQ(compare_alarm_time(alarm_time_set, alarm_time_read),0);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_wake_alarm_one_day)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(open_aie(), 0);
        EXPECT_EQ(read_alarm_time(),0);
        EXPECT_EQ(set_wkalm_alarm_time(86400),0);
        EXPECT_EQ(read_alarm_time(),0);
        sleep(60);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_early_than_rtc)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(-10), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_equal_rtc)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(open_aie(), 0);
        for (int i = 0; i < 1000; i++)
        {
            EXPECT_EQ(set_alarm_time(1), 0);
            sleep(1);
        }
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_disable_irq_10s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        close_aie();
        EXPECT_EQ(set_alarm_time(10), 0);
        close_aie();
        sleep(12);
        close_rtc_dev();
    }


    TEST_F(VrtcTestFunc, test_set_alarm_10s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(-10), 0);
        EXPECT_EQ(open_aie(), 0);
        sleep(10);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_30s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(30), 0);
        EXPECT_EQ(open_aie(), 0);
        sleep(30);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_20s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(20), 0);
        EXPECT_EQ(open_aie(), 0);
        sleep(20);
        close_aie();
        close_rtc_dev();
    }


    TEST_F(VrtcTestFunc, test_set_alarm_60s)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(60), 0);
        sleep(60);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_and_read_alarm_1000_times)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(60), 0);
        EXPECT_EQ(open_aie(), 0);
        for (int i = 0; i < 1000; i++)
        {
            EXPECT_EQ(read_alarm_time(),0);
            usleep(1000);
        }
        sleep(60);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_read_alarm_after_alarm_tigger)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(1), 0);
        EXPECT_EQ(open_aie(), 0);
        sleep(2);
        EXPECT_EQ(read_alarm_time(),0);
        close_aie();
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_loop_set_alarm_trigger_alarm)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(open_aie(), 0);
        EXPECT_EQ(set_alarm_time(20), 0);
        for (int i = 0; i < 10; i++)
        {
            EXPECT_EQ(read_alarm_time(),0);
            sleep(20);
        }
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_read_alram)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_alarm_time(),0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_early_than_rtc_after_set_alarm)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(20), 0);
        EXPECT_NE(set_alarm_time(-10), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_middle_rtc_after_set_alarm)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(60), 0);
        sleep(10);
        EXPECT_EQ(set_alarm_time(30), 0);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_set_alarm_middle_later_after_set_alarm)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(set_alarm_time(20), 0);
        sleep(10);
        EXPECT_EQ(set_alarm_time(20), 0);
        sleep(30);
        close_rtc_dev();
    }

    TEST_F(VrtcTestFunc, test_posix)
    {
        EXPECT_EQ(open_rtc_dev(), 0);
        EXPECT_EQ(read_rtc_time_posix(), 0);
        close_rtc_dev();
    }
}