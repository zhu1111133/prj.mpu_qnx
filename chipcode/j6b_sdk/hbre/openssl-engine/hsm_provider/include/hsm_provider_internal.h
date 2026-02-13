/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_internal.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_INTERNAL_H
#define HSM_PROVIDER_INTERNAL_H

#include <string.h>
#include <stdio.h>
#include <openssl/crypto.h>
#include <openssl/proverr.h>
#include <openssl/core_dispatch.h>
#include <openssl/core_names.h>
#include <openssl/evp.h>
#include <openssl/err.h>
#include <openssl/provider.h>
#include <openssl/aes.h>
#include <openssl/params.h>
#include <openssl/modes.h>
#include <internal/refcount.h>

#include <hsm_provider.h>
#include <tee_client_api.h>
#include <hsm_crypto_interface.h>
#include <hb_st_key_manager.h>

#include <logging.h>

#ifdef __cplusplus
	extern "C" {
#endif

#define HSM_PROVIDER_DEBUG  0

#ifdef LOG_TAG
#undef LOG_TAG
#endif

#define LOG_TAG 					"[HSM_PROVIDER]"

#if HSM_PROVIDER_DEBUG
#ifdef Log_Debug
#undef Log_Debug
#endif

#define Log_Debug(...) 				printf(__VA_ARGS__);

#ifdef Log_Error
#undef Log_Error
#endif

#define Log_Error(...) 				printf(__VA_ARGS__);
#else
#ifdef Log_Debug
#undef Log_Debug
#endif

#define Log_Debug(...) 				ALOGD(__VA_ARGS__);

#ifdef Log_Error
#undef Log_Error
#endif

#define Log_Error(...) 				ALOGE(__VA_ARGS__);
#endif
/**
 * @ op_mode
 * Describe CA operation mode
 */
#define EN_MODE_ENCRYPT		0U		/**< encrypt */
#define EN_MODE_DECRYPT		1U		/**< decrypt */
#define EN_MODE_SIGN		2U		/**< sign */
#define EN_MODE_VERIFY		3U		/**< verify */
#define EN_MODE_MAC			4U		/**< hmac/gmac/cmac */
#define EN_MODE_DIGEST		5U		/**< hash */
#define EN_MODE_DERIVE		6U		/**< key exchange */

#define 	SZ_1K                     0x400U        /**< 1k size */
#define 	SZ_8K                     0x2000U       /**< 8k size */
#define 	SZ_16K                    0x4000U       /**< 16k size */
#define 	SZ_64K                    0x10000U      /**< 64k size */
#define 	SZ_1M                     0x100000U     /**< 1M size */
#define 	SZ_4G                     0x100000000U  /**< 4G size */

#define HSM_HMAC_ALGO	0U      /**< hmac algo */
#define HSM_CMAC_ALGO	1U      /**< cmac algo */

#define  	HSM_KEYID_SIZE			((int)sizeof(int64_t))   /**< hsm key size */
#define HSM_CRYPTO_CTX_FLAG_INIT_DONE         	0x2U         /**< complete init  */

# define OSSL_MAX_NAME_SIZE           50 /**< Algorithm name */
# define OSSL_MAX_ALGORITHM_ID_SIZE  256 /**< AlgorithmIdentifier DER */

#define KEY_SIZE_128BIT		16U		/**< key size 128 bits */
#define KEY_SIZE_192BIT		24U		/**< key size 192 bits */
#define KEY_SIZE_256BIT		32U		/**< key size 256 bits */

#define HSM_MAC_FIINAL_OUT_LENGTH 64  /**< hsm provider mac final length */

/**
 * @struct HSM_PROVIDER_CTX
 * @brief Define the descriptor of hsm provider context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;                   /**< provider lib context */
    const OSSL_CORE_HANDLE *core_handle;    /**< provider core handle */
} HSM_PROVIDER_CTX;

/**
 * @struct hsm_ctx_st
 * @brief Define the descriptor of hsm context.
 * @NO{S06EXXCXXI}
 */
typedef struct hsm_ctx_st {
	struct hb_crypto_st context;    /**< eddsa context */
	uint32_t flag;                  /**< eddsa flag */
} hb_hsm_ctx;

/**
 * @struct hb_asym_eddsa_ctx
 * @brief Define the descriptor of eddsa context.
 * @NO{S06EXXCXXI}
 */
struct hb_asym_eddsa_ctx {
	uint8_t		ph_flag;            /**< eddsa ph flag */
	uint8_t 	*eddsa_context;     /**< eddsa context */
    uint32_t 	eddsa_context_len;  /**< eddsa context size */
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get lib context
 *
 * @param[in] ctx: provider context
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline OSSL_LIB_CTX *ossl_prov_ctx_get0_libctx(HSM_PROVIDER_CTX *ctx)
{
    if (ctx == NULL) {
        printf("[%s:%d]\n", __func__, __LINE__);
        return NULL;
    }
    return ctx->libctx;
}

# define PROV_LIBCTX_OF(provctx)        \
    ossl_prov_ctx_get0_libctx((provctx)) /**< Get lib context */

int hsm_md_to_hmac_type(int md, uint32_t *algo);
int test_get_hash_block_size(uint32_t algo, size_t *block_size);
void params_name_print(char *name, const unsigned char *desc, size_t dlen);
void free_vp(void **vp);

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_INTERNAL_H */
