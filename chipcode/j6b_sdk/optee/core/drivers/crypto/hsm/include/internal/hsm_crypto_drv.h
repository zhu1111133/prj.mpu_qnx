#ifndef _HSM_CRYPTO_DRV_H_
#define _HSM_CRYPTO_DRV_H_

#include <tee/cache.h>

#include <crypto/crypto.h>
#include <tee_api_defines_extensions.h>
#include <drvcrypt.h>
#include "hsm_utils_mem.h"

#define HSM_DRV_CRYPTO_DUMPBUF(title, buf, len)                                        			\
	do {                                                                   				\
		void *_buf = (void *)(buf);                                  \
		size_t _len = (len > 128 ? 128 : len);                                  \
		CRYPTO_TRACE("%s @%p: %zu", title, _buf, _len);                \
		if (!buf) break;											\
		dhex_dump(NULL, 0, 0, _buf, _len);                             \
	} while (0)

#define TA_MAX_PATH_LEN         	128
#define TA_KEY_SIZE_128BIT		(128 / 8)
#define TA_KEY_SIZE_192BIT		(192 / 8)
#define TA_KEY_SIZE_256BIT		(256 / 8)

#define SZ_1K                   0x400U
#define SZ_8K                   0x2000U
#define SZ_1M                   0x100000U

#define HSM_BYTE_0( x ) ( (uint8_t) (   ( x )         & 0xff ) )
#define HSM_BYTE_1( x ) ( (uint8_t) ( ( ( x ) >> 8  ) & 0xff ) )
#define HSM_BYTE_2( x ) ( (uint8_t) ( ( ( x ) >> 16  ) & 0xff ) )
#define HSM_BYTE_3( x ) ( (uint8_t) ( ( ( x ) >> 24  ) & 0xff ) )

#define HSM_HASH_PRIMARY_INIT		0x01U
#define HSM_HASH_SECONDARY_INIT		0x02U
#define HSM_HASH_INIT_DONE			(HSM_HASH_PRIMARY_INIT | HSM_HASH_SECONDARY_INIT)

#define HSM_ECIES_INIT_DONE			0x01U
#define HSM_ECIES_SET_MODE_DONE		0x02U

/**
 * Put in memory a 32 bits unsigned integer in big-endian order.
 *
 * \param   n       32 bits unsigned integer to put in memory.
 * \param   data    Base address of the memory where to put the 32
 *                  bits unsigned integer in.
 * \param   offset  Offset from \p base where to put the most significant
 *                  byte of the 32 bits unsigned integer \p n.
 */
#define HSM_PUT_UINT32_BE( n, data, offset )                \
{                                                               \
    ( data )[( offset )    ] = HSM_BYTE_3( n );             \
    ( data )[( offset ) + 1] = HSM_BYTE_2( n );             \
    ( data )[( offset ) + 2] = HSM_BYTE_1( n );             \
    ( data )[( offset ) + 3] = HSM_BYTE_0( n );             \
}

#define EN_MODE_ENCRYPT		0U
#define EN_MODE_DECRYPT		1U
#define EN_MODE_SIGN		2U
#define EN_MODE_VERIFY		3U
#define EN_MODE_MAC			4U
#define EN_MODE_DIGEST		5U
#define EN_MODE_DERIVE		6U

#define HSM_GCM_IV_LENGTH	12U

/**
 * @struct gmac_ctx
 * Define the gmac context used in sm9 pta
 * @NO{S06E05C11}
 */
struct gmac_ctx {
	uint32_t		algo;				/**< sm9 algo */
	int64_t 		keyid;				/**< masterkey id, provided by key management module */

    uint8_t 		iv[16]; 			/**< own identity data */
    uint32_t 		ivlen;				/**< length of own identity */
};

struct ecies_ctx {
	uint32_t 	flag;
	uint32_t	algo;				/**< ecies tee algo */
	int64_t 	keyid;				/**< masterkey id, provided by key management module */
	uint32_t 	kdf_hash_mode;		/**< ecies cipher mode */
	uint32_t 	hmac_hash_mode;		/**< ecies mac mode */
	uint32_t	hmac_key_len;
	uint8_t		*kdf_share_info_data;
	uint32_t	kdf_share_info_len;
	uint8_t		*hmac_share_info_data;
	uint32_t	hmac_share_info_len;
	
