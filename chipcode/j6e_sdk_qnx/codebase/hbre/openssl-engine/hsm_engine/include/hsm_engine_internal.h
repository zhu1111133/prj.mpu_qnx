/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_HSM_INTERNAL_H
#define HB_HSM_INTERNAL_H

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/ossl_typ.h>
#include <openssl/cmac.h>

#include <hb_st_key_manager.h>
#include <logging.h>

#include <hsm_crypto_interface.h>
#include "hsm_engine.h"

#ifdef __cplusplus
	extern "C" {
#endif

#define EVP_PKEY_set_alias_type EVP_PKEY_set_type

#define	DEBUG 1

#ifdef LOG_TAG
#undef LOG_TAG
#endif
	
#define LOG_TAG 					"[HSM_ENGINE]"

#ifdef Log_Debug
#undef Log_Debug
#endif

#ifdef DEBUG
#define Log_Debug(...) 			ALOGD(__VA_ARGS__);
#else
#define Log_Debug
#endif

#ifdef Log_Error
#undef Log_Error
#endif

#define Log_Error(...) 			ALOGE(__VA_ARGS__);

#define ARRAY_SIZE(x)    		(sizeof(x)/sizeof((x)[0]))

#define HSM_KEYID_SIZE			((int)sizeof(int64_t))

#define KEY_SIZE_128BIT		16U		/**< key size 128 bits */
#define KEY_SIZE_192BIT		24U		/**< key size 192 bits */
#define KEY_SIZE_256BIT		32U		/**< key size 256 bits */

#define 	SZ_1M                     0x100000U

//#define HSM_CRYPTO_CTX_FLAG_PREPARE_DONE      0x1  /* complete prepare tee session */
#define HSM_CRYPTO_CTX_FLAG_INIT_DONE         	0x2U  /* complete init  */
#define HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD        0x4U  /* set aad  */

/* Set salt length to maximum possible */
#define HSM_RSA_PSS_SALTLEN_MAX    -1

typedef struct evp_cipher_handles_st {
	int nid;
	int key_size;
	EVP_CIPHER *_hidden;
} evp_cipher_handles;

typedef struct hsm_ctx_st {
	struct hb_crypto_st context;
	uint32_t flag;
} hb_hsm_ctx;

/* cipher */

enum {
	AES_CBC_128 = 0,
	AES_CBC_192,
	AES_CBC_256,
	AES_ECB_128,
	AES_ECB_192,
	AES_ECB_256,
	AES_CTR_128,
	AES_CTR_192,	
	AES_CTR_256,
	AES_CFB_128,
	AES_CFB_192,
	AES_CFB_256,
	AES_OFB_128,
	AES_OFB_192,
	AES_OFB_256,
	AES_XTS_128,
	AES_XTS_256,

	SM4_CBC_128,
	SM4_ECB_128,
	SM4_CTR_128,
	SM4_CFB_128,
	SM4_OFB_128,
	SM4_XTS_128,
	CIPHER_MAX,
};

enum {
	AES_GCM_128 = 0,
	AES_GCM_192,
	AES_GCM_256,
	SM4_GCM_128,
	AES_CCM_128,
	AES_CCM_192,
	AES_CCM_256,
	SM4_CCM_128,
	AEAD_MAX,
};

#ifndef AES_BLOCK_SIZE
#define AES_BLOCK_SIZE		16
#endif

#define AES_GCM_BLOCK_SIZE	1
#define AES_CCM_BLOCK_SIZE	1
#define AES_MAX_TAG_SIZE	16U
#define HSM_GCM_DEFAULT_IV_LEN		12

#define HSM_CCM_DEFAULT_L_LEN		8
#define HSM_CCM_DEFAULT_IV_LEN		(15 - HSM_CCM_DEFAULT_L_LEN)

#define AES_IV_LEN			16


/** Flags for AES-GCM method. */
#define HSM_AES_GCM_FLAGS   				  \
				((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
				(uint32_t)EVP_CIPH_CUSTOM_IV 			| \
				(uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER | \
				(uint32_t)EVP_CIPH_ALWAYS_CALL_INIT 	| \
				(uint32_t)EVP_CIPH_CTRL_INIT 			| \
				(uint32_t)EVP_CIPH_CUSTOM_COPY 		| \
				(uint32_t)EVP_CIPH_FLAG_AEAD_CIPHER 	| \
				(uint32_t)EVP_CIPH_GCM_MODE)

/** Flags for AES-GCM method. */
#define HSM_AES_CCM_FLAGS   				  \
				((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1 | \
				(uint32_t)EVP_CIPH_CUSTOM_IV 			| \
				(uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER | \
				(uint32_t)EVP_CIPH_ALWAYS_CALL_INIT 	| \
				(uint32_t)EVP_CIPH_CTRL_INIT 			| \
				(uint32_t)EVP_CIPH_CUSTOM_COPY 		| \
				(uint32_t)EVP_CIPH_FLAG_AEAD_CIPHER 	| \
				(uint32_t)EVP_CIPH_CCM_MODE)

typedef struct {
	hb_hsm_ctx		tee_ctx;
	uint32_t		algo;

    unsigned char 	key[KEY_SIZE_256BIT];

    /** IV to use with encrypt/decrypt. */
    unsigned char  iv[AES_BLOCK_SIZE];
    /** Length of IV data. */
    uint32_t       ivlen;
    /** Tag created when encrypting or tag set for decryption. */
    unsigned char  tag[AES_MAX_TAG_SIZE];
    /** Length of tag data stored.  */
    uint32_t       taglen;
    /** Additional Authentication Data (AAD) - cumulative. */
    unsigned char *aad;
    /** Length of AAD stored. */
    size_t       	aadlen;

    /* to handle ccm/gcm mode being a stream cipher */
    //unsigned char buf[AES_BLOCK_SIZE];
    //int           buf_len;

    /** Size of CCM length field, default is 8 for OpenSSL AES unless set
     *  with ctrl function. wolfSSL calculates L based on nonce, but OpenSSL
     *  allows ctrl command to set L. */
    uint32_t        L;
    size_t        	payloadlen;
	int 			encrypt;
	
    uint32_t 		key_set;                /* Set if key initialised */
    uint32_t 		iv_set;                 /* Set if an iv is set */
	
    uint32_t 		payloadlen_set;         /* Set if key initialised */
    uint32_t 		tag_set;                /* Set if an tag is set when decrypt */
} hb_hsm_aead_ctx;

int hsm_engine_create_cipher(void);
int hsm_engine_ciphers(ENGINE *e, const EVP_CIPHER **cipher, const int **nids, int nid);
int hsm_engine_destroy_cipher(void);
int hsm_engine_destroy_aead(void);
int hsm_engine_create_aead(void);
const EVP_CIPHER *hsm_engine_aeads(int nid);


/* digest */

enum {
	DGST_SHA224 = 0,
	DGST_SHA256,
	DGST_SHA384,
	DGST_SHA512,
	DGST_SHA3_224,
	DGST_SHA3_256,
	DGST_SHA3_384,
	DGST_SHA3_512,
	DGST_SM3,
    DGST_MAX
};

#define HSM_SHA224_DIGEST_LENGTH		28
#define HSM_SHA256_DIGEST_LENGTH		32
#define HSM_SHA384_DIGEST_LENGTH		48
#define HSM_SHA512_DIGEST_LENGTH		64
#define HSM_SHA3_224_DIGEST_LENGTH		28
#define HSM_SHA3_256_DIGEST_LENGTH		32
#define HSM_SHA3_384_DIGEST_LENGTH		48
#define HSM_SHA3_512_DIGEST_LENGTH		64
#define HSM_SM3_DIGEST_LENGTH			32

#define HSM_SHA224_BLOCK_SIZE		64
#define HSM_SHA256_BLOCK_SIZE		64
#define HSM_SHA384_BLOCK_SIZE		128
#define HSM_SHA512_BLOCK_SIZE		128
#define HSM_SHA3_224_BLOCK_SIZE		144
#define HSM_SHA3_256_BLOCK_SIZE		136
#define HSM_SHA3_384_BLOCK_SIZE		104
#define HSM_SHA3_512_BLOCK_SIZE		72
#define HSM_SM3_BLOCK_SIZE			64

#define HSM_DGST_MAX_BLOCK_SIZE		HSM_SHA3_224_BLOCK_SIZE

typedef struct evp_dgst_handles_st {
	int nid;
	EVP_MD *_hidden;
} evp_dgst_handles;

typedef struct {
	hb_hsm_ctx		tee_ctx;
    unsigned char  	buf[HSM_DGST_MAX_BLOCK_SIZE];	/* The remaining buffer */
    size_t          buflen;							/* The data left in buffer */
	size_t 			block_size;	
} hb_hsm_dgst_ctx;

int hsm_engine_create_digest(void);
int hsm_engine_digests(ENGINE *e, const EVP_MD **digest, const int **nids, int nid);
int hsm_engine_destroy_digest(void);

int hsm_md_to_hash_type(int md, int mac, uint32_t *algo);
int hsm_md_to_hmac_type(int md, int mac, uint32_t *algo);

/* pkey mac */
#define HSM_HMAC_ALGO	0U
#define HSM_CMAC_ALGO	1U


/* pkey */
int hsm_engine_pkeys(ENGINE *e, EVP_PKEY_METHOD **pkey, const int **nids, int nid);
int hsm_engine_pkey_asn1_meths(ENGINE *e, EVP_PKEY_ASN1_METHOD **asn1_meths, const int **nids, int nid);
//int hsm_engine_free_pkeys(void);
//int hsm_engine_free_pkey_ans1_meths(void);

typedef struct hsm_asym_rsa_st {
	struct hb_crypto_st context;
	uint32_t flag;
    key_serial_t keyid;
	uint32_t n_bitlen;
	uint32_t is_private;
    /* RSA padding mode */
    int pad_mode;
    /* message digest */
    const EVP_MD *md;
    /* message digest for MGF1 */
    const EVP_MD *mgf1md;
	int	md_set;
	int	mgf1md_set;
	/* OAEP label */
	uint8_t *label;
    uint32_t label_len;
    /* PSS salt length */
    int saltlen;
	//EVP_PKEY *evp_key;		/**< initially NULL, need to call PKCS11_load_key */
} hsm_asym_rsa;

struct hb_asym_sm2_ctx {
	uint8_t 	*id;				//sm2
    uint32_t 	id_len;
	int 		id_set;
    key_serial_t 	local_eph_keyid;
    key_serial_t 	peer_eph_keyid;
	int 		role;
	uint8_t 	*initiator_id;
	uint32_t 	initiator_id_len;
	uint8_t 	*responder_id;
	uint32_t 	responder_id_len;
};

struct hb_asym_eddsa_ctx {
	uint8_t		ph_flag;
	uint8_t 	*eddsa_context;
    uint32_t 	eddsa_context_len;
};

typedef struct hsm_asym_ec_st {
	struct hb_crypto_st context;
	uint32_t 		algo;
	uint32_t flag;
    key_serial_t 	keyid;
    key_serial_t 	peer_keyid;
	int nid;
	uint32_t is_private;
	EVP_MD        *md;		//not used
	struct hb_asym_sm2_ctx	sm2_ctx;
	struct hb_asym_eddsa_ctx eddsa_ctx;
} hsm_asym_ec;

typedef struct hsm_asym_ecx_st {
	struct hb_crypto_st context;
	uint32_t algo;
	uint32_t flag;
    key_serial_t 	keyid;
    key_serial_t 	peer_keyid;
	uint32_t curve;
	uint32_t is_private;
	struct hb_asym_eddsa_ctx eddsa_ctx;
} hsm_asym_ecx;

/* engine key */
EVP_PKEY *hsm_engine_load_pubkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data);
EVP_PKEY *hsm_engine_load_privkey(ENGINE *engine, const char *priv_key,
											UI_METHOD *ui_method, void *callback_data);

void hsm_engine_print_openssl_errors(void);

#ifdef __cplusplus
}
#endif

#endif /* HB_HSM_INTERNAL_H */
