#ifndef HB_IPCF_HAL_STUB_H
#define HB_IPCF_HAL_STUB_H

#ifdef __cplusplus
extern "C" {
#endif

/* ipc_send controls – used by RPMB key injection tests */
extern int g_hb_ipcfhal_send_fail_count;  /* calls to return 0 before succeeding */
extern int g_hb_ipcfhal_send_call_count;  /* total calls made                     */

/* New IPC stub controls – used by main_app tests */
extern int32_t g_hb_ipcfhal_recv_ret;          /* return value for hb_ipcfhal_recv; default: -110 (timeout) */
extern int     g_hb_ipcfhal_getchan_ret;        /* return value for hb_ipcfhal_getchan_byjson; default: 0    */
extern int     g_hb_ipcfhal_init_ret;           /* return value for hb_ipcfhal_init; default: 0              */
extern int     g_hb_ipcfhal_config_ret;         /* return value for hb_ipcfhal_config; default: 0            */
extern int     g_hb_ipcfhal_deinit_call_count;  /* incremented on every hb_ipcfhal_deinit call               */

#ifdef __cplusplus
}
#endif

#endif /* HB_IPCF_HAL_STUB_H */
