#ifndef HB_ST_KEY_MANAGER_H
#define HB_ST_KEY_MANAGER_H

#include <stdint.h>
#include <stddef.h>

/* Return codes */
#define HBST_OK                  ((int64_t) 0)
#define HBST_STORE_ERR_GENERIC   ((int64_t)-1)
#define HBST_STORE_ERR_PARAM     ((int64_t)-2)
#define HBST_STORE_ERR_KEYPATH   ((int64_t)-3)
#define HBST_STORE_ERR_MALLOC    ((int64_t)-4)
#define HBST_STORE_ERR_FILEOPEN  ((int64_t)-5)
#define HBST_STORE_ERR_DELFILE   ((int64_t)-6)
#define HBST_STORE_ERR_FILEWR    ((int64_t)-7)
#define HBST_STORE_ERR_FILERD    ((int64_t)-8)
#define HBST_STORE_ERR_FILENULL  ((int64_t)-9)
#define HBST_STORE_ERR_OLDFILE   ((int64_t)-10)
#define HBST_STORE_ERR_BADFILE   ((int64_t)-11)
#define HBST_STORE_ERR_VERIFY    ((int64_t)-12)
#define HBST_STORE_ERR_ENCRYPT   ((int64_t)-13)
#define HBST_STORE_ERR_CIPHER    ((int64_t)-14)
#define HBST_STORE_ERR_HASH      ((int64_t)-15)

/* TEE key types */
#define TEE_TYPE_AES              ((uint32_t)0x10000010)
#define TEE_TYPE_ECDSA_PUBLIC_KEY ((uint32_t)0x70004041)
#define TEE_TYPE_RSA_PUBLIC_KEY   ((uint32_t)0x70000030)

/* Storage mode */
#define SECURE_STORAGE_PRIVATE_RPMB ((uint32_t)1)

/* Key metadata structure (flexible array member matches real SDK layout) */
typedef struct {
    uint32_t version;
    uint32_t key_src;
    uint32_t export_type;
    uint32_t key_st_type;
    uint32_t key_type;
    uint16_t keysize;
    uint16_t keydata_len;
    uint16_t digest_len;
    uint32_t store_mode;
    uint8_t  payload[];
} hb_key_meta_data;

/* Stub function declarations — implemented in stubs.cpp */
int64_t hb_st_key_init(void* a, void* b);
int64_t hb_st_key_import(void* ctx, hb_key_meta_data* meta);
int64_t hb_st_skey_read(int64_t key_ser, char* buf, size_t buf_len);
int64_t hb_st_key_store(const char* path, hb_key_meta_data* meta);
void    hb_st_key_deinit(void);
void    hb_st_key_invalidate(int64_t key_ser);

#endif /* HB_ST_KEY_MANAGER_H */
