#include <cstdint>
#include "stub/McuCanFlash.hpp"
#include "stub/ipcf_hal_errno.h"

int32_t g_ipcf_stub_getchan_ret = 0;
int32_t g_ipcf_stub_init_ret = 0;
int32_t g_ipcf_stub_config_ret = 0;
int32_t g_ipcf_stub_recv_ret = -IPCF_HAL_E_TIMEOUT;
bool g_ipcf_stub_send_success = true;

extern "C" {

int32_t hb_ipcfhal_init(ipcfhal_chan_t*)
{
    return g_ipcf_stub_init_ret;
}

int32_t hb_ipcfhal_getchan_byjson(const char*, ipcfhal_chan_t*, const char*)
{
    return g_ipcf_stub_getchan_ret;
}

int32_t hb_ipcfhal_config(ipcfhal_chan_t*)
{
    return g_ipcf_stub_config_ret;
}

int32_t hb_ipcfhal_send(const uint8_t*, uint32_t length, ipcfhal_chan_t*)
{
    return g_ipcf_stub_send_success ? static_cast<int32_t>(length) : -1;
}

int32_t hb_ipcfhal_recv(uint8_t*, uint32_t, int32_t, ipcfhal_chan_t*)
{
    return g_ipcf_stub_recv_ret;
}

int32_t hb_ipcfhal_deinit(ipcfhal_chan_t*)
{
    return 0;
}

unsigned int sleep(unsigned int) { return 0; }

}  // extern "C"
