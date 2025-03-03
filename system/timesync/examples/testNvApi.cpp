/*
 * @Date         : 2023-07-05 15:08:47
 * @FilePath     : w3-up1-bsw/system/timesync/test/testNvApi.cpp
 * @LastEditors  : jiajian.yang@cn.bosch.com
 * @LastEditTime : 2023-11-23 22:14:13
 * @Description  :
 */
#include <stdio.h>
#include <sys/time.h>
#include <stdlib.h>

#include <fcntl.h>
#include <devctl.h>
#include <dcmd_ptpd.h>

#include "nvtime2.h"

#define DIS 1000000000

static int32_t s_PTPFd;
static bool s_PTPFd_open = false;
const char* PTPD_NODE = "/dev/ptpd/mgbe2_0";
const char* NVTIME2_DEV_NODE = "/dev/nvtime2";

static int32_t getPTPTimeFromPTPD(const char* ptpd_path, struct timespec *tspec)
{
    int32_t ret = -1;
    MyTimeInternal data;

    if(s_PTPFd_open != true) {
        s_PTPFd = open(ptpd_path, O_RDWR);
        if(s_PTPFd < 0) {
            printf("%s: unable to open %s\n", __func__, ptpd_path);
            s_PTPFd_open = false;
            return -1;
        }
        s_PTPFd_open = true;
    }
    ret = devctl(s_PTPFd, DCMD_PTPD_GET_TIME, &data, sizeof(data), NULL);
    if(ret != 0) {
        printf("%s: devctl() to PTPD failed, returned %d\n", __func__, ret);
        return -1;
    }

    tspec->tv_sec = (time_t) data.seconds;
    tspec->tv_nsec = (long) data.nanoseconds;

    return ret;
}

int main()
{
    struct timeval start;
    long diff;
    int32_t ret = -1;

    if (access(PTPD_NODE, F_OK) != 0)
    {
        // ptpd daemon is not running
        printf("ptpd-avb is not running, return!\n");
    }
    if (access(NVTIME2_DEV_NODE, F_OK) != 0)
    {
        printf("nvtime2 resmgr is not available, return!\n");
    }

    gettimeofday(&start,NULL);
    printf("gettimeofday:sec:%ld, usec:%d\n",start.tv_sec, start.tv_usec);

    struct timespec timeM{0,0};
    ret = nvtime_gettime_mono(&timeM);
    printf("nvtime_gettime_mono:sec = %lu, nsec = %lu, ret = %d\n",timeM.tv_sec, timeM.tv_nsec, ret);

    struct timespec timeN{0,0};
    ret = nvtime_gettime_real(&timeN);
    printf("nvtime_gettime_real:sec = %lu, nsec = %lu, ret = %d\n",timeN.tv_sec, timeN.tv_nsec, ret);

    struct timespec timeP{0,0};
    getPTPTimeFromPTPD("/dev/ptpd/mgbe2_0", &timeP);
    printf("getPTPTimeFromPTPD:sec = %lu, nsec = %lu\n",timeP.tv_sec, timeP.tv_nsec);

    //diffNv = (timeP.tv_sec *DIS + timeP.tv_nsec) - (timeN.tv_sec *DIS + timeN.tv_nsec);
    diff = (timeP.tv_sec - timeN.tv_sec)*DIS  + timeP.tv_nsec - timeN.tv_nsec;
    printf("diff(real<->getPTPTimeFromPTPD):%ld\n", diff);

    uint32_t status = 0;
    ret =  nvtime_get_sync_status(&status);
    printf("nvtime_get_sync_status: status=%d, ret=%d\n",status, ret);

}
