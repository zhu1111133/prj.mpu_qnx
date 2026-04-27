#ifdef __cplusplus
extern "C" {
#endif
#include "hb_st_key_manager.h"
#include "hb_ipcf_hal.h"
#ifdef __cplusplus
}
#endif

#include <string.h>
#include <stddef.h>

/* -----------------------------------------------------------------------
 * Key-manager stub controls
 * --------------------------------------------------------------------- */
extern "C" {

int64_t g_hb_st_key_init_ret    = HBST_OK;
int64_t g_hb_st_key_import_ret  = 1;     /* positive = valid key_ser  */
int64_t g_hb_st_skey_read_ret   = 64;    /* positive = encrypted len  */
int64_t g_hb_st_key_store_ret   = HBST_OK;

int g_hb_st_key_init_call_count  = 0;
int g_hb_st_key_store_call_count = 0;

int64_t hb_st_key_init(void* /*a*/, void* /*b*/)
{
    ++g_hb_st_key_init_call_count;
    return g_hb_st_key_init_ret;
}

int64_t hb_st_key_import(void* /*ctx*/, hb_key_meta_data* /*meta*/)
{
    return g_hb_st_key_import_ret;
}

int64_t hb_st_skey_read(int64_t /*key_ser*/, char* buf, size_t buf_len)
{
    if (g_hb_st_skey_read_ret > 0 &&
        static_cast<size_t>(g_hb_st_skey_read_ret) <= buf_len)
    {
        memset(buf, 0xAB, static_cast<size_t>(g_hb_st_skey_read_ret));
    }
    return g_hb_st_skey_read_ret;
}

int64_t hb_st_key_store(const char* /*path*/, hb_key_meta_data* /*meta*/)
{
    ++g_hb_st_key_store_call_count;
    return g_hb_st_key_store_ret;
}

void hb_st_key_deinit(void) {}

void hb_st_key_invalidate(int64_t /*key_ser*/) {}

/* -----------------------------------------------------------------------
 * IPC-HAL stub controls
 * --------------------------------------------------------------------- */

int g_hb_ipcfhal_send_fail_count = 0;
int g_hb_ipcfhal_send_call_count = 0;

int hb_ipcfhal_send(const uint8_t* /*data*/, int len, ipcfhal_chan_t* /*channel*/)
{
    ++g_hb_ipcfhal_send_call_count;
    if (g_hb_ipcfhal_send_fail_count > 0) {
        --g_hb_ipcfhal_send_fail_count;
        return 0;   /* failure: did not send `len` bytes */
    }
    return len;     /* success */
}

int32_t g_hb_ipcfhal_recv_ret          = -110; /* default: -IPCF_HAL_E_TIMEOUT */
int     g_hb_ipcfhal_getchan_ret       = 0;
int     g_hb_ipcfhal_init_ret          = 0;
int     g_hb_ipcfhal_config_ret        = 0;
int     g_hb_ipcfhal_deinit_call_count = 0;

int32_t hb_ipcfhal_recv(uint8_t* /*frame*/, uint32_t /*len*/, uint32_t /*timeout_ms*/, ipcfhal_chan_t* /*channel*/)
{
    return g_hb_ipcfhal_recv_ret;
}

int hb_ipcfhal_getchan_byjson(const char* /*name*/, ipcfhal_chan_t* /*chan*/, const char* /*json_path*/)
{
    return g_hb_ipcfhal_getchan_ret;
}

int hb_ipcfhal_init(ipcfhal_chan_t* /*chan*/)
{
    return g_hb_ipcfhal_init_ret;
}

int hb_ipcfhal_config(ipcfhal_chan_t* /*chan*/)
{
    return g_hb_ipcfhal_config_ret;
}

int hb_ipcfhal_deinit(ipcfhal_chan_t* /*chan*/)
{
    ++g_hb_ipcfhal_deinit_call_count;
    return 0;
}

} /* extern "C" */
