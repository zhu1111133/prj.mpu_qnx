#ifndef HB_IPCF_HAL_STUB_H
#define HB_IPCF_HAL_STUB_H

#ifdef __cplusplus
extern "C" {
#endif

/* Number of calls that should return 0 (failure) before returning len. */
extern int g_hb_ipcfhal_send_fail_count;
/* Total call counter – reset in test SetUp. */
extern int g_hb_ipcfhal_send_call_count;

#ifdef __cplusplus
}
#endif

#endif /* HB_IPCF_HAL_STUB_H */
