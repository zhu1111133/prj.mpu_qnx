// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019-2020, Linaro Limited
 */

#include <assert.h>
#include <string.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <util.h>
#include <tee/cache.h>
#include <crypto/crypto.h>
#include <mbedtls/pk.h>
#include <mbedtls/rsa.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include "include/hb_hbm_parser.h"
#include "include/hb_hbm_decrypt.h"
#include "include/hb_hbm_firewall.h"
#include "include/hb_hash.h"

#define CHECK_RES(res)  do{ \
		if (res != TEE_SUCCESS) { \
			EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res); \
			return res; \
		} \
	}while(0)

#define SECKEY_SKP_BPU_CTX_ID 0
#define SZ_512K (512 * 1024)
#define PUBKEY_PEM_SIZE 294

#define DEBUG_TEST_J6 1

static uint8_t signature[TEE_RSA2048_SIG_SIZE] = {0};

static int32_t hb_bpu_sha256(void *src, size_t len, void *dst)
{
	int32_t res;
	struct crypto_hash_ctx *ctx;
	res = crypto_hash_alloc_ctx((void **)&ctx, TEE_ALG_SHA256, 1);
	CHECK_RES(res);
	res = crypto_hash_init(ctx);
	CHECK_RES(res);
	res = crypto_hash_update(ctx, src, len);
	CHECK_RES(res);
	res = crypto_hash_final(ctx, dst, TEE_SHA256_HASH_SIZE);
	CHECK_RES(res);
	crypto_hash_free_ctx(ctx);
	return res;
}


/*bpu sign use rsa_nopadding, which actually is decrypt with priv key*/
/*so, in dec sign process, should be rsanopad_encrypt*/
static TEE_Result hb_bpu_rsa2048_decsign(uint8_t *key_pub, uint32_t key_buf_sz, uint8_t *src, uint32_t srclen,
								uint8_t *dst, uint32_t dstlen)
{
	TEE_Result res = TEE_SUCCESS;
	struct rsa_public_key rsa_pub;
	size_t ldlen = dstlen;
	int32_t loop;
	mbedtls_pk_context pk;
	mbedtls_rsa_context *rsa_ctx;

	if(key_pub == NULL || src == NULL || dst == NULL) {
		EMSG("%s %d:input pointer NULL\n", __func__, __LINE__);
		return TEE_ERROR_BAD_FORMAT;
	}

	IMSG("keypub 0x%x, 0x%x, 0x%x, 0x%x, size 0x%x\n", key_pub[0], key_pub[1], key_pub[2], key_pub[3], key_buf_sz);
	mbedtls_pk_init(&pk);
	res = mbedtls_pk_parse_public_key(&pk, key_pub, key_buf_sz);
	if (res != 0) {
		EMSG("%s %d:parse rsa public key failed, res 0x%x\n", __func__, __LINE__, res);
		res = TEE_ERROR_BAD_FORMAT;
		return res;
	}

	res = crypto_acipher_alloc_rsa_public_key(&rsa_pub, RSA2048_KEYBITS);
	if(res) {
		EMSG("%s %d:crypto_acipher_alloc_rsa_public_key failed,res 0x%x\n",
			__func__, __LINE__, res);
		return res;
	}

	rsa_ctx = pk.pk_ctx;
	crypto_bignum_copy(rsa_pub.e, (void *)&rsa_ctx->E);
	crypto_bignum_copy(rsa_pub.n, (void *)&rsa_ctx->N);

	res = crypto_acipher_rsanopad_encrypt(&rsa_pub,
						src, srclen,
						dst, &ldlen);
	if (res) {
		EMSG("%s %d:rsaes_decrypt failed!res 0x%x\n", __func__, __LINE__, res);
	}

	if(res == TEE_SUCCESS && ldlen != TEE_RSA2048_SIG_SIZE) {
		IMSG("dec sign len not 256, mov dst to right place\n");
		for(loop = 0; loop < TEE_SHA256_HASH_SIZE; loop++) {
			dst[dstlen - loop - 1] = dst[ldlen - loop - 1];
		}
	}

	crypto_acipher_free_rsa_public_key(&rsa_pub);
	//IMSG("ldlen %ld, dstlen %d, srclen %d\n", ldlen, dstlen, srclen);
	//dhex_dump(__func__, __LINE__, TRACE_LEVEL, dst, dstlen);
	return res;
}

