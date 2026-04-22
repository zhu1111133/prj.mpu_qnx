#ifndef HB_IPCF_HAL_H
#define HB_IPCF_HAL_H

#include <stdint.h>

typedef struct {
    int id;
} ipcfhal_chan_t;

#ifdef __cplusplus
extern "C" {
#endif

int     hb_ipcfhal_send(const uint8_t* data, int len, ipcfhal_chan_t* channel);
int32_t hb_ipcfhal_recv(uint8_t* frame, uint32_t len, uint32_t timeout_ms, ipcfhal_chan_t* channel);
int     hb_ipcfhal_getchan_byjson(const char* name, ipcfhal_chan_t* chan, const char* json_path);
int     hb_ipcfhal_init(ipcfhal_chan_t* chan);
int     hb_ipcfhal_config(ipcfhal_chan_t* chan);
int     hb_ipcfhal_deinit(ipcfhal_chan_t* chan);

#ifdef __cplusplus
}
#endif

#endif /* HB_IPCF_HAL_H */
