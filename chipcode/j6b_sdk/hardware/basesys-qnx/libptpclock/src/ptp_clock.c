#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include "osal_log_ctx.h"
#include "osal_time.h"
#include "ptp_clock.h"
#include "hobot_ptp.h"
#include "global_time.h"

#define PTP_DEV_NAMESIZE    (10)

static int32_t fd = -1;
static struct ptp_shm shm;
static bool init_flag = false;
static char dev[PTP_DEV_NAMESIZE];
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int32_t hobot_eth_phc_time_init(void);
int32_t hobot_eth_phc_time_deinit(void);
int32_t hobot_eth_get_phc_time(osal_time_t *ts);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_eth_phc_time_init(void)
{
    int32_t ret = 0;
    uint32_t id = 0;

    (void)pthread_mutex_lock(&mutex);
    if (init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    hobot_get_phc_index(&id);
    //coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
    snprintf(dev, sizeof(dev), "%s%d", "/dev/ptp", id);

    fd = open(dev, O_RDONLY);
    if(fd == -1) {
        osal_pr_err("Failed to open ptp device errno=%d\n", errno);
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    shm.is_mmap = true;
    shm.pid = getpid();
    ret = ioctl(fd, PTP_MMAP_MUNMAP_SHM, &shm);
    if (ret) {
        osal_pr_err("Failed to mmap ptp shm vaddr\n");
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    close(fd);
    init_flag = true;
    (void)pthread_mutex_unlock(&mutex);

    return 0;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_eth_phc_time_deinit(void)
{
    int32_t ret = 0;

    (void)pthread_mutex_lock(&mutex);
    if (!init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    fd = open(dev, O_RDONLY);
    if(fd == -1) {
        osal_pr_err("Failed to open ptp device errno=%d\n", errno);
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    shm.is_mmap = false;
    ret = ioctl(fd, PTP_MMAP_MUNMAP_SHM, &shm);
    if (ret) {
        osal_pr_err("Failed to munmap ptp shm vaddr\n");
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }
    shm.vaddr = NULL;

    close(fd);
    init_flag = false;
    (void)pthread_mutex_unlock(&mutex);

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_eth_get_phc_time(osal_time_t *ts)
{
    uint8_t idx = 0;
    uint64_t ns = 0;
    uint64_t sec0 = 0, sec1 = 0;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    void *ptp_ioaddr = shm.vaddr + PTP_GMAC_OFFSET;

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (shm.vaddr == NULL || shm.vaddr == MAP_FAILED) {
        return -1;
    }

    /*The purpose of reading the time in this way is to prevent the time reading
     * error caused by the carry of the nanosecond.
     * E.g:
     * First read the nanosecond value: 999999999 (the time at this moment is 10s + 999999999ns);
     * Then read the second value: 11 (the time at this moment is 11s + 10ns);
     * The time returned by the function is: 11s + 999999999ns;
     */
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    sec1 = readl((void*)((uint64_t)ptp_ioaddr + (uint64_t)PTP_STSR));;
    do {
        sec0 = sec1;
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        ns = readl((void*)((uint64_t)ptp_ioaddr + (uint64_t)PTP_STNSR));
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        sec1 = readl((void*)((uint64_t)ptp_ioaddr + (uint64_t)PTP_STSR));;
        idx++;
    } while((sec0 != sec1) && (idx < (uint8_t)3));

    if (sec0 != sec1) {
        osal_pr_warn("Failed to get ptp time\n");
        return -1;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ts->tv_sec = sec1;
    ts->tv_nsec = ns;

    return 0;
}