static TEE_Result hb_bpu_aes_cipher_dec(void *cipher_text, void *plain_text, uint32_t text_len,
			uint8_t *key, uint8_t *iv)
{
	TEE_Result res = TEE_SUCCESS;
	struct crypto_cipher_ctx *ctx = NULL;

	if(text_len % AES128_CBC_ALAIGN != 0) {
		EMSG("%s %d:data should alaign 16\n", __func__, __LINE__);
		return TEE_ERROR_BAD_FORMAT;
	}
	res = crypto_aes_cbc_alloc_ctx(&ctx);
	if (res) {
		EMSG("%s:cipher_alloc_ctx failed!res 0x%x\n", __func__, res);
		return res;
	}
	res = crypto_cipher_init(ctx, TEE_MODE_DECRYPT,
			      key, AES128_KEYLEN,
			      NULL, 0, iv, AES128_IVLEN);
	if (res) {
		EMSG("%s:setkey failed!res 0x%x\n", __func__, res);
		goto _exit;
	}

	res = crypto_cipher_update(ctx, TEE_ALG_AES_CBC_NOPAD,
				true, cipher_text,
				text_len, plain_text);
	if (res) {
		EMSG("%s:encrypt failed!res 0x%x\n", __func__, res);
		goto _exit;
	}

	crypto_cipher_final(ctx);;
	dhex_dump(__func__, __LINE__, TRACE_LEVEL, plain_text, 64);
_exit:
	crypto_cipher_free_ctx(ctx);
	return res;
}

