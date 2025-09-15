/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 /**
 * @file hsm_provider_pkey_kmgmt.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_PKEY_KMGMT_H
#define HSM_PROVIDER_PKEY_KMGMT_H

#include <internal/refcount.h>

#include "hsm_provider_internal.h"
#include "hsm_provider_pkey_ecc.h"
#include "hsm_provider_pkey_ecx.h"
#include "hsm_provider_pkey_rsa.h"
#include "hsm_provider_pkey_sm2.h"

#ifdef __cplusplus
	extern "C" {
#endif

/**
 * @struct PROV_CIPHER
 * @brief Define the descriptor of cipher context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    const EVP_CIPHER *cipher;   /**< cipher */
    EVP_CIPHER *alloc_cipher;   /**< fetched cipher */
} PROV_CIPHER;

/**
 * @struct mac_gen_ctx
 * @brief Define the descriptor of mac context.
 * @NO{S06EXXCXXI}
 */
struct mac_gen_ctx {
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
    int selection;          /**< mac selection */
	key_serial_t keyid;     /**< mac key id */
    size_t keylen;          /**< the length of key id */
    char cipher[64];        /**< the length of key id */
    size_t cipher_set;      /**< cipher name is set */
    char digest[64];        /**< the name of digest */
    size_t digest_set;      /**< digest name is set */
};

/**
 * @struct mac_key_st
 * @brief Define the descriptor of mac key context.
 * @NO{S06EXXCXXI}
 */
struct mac_key_st {
    CRYPTO_RWLOCK *lock;    /**< mac read write lock */
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
	key_serial_t keyid;     /**< mac key id */
    size_t keylen;          /**< the length of key id */
    char cipher[64];        /**< the length of key id */
    size_t cipher_set;      /**< cipher name is set */
    char digest[64];        /**< the name of digest */
    size_t digest_set;      /**< digest name is set */
};

typedef struct mac_key_st HSM_MAC_KEY;

/**
 * @global_var hsm cmac legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_cmac_legacy_keymgmt_functions[];

/**
 * @global_var hsm mac legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_mac_legacy_keymgmt_functions[];

/**
 * @struct ecc_gen_ctx
 * @brief Define the descriptor of ecc context.
 * @NO{S06EXXCXXI}
 */
struct ecc_gen_ctx {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    key_serial_t 	keyid;          /**< ecc key id */
    key_serial_t peer_keyid;		/**< the peer key id */
    unsigned char dgst[64];         /**< ecc digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider ecc name */
    int gname_set;                   /**< is group name set */
    int selection;
};

/**
 * @struct ecc_key_st
 * @brief Define the descriptor of ecc key context.
 * @NO{S06EXXCXXI}
 */
struct ecc_key_st {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    hsm_asym_ec hsm_ec;             /**< ecc context */
    size_t keylen;                  /**< the length of key id */
    unsigned char dgst[64];         /**< ecc digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider ecc name */
    int gname_set;                   /**< is group name set */
};
typedef struct ecc_key_st HSM_ECC_KEY;

/**
 * @global_var hsm ecc legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_ecc_legacy_keymgmt_functions[];

/**
 * @struct hsm_ecx_gen_ctx
 * @brief Define the descriptor of ecx context.
 * @NO{S06EXXCXXI}
 */
struct hsm_ecx_gen_ctx {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    key_serial_t 	keyid;          /**< ecx key id */
    key_serial_t peer_keyid;		/**< the peer key id */
    unsigned char dgst[64];         /**< ecx digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider ecx name */
    int gname_set;                   /**< is group name set */
    int selection;                  /**< ecx selection*/
    struct hb_asym_eddsa_ctx eddsa_ctx; /**< eddsa context*/
};

/**
 * @struct hsm_ecx_key_st
 * @brief Define the descriptor of ecx key context.
 * @NO{S06EXXCXXI}
 */
struct hsm_ecx_key_st {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    hsm_asym_ecx hsm_ecx;           /**< ecx context */
    size_t keylen;                  /**< the length of key id */
    unsigned char dgst[64];         /**< ecx digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider ecx name */
    int gname_set;                   /**< is group name set */
};
typedef struct hsm_ecx_key_st HSM_ECX_KEY;

/**
 * @global_var hsm ecx legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_ecx_legacy_keymgmt_functions[];

/**
 * @struct hsm_rsa_gen_ctx
 * @brief Define the descriptor of rsa context.
 * @NO{S06EXXCXXI}
 */
struct hsm_rsa_gen_ctx {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    unsigned char dgst[64];         /**< rsa digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider rsa name */
    int selection;                  /**< ecx selection*/
    hsm_asym_rsa rsa_ctx;           /**< rsa context */
};

/**
 * @struct hsm_rsa_key_st
 * @brief Define the descriptor of rsa key context.
 * @NO{S06EXXCXXI}
 */
struct hsm_rsa_key_st {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    hsm_asym_rsa rsa_key;           /**< rsa key id */
    size_t keylen;                  /**< the length of key id */
    unsigned char dgst[64];         /**< rsa digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider rsa name */
};
typedef struct hsm_rsa_key_st HSM_RSA_KEY;

/**
 * @global_var hsm rsa legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_rsa_legacy_keymgmt_functions[];

/**
 * @struct PROV_ECX_CTX
 * @brief Define the descriptor of ecx context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    hsm_asym_ecx hsm_local_ecx;      /**< ecx context */
    unsigned char group_name[64];    /**< provider rsa name */
    int evp_type;                    /**< provider ecx type */
} PROV_ECX_CTX;

/**
 * @global_var x25519 keyexch functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_x25519_keyexch_functions[];

/**
 * @global_var x448 keyexch functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_x448_keyexch_functions[];

/**
 * @enum kdf_type
 * Describe kdf type
 */
enum kdf_type {
    PROV_ECDH_KDF_NONE = 0,  /**< ecdh kdf none */
    PROV_ECDH_KDF_X9_63      /**< ecdh kdf x9 63 */
};

/**
 * @struct PROV_ECDH_CTX
 * @brief Define the descriptor of ecdh context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;            /**< provider lib context */
	hsm_asym_ec hsm_ecdh;            /**< ecdh context */
    unsigned char group_name[64];    /**< provider ecdh name */
	uint32_t ecc_algo;               /**< ecc algo */
} PROV_ECDH_CTX;

/**
 * @global_var hsm ecdh legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_ecdh_keyexch_functions[];

/**
 * @struct hsm_sm2_gen_ctx
 * @brief Define the descriptor of rsa context.
 * @NO{S06EXXCXXI}
 */
struct hsm_sm2_gen_ctx {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    unsigned char dgst[64];         /**< sm2 digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider sm2 name */
    hsm_asym_sm2 sm2_ctx;            /**< sm2 context */
};

/**
 * @struct hsm_sm2_key_st
 * @brief Define the descriptor of sm2 key context.
 * @NO{S06EXXCXXI}
 */
struct hsm_sm2_key_st {
    OSSL_LIB_CTX *libctx;           /**< provider lib context */
    hsm_asym_sm2 sm2_key;           /**< sm2 key id */
    size_t keylen;                  /**< the length of key id */
    unsigned char dgst[64];         /**< sm2 digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider sm2 name */
};
typedef struct hsm_sm2_key_st HSM_SM2_KEY;

/**
 * @global_var sm2 keyexch functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_sm2_keyexch_functions[];

/**
 * @global_var sm2 legacy keymgmt functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_sm2_legacy_keymgmt_functions[];
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_PKEY_KMGMT_H */
