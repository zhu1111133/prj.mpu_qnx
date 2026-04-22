#ifndef HB_ST_KEY_MANAGER_STUB_H
#define HB_ST_KEY_MANAGER_STUB_H

#include "hb_st_key_manager.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return-value controls – set these before each test. */
extern int64_t g_hb_st_key_init_ret;    /* default: HBST_OK           */
extern int64_t g_hb_st_key_import_ret;  /* default: 1 (valid key_ser) */
extern int64_t g_hb_st_skey_read_ret;   /* default: 64 (enc length)   */
extern int64_t g_hb_st_key_store_ret;   /* default: HBST_OK           */

/* Call-count trackers – reset these in test SetUp. */
extern int g_hb_st_key_init_call_count;
extern int g_hb_st_key_store_call_count;

#ifdef __cplusplus
}
#endif

#endif /* HB_ST_KEY_MANAGER_STUB_H */
