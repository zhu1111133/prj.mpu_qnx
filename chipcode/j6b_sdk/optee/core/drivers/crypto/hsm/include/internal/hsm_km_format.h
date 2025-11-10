// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */
/**
 * @file hb_km_pta.h
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#ifndef __HSM_KM_FORMAT_H__
#define __HSM_KM_FORMAT_H__

#include <kernel/user_access.h>
#include <crypto/crypto.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/cache.h>
#include "mbedtls/cipher.h"
#include "mbedtls/rsa.h"
#include "mbedtls/ecp.h"
#include "mbedtls/ecdsa.h"
#include "mbedtls/pk.h"
#include "hsm_utils_mem.h"
#define  DOXYGEN 0
// #include <decaf/point_448.h>
//#include "mbedtls/base64.h"
//#include "mbedtls/asn1.h"
//#include "mbedtls/pem.h"

#define HSM_RSA_CRT_ELM_N      0
#define HSM_RSA_CRT_ELM_E      1
#define HSM_RSA_CRT_ELM_P      2
#define HSM_RSA_CRT_ELM_Q      3
#define HSM_RSA_CRT_ELM_DP     4
#define HSM_RSA_CRT_ELM_DQ     5
#define HSM_RSA_CRT_ELM_QP     6
#define HSM_RSA_CRT_ELM_D      7
#define HSM_RSA_CRT_ELM_NUM    8

#define HSM_ECC_ELM_X          0
#define HSM_ECC_ELM_Y          1
#define HSM_ECC_ELM_D          2
#define HSM_ECC_ELM_NUM        3

//ed25519/x25519/x448/ed448
#define HSM_EDX_ELM_PUB        0
#define HSM_EDX_ELM_PRIV       1
#define HSM_EDX_ELM_NUM        2

#define HSM_KM_ALIGN_SIZE        (4u)
// #define BYTE_ALIGN(x,a)		(((x) + ((a) - 1u)) & (~((a) - 1u)))

/*
 * Definition of a CAAM buffer type
 */
struct hsm_key_buf {
	uint8_t *data;	 /* Data buffer */
	paddr_t paddr;	 /* Physical address of the buffer */
	size_t  length;	 /* Number of bytes in the data buffer */
};

/*
 * Definition of the local RSA keypair
 *   Public Key Format: (n, e)
 *   Private Key Format #1: (n, d)
 *   Private Key Format #2: (p, q, dp, dq, qp)
 */
struct hsm_rsa_keypair {
	uint8_t format;	   /* NA:Define the Private Key Format (1, 2 or 3) */
	/*
		n;  Modulus [n = p * q]
		e;  Public Exponent 65537 <= e < 2^256
		d;  Private Exponent [d = 1/e mod LCM(p-1, q-1)];NA;
		p;  Private Prime p
		q;  Private Prime q
		dp; Private [dp = d mod (p-1)]
		dq; Private [dq = d mod (q-1)]
		qp; Private [qp = 1/q mod p]
	*/
	size_t elem_size[HSM_RSA_CRT_ELM_NUM];
	struct hsm_key_buf rsa_key_buf;
};

/*
 * Definition of the local ECC Keypair
 *   Public Key format (x, y)
 *   Private Key format (d)
 */
struct hsm_ecc_keypair {
	/*
		d;  Private key
		x;  Public Key format (x, y)
		y;  Public Key format (x, y)
	*/	
	size_t   elem_size[HSM_ECC_ELM_NUM];
	uint32_t ecc_curve;	        /* Curve type */
	struct hsm_key_buf ecc_key_buf;	
};

/*
	pub;  Public key
	priv; Private key
*/	
struct hsm_edx_keypair {
	size_t elem_size[HSM_EDX_ELM_NUM];
	uint32_t curve_type;	        /* Curve type */
	struct hsm_key_buf edx_key_buf;	
};

struct hsm_common_keyobj {
	size_t elem_size;
	struct hsm_key_buf com_key_buf;	
};
struct hsm_key_obj {
	void *key_attr;
	union
	{
		struct hsm_rsa_keypair      rsa_pair;     /**< rsa key pair. */
		struct hsm_ecc_keypair      ecc_pair;     /**< ecc key pair. */
		struct hsm_edx_keypair      edx448_pair;  /**< edx448 key pair. */
		struct hsm_edx_keypair      edx25519_pair;  /**< edx25519 key pair. */
		struct hsm_common_keyobj    sym_key;
		struct hsm_common_keyobj    exenc_key;
	} attr;
};

void hsm_km_kbuf_free(struct hsm_key_buf *buf);
TEE_Result hsm_km_rsa_key_bin2bin(struct hsm_rsa_keypair *outkey, uint8_t *key_data, size_t data_size, uint8_t key_type, uint32_t key_size_bit);
TEE_Result hsm_km_ecc_key_bin2bin(struct hsm_ecc_keypair *outkey, uint8_t *key_data, size_t data_size, uint8_t key_type, uint8_t curve_type);

TEE_Result hsm_km_sym_key_bin2bin(struct hsm_common_keyobj *outkey, uint8_t *key_data, uint32_t data_len, size_t size_bits);
TEE_Result hsm_km_edx_keypub_bin2bin(struct hsm_edx_keypair *outkey, uint8_t *key_data, uint32_t data_len, uint8_t key_type, uint8_t curve_type);
TEE_Result hsm_km_edx_keypair_bin2bin(struct hsm_edx_keypair *outkey, uint8_t *key_data, uint32_t data_len, uint8_t key_type, uint8_t curve_type);
TEE_Result hsm_km_kbuf_alloc(struct hsm_key_buf *buf, size_t size,uint8_t type);
TEE_Result hsm_km_rsa_keypair_alloc(struct hsm_rsa_keypair *key, uint32_t data_len, uint32_t key_size, uint8_t is_pub, uint8_t have_info);
TEE_Result hsm_km_ecc_keypair_alloc(struct hsm_ecc_keypair *key, uint32_t data_len, uint8_t key_type, uint8_t curve_type, uint8_t is_pub, uint8_t have_info);
TEE_Result hsm_km_sym_keyobj_alloc(struct hsm_common_keyobj *key, uint32_t data_len, size_t size_bits, uint8_t have_info);
TEE_Result hsm_km_edx_keyobj_alloc(struct hsm_edx_keypair *key, uint32_t data_len, uint8_t key_type, uint8_t curve_type, uint8_t is_pub, uint8_t have_info);
TEE_Result hsm_km_get_rsakey_size(uint32_t key_size_bit, uint16_t *sizew_n, uint16_t *sizew_e,uint16_t *sizew_elm);
TEE_Result hsm_km_get_ecckey_size(uint8_t key_type, uint8_t curve_type, uint16_t *sizew_pub, uint16_t *sizew_pri);
TEE_Result hsm_km_exenc_key_bin2bin(struct hsm_common_keyobj *outkey, uint8_t *key_data, uint32_t data_len);
#endif /* __HSM_KM_FORMAT_H__ */
