#ifndef HB_IPCF_HAL_H
#define HB_IPCF_HAL_H

#include <stdint.h>

typedef struct {
    int id;
} ipcfhal_chan_t;

#ifdef __cplusplus
extern "C" {
#endif

int hb_ipcfhal_send(const uint8_t* data, int len, ipcfhal_chan_t* channel);

#ifdef __cplusplus
}
#endif

#endif /* HB_IPCF_HAL_H */
