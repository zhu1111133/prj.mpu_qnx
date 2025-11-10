/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 /**
 * @file hsm_provider_pkey_sm2.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_SM2_H
#define HSM_PROVIDER_SM2_H

#include "hsm_provider_internal.h"

#ifdef __cplusplus
	extern "C" {
#endif

#define SM2_POINT_UNCOMPRESSED        	(4U)	/**< sm2 point uncompressed */
#define SM2_KEY_BYTE_LEN				(32)	/**< sm2 key byte length */

#define HSM_SM2_MAX_SIGNATURE_LENGTH 	132	/**<  max signature length */
#define HSM_SM2_EXCH_MAX_OUTLENGTH 	    32	/**<  sm2 ecxh max out length */

/* The default user id as specified in GM/T 0009-2012 */
#define SM2_DEFAULT_USERID "1234567812345678" 	/**<  sm2 default userid */
#define SM2_DEFAULT_USERID_LEN 16				/**<  sm2 default userid length*/

/**
 * @struct hb_asym_sm2_ctx
 * @brief Define the descriptor of sm2 context.
 * @NO{S06EXXCXXI}
 */
struct hb_asym_sm2_ctx {
	uint8_t *id;						/**< the point of id */
    uint32_t id_len;					/**< id length */
	int id_set;							/**< is id set */
    key_serial_t local_eph_keyid;		/**< the local key id */
    key_serial_t peer_eph_keyid;		/**< the peer key id */
	int role;							/**< the role */
	uint8_t *initiator_id;				/**< the initiator id */
	uint32_t initiator_id_len;			/**< the initiator id length */
	uint8_t *responder_id;				/**< the responder id */
	uint32_t responder_id_len;			/**< the responder id length*/
};

/**
 * @struct hsm_asym_sm2_st
 * @brief Define the descriptor of sm2 context.
 * @NO{S06EXXCXXI}
 */
typedef struct hsm_asym_sm2_st {
	struct hb_crypto_st context;		/**< the crypto context */
	uint32_t algo;						/**< the algo of eddsa*/
	uint32_t flag;						/**< the flag of eddsa */
    key_serial_t keyid;					/**< the key id */
    key_serial_t peer_keyid;			/**< the peer key id */
	int nid;							/**< the nid of eddsa */
	uint32_t is_private;				/**< is peivate data */
	EVP_MD *md;							/**< evp mp */
	struct hb_asym_sm2_ctx	sm2_ctx;	/**< sm2 context */
} hsm_asym_sm2;

/**
 * @struct PROV_SM2_CTX
 * @brief Define the descriptor of sm2 context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
    hsm_asym_sm2 hsm_sm2;   /**< sm2 context */
    uint32_t mode;          /**< the mode of sm2 */
    void *data;             /**< update data */
    size_t data_len;        /**< update data length */
    unsigned char dgst[64];         /**< rsa digest name */
    int dgst_set;                   /**< is digest set */
} PROV_SM2_CTX;

/**
 * @global_var hsm sm2 signature functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_sm2_signature_functions[];

/**
 * @global_var hsm sm2 asym cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_sm2_asym_cipher_functions[];
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_SM2_H */