TEE_Result efuse_bank_read(uint32_t chip, uint32_t bank_num, uint32_t *value)
{
    if(chip == 1 && bank_num == 28)
	{
		*value = 0xabf8500;
	}
	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief
 *
 * @param[in] msg: input msg buffer
 * @param[in] msg_len: msg length
 * @param[in] golden: digest to be compared
 *
 * @retval =0: Consistent with the comparison value
 * @retval <0: Not consistent with the comparison value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_bpu_hash_cmp(uintptr_t msg, uint32_t msg_len, uint8_t *golden)
{
	TEE_Result ret;
	uint8_t hsh[32] __attribute__ ((aligned (8))) = {0};

	ret = hb_bpu_sha256((void *) (uintptr_t)msg, msg_len, hsh);
	if (ret) {
		EMSG("secboot_hash failed with status %d\n", ret);
		return ret;
	}

#ifdef BPU_DEC_DEBUG
	dump_hash("calc hash:", hsh);
	dump_hash("gloden hash:", &golden[TEE_RSA2048_SIG_SIZE - TEE_SHA256_HASH_SIZE]);
#endif
	//IMSG("golden: %d, %d\n", TEE_RSA2048_SIG_SIZE, TEE_SHA256_HASH_SIZE);
	//dhex_dump(__func__, __LINE__, TRACE_LEVEL, &golden[TEE_RSA2048_SIG_SIZE - TEE_SHA256_HASH_SIZE], TEE_SHA256_HASH_SIZE);
	//IMSG("hsh:\n");
	//dhex_dump(__func__, __LINE__, TRACE_LEVEL, hsh, TEE_SHA256_HASH_SIZE);

	if(memcmp(&golden[TEE_RSA2048_SIG_SIZE - TEE_SHA256_HASH_SIZE],
			hsh, TEE_SHA256_HASH_SIZE)) {
		IMSG("%s %d:hash compare failed!\n", __func__, __LINE__);
		return TEE_ERROR_MAC_INVALID;
	} else {
		return TEE_SUCCESS;
	}
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief verify the signature of hbm
 *
 * @param[in] BPU image parse info
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hb_verify_bpu_sign(struct bpu_load_info *auth_info)
{
    TEE_Result res = TEE_SUCCESS;
    res = hb_bpu_rsa2048_decsign((uint8_t *)auth_info->pubkey, PUBKEY_PEM_SIZE, auth_info->signature_addr,
        TEE_RSA2048_SIG_SIZE, signature, TEE_RSA2048_SIG_SIZE);
    res = hb_bpu_hash_cmp((uintptr_t)auth_info->verify_src_addr, auth_info->verify_src_size, signature);
    return res;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Calculate hash and compare with pre-stored value
 *
 * @param[in] auth_info: hbm info struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hb_verify_bpu_hbm(struct bpu_load_info *auth_info)
{
	int err = 0;
	uint8_t hash[TEE_SHA256_HASH_SIZE] = {0};
	struct bpu_certi_content *tmp = NULL;

#if DEBUG_TEST_J6
	IMSG("auth_info->hbm_hash_type is %d\n", auth_info->hbm_hash_type);
	IMSG("auth_info->hbm_start_addr is %p\n", auth_info->hbm_start_addr);
	IMSG("auth_info->hbm_size is %d\n", auth_info->hbm_size);
#endif

	err = hb_hash(auth_info->hbm_start_addr, auth_info->hbm_size, hash, hb_bpu_sha256);
	if (err)
		return err;

    tmp = (struct bpu_certi_content*)(void*)(auth_info->verify_src_addr);
	IMSG("%s %d:auth_info hbm_hash_type %d\n", __func__, __LINE__, auth_info->hbm_hash_type);
	if (auth_info->hbm_hash_type) {
		if (memcmp(tmp->model_hash, hash, sizeof(hash))) {
#if DEBUG_TEST_J6
			IMSG("%s %d:calc hash:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, hash, sizeof(hash));
			IMSG("%s %d:tmp->model_hash_part:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, tmp->model_hash_part, sizeof(hash));
			IMSG("%s %d:tmp->model_hash:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, tmp->model_hash, sizeof(hash));
#endif
			return -EKEYREJECTED;
		}
	} else {
		if (memcmp(tmp->model_hash_part, hash, sizeof(hash))) {
#if DEBUG_TEST_J6
			IMSG("%s %d:calc hash:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, hash, sizeof(hash));
			IMSG("%s %d:tmp->model_hash_part:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, tmp->model_hash_part, sizeof(hash));
			IMSG("%s %d:tmp->model_hash:\n", __func__, __LINE__);
			dhex_dump(__func__, __LINE__, TRACE_LEVEL, tmp->model_hash, sizeof(hash));
#endif
			return -EKEYREJECTED;
		}
	}
	return 0;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Decrypt the bpu image to the specified address
 *
 * @param[in] auth_info: bpu info struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hb_decrypt_bpu_img(struct bpu_load_info *auth_info)
{
	int err = 0;

#if DEBUG_TEST
	dump_bpu_auth_info(auth_info);
#endif

#if DEBUG_TEST
	dumphex("inst enc data", (uint8_t *)auth_info->inst_enc_data_addr, 256);
	INFO("********auth_info->hbm_enc_type:%d\n", auth_info->hbm_enc_type);
#endif
	IMSG("%s %d: auth_info->inst_load_addr 0x%lx, auth_info->inst_enc_data_addr 0x%lx, auth_info->inst_load_size 0x%x\n",
		__func__, __LINE__, auth_info->inst_load_addr, auth_info->inst_enc_data_addr, auth_info->inst_load_size);
	IMSG("%s %d: auth_info->par_load_addr 0x%lx, auth_info->par_enc_data_addr 0x%lx, auth_info->par_load_size 0x%x\n",
		__func__, __LINE__, auth_info->par_load_addr, auth_info->par_enc_data_addr, auth_info->par_load_size);

	if(auth_info->inst_load_addr != auth_info->inst_enc_data_addr) {
		memcpy((void *)auth_info->inst_load_addr, (void *)auth_info->inst_enc_data_addr, auth_info->inst_load_size);
		cache_operation(TEE_CACHEFLUSH, (void*)auth_info->inst_load_addr, auth_info->inst_load_size);
	} else {
		IMSG("%s %d: inst_load_addr enc and dec addr is same\n", __func__, __LINE__);
	}

	if(auth_info->par_load_addr != auth_info->par_enc_data_addr) {
		memcpy((void *)auth_info->par_load_addr, (void *)auth_info->par_enc_data_addr, auth_info->par_load_size);
		cache_operation(TEE_CACHEFLUSH, (void*)auth_info->par_load_addr, auth_info->par_load_size);
	} else {
		IMSG("%s %d: par_load_addr enc and dec addr is same\n", __func__, __LINE__);
	}
	//Todo:Get hbm key
	if (auth_info->hbm_enc_type) {
		err = hb_bpu_aes_cipher_dec((uint8_t *)auth_info->inst_load_addr,(uint8_t *)auth_info->inst_load_addr,
				auth_info->inst_load_size, auth_info->aes_key, auth_info->aes_iv);
		if (err != 0) {
			EMSG("decrypt fail\n");
			return err;
		}

		err = hb_bpu_aes_cipher_dec((uint8_t *)auth_info->par_load_addr, (uint8_t *)auth_info->par_load_addr,
				auth_info->par_load_size, auth_info->aes_key, auth_info->aes_iv);
		if (err != 0) {
			EMSG("decrypt fail\n");
			return err;
		}
	} else {
#if DEBUG_TEST
		dumphex("inst load data", (uint8_t *)auth_info->inst_load_addr, 256);
		dumphex("aes_iv", (uint8_t *)auth_info->aes_iv, 16);
		INFO("auth_info->hbm_inst_enc_size: %d\n", auth_info->hbm_inst_enc_size);
#endif
		err = hb_bpu_aes_cipher_dec((uint8_t *)auth_info->inst_load_addr, (uint8_t *)auth_info->inst_load_addr,
				auth_info->hbm_inst_enc_size, auth_info->aes_key, auth_info->aes_iv);
		if (err != 0) {
			EMSG("decrypt fail\n");
			return err;
		}
#if DEBUG_TEST
		dumphex("inst load data", (uint8_t *)auth_info->inst_load_addr, 256);
#endif
	}

	return err;
}