	uint8_t 		*src;   			/**< pointer to input data */
	uint32_t  		srclen;       		/**< length of input data */

	uint8_t 		*dst;         		/**< pointer to ouput data */
	uint32_t  		*dstlen;      		/**< length of ouput data */
};


/**
 * @struct sm9_ctx
 * Define the sm9 context used in sm9 pta
 * @NO{S06E05C11}
 */
struct sm9_ctx {
	uint32_t		algo;				/**< sm9 algo */
	int64_t 		master_keyid;		/**< masterkey id, provided by key management module */

	uint32_t 		mode;				/**< encrypt, decrypt, sign, verify, kpp */

    uint8_t 		*id; 				/**< own identity data */
    uint32_t 		idlen;				/**< length of own identity */

	uint8_t 		*src;   			/**< pointer to input data */
	uint32_t  		srclen;       		/**< length of input data */

	uint8_t 		*dst;         		/**< pointer to ouput data */
	uint32_t  		*dstlen;      		/**< length of ouput data */

	/* sm9-kep */
	uint32_t		role;				/**< key exchange API role */
	int64_t 		own_eph_keyid;		/**< own ephemeral keyid, provided by key management module */
	int64_t 		peer_eph_keyid;		/**< friend ephemeral keyid, provided by key management module */
    uint8_t 		*peer_id; 			/**< friend identity data */
    uint32_t 		peer_idlen;			/**< length of friend identity */
};

/**
 * @NO{S06E08C02I}
 * @ASIL{B}
 * @brief sm9 encrypt data
 *
 * @param[in] enc_ctx sm9 encrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_sm9_encrypt(struct sm9_ctx *enc_ctx);

/**
 * @NO{S06E08C02I}
 * @ASIL{B}
 * @brief sm9 decrypt data
 *
 * @param[in] dec_ctx sm9 decrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_sm9_decrypt(struct sm9_ctx *dec_ctx);

/**
 * @NO{S06E08C02I}
 * @ASIL{B}
 * @brief sm9 sign operation
 *
 * @param[in] sign_ctx sm9 sign context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_sm9_sign(struct sm9_ctx *sign_ctx);

/**
 * @NO{S06E08C02I}
 * @ASIL{B}
 * @brief sm9 verify operation
 *
 * @param[in] verify_ctx sm9 verify context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_sm9_verify(struct sm9_ctx *verify_ctx);

/**
 * @NO{S06E08C06I}
 * @ASIL{B}
 * @brief sm9 key exchange operation
 *
 * @param[in] kpp_ctx sm9 key exchange context
 * @param[out] derive_key derive key data
 * @param[out] derive_keylen length of derive key
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_sm9_keyexchange(struct sm9_ctx *kpp_ctx, uint8_t *derive_keyid, uint32_t *derive_keylen);

TEE_Result hsm_gmac_generate_oneshot(struct gmac_ctx *ctx, uint8_t *msg, uint32_t pad_msg_len, uint32_t msg_len, uint8_t *mac, uint32_t *mac_len);

TEE_Result hsm_ecies_encrypt(struct ecies_ctx *ctx);

TEE_Result hsm_ecies_decrypt(struct ecies_ctx *ctx);

TEE_Result optee_hsm_ecies_encrypt(struct ecies_ctx *ctx);


TEE_Result tee_get_hsm_hash_type(uint32_t tee_hash_algo, uint32_t *hsm_hash_algo);

TEE_Result hsm_add_share_secret_keyid(int64_t key_id, uint32_t key_bit_len, int64_t *optee_key_id);
TEE_Result crypto_import_share_secret(uint32_t to_hsm, uint8_t *keydata, uint32_t keylen, int64_t *keyid);

TEE_Result hsm_check_ipc_ready(void);
#endif  // _HSM_CRYPTO_DRV_H_
