#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include <string.h>
#include <logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/un.h>
#include <unistd.h>
#include <time.h>
#include "hobot_clock_hal.h"

int main(){
    timesyncClock sys_clock;
    timesyncClock phc0_clock;
    timesyncClock phc1_clock;
    timesyncClock rtc_clock;
    timesynCapability cap;
    struct timespec ts;
    double freq;
    int ret;
    timesyncPPS hb_pps;
    pps_info_t infobuf;

/*3001~3007:open-close-open
*30012:正常顺序调用
*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Close sys clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Close phc0 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Close phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Close rtc clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }

/*30008: reopen test*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }

/*3009: 传入异常参数测试*/
    ret = timesyncOpenClock((enum timesynClockID)(-1), &sys_clock);
    if (ret >= 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock((enum timesynClockID)(7), &sys_clock);
    if (ret >= 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }

/*30014:No open ,just close, check if program will corrupt*/
    sys_clock.type =  CLOCK_SYS;
    phc0_clock.type = CLOCK_PHC;
    phc1_clock.type = CLOCK_PHC;
    rtc_clock.type = CLOCK_EXRTC_32768;
    ret = timesyncCloseClock(&sys_clock);
    ret = timesyncCloseClock(&phc0_clock);
    ret = timesyncCloseClock(&phc1_clock);
    ret = timesyncCloseClock(&rtc_clock);
/*30015: open-close-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Close sys clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Reclose sys clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Close phc0 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret>= 0) {
        pr_err("Reclose phc0 clock test failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Close phc1 clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret >= 0) {
        pr_err("Reclose phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Close rtc clock failed. ret = %d\n", ret);
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret >= 0) {
        pr_err("Reclose rtc clock failed. ret = %d\n", ret);
    }

/*30016,30017:open-get-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed. ret = %d\n", ret);
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Get sys clock current time failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Get sys clock current time failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Close sys clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Open phc0 clock failed. ret = %d\n", ret);
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Get sys clock current time failed\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Get sys clock current time failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Close phc0 clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Open phc1 clock failed. ret = %d\n", ret);
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Get phc1_clock current time failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Get phc1_clock current time failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Close phc1 clock failed. ret = %d\n", ret);
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed. ret = %d\n", ret);
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Get rtc_clock current time failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Get rtc_clock current time failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Close rtc clock failed. ret = %d\n", ret);
    }

/*30019:No open ,just get time*/
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed: rtc 30019\n");
    }
    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed: phc0 30019\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed: phc1 30019\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed: sys 30019\n");
    }

/*30020:open-get-close-get*/
//the above test code cover this case

/*30021:open-get-set-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30022:open-set-get-close*/
// firstly, get sys time for set
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30023:open-set-get-set-get-close*/
//get time for set
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30024:hb_set_current_time, hb_clock=NULL*/
    ret = timesyncSetCurrentTime(NULL, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30027:未open直接set*/
    //get time for set
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret >= 0 ) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0 ) {
        pr_err("Test failed\n");
    }

