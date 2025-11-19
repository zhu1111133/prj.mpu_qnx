/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_dgst.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_DGST_H
#define HSM_PROVIDER_DGST_H

#include "hsm_provider_internal.h"

#ifdef __cplusplus
	extern "C" {
#endif

/**
 * @enum hsm digest
 * Describe hsm digest id
 */
enum {
	DGST_SHA224 = 0,	/**< digest sha224 */
	DGST_SHA256,		/**< digest sha256 */
	DGST_SHA384,		/**< digest sha384 */
	DGST_SHA512,		/**< digest sha512 */
	DGST_SHA3_224,		/**< digest sha3 224 */
	DGST_SHA3_256,		/**< digest sha3 256 */
	DGST_SHA3_384,		/**< digest sha3 384 */
	DGST_SHA3_512,		/**< digest sha3 512 */
	DGST_SM3,			/**< digest sm3 */
    DGST_MAX			/**< digest max number */
};

#define HSM_SHA224_DIGEST_LENGTH		28	/**< digest sha224 length */
#define HSM_SHA256_DIGEST_LENGTH		32	/**< digest sha256 length */
#define HSM_SHA384_DIGEST_LENGTH		48	/**< digest sha384 length */
#define HSM_SHA512_DIGEST_LENGTH		64	/**< digest sha512 length */
#define HSM_SHA3_224_DIGEST_LENGTH		28	/**< digest sha3 224 length */
#define HSM_SHA3_256_DIGEST_LENGTH		32	/**< digest sha3 256 length */
#define HSM_SHA3_384_DIGEST_LENGTH		48	/**< digest sha3 384 length */
#define HSM_SHA3_512_DIGEST_LENGTH		64	/**< digest sha3 512 length */
#define HSM_SM3_DIGEST_LENGTH			32	/**< digest sm3 length */

#define HSM_SHA224_BLOCK_SIZE		64	/**< digest sha224 block size */
#define HSM_SHA256_BLOCK_SIZE		64	/**< digest sha256 block size */
#define HSM_SHA384_BLOCK_SIZE		128	/**< digest sha384 block size */
#define HSM_SHA512_BLOCK_SIZE		128	/**< digest sha512 block size */
#define HSM_SHA3_224_BLOCK_SIZE		144	/**< digest sha3 224 block size */
#define HSM_SHA3_256_BLOCK_SIZE		136	/**< digest sha3 256 block size */
#define HSM_SHA3_384_BLOCK_SIZE		104	/**< digest sha3 384 block size */
#define HSM_SHA3_512_BLOCK_SIZE		72	/**< digest sha3 512 block size */
#define HSM_SM3_BLOCK_SIZE			64	/**< digest sm3 block size */

#define HSM_DGST_MAX_BLOCK_SIZE		HSM_SHA3_224_BLOCK_SIZE /**< digest max block size */

#define PROV_DIGEST_FLAG_XOF             0x0001 /**< digest flag xof*/
#define PROV_DIGEST_FLAG_ALGID_ABSENT    0x0002 /**< digest flag algid absent*/

/**
 * @struct hb_hsm_dgst_ctx
 * @brief Define the descriptor of hsm digest context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
	hb_hsm_ctx		tee_ctx;		/**< tee context */
    unsigned char  	buf[HSM_DGST_MAX_BLOCK_SIZE];	/**< The remaining buffer */
    size_t          buflen;							/**< The data left in buffer */
	size_t 			block_size;		/**< block size */
	size_t 			digest_len;		/**< digest length */
} hb_hsm_dgst_ctx;

/**
 * @struct PROV_HSM_DGST_CTX
 * @brief Define the descriptor of hsm digest context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    hb_hsm_dgst_ctx actx; /**< digest conetxt */
} PROV_HSM_DGST_CTX;

/**
 * @global_var hsm dgest sha224 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha224_functions[];

/**
 * @global_var hsm dgest sha256 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha256_functions[];

/**
 * @global_var hsm dgest sha384 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha384_functions[];

/**
 * @global_var hsm dgest sha512 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha512_functions[];

/**
 * @global_var hsm dgest sha3 224 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha3_224_functions[];

/**
 * @global_var hsm dgest sha3 256 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha3_256_functions[];

/**
 * @global_var hsm dgest sha3 384 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha3_384_functions[];

/**
 * @global_var hsm dgest sha3 512 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sha3_512_functions[];

/**
 * @global_var hsm dgest sm3 functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_sm3_functions[];

/**
 * @global_var hsm dgest mac functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_dgest_mac_functions[];

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_DGST_H */
