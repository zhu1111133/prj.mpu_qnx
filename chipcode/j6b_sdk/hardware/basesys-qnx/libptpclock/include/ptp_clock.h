#ifndef PTP_CLOCK__H
#define PTP_CLOCK__H
int32_t hobot_eth_phc_time_init(void);
int32_t hobot_eth_phc_time_deinit(void);
int32_t hobot_eth_get_phc_time(osal_time_t *ts);
#endif
