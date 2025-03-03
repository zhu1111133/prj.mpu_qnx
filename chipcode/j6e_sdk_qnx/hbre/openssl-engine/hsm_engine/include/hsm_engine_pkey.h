/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_HSM_PKEY_H
#define HB_HSM_PKEY_H

#include <crypto/evp.h>

struct hsm_pkey_meth {
	EVP_PKEY_METHOD *hmac;
	EVP_PKEY_METHOD *cmac;
	EVP_PKEY_METHOD *hsm_engine_cmac;
	EVP_PKEY_METHOD *rsa;
	EVP_PKEY_METHOD *ecc;
	EVP_PKEY_METHOD *sm2;
	EVP_PKEY_METHOD *ed25519;
	EVP_PKEY_METHOD *x25519;
	EVP_PKEY_METHOD *ed448;
	EVP_PKEY_METHOD *x448;
};

struct hsm_pkey_ans1_meth {
	EVP_PKEY_ASN1_METHOD *ans1_cmac;
	EVP_PKEY_ASN1_METHOD *hsm_engine_ans1_cmac;
};

extern struct hsm_pkey_meth pkey_meth;
extern struct hsm_pkey_ans1_meth pkey_ans1_meth;

int hsm_engine_create_pkey(void);

/* mac */
#define EVP_PKEY_HSM_ENGINE_CMAC 4100

typedef struct {
	hb_hsm_ctx			tee_ctx;
    /** Type of algorithm i.e HMAC, CMAC ... */
    uint32_t mac_type;
    /** Algo to use. */
    uint32_t algo;
	size_t block_size;
	key_serial_t keyid;

    unsigned char  	buf[HSM_DGST_MAX_BLOCK_SIZE];	/* The remaining buffer */
    uint32_t        buflen;							/* The data left in buffer */
} hb_hsm_mac_ctx;

typedef struct {
    uint32_t algo;
	key_serial_t keyid;
} hb_hsm_cmac_ans1_ctx;

int hsm_pkey_create_hmac(void);

int hsm_pkey_create_cmac(void);
int hsm_pkey_create_cmac_ans1_meth(void);

hb_hsm_mac_ctx *hsm_engine_get_mac(EVP_MD_CTX *ctx);
int hsm_engine_mac_ctrl_setkey(hb_hsm_mac_ctx *mctx, int num, void *ptr);
int hsm_engine_mac_update_block_data(hb_hsm_mac_ctx *mctx, const void *data, size_t update_len, size_t *actual_len);
int hsm_engine_mac_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src);

/* rsa */
extern int rsa_ex_index;

struct hsm_rsa_algo_st {
	int opeartion;
    uint32_t hash_algo;
	int padding;
	uint32_t hsm_algo;
};

int hsm_pkey_create_rsa(void);
void hsm_alloc_rsa_ex_index(void);

/* ec */
#define HSM_EC_MAX_SIGNATURE_LENGTH 	132
#define HSM_EC_MAX_KEY_BITS		521
#define HSM_EC_MAX_KEY_BYTES		66

extern int ec_ex_index;

int hsm_pkey_create_ecc(void);

extern void hsm_alloc_ec_ex_index(void);

extern hsm_asym_ec *hsm_engine_pkey_ec_get_data(EVP_PKEY_CTX *ctx, EVP_PKEY **pkey, EC_KEY **ec);
extern int hsm_engine_pkey_ec_init(EVP_PKEY_CTX *ctx);
extern int hsm_engine_pkey_ec_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src);
extern int hsm_engine_pkey_ec_sign(EVP_PKEY_CTX *ctx,
                                         unsigned char *sig, size_t *siglen,
                                         const unsigned char *tbs,
                                         size_t tbslen);

extern int hsm_engine_pkey_ec_verify(EVP_PKEY_CTX *ctx,
                                             const unsigned char *sig,
                                             size_t siglen,
                                             const unsigned char *tbs,
                                             size_t tbslen);
int hsm_engine_pkey_ec_sign_init(EVP_PKEY_CTX *ctx);
int hsm_engine_pkey_ec_verify_init(EVP_PKEY_CTX *ctx);

/* ecx */
/*typedef struct
{
    unsigned char pubkey[57];
    unsigned char *privkey;
} ECX_KEY;
*/
int hsm_pkey_create_eddsa(void);
int hsm_pkey_create_ecxdh(void);


/* sm2 */

#define SM2_POINT_UNCOMPRESSED        	(4U)
#define SM2_KEY_BYTE_LEN				(32)

/* The default user id as specified in GM/T 0009-2012 */
#define SM2_DEFAULT_USERID "1234567812345678"
#define SM2_DEFAULT_USERID_LEN 16

int hsm_pkey_create_sm2(void);

#endif /* HB_HSM_PKEY_H */
