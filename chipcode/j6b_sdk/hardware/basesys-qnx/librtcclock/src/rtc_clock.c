#include "osal_log_ctx.h"
#include "rtc-j6.h"
#include "rtc_clock.h"

static int32_t fd = -1;
static struct rtc_shm shm;
static bool init_flag = false;
static char *dev = "/dev/rtc0";
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_rtc_time_init(void)
{
    int32_t ret = 0;

    (void)pthread_mutex_lock(&mutex);
    if (init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    fd = open(dev, O_RDONLY);
    if(fd == -1) {
        osal_pr_err("Failed to open rtc device errno=%d\n", errno);
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    shm.is_mmap = true;
    shm.pid = getpid();
    ret = ioctl(fd, RTC_MMAP_MUNMAP_SHM, &shm);
    if (ret) {
        osal_pr_err("Failed to mmap rtc shm vaddr");
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    close(fd);
    init_flag = true;
    (void)pthread_mutex_unlock(&mutex);

    return 0;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_rtc_time_deinit(void)
{
    int32_t ret = 0;

    (void)pthread_mutex_lock(&mutex);
    if (!init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    fd = open(dev, O_RDONLY);
    if(fd == -1) {
        osal_pr_err("Failed to open rtc device errno=%d\n", errno);
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    shm.is_mmap = false;
    ret = ioctl(fd, RTC_MMAP_MUNMAP_SHM, &shm);
    if (ret) {
        osal_pr_err("Failed to munmap rtc shm vaddr");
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
int32_t hobot_get_rtc_time(osal_time_t *ts)
{
    struct rtc_binary_time bin_tm;
    uint8_t retry_count = RETRY_COUNT;
    uint32_t gesecond_tmp;
    int64_t tmp_ltsecond_value;
    int64_t tmp_period;

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (shm.vaddr == NULL || shm.vaddr == MAP_FAILED) {
        return -1;
    }

    while(retry_count)
    {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        bin_tm.gesecond_value = readl((void*)((uint64_t)shm.vaddr + (uint64_t)J6_RTC_BIN_CUR_TIME_GESECOND));
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        bin_tm.ltsecond_value = readl((void*)((uint64_t)shm.vaddr + (uint64_t)J6_RTC_BIN_CUR_TIME_LTSECOND));
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        gesecond_tmp = readl((void*)((uint64_t)shm.vaddr + (uint64_t)J6_RTC_BIN_CUR_TIME_GESECOND));
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
        if((gesecond_tmp & 0xffffu) == (bin_tm.gesecond_value & 0xffffu))
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
        if(gesecond_tmp == bin_tm.gesecond_value)
#endif
        {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
            bin_tm.gesecond_value = (bin_tm.gesecond_value << 16u) | (bin_tm.ltsecond_value >> 16u);
#endif
            bin_tm.ltsecond_value = bin_tm.ltsecond_value & 0xffffu;
            break;
        }
        retry_count--;
    }

    if (retry_count == 0u)
    {
        osal_pr_warn("Failed to get rtc time\n");
        return -1;
    }

    ts->tv_sec = (time64_t)bin_tm.gesecond_value;
    tmp_ltsecond_value = (int64_t)bin_tm.ltsecond_value;
    tmp_period = (int64_t)shm.period;
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    ts->tv_nsec = (uint64_t)(tmp_ltsecond_value * tmp_period);

    return 0;
}