/*30028:open-set-get-close-set*/
    // firstly, get sys time for set
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30029:open-get-adj-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30030:open-get-adj-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30031:open-get-set-adj-get-adj-get-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30032:hb_adj_clock_time, hb_clock=NULL*/
    ret = timesyncAdjClockTime(NULL, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30035:hb_adj_clock_time, 未open直接adj*/
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30036:open-set-adj-get-close-adj*/
    //get sys time for test
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&sys_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc0_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&phc1_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetCurrentTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncAdjClockTime(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30037:open-get_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30038:open-get_freq-get_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30039:hb_get_clock_freq, hb_clock=NULL*/
    ret = timesyncGetClockFreq(NULL, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30040:未open直接get*/
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30041:open-get_freq-close-get_freq*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30042:open-get_freq-set_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30043:open-Set_freq-Get_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }


/*30044:open-get_freq-set_freq-get_freq-set_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30045:hb_set_clock_freq, hb_clock=NULL*/
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30048:未open直接set*/
    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30049:open-set_freq-get_freq-close-set_freq*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&sys_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&sys_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc0_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc0_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&phc1_clock, &freq);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&phc1_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockFreq(&rtc_clock, &freq);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockFreq(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30050:open-get_max_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30051 :open-get_max_freq-get_max_freq-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30052 :hb_get_max_clock_freq, hb_clock=NULL*/
    ret = timesyncGetMaxClockFreq(NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30053 :未open直接get*/
    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30054 :open-get_freq-close-get_freq*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc0_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&phc1_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetMaxClockFreq(&rtc_clock);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30055、30060~30062 :open-generate_pps-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClockGeneratePPS(&sys_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, 1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30056 :hb_clock_generate_pps, null*/
    ret = timesyncClockGeneratePPS(NULL, 1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30057 :open-generate_pps-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClockGeneratePPS(&sys_clock, 0);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, 0);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, 0);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, 0);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30059 :open-generate_pps-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30063 :未open直接generate*/
    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30064 :open-generate-close-generate*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30065 :open-generate-generate-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&sys_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc0_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&phc1_clock, -1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClockGeneratePPS(&rtc_clock, -1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30066~30073 :open-generate-generate-close*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30074 :open-close-open*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30075 :hb_clock=NULL*/
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenPPS("/dev/pps4", NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30076~30077 not existing pps name*/
    ret = timesyncOpenPPS("/dev/pps10", NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30078 :重复open同一个pps*/
    ret = timesyncOpenPPS("/dev/pps4",&hb_pps );
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30079 : open-set_source-close*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30080 : hb_clock=NULL*/
    ret = timesyncSetClockSnapshotSource(NULL, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30081~30082 : out of range pps*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)8);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)8);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)8);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)8);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }


/*30083 : 未open直接set_source*/
    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)-1);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)8);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30084 : open-set_source-close-set_source*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&sys_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&rtc_clock, (enum timesyncSnapshotSource)4);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30085 : open-set_source-set_source-close*/
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)1);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30086 : 重复设置同一个clock，相同的触发源*/
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30087 : open-fetch-close*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncFetchPPS(&hb_pps, &infobuf);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30088 : hb_pps=NULL*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncFetchPPS(NULL, &infobuf);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30089 : hb_clock=NULL*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncFetchPPS(&hb_pps, NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30090~30092 : 未open直接fetch, open-fetch-close-fetch*/
    ret = timesyncFetchPPS(&hb_pps, NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }

/*30093 : open-set_source-get-close*/
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30094 : open-set_source-get-get-close*/
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncSetClockSnapshotSource(&phc0_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncSetClockSnapshotSource(&phc1_clock, (enum timesyncSnapshotSource)4);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30095 : null para check*/
    ret = timesyncGetClockSnapshotTime(NULL, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30096,30099 : 未open直接get*/
    ret = timesyncGetClockSnapshotTime(&phc0_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc1_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&rtc_clock, &ts);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30097 : 未set_source未fetch直接get*/
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockSnapshotTime(&phc0_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockSnapshotTime(&phc1_clock, &ts);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

/*30100 : open-close*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30102 : close, null*/
    ret = timesyncOpenPPS("/dev/pps4", NULL);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30103 : 未open直接close*/
    ret = timesyncClosePPS(&hb_pps);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30104 : open-close-close*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30106 : open-get_clock*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockCapability(&sys_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc0_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc1_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&rtc_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30107 : NULL*/
    ret = timesyncGetClockCapability(NULL, &cap);
    if (ret >= 0) {
        pr_err("Test failed\n");
    }
/*30108*/
    ret = timesyncGetClockCapability(&rtc_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30109:open-get-close-get*/
    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncGetClockCapability(&sys_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret =  timesyncCloseClock(&sys_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&sys_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc0_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc0_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc0_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc1_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&phc1_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&phc1_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&rtc_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret =  timesyncCloseClock(&rtc_clock);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncGetClockCapability(&rtc_clock, &cap);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30121:open_clock*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
/*30123:open-fetch-fetch-close*/
    ret = timesyncOpenPPS("/dev/pps4", &hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncFetchPPS(&hb_pps, &infobuf);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
    ret = timesyncFetchPPS(&hb_pps, &infobuf);
    if (ret < 0) {
        pr_err("Test failed\n");
    }

    ret = timesyncClosePPS(&hb_pps);
    if (ret < 0) {
        pr_err("Test failed\n");
    }
}




