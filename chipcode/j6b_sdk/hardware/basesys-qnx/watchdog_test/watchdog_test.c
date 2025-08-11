#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hb_wdt.h"
#include "hobot_watchdog.h"

#define WDT_DEVICE_4 "/dev/watchdog4"
#define WDT_TEST "WDT_TEST"

/*
 * Only 16 level of timeout is supported on J6X qnx watchdog
 */
#define WDT_TIMEOUT_5_MS        5
#define WDT_TIMEOUT_10_MS       10
#define WDT_TIMEOUT_20_MS       20
#define WDT_TIMEOUT_40_MS       40
#define WDT_TIMEOUT_80_MS       80
#define WDT_TIMEOUT_161_MS      161
#define WDT_TIMEOUT_322_MS      322
#define WDT_TIMEOUT_645_MS      645
#define WDT_TIMEOUT_1290_MS     1290
#define WDT_TIMEOUT_2581_MS     2581
#define WDT_TIMEOUT_5162_MS     5162
#define WDT_TIMEOUT_10324_MS    10324
#define WDT_TIMEOUT_20648_MS    20648
#define WDT_TIMEOUT_41297_MS    41297
#define WDT_TIMEOUT_82595_MS    82595
#define WDT_TIMEOUT_165191_MS   165191

int main(void)
{
    int fd, flags, ret, timeout;

    fd = open(WDT_DEVICE_4, O_WRONLY);
    if (fd < 0)
    {
        printf("%s: open device %s error: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    flags = WDIOS_DISABLECARD;
    ret = ioctl(fd, WDIOC_SETOPTIONS, &flags);
    if (ret == 0)
    {
        printf("%s: device %s disable success\n", WDT_TEST, WDT_DEVICE_4);
    }
    else
    {
        printf("%s: device %s disable failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    ret = ioctl(fd, WDIOC_GETTIMEOUT, &timeout);
    if (ret == 0)
    {
        printf("%s: device %s get timeout success, timeout %d ms\n", WDT_TEST, WDT_DEVICE_4, timeout);
    }
    else
    {
        printf("%s: device %s get timeout failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    timeout = WDT_TIMEOUT_161_MS;
    ret = ioctl(fd, WDIOC_SETTIMEOUT, &timeout);
    if (ret == 0)
    {
        printf("%s: device %s set timeout success, timeout %d ms\n", WDT_TEST, WDT_DEVICE_4, timeout);
    }
    else
    {
        printf("%s: device %s set timeout failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    ret = ioctl(fd, WDIOC_GETTIMEOUT, &timeout);
    if (ret == 0)
    {
        printf("%s: device %s get timeout success, timeout %d ms\n", WDT_TEST, WDT_DEVICE_4, timeout);
    }
    else
    {
        printf("%s: device %s get timeout failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    flags = WDIOS_ENABLECARD;
    ret = ioctl(fd, WDIOC_SETOPTIONS, &flags);
    if (ret == 0)
    {
        printf("%s: device %s enable success\n", WDT_TEST, WDT_DEVICE_4);
    }
    else
    {
        printf("%s: device %s enable failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    usleep(50000);

    ret = ioctl(fd, WDIOC_KEEPALIVE, &flags);
    if (ret == 0)
    {
        printf("%s: device %s keep alive success\n", WDT_TEST, WDT_DEVICE_4);
    }
    else
    {
        printf("%s: device %s keep alive failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    usleep(50000);

    flags = WDIOS_DISABLECARD;
    ret = ioctl(fd, WDIOC_SETOPTIONS, &flags);
    if (ret == 0)
    {
        printf("%s: device %s disable success\n", WDT_TEST, WDT_DEVICE_4);
    }
    else
    {
        printf("%s: device %s disable failed: %s\n", WDT_TEST, WDT_DEVICE_4, strerror(errno));
    }

    return 0;
}