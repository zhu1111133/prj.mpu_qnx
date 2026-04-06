// SPDX-License-Identifier: MIT
/**
 * @file hb_ipcf_hal_stub.h
 * @brief Stub header for the IPCF HAL API used in unit tests.
 *        Provides the minimum type definitions and a configurable
 *        hb_ipcfhal_send() stub so the SUT can be built without the
 *        real IPCF shared library.
 */
#ifndef HB_IPCF_HAL_STUB_H
#define HB_IPCF_HAL_STUB_H

#include <cstdint>
#include <cstring>

/* ------------------------------------------------------------------ */
/* Minimal type definitions mirroring hb_ipcfhal_interface.h           */
/* ------------------------------------------------------------------ */
struct dev_info_t {
    int32_t fd{-1};
    unsigned char users{0};
    char dev_path[128]{};
    char dev_name[128]{};
    bool vaild_state{false};
};

struct hal_info_t {
    bool     init_state{false};
    bool     vaild_state{false};
    uint32_t pkg_size_max{0};
};

struct IPCFHAL_Channel {
    int32_t instance{0};
    int32_t id{1};
    char    name[64]{};
    int32_t fifo_size{0};
    int32_t fifo_type{0};
    struct dev_info_t ipcf_dev;
    struct hal_info_t ipcf_hal;
};

typedef struct IPCFHAL_Channel ipcfhal_chan_t;

/* ------------------------------------------------------------------ */
/* Stub control                                                         */
/* ------------------------------------------------------------------ */
namespace IpcfStubControl {
    /** Bytes "sent" per call – set to a negative value to simulate failure */
    extern int send_ret;

    inline void reset() { send_ret = 1; /* return positive = sent 1 byte */ }
}

/* ------------------------------------------------------------------ */
/* Stub implementations                                                 */
/* ------------------------------------------------------------------ */
#ifdef __cplusplus
extern "C" {
#endif

inline int hb_ipcfhal_send(const uint8_t* /*data*/, int len, ipcfhal_chan_t* /*ch*/)
{
    /* Return the full length to signal success, or the configured value */
    return (IpcfStubControl::send_ret >= 0) ? len : IpcfStubControl::send_ret;
}

#ifdef __cplusplus
}
#endif

/* Satisfy the indirect include chain in the SUT header */
#ifndef HORIZON_IPCF_HAL_H
#define HORIZON_IPCF_HAL_H
#endif

#ifndef HB_IPCFHAL_INTERFACE_H
#define HB_IPCFHAL_INTERFACE_H
#endif

#endif /* HB_IPCF_HAL_STUB_H */
