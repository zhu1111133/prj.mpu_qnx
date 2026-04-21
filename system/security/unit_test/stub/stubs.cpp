// SPDX-License-Identifier: MIT
/**
 * @file stubs.cpp
 * @brief Translation unit that defines stub control variables used by
 *        hb_st_key_manager_stub.h and hb_ipcf_hal_stub.h.
 */
#include "hb_st_key_manager_stub.h"
#include "hb_ipcf_hal_stub.h"

/* HbStubControl defaults */
namespace HbStubControl {
    int64_t key_init_ret   = HBST_OK;
    int64_t key_import_ret = 1;
    int64_t skey_read_ret  = 16;
    int64_t key_store_ret  = HBST_OK;
}

/* IpcfStubControl defaults */
namespace IpcfStubControl {
    int send_ret = 1;
}
