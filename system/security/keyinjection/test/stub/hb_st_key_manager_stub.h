// SPDX-License-Identifier: MIT
/**
 * @file hb_st_key_manager_stub.h
 * @brief Stub header for hb_st_key_manager API used in unit tests.
 *        Provides configurable return values for all API functions used
 *        by security_app_rpmb_keyinjection.
 */
#ifndef HB_ST_KEY_MANAGER_STUB_H
#define HB_ST_KEY_MANAGER_STUB_H

#include <stdint.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>

/* ------------------------------------------------------------------ */
/* Return codes                                                         */
/* ------------------------------------------------------------------ */
#define HBST_OK                     0

#define HBST_STORE_ERR_BASE         -10000
#define HBST_STORE_ERR_GENERIC      (HBST_STORE_ERR_BASE)
#define HBST_STORE_ERR_PARAM        (HBST_STORE_ERR_BASE + (-1))
#define HBST_STORE_ERR_KEYPATH      (HBST_STORE_ERR_BASE + (-2))
#define HBST_STORE_ERR_MALLOC       (HBST_STORE_ERR_BASE + (-3))
#define HBST_STORE_ERR_FILEOPEN     (HBST_STORE_ERR_BASE + (-4))
#define HBST_STORE_ERR_DELFILE      (HBST_STORE_ERR_BASE + (-5))
#define HBST_STORE_ERR_FILEWR       (HBST_STORE_ERR_BASE + (-6))
#define HBST_STORE_ERR_FILERD       (HBST_STORE_ERR_BASE + (-7))
#define HBST_STORE_ERR_FILENULL     (HBST_STORE_ERR_BASE + (-8))
#define HBST_STORE_ERR_OLDFILE      (HBST_STORE_ERR_BASE + (-9))
#define HBST_STORE_ERR_BADFILE      (HBST_STORE_ERR_BASE + (-10))
#define HBST_STORE_ERR_VERIFY       (HBST_STORE_ERR_BASE + (-12))
#define HBST_STORE_ERR_ENCRYPT      (HBST_STORE_ERR_BASE + (-11))
#define HBST_STORE_ERR_CIPHER       (HBST_STORE_ERR_BASE + (-18))
#define HBST_STORE_ERR_HASH         (HBST_STORE_ERR_BASE + (-19))

/* ------------------------------------------------------------------ */
/* Key types                                                            */
/* ------------------------------------------------------------------ */
typedef enum {
    TEE_TYPE_AES              = (int)0xA0000010,
    TEE_TYPE_RSA_PUBLIC_KEY   = (int)0xA0000030,
    TEE_TYPE_ECDSA_PUBLIC_KEY = (int)0xA0000041,
} hb_key_type;

/* ------------------------------------------------------------------ */
/* Storage mode                                                         */
/* ------------------------------------------------------------------ */
#define SECURE_STORAGE_PRIVATE_RPMB  0u
#define SECURE_STORAGE_PRIVATE_REE   1u

/* ------------------------------------------------------------------ */
/* Key metadata structure                                               */
/* ------------------------------------------------------------------ */
typedef struct {
    uint32_t uid;
    uint32_t gid;
} hb_user_id;

typedef struct {
    uint32_t  version;
    uint32_t  index;
    hb_user_id usergroup;
    uint32_t  key_src;
    uint32_t  export_type;
    uint32_t  key_st_type;
    uint32_t  key_type;
    uint32_t  reserved[4];
    uint8_t   store_mode;
    uint8_t   key_workspace;
    uint8_t   reservedchar[2];
    uint32_t  reserved2[3];
    uint32_t  keysize;
    uint32_t  keydata_len;
    uint64_t  digest_len;
    unsigned char payload[0];
} hb_key_meta_data;

typedef int64_t key_serial_t;

/* ------------------------------------------------------------------ */
/* Stub control – set these in each test to drive the SUT behaviour    */
/* ------------------------------------------------------------------ */
namespace HbStubControl {
    extern int64_t key_init_ret;      /**< return value of hb_st_key_init  */
    extern int64_t key_import_ret;    /**< return value of hb_st_key_import (key serial) */
    extern int64_t skey_read_ret;     /**< return value of hb_st_skey_read (bytes written) */
    extern int64_t key_store_ret;     /**< return value of hb_st_key_store */

    /** Reset all stub controls to "success" defaults. */
    inline void reset() {
        key_init_ret   = HBST_OK;
        key_import_ret = 1;          /* valid key serial */
        skey_read_ret  = 16;         /* some positive byte count */
        key_store_ret  = HBST_OK;
    }
}

/* ------------------------------------------------------------------ */
/* Stub implementations – declared extern "C" to match the production  */
/* header (wrapped in extern "C" blocks in the SUT).                   */
/* ------------------------------------------------------------------ */
#ifdef __cplusplus
extern "C" {
#endif

inline int64_t hb_st_key_init(void* /*cfg*/, void* /*reserved*/)
{
    return HbStubControl::key_init_ret;
}

inline int64_t hb_st_key_import(void* /*ctx*/, hb_key_meta_data* /*meta*/)
{
    return HbStubControl::key_import_ret;
}

inline int64_t hb_st_skey_read(key_serial_t /*id*/, char* buf, size_t buflen)
{
    if (HbStubControl::skey_read_ret > 0 && buf != nullptr) {
        size_t to_fill = static_cast<size_t>(HbStubControl::skey_read_ret);
        if (to_fill > buflen) to_fill = buflen;
        memset(buf, 0xAB, to_fill);
    }
    return HbStubControl::skey_read_ret;
}

inline int64_t hb_st_key_store(const char* /*path*/, hb_key_meta_data* /*meta*/)
{
    return HbStubControl::key_store_ret;
}

inline void hb_st_key_deinit(void) {}

inline int64_t hb_st_key_invalidate(key_serial_t /*id*/) { return HBST_OK; }

#ifdef __cplusplus
}
#endif

#endif /* HB_ST_KEY_MANAGER_STUB_H */
