/**
 * @file hsm_km_drv.c
 *
 * @NO{S06E08C01}
 * @ASIL{B}
 */ 
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <platform_config.h>
#include <utee_defines.h>
#include "hsm_interface.h"
#include "hsm_ipc_service.h"
#include "hsm_km_drv.h"

#include <utee_syscalls.h>
#include <tee_api.h>
#include <tee_api_types.h>
#include <tee/tee_obj.h>
#include <tee/tee_svc_cryp.h>
#include <tee/tee_cryp_pbkdf2.h>

#include "curve448_local.h"

#include <hb_km_secure_key.h>
#define LTC_NO_PROTOTYPES
#include <tomcrypt_private.h>
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * @def HSM_KM_HUK3_SLOT
 * HRK1 key slot owned by horizon
 */
#define HSM_KM_HUK3_SLOT         12
#define HSM_EDX448_SUPPORT       1

//#define HSM_KM_TEST
static Hsm_ReqType ipc_reqtype = HSM_IPC_REQTYPE_ASYNC_IRQ; //HSM_IPC_REQTYPE_ASYNC_IRQ; //HSM_IPC_REQTYPE_ASYNC_POLL //HSM_IPC_REQTYPE_ASYNC_IRQ

static uint8_t std_km_gcm_iv[12] __attribute__((aligned(4))) = {0xca, 0xfe, 0xba, 0xbe, 0xfa, 0xce, 0xdb, 0xad, 0xde, 0xca, 0xf8, 0x88};
static uint8_t std_km_aad[65] __attribute__((aligned(4))) = {
    0xfe, 0xed, 0xfa, 0xce, 0xde, 0xad, 0xbe, 0xef, 0xfe, 0xed, 0xfa, 0xce, 0xde, 0xad, 0xbe, 0xef, 0xab,
    0xad, 0xda, 0xd2, 0x7C, 0xA4, 0x8E, 0x82, 0x99, 0xFC, 0x5A, 0xD3, 0xE9, 0x08, 0xB7, 0x65, 0x1B, 0xfe,
    0xed, 0xfa, 0xce, 0xde, 0xad, 0xbe, 0xef, 0xfe, 0xed, 0xfa, 0xce, 0xde, 0xad, 0xbe, 0xef, 0xab, 0xad,
    0xda, 0xd2, 0x7C, 0xA4, 0x8E, 0x82, 0x99, 0xFC, 0x5A, 0xD3, 0xE9, 0x08, 0xB7, 0x65,
};

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#ifdef CFG_QEMU_EMU
TAILQ_HEAD(ipc_key_head, ipc_key_entry);

struct ipc_key_entry {
	uint64_t key_id;
	uint8_t  *key_data;
	uint32_t key_size;
	TAILQ_ENTRY(ipc_key_entry) link;
};

struct ipc_key_head key_head = {NULL, &key_head.tqh_first};

static uint32_t hsm_km_service_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType __unused *reply, uint32_t __unused addr_type)
{
	static int32_t i = 0;
	struct ipc_key_entry *entry;
	uint16_t pubsize, privsize;
	uint16_t sizeb_n = 0, sizeb_e = 0, sizeb_elm = 0;
	TEE_Result res;
	IMSG("%s %d Success\n", __func__, __LINE__);
	req->Result = HSM_RSP_OK;
	switch (req->HsmSrv.KmReq.Cmd) {
		case HSM_KM_CMD_EXPORT_KEY:
			DMSG("\n\n------------------HSM_KM_CMD_EXPORT_KEY-------------------\n\n");
			req->HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen = 1000;
			TAILQ_FOREACH(entry, &key_head, link) {
				DMSG("keyid: %ld", entry->key_id);
				if (entry->key_id == req->HsmSrv.KmReq.Srv.RevokeKeyReq.KeyHandle) {
					break;
				}
			}
			if (entry) {
				req->HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen = (uint16_t)entry->key_size;
				DMSG("entry->key_size %d %d", entry->key_size, req->HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);
				memcpy((void *)(uint64_t)req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyContainer.KeyContainerPtr, entry->key_data, req->HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);
				// DMSG("length %d", entry->key_size);
				// DMSG("%s", req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyContainer.KeyContainerPtr);
			}
			else {
				EMSG("Unknow entry-------------------------------");
			}
			break;
		case HSM_KM_CMD_GEN_KEK:
			DMSG("\n\n------------------HSM_KM_CMD_GEN_KEK-------------------\n\n");
			req->HsmSrv.KmReq.Srv.GenKekReq.KeyId = (uint32_t)i;
			++i;
			break;
		case HSM_KM_CMD_GEN_KEY:
			DMSG("\n\n------------------HSM_KM_CMD_GEN_KEY-------------------\n\n");
			req->HsmSrv.KmReq.Srv.GenKeyReq.KeyId = (uint32_t)i;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			entry = malloc(sizeof(struct ipc_key_entry));
			if (entry == NULL) {
				EMSG("malloc failed");
				return 0;
			}
			entry->key_id = (uint64_t)i;

			switch(req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyType) {
				case HSM_KEY_TYPE_AES:
				case HSM_KEY_TYPE_SYM:
				case HSM_KEY_TYPE_SM4:
				case HSM_KEY_TYPE_HMAC:
					entry->key_size = (uint32_t)req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyBitLen / 8u;
					break;
				case HSM_KEY_TYPE_ED25519_PUB:
				case HSM_KEY_TYPE_ED25519_PAIR:
				case HSM_KEY_TYPE_X25519_PUB:
				case HSM_KEY_TYPE_X25519_PAIR:
				case HSM_KEY_TYPE_ECC_PAIR:
				case HSM_KEY_TYPE_ECC_PUB:
					res = hsm_km_get_ecckey_size(req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyType, req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.m.CurveType, &pubsize, &privsize);
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					if(res != TEE_SUCCESS) {
						EMSG("%s:hsm_km_get_ecckey_size fail\n",__func__);
						return 0;
					}
					entry->key_size = (uint32_t)pubsize + privsize;
					break;
				case HSM_KEY_TYPE_RSA_PAIR:
				case HSM_KEY_TYPE_RSA_PUB:
					DMSG("req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyBitLen %d", req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyBitLen);
					res = hsm_km_get_rsakey_size(req->HsmSrv.KmReq.Srv.GenKeyReq.KeyInfo.KeyProps.KeyBitLen, &sizeb_n, &sizeb_e, &sizeb_elm);
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					if(res != TEE_SUCCESS) {
						EMSG("%s:hsm_km_get_rsakey_size fail\n",__func__);
						return 0;
					}
					entry->key_size = 2u * (uint32_t)sizeb_n + sizeb_e + sizeb_elm*5u;
					break;
				default:
					//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
					break;
			}
			DMSG("gen key len %d", entry->key_size);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			entry->key_data = malloc(entry->key_size);
			TAILQ_INSERT_TAIL(&key_head, entry, link);
			++i;
			break;
		case HSM_KM_CMD_IMPORT_KEY:
			DMSG("\n\n------------------HSM_KM_CMD_IMPORT_KEY-------------------\n\n");
			req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyId = (uint32_t)i;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			entry = malloc(sizeof(struct ipc_key_entry));
			entry->key_id = (uint64_t)i;
			entry->key_size = req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyContainer.KeyContainerLen;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			entry->key_data = malloc(entry->key_size);
			memcpy(entry->key_data, (void *)(uint64_t)req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyContainer.KeyContainerPtr, req->HsmSrv.KmReq.Srv.ImportKeyReq.KeyContainer.KeyContainerLen);
			DMSG("key len %d", entry->key_size);
			// DHEXDUMP(entry->key_data, entry->key_size);
			TAILQ_INSERT_TAIL(&key_head, entry, link);
			++i;
			break;
		case HSM_KM_CMD_DELETE_KEY:
			TAILQ_FOREACH(entry, &key_head, link) {
				// DMSG("keyid: %d", entry->key_id);
				if (entry->key_id == req->HsmSrv.KmReq.Srv.RevokeKeyReq.KeyHandle) {
					break;
				}
			}
			if (entry) {
				DMSG("free keyid %ld", entry->key_id);
				free(entry->key_data);
				TAILQ_REMOVE(&key_head, entry, link);
				free(entry);
				DMSG("free success");
			} else {
				DMSG("no keyid %d", req->HsmSrv.KmReq.Srv.RevokeKeyReq.KeyHandle);
			}
			break;
		default:
			DMSG("Unknow cmd");
			break;
	}
	// reply->Result = HSM_RSP_OK;
	return 0;
}
#endif
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key type to hsm key type
 *
 * @param[in] tee_key_type: key type in tee
 * @param[out] hsm_key_type: key type in hsm
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
TEE_Result hsm_km_key_tee2hsm(uint8_t *hsm_key_type, uint32_t tee_key_type)
{
	if (hsm_key_type == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (tee_key_type) {
		case TEE_TYPE_AES:
			*hsm_key_type = HSM_KEY_TYPE_AES;
			break;
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_HMAC_MD5:
			*hsm_key_type = HSM_KEY_TYPE_SYM;
			break;
		case TEE_TYPE_SM4:
			*hsm_key_type = HSM_KEY_TYPE_SM4;
			break;
		case TEE_TYPE_GENERIC_SECRET:
			*hsm_key_type = HSM_KEY_TYPE_SHARED_SECRET;
			break;
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_HMAC_SM3:
			*hsm_key_type = HSM_KEY_TYPE_HMAC;
			break;
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_SM2_PAIR;
			break;
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_SM2_PUB;
			break;
		case TEE_TYPE_ED25519_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_ED25519_PUB;
			break;
		case TEE_TYPE_ED25519_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_ED25519_PAIR;
			break;
		case TEE_TYPE_X25519_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_X25519_PUB;
			break;
		case TEE_TYPE_X25519_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_X25519_PAIR;
			break;
		case TEE_TYPE_X448_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_X448_PAIR;
			break;
		case TEE_TYPE_X448_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_X448_PUB;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_ED448_PAIR;
			break;
		case TEE_TYPE_ED448_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_ED448_PUB;
			break;
		case TEE_TYPE_RSA_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_RSA_PAIR;
			break;
		case TEE_TYPE_RSA_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_RSA_PUB;
			break;
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_ECDH_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_ECC_PAIR;
			break;

		case TEE_TYPE_ECDSA_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_ECC_PUB;
			break;
		case TEE_TYPE_SM9_DSA_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MSIGN_PUB;
			break;
		case TEE_TYPE_SM9_DSA_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MSIGN_PAIR;
			break;
		case TEE_TYPE_SM9_KEP_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MEXC_PUB;
			break;
		case TEE_TYPE_SM9_KEP_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MEXC_PAIR;
			break;
		case TEE_TYPE_SM9_PKE_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MENC_PUB;
			break;
		case TEE_TYPE_SM9_PKE_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_SM9_MENC_PAIR;
			break;
		case TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY:
			*hsm_key_type = HSM_KEY_TYPE_SM9_TEXC_PUB;
			break;
		case TEE_TYPE_SM9_TEM_KEP_KEYPAIR:
			*hsm_key_type = HSM_KEY_TYPE_SM9_TEXC_PAIR;
			break;
		default:
			return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
TEE_Result hsm_km_key_hsm2tee(uint32_t *tee_key_type, uint8_t hsm_key_type)
{
	if (tee_key_type == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (hsm_key_type) {
		case HSM_KEY_TYPE_AES:
			*tee_key_type = TEE_TYPE_AES;
			break;
		case HSM_KEY_TYPE_SYM:
			*tee_key_type = TEE_TYPE_DES;
			break;
		case HSM_KEY_TYPE_SM4:
			*tee_key_type = TEE_TYPE_SM4;
			break;
		case HSM_KEY_TYPE_SHARED_SECRET:
			*tee_key_type = TEE_TYPE_GENERIC_SECRET;
			break;
		case HSM_KEY_TYPE_HMAC:
			*tee_key_type = TEE_TYPE_HMAC_SHA512;
			break;
		case HSM_KEY_TYPE_SM2_PAIR:
			*tee_key_type = TEE_TYPE_SM2_KEP_KEYPAIR;
			break;
		case HSM_KEY_TYPE_SM2_PUB:
			*tee_key_type = TEE_TYPE_SM2_KEP_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_ED25519_PUB:
			*tee_key_type = TEE_TYPE_ED25519_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_ED25519_PAIR:
			*tee_key_type = TEE_TYPE_ED25519_KEYPAIR;
			break;
		case HSM_KEY_TYPE_X25519_PUB:
			*tee_key_type = TEE_TYPE_X25519_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_X25519_PAIR:
			*tee_key_type = TEE_TYPE_X25519_KEYPAIR;
			break;
		case HSM_KEY_TYPE_X448_PAIR:
			*tee_key_type = TEE_TYPE_X448_KEYPAIR;
			break;
		case HSM_KEY_TYPE_X448_PUB:
			*tee_key_type = TEE_TYPE_X448_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_ED448_PAIR:
			*tee_key_type = TEE_TYPE_ED448_KEYPAIR;
			break;
		case HSM_KEY_TYPE_ED448_PUB:
			*tee_key_type = TEE_TYPE_ED448_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_RSA_PAIR:
			*tee_key_type = TEE_TYPE_RSA_KEYPAIR;
			break;
		case HSM_KEY_TYPE_RSA_PUB:
			*tee_key_type = TEE_TYPE_RSA_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_ECC_PAIR:
			*tee_key_type = TEE_TYPE_ECDH_KEYPAIR;
			break;

		case HSM_KEY_TYPE_ECC_PUB:
			*tee_key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_SM9_MSIGN_PUB:
			*tee_key_type = TEE_TYPE_SM9_DSA_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_SM9_MSIGN_PAIR:
			*tee_key_type = TEE_TYPE_SM9_DSA_KEYPAIR;
			break;
		case HSM_KEY_TYPE_SM9_MEXC_PUB:
			*tee_key_type = TEE_TYPE_SM9_KEP_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_SM9_MEXC_PAIR:
			*tee_key_type = TEE_TYPE_SM9_KEP_KEYPAIR;
			break;
		case HSM_KEY_TYPE_SM9_MENC_PUB:
			*tee_key_type = TEE_TYPE_SM9_PKE_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_SM9_MENC_PAIR:
			*tee_key_type = TEE_TYPE_SM9_PKE_KEYPAIR;
			break;
		case HSM_KEY_TYPE_SM9_TEXC_PUB:
			*tee_key_type = TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY;
			break;
		case HSM_KEY_TYPE_SM9_TEXC_PAIR:
			*tee_key_type = TEE_TYPE_SM9_TEM_KEP_KEYPAIR;
			break;
		default:
			*tee_key_type = TEE_TYPE_GENERIC_SECRET;
			EMSG("Unknow key type %d", hsm_key_type);
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key type to hsm key type
 *
 * @param[in] tee_key_type: key type in tee
 * @param[out] hsm_key_type: key type in hsm
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_km_algo_tee2hsm(uint32_t *hsm_algo, uint32_t tee_algo)
{
	if (hsm_algo == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (tee_algo) {
		case TEE_ALG_SHA224:
			*hsm_algo = HSM_HASH_SHA224;
			break;
		case TEE_ALG_SHA256:
			*hsm_algo = HSM_HASH_SHA256;
			break;
		case TEE_ALG_SHA384:
			*hsm_algo = HSM_HASH_SHA384;
			break;
		case TEE_ALG_SHA512:
			*hsm_algo = HSM_HASH_SHA512;
			break;
		case TEE_ALG_SHA3_224:
			*hsm_algo = HSM_HASH_SHA3_224;
			break;
		case TEE_ALG_SHA3_256:
			*hsm_algo = HSM_HASH_SHA3_256;
			break;
		case TEE_ALG_SHA3_384:
			*hsm_algo = HSM_HASH_SHA3_384;
			break;
		case TEE_ALG_SHA3_512:
			*hsm_algo = HSM_HASH_SHA3_512;
			break;
#if 0
		case TEE_ALG_SHA256:
			*hsm_algo = HSM_HASH_SM3_256;
			break;
#endif
		default:
			return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key curve to hsm key curve
 *
 * @param[in] tee_key_type: key type in tee
 * @param[in] tee_key_curve: ecc curve in tee
 * @param[out] hsm_key_curve: ecc curve in hsm
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_km_curve_tee2hsm(uint8_t *hsm_key_curve, uint32_t tee_key_curve, uint32_t tee_key_type)
{
	(void)tee_key_type;

	if (hsm_key_curve == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (tee_key_curve) {
		case TEE_ECC_CURVE_NIST_P256:
			*hsm_key_curve = HSM_ECC_CURVE_NIST_P256;
			break;
		case TEE_ECC_CURVE_NIST_P384:
			*hsm_key_curve = HSM_ECC_CURVE_NIST_P384;
			break;
		case TEE_ECC_CURVE_NIST_P521:
			*hsm_key_curve = HSM_ECC_CURVE_NIST_P521;
			break;
		case TEE_ECC_CURVE_25519:
			*hsm_key_curve = HSM_ECC_CURVE_25519;
			break;
		case TEE_ECC_CURVE_SM2:
			*hsm_key_curve = HSM_ECC_CURVE_SM2;
			break;
		case TEE_ECC_CURVE_448:
			*hsm_key_curve = HSM_ECC_CURVE_448;
			break;
		case TEE_ECC_CURVE_SM9_PKE:
			*hsm_key_curve = HSM_ECC_CURVE_SM9_PKE;
			break;
		case TEE_ECC_CURVE_SM9_DSA:
			*hsm_key_curve = HSM_ECC_CURVE_SM9_DSA;
			break;
		case TEE_ECC_CURVE_SM9_KEP:
			*hsm_key_curve = HSM_ECC_CURVE_SM9_KEP;
			break;
		default:
			DMSG("%s: key_type%x;key_curve:%d\n", __func__, tee_key_type, tee_key_curve);
	}

	return TEE_SUCCESS;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key curve to hsm key curve
 *
 * @param[in] key_type: key type in tee
 * @param[in] key_size_bit: key size in bit
 * @param[out] key_curve: ecc curve in hsm
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_km_key2curve(uint32_t *key_curve, uint32_t key_type, uint32_t key_size_bit)
{
	TEE_Result res = TEE_SUCCESS;

	if (key_curve == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (key_type) {
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_ECDSA_PUBLIC_KEY:
			switch (key_size_bit) {
				case 192u:
					*key_curve = TEE_ECC_CURVE_NIST_P192;
					break;
				case 224u:
					*key_curve = TEE_ECC_CURVE_NIST_P224;
					break;
				case 256u:
					*key_curve = TEE_ECC_CURVE_NIST_P256;
					break;
				case 384u:
					*key_curve = TEE_ECC_CURVE_NIST_P384;
					break;
				case 521u:
					*key_curve = TEE_ECC_CURVE_NIST_P521;
					break;
				default:
					res = TEE_ERROR_NOT_SUPPORTED;
			}
			break;
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_SM2;
			break;
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_25519;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_448;
			break;
		case TEE_TYPE_SM9_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM9_DSA_KEYPAIR:
			*key_curve = TEE_ECC_CURVE_SM9_DSA;
			break;
		case TEE_TYPE_SM9_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_KEP_KEYPAIR:
			*key_curve = TEE_ECC_CURVE_SM9_KEP;
			break;
		case TEE_TYPE_SM9_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM9_PKE_KEYPAIR:
			*key_curve = TEE_ECC_CURVE_SM9_PKE;
			break;
		default:
			res = TEE_SUCCESS;
			break;
	}

	return res;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key flag to hsm key flag
 *
 * @param[in] tee_keyusage: key type in tee
 * @param[in] tee_keyflag: key size in bit
 * @param[out] hsm_keyusage: ecc curve in hsm
 * @param[out] hsm_keyflag: ecc curve in hsm
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static TEE_Result hsm_km_kflag_tee2hsm(uint16_t *hsm_keyusage, uint16_t *hsm_keyflag,uint16_t tee_keyusage, uint16_t tee_keyflag)
{
	if (hsm_keyusage == NULL || hsm_keyflag == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (tee_keyusage) {
		case HB_KEY_USAGE_KIMAGE_UP:
			*hsm_keyusage = HSM_KEY_USAGE_KIMAGE_UP;
			break;
		case HB_KEY_USAGE_SBL_SECBOOT:
			*hsm_keyusage = HSM_KEY_USAGE_SBL_SECBOOT;
			break;
		case HB_KEY_USAGE_BL31_SECBOOT:
			*hsm_keyusage = HSM_KEY_USAGE_BL31_SECBOOT;
			break;
		case HB_KEY_USAGE_OPTEE_SECBOOT:
			*hsm_keyusage = HSM_KEY_USAGE_OPTEE_SECBOOT;
			break;
		case HB_KEY_USAGE_UBOOT_SECBOOT:
			*hsm_keyusage = HSM_KEY_USAGE_UBOOT_SECBOOT;
			break;
		case HB_KEY_USAGE_LOAD_BPU:
			*hsm_keyusage = HSM_KEY_USAGE_LOAD_BPU;
			break;
		case HB_KEY_USAGE_LOAD_TA:
			*hsm_keyusage = HSM_KEY_USAGE_LOAD_TA;
			break;
		case HB_KEY_USAGE_IMPORT_KEY:
			*hsm_keyusage = HSM_KEY_USAGE_IMPORT_KEY;
			break;
		default:
			*hsm_keyusage = HSM_KEY_USAGE_GENERAL;
			break;
	}
	if(tee_keyflag&HB_KF_FUNC_ENCRYPT)
	{
		*hsm_keyflag |= HSM_KF_FUNC_ENCRYPT;
	}
	if(tee_keyflag&HB_KF_FUNC_DECRYPT)
	{
		*hsm_keyflag |= HSM_KF_FUNC_DECRYPT;
	}
	if(tee_keyflag&HB_KF_FUNC_SIGN)
	{
		*hsm_keyflag |= HSM_KF_FUNC_SIGN;
	}
	if(tee_keyflag&HB_KF_FUNC_VERIFY)
	{
		*hsm_keyflag |= HSM_KF_FUNC_VERIFY;
	}
	if(tee_keyflag&HB_KF_FUNC_EXCHANGE)
	{
		*hsm_keyflag |= HSM_KF_FUNC_EXCHANGE;
	}
	if(tee_keyflag&HB_KF_FUNC_DERIVE)
	{
		*hsm_keyflag |= HSM_KF_FUNC_DERIVE;
	}
	if(tee_keyflag&HB_KF_FUNC_AUTHORIZATION)
	{
		*hsm_keyflag |= HSM_KF_ACCESS_HOST_NOT;
	}
	if(tee_keyflag&HB_KF_ACCESS_WRITE_PROT)
	{
		*hsm_keyflag |= HSM_KF_ACCESS_WRITE_PROT;
	}
	if(tee_keyflag&HB_KF_ACCESS_DEBUG_PROT)
	{
		*hsm_keyflag |= HSM_KF_ACCESS_DEBUG_PROT;
	}
	if(tee_keyflag&HB_KF_ACCESS_EXPORTABLE)
	{
		*hsm_keyflag |= HSM_KF_ACCESS_EXPORTABLE;
	}
	if(tee_keyflag&HB_KF_FUNC_MAC)
	{
		*hsm_keyflag |= HSM_KF_FUNC_MAC;
	}
	if (tee_keyflag == 0u)
	{
		*hsm_keyflag |= (HSM_KF_FUNC_ENCRYPT | HSM_KF_FUNC_DECRYPT | HSM_KF_FUNC_SIGN |  \
				HSM_KF_FUNC_VERIFY | HSM_KF_FUNC_EXCHANGE | \
				HSM_KF_FUNC_DERIVE | HSM_KF_ACCESS_EXPORTABLE | HSM_KF_FUNC_MAC);
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_km_set_bin_data(struct hsm_key_obj *key_obj, uint8_t *key_data, uint32_t data_len, uint8_t key_type, uint32_t key_size, uint8_t key_curve)
{
	TEE_Result res = TEE_SUCCESS;

	if(key_obj == NULL || key_data == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	switch(key_type)
	{
		case HSM_KEY_TYPE_RSA_PAIR:
		case HSM_KEY_TYPE_RSA_PUB:
		{
			res = hsm_km_rsa_key_bin2bin(&key_obj->attr.rsa_pair, key_data, data_len, key_type, key_size);
			break;
		}
		case HSM_KEY_TYPE_ECC_PAIR:
		case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_SM2_PUB:
		case HSM_KEY_TYPE_SM2_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PAIR:
		case HSM_KEY_TYPE_SM9_MENC_PAIR:
		case HSM_KEY_TYPE_SM9_MEXC_PAIR:
		case HSM_KEY_TYPE_SM9_TEXC_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PUB:
		case HSM_KEY_TYPE_SM9_MENC_PUB:
		case HSM_KEY_TYPE_SM9_MEXC_PUB:
		case HSM_KEY_TYPE_SM9_TEXC_PUB:
		{
			res = hsm_km_ecc_key_bin2bin(&key_obj->attr.ecc_pair, key_data, data_len, key_type, key_curve);
			break;
		}
		case HSM_KEY_TYPE_AES:
		case HSM_KEY_TYPE_SM4:
		case HSM_KEY_TYPE_HMAC:
		case HSM_KEY_TYPE_SYM:
		case HSM_KEY_TYPE_SHARED_SECRET:
		{
			res = hsm_km_sym_key_bin2bin(&key_obj->attr.sym_key, key_data, data_len, key_size);
			break;
		}
		case HSM_KEY_TYPE_X448_PAIR:
		case HSM_KEY_TYPE_ED448_PAIR:
		case HSM_KEY_TYPE_X25519_PAIR:
		case HSM_KEY_TYPE_ED25519_PAIR:
		{
			res = hsm_km_edx_keypair_bin2bin(&key_obj->attr.edx25519_pair, key_data, data_len, key_type, key_curve);
			break;
		}
		case HSM_KEY_TYPE_X448_PUB:
		case HSM_KEY_TYPE_ED448_PUB:
		case HSM_KEY_TYPE_X25519_PUB:
		case HSM_KEY_TYPE_ED25519_PUB:
		{
			res = hsm_km_edx_keypub_bin2bin(&key_obj->attr.edx25519_pair, key_data, data_len, key_type, key_curve);
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}
#if 0
static TEE_Result hsm_km_alloc_key_buf(struct hsm_key_obj *key_obj,
								uint32_t data_len,
							    uint8_t key_type, 
								uint32_t key_size, 
								uint8_t key_curve,
								uint8_t have_info)
{
	// uint8_t is_pub = 1;
	TEE_Result res = TEE_SUCCESS;
	// mbedtls_pk_context  k_ctx;
	// mbedtls_rsa_context *p_rsa = NULL;
	// mbedtls_ecp_keypair *p_ecc = NULL;

	if(!key_obj) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	switch(key_type)
	{
		case HSM_KEY_TYPE_RSA_PAIR:
		{
			res = hsm_km_rsa_keypair_alloc(&key_obj->attr.rsa_pair, data_len, key_size, 0, have_info);
			break;
		}
		case HSM_KEY_TYPE_RSA_PUB:
		{
			res = hsm_km_rsa_keypair_alloc(&key_obj->attr.rsa_pair, data_len, key_size, 1, have_info);
			break;
		}
		case HSM_KEY_TYPE_ECC_PAIR:
		case HSM_KEY_TYPE_SM2_PAIR:
		{
			res = hsm_km_ecc_keypair_alloc(&key_obj->attr.ecc_pair, data_len, key_type, key_curve, 0, have_info);
			break;
		}
		case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_SM2_PUB:
		{
			res = hsm_km_ecc_keypair_alloc(&key_obj->attr.ecc_pair, data_len, key_type, key_curve, 1, have_info);
			break;
		}
		case HSM_KEY_TYPE_AES:
		case HSM_KEY_TYPE_SM4:
		case HSM_KEY_TYPE_HMAC:
		case HSM_KEY_TYPE_SYM:
		case HSM_KEY_TYPE_SHARED_SECRET:
		{
			res = hsm_km_sym_keyobj_alloc(&key_obj->attr.sym_key, data_len, key_size, have_info);
			break;
		}
		case HSM_KEY_TYPE_ED25519_PAIR:
		case HSM_KEY_TYPE_X25519_PAIR:
		{
			res = hsm_km_edx_keyobj_alloc(&key_obj->attr.edx25519_pair, data_len, key_type, key_curve, 0, have_info);
			break;
		}
		case HSM_KEY_TYPE_ED25519_PUB:
		case HSM_KEY_TYPE_X25519_PUB:
		{
			res = hsm_km_edx_keyobj_alloc(&key_obj->attr.edx25519_pair, data_len, key_type, key_curve, 1, have_info);
			break;
		}
		case HSM_KEY_TYPE_ED448_PAIR:
		case HSM_KEY_TYPE_X448_PAIR:
		{
			res = hsm_km_edx_keyobj_alloc(&key_obj->attr.edx448_pair, data_len, key_type, key_curve, 0, have_info);
			break;
		}
		case HSM_KEY_TYPE_X448_PUB:
		case HSM_KEY_TYPE_ED448_PUB:
		{
			res = hsm_km_edx_keyobj_alloc(&key_obj->attr.edx448_pair, data_len, key_type, key_curve, 1, have_info);
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}
#endif

static void hsm_km_free_bin_buf(struct hsm_key_obj *key_obj, uint32_t key_type)
{
	if(key_obj == NULL) {
		EMSG("%s: input buffer size error\n", __func__);
		return ;
	}

	switch(key_type)
	{
		case HSM_KEY_TYPE_RSA_PAIR:
		case HSM_KEY_TYPE_RSA_PUB:
		{
			hsm_km_kbuf_free(&key_obj->attr.rsa_pair.rsa_key_buf);
			break;
		}
		case HSM_KEY_TYPE_ECC_PAIR:
		case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_SM2_PUB:
		case HSM_KEY_TYPE_SM2_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PAIR:
		case HSM_KEY_TYPE_SM9_MENC_PAIR:
		case HSM_KEY_TYPE_SM9_MEXC_PAIR:
		case HSM_KEY_TYPE_SM9_TEXC_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PUB:
		case HSM_KEY_TYPE_SM9_MENC_PUB:
		case HSM_KEY_TYPE_SM9_MEXC_PUB:
		case HSM_KEY_TYPE_SM9_TEXC_PUB:
		{
			hsm_km_kbuf_free(&key_obj->attr.ecc_pair.ecc_key_buf);
			break;
		}
		case HSM_KEY_TYPE_AES:
		case HSM_KEY_TYPE_SM4:
		case HSM_KEY_TYPE_HMAC:
		case HSM_KEY_TYPE_SYM:
		case HSM_KEY_TYPE_SHARED_SECRET:
		{
			hsm_km_kbuf_free(&key_obj->attr.sym_key.com_key_buf);
			break;
		}
		case HSM_KEY_TYPE_ED25519_PAIR:
		case HSM_KEY_TYPE_ED25519_PUB:
		case HSM_KEY_TYPE_X25519_PAIR:
		case HSM_KEY_TYPE_X25519_PUB:
		{
			hsm_km_kbuf_free(&key_obj->attr.edx25519_pair.edx_key_buf);
			break;
		}
		case HSM_KEY_TYPE_ED448_PAIR:
		case HSM_KEY_TYPE_ED448_PUB:
		case HSM_KEY_TYPE_X448_PAIR:
		case HSM_KEY_TYPE_X448_PUB:
		{
			hsm_km_kbuf_free(&key_obj->attr.edx448_pair.edx_key_buf);
			break;
		}
		default:
		{
			DMSG("Not free");
			break;
		}
	}

	return ;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_km_build_rsa_key_container(struct hsm_rsa_keypair *rsa_pair,
		struct HSM_KeyContType *p_container, uint32_t key_bit_len, uint8_t hsm_key_type,
		uint8_t have_key_info, uint32_t info_size)
{
	uint16_t size_0 = 0;
	uint16_t size_1 = 0;
	uint16_t size_2 = 0;
	TEE_Result res = TEE_SUCCESS;

	p_container->KeyContainerPtr = (HOST_ADDR)rsa_pair->rsa_key_buf.paddr;
	p_container->KeyContainerLen = (uint16_t)rsa_pair->rsa_key_buf.length;
	res = hsm_km_get_rsakey_size(key_bit_len, &size_0, &size_1, &size_2);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hsm_km_get_rsakey_size fail\n",__func__);
		return res;
	}
	if (have_key_info == HSM_KM_INFO_CONTAINER)
	{
		p_container->KeyInfoAddr = (HOST_ADDR)rsa_pair->rsa_key_buf.paddr;
	}
	p_container->KeyDataLen[0] = size_0;
	p_container->KeyDataPtr[0] = (HOST_ADDR)rsa_pair->rsa_key_buf.paddr + info_size;
	p_container->KeyDataLen[1] = size_1;
	p_container->KeyDataPtr[1] = (HOST_ADDR)rsa_pair->rsa_key_buf.paddr + info_size + size_0;

	if(hsm_key_type == HSM_KEY_TYPE_RSA_PUB)
	{
		p_container->KeyDataLen[2] = 0;
		p_container->KeyDataPtr[2] = 0;
	}
	else
	{
		p_container->KeyDataLen[2] = size_2*5u;
		p_container->KeyDataPtr[2] = (HOST_ADDR)rsa_pair->rsa_key_buf.paddr + info_size + size_0 + size_1;
	}

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_km_build_ecc_key_container(struct hsm_ecc_keypair *ecc_pair,
		struct HSM_KeyContType *p_container,
		uint8_t hsm_key_type, uint8_t hsm_key_curve,
		uint8_t have_key_info, uint32_t info_size)
{
	uint16_t size_0 = 0;
	uint16_t size_1 = 0;
	TEE_Result res = TEE_SUCCESS;

	p_container->KeyContainerPtr = (HOST_ADDR)ecc_pair->ecc_key_buf.paddr;
	p_container->KeyContainerLen = (uint16_t)ecc_pair->ecc_key_buf.length;
	res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, &size_0, &size_1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hsm_km_get_ecckey_size fail\n",__func__);
		return res;
	}
	if (have_key_info == HSM_KM_INFO_CONTAINER)
	{
		p_container->KeyInfoAddr = (HOST_ADDR)ecc_pair->ecc_key_buf.paddr;
	}
	p_container->KeyDataLen[0] = size_0;
	p_container->KeyDataPtr[0] = (HOST_ADDR)ecc_pair->ecc_key_buf.paddr + info_size;
	p_container->KeyDataLen[2] = 0;
	p_container->KeyDataPtr[2] = 0;

	if(hsm_key_type == HSM_KEY_TYPE_ECC_PUB || hsm_key_type == HSM_KEY_TYPE_SM9_MSIGN_PUB
		|| hsm_key_type == HSM_KEY_TYPE_SM9_MENC_PUB || hsm_key_type == HSM_KEY_TYPE_SM9_MEXC_PUB
		|| hsm_key_type == HSM_KEY_TYPE_SM9_TEXC_PUB)
	{
		p_container->KeyDataLen[1] = 0;
		p_container->KeyDataPtr[1] = 0;
	}
	else
	{
		p_container->KeyDataLen[1] = size_1;
		p_container->KeyDataPtr[1] = (HOST_ADDR)ecc_pair->ecc_key_buf.paddr + info_size + size_0;
	}

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_km_build_sym_key_container(struct hsm_common_keyobj *sym_key,
		struct HSM_KeyContType *p_container,
		uint8_t have_key_info, uint32_t info_size)
{
	p_container->KeyContainerPtr = (HOST_ADDR)sym_key->com_key_buf.paddr;
	p_container->KeyContainerLen = (uint16_t)sym_key->com_key_buf.length;
	p_container->KeyDataLen[0] = 0;
	p_container->KeyDataPtr[0] = 0;
	p_container->KeyDataLen[1] = 0;
	p_container->KeyDataPtr[1] = 0;
	p_container->KeyDataLen[2] = (uint16_t)sym_key->com_key_buf.length;
	p_container->KeyDataPtr[2] = (HOST_ADDR)(sym_key->com_key_buf.paddr + info_size);
	if (have_key_info == HSM_KM_INFO_CONTAINER)
	{
		p_container->KeyInfoAddr = (HOST_ADDR)sym_key->com_key_buf.paddr;
	}
	return TEE_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_km_build_edx_key_container(struct hsm_edx_keypair *edx25519_pair,
		struct HSM_KeyContType *p_container,
		uint8_t hsm_key_type, uint8_t hsm_key_curve,
		uint8_t have_key_info, uint32_t info_size)
{
	uint16_t size_0 = 0;
	uint16_t size_1 = 0;
	TEE_Result res = TEE_SUCCESS;

	res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, &size_0, &size_1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hsm_km_get_rsakey_size fail\n",__func__);
		return res;
	}
	if (have_key_info == HSM_KM_INFO_CONTAINER)
	{
		p_container->KeyInfoAddr = (HOST_ADDR)edx25519_pair->edx_key_buf.paddr;
	}
	p_container->KeyContainerPtr = (HOST_ADDR)edx25519_pair->edx_key_buf.paddr;
	p_container->KeyContainerLen = (uint16_t)edx25519_pair->edx_key_buf.length;
	if(hsm_key_type == HSM_KEY_TYPE_ED25519_PUB ||
		hsm_key_type == HSM_KEY_TYPE_X25519_PUB)
	{
		p_container->KeyDataLen[0] = size_0;
		p_container->KeyDataPtr[0] = (HOST_ADDR)(edx25519_pair->edx_key_buf.paddr + info_size);
		p_container->KeyDataLen[1] = 0;
		p_container->KeyDataPtr[1] = 0;
	}
	else
	{
		p_container->KeyDataLen[0] = 0;
		p_container->KeyDataPtr[0] = 0;
		p_container->KeyDataLen[1] = size_1;
		p_container->KeyDataPtr[1] = (HOST_ADDR)edx25519_pair->edx_key_buf.paddr + info_size + size_0;
	}

	return res;
}

static TEE_Result hsm_km_build_key_container(struct HSM_KeyContType *p_container,
									  struct hsm_key_obj *key_obj,
								      uint8_t hsm_key_type,
									  uint8_t hsm_key_curve,
									  uint32_t key_bit_len,
									  uint8_t have_key_info)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t info_size = 0;

	if(p_container == NULL || key_obj == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}
	p_container->KeyInfoAddr = 0;
	if (have_key_info == HSM_KM_INFO_CONTAINER)
	{
		info_size = (uint32_t)HSM_KM_INFO_SIZE;
	}

	switch(hsm_key_type)
	{
		case HSM_KEY_TYPE_RSA_PAIR:
		case HSM_KEY_TYPE_RSA_PUB:
		{
			res = hsm_km_build_rsa_key_container(&key_obj->attr.rsa_pair, p_container, key_bit_len, hsm_key_type, have_key_info, info_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				EMSG("%s:hsm_km_get_rsakey_size fail\n",__func__);
				return res;
			}
			break;
		}
		case HSM_KEY_TYPE_ECC_PAIR:
		case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_SM2_PUB:
		case HSM_KEY_TYPE_SM2_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PAIR:
		case HSM_KEY_TYPE_SM9_MENC_PAIR:
		case HSM_KEY_TYPE_SM9_MEXC_PAIR:
		case HSM_KEY_TYPE_SM9_TEXC_PAIR:
		case HSM_KEY_TYPE_SM9_MSIGN_PUB:
		case HSM_KEY_TYPE_SM9_MENC_PUB:
		case HSM_KEY_TYPE_SM9_MEXC_PUB:
		case HSM_KEY_TYPE_SM9_TEXC_PUB:
		{
			res = hsm_km_build_ecc_key_container(&key_obj->attr.ecc_pair, p_container, hsm_key_type, hsm_key_curve, have_key_info, info_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				EMSG("%s:hsm_km_get_ecckey_size fail\n",__func__);
				return res;
			}
			break;
		}
		case HSM_KEY_TYPE_AES:
		case HSM_KEY_TYPE_SM4:
		case HSM_KEY_TYPE_HMAC:
		case HSM_KEY_TYPE_SYM:
		case HSM_KEY_TYPE_SHARED_SECRET:
		{
			res = hsm_km_build_sym_key_container(&key_obj->attr.sym_key, p_container, have_key_info, info_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				EMSG("%s:hsm_km_get_sym_size fail\n",__func__);
				return res;
			}
			break;
		}
		case HSM_KEY_TYPE_ED25519_PAIR:
		case HSM_KEY_TYPE_ED25519_PUB:
		case HSM_KEY_TYPE_X25519_PAIR:
		case HSM_KEY_TYPE_X25519_PUB:
		{
			res = hsm_km_build_edx_key_container(&key_obj->attr.edx25519_pair, p_container, hsm_key_type, hsm_key_curve, have_key_info, info_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				EMSG("%s:hsm_km_get_ecckey_size fail\n",__func__);
				return res;
			}

			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_km_build_kdf_scheme(Hsm_DeriveKeyReqType *hsm_req, hb_key_derive_req *host_req, struct hsm_key_buf *kdf_buf, struct hsm_km_param *param)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t size_all = 0;
	uint32_t  hsm_algo;

	if(hsm_req == NULL || host_req == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	switch(host_req->kdf_type)
	{
		case HB_KDF_ALGO_PBKDF2HMAC:
		{
			if(param->data_len == 0u)
			{
				return TEE_ERROR_BAD_PARAMETERS;
			}

			hsm_req->KdfAlgo = HSM_KDF_ALGO_PBKDF2HMAC;
			res = hsm_km_algo_tee2hsm(&hsm_algo, host_req->Sch.pbkdf_scheme.hash_algo);
			if(res) {
				EMSG("%s:hsm_km_algo_tee2hsm fail\n",__func__);
				return res;
			}
			hsm_req->Sch.PBKDFScheme.HashAlgo = (Hsm_HashAlgoType)hsm_algo;
			hsm_req->Sch.PBKDFScheme.Iterations = host_req->Sch.pbkdf_scheme.iterations;
			hsm_req->Sch.PBKDFScheme.SrcKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)host_req->Sch.pbkdf_scheme.src_key_id);
			hsm_req->Sch.PBKDFScheme.DstKeyType = (Hsm_KeyType)host_req->Sch.pbkdf_scheme.dst_key_type;
			hsm_req->Sch.PBKDFScheme.DstKeyBytes = host_req->Sch.pbkdf_scheme.dst_key_bytes;
			size_all = BYTE_ALIGN(param->data_len,HSM_KM_ALIGN_SIZE);
			res = hsm_km_kbuf_alloc(kdf_buf, size_all, HSM_MEM_TYPE_ZEROED);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS)
			{
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
			}

			memcpy(kdf_buf->data, param->data_addr, param->data_len);

			cache_operation(TEE_CACHECLEAN, kdf_buf->data, size_all);

			hsm_req->Sch.PBKDFScheme.SaltLength = param->data_len;
			hsm_req->Sch.PBKDFScheme.SaltAddr = (uint32_t)kdf_buf->paddr;
			break;
		}
		case HB_KDF_ALGO_ANS_X963:
		{
			hsm_req->KdfAlgo = HSM_KDF_ALGO_ANS_X963;

			if(param->data_len == 0u ||
					param->data_len >256u)
			{
				return TEE_ERROR_BAD_PARAMETERS;
			}
			res = hsm_km_algo_tee2hsm(&hsm_algo, host_req->Sch.pbkdf_scheme.hash_algo);
			if(res) {
				EMSG("%s:hsm_km_algo_tee2hsm fail\n",__func__);
				return res;
			}

			hsm_req->Sch.X963Scheme.HashAlgo = (Hsm_HashAlgoType)hsm_algo;
			hsm_req->Sch.X963Scheme.SrcKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)host_req->Sch.x963_scheme.src_key_id);
			hsm_req->Sch.X963Scheme.DstKeyBytes[0] = host_req->Sch.x963_scheme.dst_key_bytes[0];
			hsm_req->Sch.X963Scheme.DstKeyBytes[1] = host_req->Sch.x963_scheme.dst_key_bytes[1];
			hsm_req->Sch.X963Scheme.DstKeyType[0] = (Hsm_KeyType)host_req->Sch.x963_scheme.dst_key_type[0];
			hsm_req->Sch.X963Scheme.DstKeyType[1] = (Hsm_KeyType)host_req->Sch.x963_scheme.dst_key_type[1];
			size_all = BYTE_ALIGN(param->data_len, HSM_KM_ALIGN_SIZE);
			res = hsm_km_kbuf_alloc(kdf_buf, size_all, HSM_MEM_TYPE_ZEROED);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS)
			{
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
			}

			memcpy(kdf_buf->data,  param->data_addr, param->data_len);

			cache_operation(TEE_CACHECLEAN, kdf_buf->data, size_all);

			hsm_req->Sch.X963Scheme.InfoLength = param->data_len;
			hsm_req->Sch.X963Scheme.InfoAddr = (uint32_t)kdf_buf->paddr;
			break;
		}
		default:
		{
			EMSG("Bad host_req->kdf_type %d", host_req->kdf_type);
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

out:
	return res;
}

static uint32_t edx448_get_size(hb_key_gen_req *host_req, uint16_t *sizeb_pub, uint16_t *sizeb_pri)
{
	uint32_t res = TEE_SUCCESS;
	uint32_t key_type = host_req->key_type;
	uint8_t hsm_key_type;
	uint8_t hsm_key_curve = 0;
	res = hsm_km_key_tee2hsm(&hsm_key_type, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_key2curve(&host_req->key_curve, key_type, host_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_curve_tee2hsm(&hsm_key_curve, host_req->key_curve, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_curve_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}

	res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, sizeb_pub, sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}
	return res;
}

static uint32_t hsm_km_key_gen_edx448(struct hsm_km_param *param)
{
	uint32_t  			res = TEE_SUCCESS;
	hb_key_desc         *p_desc;
	hb_key_gen_req      *host_req = NULL;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t sizeb_all = 0;
	struct hsm_edx_keypair *edx_keypair = NULL;
	struct montgomery_keypair ed448_keypair;
	struct montgomery_keypair x448_keypair;
	struct hsm_key_buf *edx_key_buf;
	size_t *elem_size;
	uint8_t *data;

	if (param == NULL) {
		EMSG("%s:invalid param\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	p_desc  = param->pdesc;

	host_req = &p_desc->srv.gen_req;
	res = edx448_get_size(host_req, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}
	sizeb_all = sizeb_pub + sizeb_pri;

	edx_keypair = &param->key_obj->attr.edx448_pair;
	edx_key_buf = &edx_keypair->edx_key_buf;
	edx_key_buf->data = NULL;
	res = hsm_km_kbuf_alloc(edx_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}
	elem_size = edx_keypair->elem_size;
	elem_size[HSM_EDX_ELM_PUB] = sizeb_pub;
	elem_size[HSM_EDX_ELM_PRIV] = sizeb_pri;
	data = edx_key_buf->data;
	switch(host_req->key_type)
	{
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		{
			x448_keypair.pub  = data;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			x448_keypair.priv = data+sizeb_pub;
			res = crypto_acipher_gen_x448_key(&x448_keypair, X448_PARAM_KEY_BYTE_LEN<<3);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
			}
			break;
		}
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_ED448_PUBLIC_KEY:
		{
			ed448_keypair.pub  = data;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			ed448_keypair.priv = data+sizeb_pub;
			res = crypto_acipher_gen_ed448_key(&ed448_keypair, ED448_PARAM_KEY_BYTE_LEN<<3);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
			}
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
	}

	param->key_id_target[0] = (uint32_t)virt_to_phys(data) - 0x40000000u;

	return res;

out:
	hsm_km_kbuf_free(edx_key_buf);
	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief get keyid by key_flag from hsm
 *
 * @param[in] key_flag: Hsm_KeyFlagType
 * @param[in] key_usage: Hsm_KeyUsageType
 * @param[out] param: keyid & key_type&key_bit&curve_type
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hsm_km_key_id_get(Hsm_KeyFlagType key_flag, Hsm_KeyUsageType key_usage,struct hsm_km_param *param)
{
	uint32_t  			  ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType        req_msg;
	Hsm_GetKeyIdReqType   *hsm_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = 0;
	req_msg.ChanId  = 0;
	req_msg.ReqType = HSM_IPC_REQTYPE_SYNC;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_GET_KEY_ID;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.GetKeyIdReq;
	hsm_req->KeyFlags = key_flag;
	hsm_req->KeyUsage = key_usage;
#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else	
	ret_val = hsm_ipc_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		IMSG("%s:success to handle in hsm\n",__func__);
		param->key_type = req_msg.HsmSrv.KmReq.Srv.GetKeyIdReq.KeyType;
		param->key_curve = req_msg.HsmSrv.KmReq.Srv.GetKeyIdReq.CurveType;
		param->key_bit_len = req_msg.HsmSrv.KmReq.Srv.GetKeyIdReq.KeyBitLen;
		param->key_id_target[0] = req_msg.HsmSrv.KmReq.Srv.GetKeyIdReq.KeyId;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}

	return ret_val;
}

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief export key material from hsm
 *
 * @param[in] param of key exporting
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_info_get(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_key_info_get(struct hsm_km_param *param)
{
	uint32_t  			ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_GetKeyInfoReqType  *hsm_req = NULL;
	hb_key_desc         *p_desc = param->pdesc;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	if (p_desc == NULL) {
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		return TEE_ERROR_GENERIC;
	}

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;

	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_GET_KEY_INFO;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.GetKeyInfoReq;
	hsm_req->KeyId = (uint32_t)p_desc->srv.info_req.key_id;
#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	ret_val = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		IMSG("%s:success to handle in hsm\n",__func__);
		p_desc->srv.info_req.key_type = hsm_req->KeyProps.KeyType;
		p_desc->srv.info_req.key_curve = hsm_req->KeyProps.m.CurveType;
		p_desc->srv.info_req.key_bit_len = hsm_req->KeyProps.KeyBitLen;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}

	return ret_val;
}
#endif
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief generate a key id from hsm
 *
 * @param[in] param of key generating
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_add(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
uint32_t hsm_km_key_add(struct hsm_km_param *param)
{
	uint32_t  			res = TEE_SUCCESS;
	uint8_t            hsm_key_type = 0;
	uint8_t 		    hsm_key_curve = 0;
	uint16_t            hsm_key_usage = 0;
	uint16_t            hsm_key_flag = 0;
	Hsm_MsgSrvType      req_msg;
	Hsm_GenKeyReqType   *hsm_req = NULL;
	hb_key_desc         *p_desc  = param->pdesc;
	hb_key_gen_req      *host_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	if (p_desc == NULL) {
		EMSG("%s:invalid param\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		return TEE_ERROR_GENERIC;
	}

	host_req = &p_desc->srv.gen_req;
	res = hsm_km_kflag_tee2hsm(&hsm_key_usage, &hsm_key_flag,
					host_req->key_perm.key_usage, host_req->key_perm.key_flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_kflag_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	param->perm.key_flags = hsm_key_flag;
	param->perm.key_usage = hsm_key_usage;

#if HSM_EDX448_SUPPORT
	if ((host_req->key_type == TEE_TYPE_X448_KEYPAIR) ||
		(host_req->key_type == TEE_TYPE_ED448_KEYPAIR) ||
		(host_req->key_type == TEE_TYPE_X448_PUBLIC_KEY) ||
		(host_req->key_type == TEE_TYPE_ED448_PUBLIC_KEY))
	{
		return hsm_km_key_gen_edx448(param);
	}
#endif
	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_GEN_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.GenKeyReq;
	hsm_req->KeyInfo.KeyProps.KeyBitLen = (uint16_t)host_req->key_bit_len;

	res = hsm_km_key_tee2hsm(&hsm_key_type, host_req->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_key2curve(&host_req->key_curve, host_req->key_type, host_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_curve_tee2hsm(&hsm_key_curve, host_req->key_curve, host_req->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_curve_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	hsm_req->KeyInfo.KeyProps.KeyType = hsm_key_type;
	hsm_req->KeyInfo.KeyProps.m.CurveType = hsm_key_curve;
	hsm_req->KeyInfo.KeyProps.KeyFlags = hsm_key_flag;
	hsm_req->KeyInfo.KeyProps.KeyUsage = hsm_key_usage;
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyGenSm9In.MasterKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(host_req->masterkeyid);
	hsm_req->KeyGenSm9In.AddrIdb = param->AddrIdb;
	hsm_req->KeyGenSm9In.IdbLen = (uint16_t)param->data_len;
	hsm_req->KeyGenSm9In.Hid = 2;
	hsm_req->KeyGenSm9In.PubLen = 64;

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else	
	res = hsm_ipc_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return res;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		param->key_id_target[0] = hsm_req->KeyId;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

	return res;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_export_optee(struct hsm_km_param *param)
{
	uint32_t  			res = TEE_SUCCESS;
	uint8_t            hsm_key_type;
	uint8_t 		    hsm_key_curve = 0;
	hb_key_desc         *p_desc;
	hb_key_export_req   *host_req = NULL;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t sizeb_all = 0;
	struct hsm_edx_keypair *edx_keypair = NULL;

	if (param == NULL) {
		EMSG("%s:invalid param\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	p_desc  = param->pdesc;

	host_req = &p_desc->srv.export_req;
	res = hsm_km_key_tee2hsm(&hsm_key_type, param->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_key2curve(&param->key_curve, param->key_type, param->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_curve_tee2hsm(&hsm_key_curve, param->key_curve, param->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_curve_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}

	switch(param->key_type)
	{
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_ED25519_KEYPAIR:
			res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, &sizeb_pub, &sizeb_pri);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return res;
			}
			if(host_req->key_export_flag & HB_KF_PORT_PUBKEY)
			{
				sizeb_all = sizeb_pub;
			} else {
				sizeb_all = sizeb_pub + sizeb_pri;
			}
			break;
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
			sizeb_all = (uint16_t)(param->key_bit_len / 8u);
			break;
		default:
		{
			sizeb_all = 0;
			res = TEE_ERROR_BAD_PARAMETERS;
		}
	}


	if (sizeb_all > param->data_len) {
		EMSG("%s:%d\n",__func__,__LINE__);
		return TEE_ERROR_BAD_STATE;
	}

	switch(param->key_type)
	{
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_ED448_KEYPAIR:
		{
			edx_keypair = &param->key_obj->attr.edx448_pair;
			if (edx_keypair->edx_key_buf.data == NULL || sizeb_all == 0u) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return TEE_ERROR_BAD_STATE;
			}
			memcpy(param->data_addr, edx_keypair->edx_key_buf.data, sizeb_all);
			param->data_len = sizeb_all;
			break;
		}
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
		{
			edx_keypair = &param->key_obj->attr.edx448_pair;
			if (edx_keypair->edx_key_buf.data == NULL || sizeb_all == 0u) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return TEE_ERROR_BAD_STATE;
			}
			memcpy(param->data_addr, edx_keypair->edx_key_buf.data, sizeb_all);
			param->data_len = sizeb_all;
			break;
		}
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_ED25519_KEYPAIR:
		{
			edx_keypair = &param->key_obj->attr.edx25519_pair;
			if (edx_keypair->edx_key_buf.data == NULL || sizeb_all == 0u) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return TEE_ERROR_BAD_STATE;
			}
			memcpy(param->data_addr, edx_keypair->edx_key_buf.data, sizeb_all);
			param->data_len = sizeb_all;
			break;
		}
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
			if (param->key_obj->attr.sym_key.com_key_buf.data == NULL || sizeb_all == 0u) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return TEE_ERROR_BAD_STATE;
			}
			memcpy(param->data_addr, param->key_obj->attr.sym_key.com_key_buf.data, sizeb_all);
			param->data_len = sizeb_all;
			break;
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
		}
	}

	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief export key material from hsm
 *
 * @param[in] param of key exporting
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_export_raw(struct hsm_km_param *param)
{
	TEE_Result  		 res = TEE_SUCCESS;
	Hsm_MsgSrvType       req_msg;
	Hsm_ExportKeyReqType *hsm_req = NULL;
	hb_key_desc          *p_desc = param->pdesc;
	hb_key_export_req    *p_req = NULL;
	// Hsm_KeyInfoType      *key_info = NULL;
	void *va_addr = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.export_req;
	if(param->data_addr == NULL) {
		EMSG("bad data_addr");
		return TEE_ERROR_GENERIC;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(ROUNDUP(((HSM_RSA_KEY_SIZEW_MAX<<2)+HSM_KM_INFO_SIZE + 32u),16u) > HSM_KM_RSA_PORT_MAXB)
	{
		EMSG("bad buffer size");
		return TEE_ERROR_SHORT_BUFFER;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	res = hsm_km_kbuf_alloc(&param->key_obj->attr.exenc_key.com_key_buf, HSM_KM_RSA_PORT_MAXB, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("alloc failed");
		return res;
	}

#ifdef DDR_CACHE_COHERENCY
	cache_operation(TEE_CACHECLEAN,
		param->key_obj->attr.exenc_key.com_key_buf.data,
		param->key_obj->attr.exenc_key.com_key_buf.length);
#endif

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	param->key_obj->attr.exenc_key.elem_size = HSM_KM_RSA_PORT_MAXB;

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;

	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_EXPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ExportKeyReq;
	hsm_req->KeyId = (uint32_t)p_desc->srv.export_req.key_id;

	hsm_req->KeyPortFlag = HSM_KF_PORT_PLAIN;
	if (p_req->key_export_flag & HB_KF_PORT_KEYINFO) {
		 hsm_req->KeyPortFlag |= HSM_KF_PORT_KEYINFO;
	} else {
		 hsm_req->KeyPortFlag &= (~HSM_KF_PORT_KEYINFO);
	}
	if (p_req->key_export_flag & HB_KF_PORT_PUBKEY) {
		 hsm_req->KeyPortFlag |= HSM_KF_PORT_PUBKEY;
	} else {
		 hsm_req->KeyPortFlag &= (~HSM_KF_PORT_PUBKEY);
	}
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyContainer.KeyContainerPtr = (HOST_ADDR)param->key_obj->attr.exenc_key.com_key_buf.paddr;
	hsm_req->KeyContainer.KeyContainerLen = (uint16_t)param->key_obj->attr.exenc_key.elem_size;
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = HSM_INVALID_KEY_SLOT;

	va_addr = param->key_obj->attr.exenc_key.com_key_buf.data;

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else	
	res = hsm_ipc_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	if(req_msg.Result == HSM_RSP_OK) {
#ifdef DDR_CACHE_COHERENCY
		cache_operation(TEE_CACHEINVALIDATE, va_addr, hsm_req->KeyContainer.KeyContainerLen);
#endif
		memcpy((void *)param->data_addr, va_addr, hsm_req->KeyContainer.KeyContainerLen);
		param->data_len = hsm_req->KeyContainer.KeyContainerLen;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_kbuf_free(&param->key_obj->attr.exenc_key.com_key_buf);
	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
uint32_t hsm_km_key_export_enc(struct hsm_km_param *param, int64_t kek_id, uint8_t *tag)
{
	TEE_Result  		 res = TEE_SUCCESS;
	Hsm_MsgSrvType       req_msg;
	Hsm_ExportKeyReqType *hsm_req = NULL;
	hb_key_desc          *p_desc = param->pdesc;
	hb_key_export_req    *p_req = NULL;
	// Hsm_KeyInfoType      *key_info = NULL;
	void *va_addr = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.export_req;
	if(param->data_addr == NULL) {
		EMSG("bad data_addr");
		return TEE_ERROR_GENERIC;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(ROUNDUP(((HSM_RSA_KEY_SIZEW_MAX<<2)+HSM_KM_INFO_SIZE + 32u),16u) > HSM_KM_RSA_PORT_MAXB)
	{
		EMSG("bad buffer size");
		return TEE_ERROR_SHORT_BUFFER;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	res = hsm_km_kbuf_alloc(&param->key_obj->attr.exenc_key.com_key_buf, HSM_KM_RSA_PORT_MAXB, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("alloc failed");
		return res;
	}

#ifdef DDR_CACHE_COHERENCY
	cache_operation(TEE_CACHECLEAN, param->key_obj->attr.exenc_key.com_key_buf.data,
		param->key_obj->attr.exenc_key.elem_size);
#endif

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	param->key_obj->attr.exenc_key.elem_size = HSM_KM_RSA_PORT_MAXB;

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = HSM_IPC_REQTYPE_SYNC;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;

	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_EXPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ExportKeyReq;
	hsm_req->KeyId = (uint32_t)p_desc->srv.export_req.key_id;

	hsm_req->KeyPortFlag = HSM_KF_PORT_PLAIN;
	if (p_req->key_export_flag & HB_KF_PORT_KEYINFO) {
		 hsm_req->KeyPortFlag |= HSM_KF_PORT_KEYINFO;
	} else {
		 hsm_req->KeyPortFlag &= (~HSM_KF_PORT_KEYINFO);
	}
	if (p_req->key_export_flag & HB_KF_PORT_PUBKEY) {
		 hsm_req->KeyPortFlag |= HSM_KF_PORT_PUBKEY;
	} else {
		 hsm_req->KeyPortFlag &= (~HSM_KF_PORT_PUBKEY);
	}
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyContainer.KeyContainerPtr = (HOST_ADDR)param->key_obj->attr.exenc_key.com_key_buf.paddr;
	hsm_req->KeyContainer.KeyContainerLen = (uint16_t)param->key_obj->attr.exenc_key.elem_size;
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = (uint32_t)kek_id;
	hsm_req->cipher.CipherScheme.AeadCipher.CipherAlgo = (Hsm_CipherAlgoType)HSM_CIPHER_ALGO_AES;
	hsm_req->cipher.CipherScheme.AeadCipher.AuthCipherMode = HSM_AUTH_CIPHER_MODE_GCM;
	hsm_req->cipher.CipherScheme.AeadCipher.IvLength = 12;
	hsm_req->cipher.CipherScheme.AeadCipher.IvPtr = (uint32)virt_to_phys(std_km_gcm_iv);
	hsm_req->cipher.CipherScheme.AeadCipher.AadLength = 16;
	hsm_req->cipher.CipherScheme.AeadCipher.AadPtr = (uint32)virt_to_phys(std_km_aad);
	hsm_req->cipher.CipherScheme.AeadCipher.TagLength = 16;
	hsm_req->cipher.CipherScheme.AeadCipher.TagPtr = (uint32_t)virt_to_phys(tag);

	va_addr = param->key_obj->attr.exenc_key.com_key_buf.data;

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	res = hsm_ipc_service_request_nolock(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	if(req_msg.Result == HSM_RSP_OK) {
#ifdef DDR_CACHE_COHERENCY
		cache_operation(TEE_CACHEINVALIDATE, va_addr, hsm_req->KeyContainer.KeyContainerLen);
#endif
		memcpy((void *)param->data_addr, va_addr, hsm_req->KeyContainer.KeyContainerLen);
		param->data_len = hsm_req->KeyContainer.KeyContainerLen;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_kbuf_free(&param->key_obj->attr.exenc_key.com_key_buf);
	return res;
}

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief export key material from hsm
 *
 * @param[in] param of key exporting
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_export(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_key_export(struct hsm_km_param *param)
{
	TEE_Result  		 res = TEE_SUCCESS;
	hb_key_desc         *p_desc;
	// hb_key_export_req   *p_req = NULL;

	if (param == NULL) {
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}
	p_desc = param->pdesc;
	if (p_desc == NULL) {
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		EMSG("bad part_id");
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		EMSG("bad magic");
		return TEE_ERROR_GENERIC;
	}

	// p_req = &p_desc->srv.export_req;
	if(param->data_addr == NULL) {
		EMSG("bad data_addr %p %d", param->data_addr, param->data_len);
		return TEE_ERROR_GENERIC;
	}

#if HSM_EDX448_SUPPORT
	if ((param->key_type == TEE_TYPE_X448_KEYPAIR) ||
		(param->key_type == TEE_TYPE_ED448_KEYPAIR) ||
		(param->key_type == TEE_TYPE_X448_PUBLIC_KEY) ||
		(param->key_type == TEE_TYPE_ED448_PUBLIC_KEY) ||
		(param->key_workspace == 1u))
	{
		return hsm_km_key_export_optee(param);
	}
#endif

	res = hsm_km_key_export_raw(param);

	return res;
}
#endif
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief import key material to hsm
 *
 * @param[in] param of key importing
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_import_exenc(struct hsm_km_param *param, Hsm_KfPortType key_port_flag)
{
	uint32_t  			   res = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_ImportKeyReqType   *hsm_req = NULL;
	hb_key_desc            *p_desc = param->pdesc;
	hb_key_import_req      *p_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.import_req;
	if(param->data_addr == NULL) {
		EMSG("bad addr");
		return TEE_ERROR_GENERIC;
	}
	res = hsm_km_exenc_key_bin2bin(&param->key_obj->attr.exenc_key,
								    param->data_addr,
									param->data_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm_km_exenc_key_bin2bin failed");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.ReplySize = 0;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ImportKeyReq;
	hsm_req->KeyPortFlag = key_port_flag;
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyInfo.KeyProps.KeyFlags = param->perm.key_flags;
	hsm_req->KeyInfo.KeyProps.KeyUsage = param->perm.key_usage;
	hsm_req->KeyContainer.KeyContainerPtr = (HOST_ADDR)param->key_obj->attr.exenc_key.com_key_buf.paddr;
	hsm_req->KeyContainer.KeyContainerLen = (uint16_t)p_req->key_data_len;

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else	
	res = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	if(req_msg.Result == HSM_RSP_OK) {
		param->key_id_target[0] = hsm_req->KeyId;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n", __func__, req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_kbuf_free(&param->key_obj->attr.exenc_key.com_key_buf);

	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief import key material to hsm
 *
 * @param[in] param of key importing
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_import_raw(struct hsm_km_param *param, 
								uint8_t hsm_key_type,
								uint8_t hsm_key_curve,
								Hsm_KfPortType key_port_flag)
{
	uint32_t  			   res = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_ImportKeyReqType   *hsm_req = NULL;
	hb_key_desc            *p_desc = param->pdesc;
	hb_key_import_req      *p_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.import_req;
	if(param->data_addr == NULL) {
		EMSG("bad addr");
		return TEE_ERROR_GENERIC;
	}

	res = hsm_km_set_bin_data(param->key_obj,
							  param->data_addr,
							  param->data_len,
							  hsm_key_type,
							  p_req->key_bit_len,
							  hsm_key_curve);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm_km_set_bin_data failed");
		return res;
	}
	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.ReplySize = 0;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ImportKeyReq;
	hsm_req->KeyPortFlag = key_port_flag;
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyInfo.KeyProps.KeyBitLen = (uint16_t)p_req->key_bit_len;
	hsm_req->KeyInfo.KeyProps.KeyType = hsm_key_type;
	hsm_req->KeyInfo.KeyProps.m.CurveType = hsm_key_curve;
	hsm_req->KeyInfo.KeyProps.KeyFlags = param->perm.key_flags;
	hsm_req->KeyInfo.KeyProps.KeyUsage = param->perm.key_usage;

	res = hsm_km_build_key_container(&hsm_req->KeyContainer,
					param->key_obj, 
					hsm_key_type, 
					hsm_key_curve, 
					p_req->key_bit_len,
					(uint8_t)~HSM_KM_INFO_CONTAINER);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hsm_km_build_key_container fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	res = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	if(req_msg.Result == HSM_RSP_OK) {
		param->key_id_target[0] = hsm_req->KeyId;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n", __func__, req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_free_bin_buf(param->key_obj, hsm_key_type);
	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
uint32_t hsm_km_key_import_enc(struct hsm_km_param *param,
				uint8_t hsm_key_type,
				uint8_t hsm_key_curve,
				Hsm_KfPortType key_port_flag,
				int64_t kek_id, uint8_t *tag)
{
	uint32_t  			   res = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_ImportKeyReqType   *hsm_req = NULL;
	hb_key_desc            *p_desc = param->pdesc;
	hb_key_import_req      *p_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.import_req;
	if(param->data_addr == NULL) {
		EMSG("bad addr");
		return TEE_ERROR_GENERIC;
	}

	// res = hsm_km_set_bin_data(param->key_obj,
	// 						  param->data_addr,
	// 						  param->data_len,
	// 						  hsm_key_type,
	// 						  p_req->key_bit_len,
	// 						  hsm_key_curve);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm_km_set_bin_data failed");
		return res;
	}
	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId = 0;
	req_msg.ReqType = HSM_IPC_REQTYPE_SYNC;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.ReplySize = 0;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ImportKeyReq;
	hsm_req->KeyPortFlag = key_port_flag;
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = (uint32_t)kek_id;
	hsm_req->cipher.CipherScheme.AeadCipher.CipherAlgo = (Hsm_CipherAlgoType)HSM_CIPHER_ALGO_AES;
	hsm_req->cipher.CipherScheme.AeadCipher.AuthCipherMode = HSM_AUTH_CIPHER_MODE_GCM;
	hsm_req->cipher.CipherScheme.AeadCipher.IvLength = 12;
	hsm_req->cipher.CipherScheme.AeadCipher.IvPtr = (HOST_ADDR)virt_to_phys(std_km_gcm_iv);
	hsm_req->cipher.CipherScheme.AeadCipher.AadLength = 16;
	hsm_req->cipher.CipherScheme.AeadCipher.AadPtr = (HOST_ADDR)virt_to_phys(std_km_aad);
	hsm_req->cipher.CipherScheme.AeadCipher.TagLength = 16;
	hsm_req->cipher.CipherScheme.AeadCipher.TagPtr = (uint32_t)virt_to_phys(tag);
	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyInfo.KeyProps.KeyBitLen = (uint16_t)p_req->key_bit_len;
	hsm_req->KeyInfo.KeyProps.KeyType = hsm_key_type;
	hsm_req->KeyInfo.KeyProps.m.CurveType = hsm_key_curve;
	hsm_req->KeyInfo.KeyProps.KeyFlags = param->perm.key_flags;
	hsm_req->KeyInfo.KeyProps.KeyUsage = param->perm.key_usage;

	// res = hsm_km_build_key_container(&hsm_req->KeyContainer,
	// 				param->key_obj, 
	// 				hsm_key_type, 
	// 				hsm_key_curve, 
	// 				p_req->key_bit_len,
	// 				(uint8_t)~HSM_KM_INFO_CONTAINER);
	// //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// if(res != TEE_SUCCESS) {
	// 	EMSG("%s:hsm_km_build_key_container fail\n",__func__);
	// 	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	// 	goto out;
	// }
	hsm_req->KeyContainer.KeyContainerPtr = (uint32_t)virt_to_phys(param->data_addr);
	hsm_req->KeyContainer.KeyContainerLen = (uint16_t)param->data_len;

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	res = hsm_ipc_service_request_nolock(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	if(req_msg.Result == HSM_RSP_OK) {
		param->key_id_target[0] = hsm_req->KeyId;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n", __func__, req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_free_bin_buf(param->key_obj, hsm_key_type);
	return res;
}

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief import key material to hsm
 *
 * @param[in] param of key importing
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_import_optee(struct hsm_km_param *param, uint8_t hsm_key_type, uint8_t hsm_key_curve)
{
	uint32_t  			res = TEE_SUCCESS;
	hb_key_desc         *p_desc = param->pdesc;
	hb_key_import_req   *p_req = NULL;
	struct hsm_edx_keypair *edx_keypair = NULL;
	struct montgomery_keypair ed448_keypair;
	struct montgomery_keypair x448_keypair;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;

	p_req = &p_desc->srv.import_req;
	if(p_req->key_data_addr == NULL) {
		return TEE_ERROR_GENERIC;
	}

	res = hsm_km_set_bin_data(param->key_obj, param->data_addr, param->data_len,
						hsm_key_type, p_req->key_bit_len, hsm_key_curve);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}
	if (p_req->key_type == TEE_TYPE_X448_KEYPAIR || p_req->key_type == TEE_TYPE_ED448_KEYPAIR ||
	    p_req->key_type == TEE_TYPE_X25519_KEYPAIR || p_req->key_type == TEE_TYPE_ED25519_KEYPAIR)
	{
		res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, &sizeb_pub, &sizeb_pri);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
	}
	switch(p_req->key_type) {
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx448_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_X448_KEYPAIR:
			edx_keypair = &param->key_obj->attr.edx448_pair;
			x448_keypair.pub  = edx_keypair->edx_key_buf.data;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			x448_keypair.priv = edx_keypair->edx_key_buf.data + sizeb_pub;
			X448_public_from_private(x448_keypair.pub, x448_keypair.priv);
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx448_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
			edx_keypair = &param->key_obj->attr.edx448_pair;
			ed448_keypair.pub  = edx_keypair->edx_key_buf.data;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			ed448_keypair.priv = edx_keypair->edx_key_buf.data + sizeb_pub;
			res = (uint32_t)ED448_public_from_private(ed448_keypair.pub, ed448_keypair.priv);
			if (res != 1u) {
				EMSG("ED448_public_from_private with code 0x%x", res);
				return TEE_ERROR_GENERIC;
			} else {
				res = 0;
			}
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx448_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_PUBLIC_KEY:
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx25519_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_X25519_KEYPAIR:
			edx_keypair = &param->key_obj->attr.edx25519_pair;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			tweetnacl_crypto_scalarmult_base(edx_keypair->edx_key_buf.data, edx_keypair->edx_key_buf.data + sizeb_pub);
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx25519_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_ED25519_KEYPAIR:
			edx_keypair = &param->key_obj->attr.edx25519_pair;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			res = (uint32_t)tweetnacl_crypto_sk_to_pk( edx_keypair->edx_key_buf.data, edx_keypair->edx_key_buf.data + sizeb_pub);
			if (res != 0u) {
				EMSG("ED448_public_from_private with code 0x%x", res);
				return TEE_ERROR_GENERIC;
			} else {
				res = 0;
			}
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.edx25519_pair.edx_key_buf.data) - 0x40000000u;
			break;
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
			param->key_id_target[0] = (uint32_t)virt_to_phys(param->key_obj->attr.sym_key.com_key_buf.data) - 0x40000000u;
			break;
		default:
			res = TEE_ERROR_BAD_PARAMETERS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
	}

	return res;

out:
	hsm_km_free_bin_buf(param->key_obj, hsm_key_type);
	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief import key material to hsm
 *
 * @param[in] param of key importing
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_import(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_key_import(struct hsm_km_param *param)
{
	uint32_t  			res = TEE_SUCCESS;
	uint8_t            hsm_key_type = 0;
	uint8_t            hsm_key_curve = 0;
	uint16_t            hsm_key_flag = 0;
	uint16_t            hsm_key_usage = 0;
	hb_key_desc         *p_desc = param->pdesc;
	hb_key_import_req   *p_req = NULL;
	Hsm_KfPortType       key_port_flag = HSM_KF_PORT_PLAIN;
	uint32_t key_type;

	if(p_desc == NULL) {
		return TEE_ERROR_GENERIC;
	}
	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		EMSG("Bad part id");
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		EMSG("Bad magic");
		return TEE_ERROR_GENERIC;
	}

	p_req = &p_desc->srv.import_req;
	if(param->data_addr == NULL) {
		EMSG("Bad addr");
		return TEE_ERROR_GENERIC;
	}

	key_type = p_req->key_type;

	res = hsm_km_kflag_tee2hsm(&hsm_key_usage, &hsm_key_flag,
					p_req->key_perm.key_usage, p_req->key_perm.key_flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_kflag_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}

	param->perm.key_flags = hsm_key_flag;
	param->perm.key_usage = hsm_key_usage;

	res = hsm_km_key_tee2hsm(&hsm_key_type, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_key2curve(&p_req->key_curve, key_type, p_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_curve_tee2hsm(&hsm_key_curve, p_req->key_curve, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_curve_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}

#if HSM_EDX448_SUPPORT
	if ((key_type == TEE_TYPE_X448_KEYPAIR) ||
		(key_type == TEE_TYPE_ED448_KEYPAIR) ||
		(key_type == TEE_TYPE_X448_PUBLIC_KEY) ||
		(key_type == TEE_TYPE_ED448_PUBLIC_KEY) ||
		p_req->key_workspace == 1u)
	{
		return hsm_km_key_import_optee(param, hsm_key_type, hsm_key_curve);
	}
#endif

	if (p_req->key_import_flag & HB_KF_PORT_KEYINFO) {
		key_port_flag |= HB_KF_PORT_KEYINFO;
		res = hsm_km_key_import_exenc(param, key_port_flag);
	} else {
		key_port_flag &= (~HSM_KF_PORT_KEYINFO);
		res = hsm_km_key_import_raw(param, hsm_key_type, hsm_key_curve, key_port_flag);
	}

	return res;
}
#endif

static uint32_t hsm_km_key_revoke_optee(struct hsm_km_param *param)
{
	switch(param->key_type) {
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_KEYPAIR:
			hsm_km_kbuf_free(&param->key_obj->attr.edx25519_pair.edx_key_buf);
			return TEE_SUCCESS;
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
			hsm_km_kbuf_free(&param->key_obj->attr.sym_key.com_key_buf);
			return TEE_SUCCESS;
		default:
			EMSG("Bad type %x", param->key_type);
			return TEE_ERROR_NOT_SUPPORTED;
	}
}

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief delete key material in hsm
 *
 * @param[in] params of key deleting
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_revoke(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_key_revoke(struct hsm_km_param *param)
{
	uint32_t  				ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType          req_msg;
	Hsm_EraseKeyReqType     *hsm_req = NULL;
	hb_key_desc         	*p_desc = param->pdesc;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	if (p_desc == NULL) {
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		EMSG("Err part id\n");
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		EMSG("Err magic\n");
		return TEE_ERROR_GENERIC;
	}

#if HSM_EDX448_SUPPORT
	if ((param->key_type == TEE_TYPE_X448_KEYPAIR) ||
		(param->key_type == TEE_TYPE_ED448_KEYPAIR) ||
		(param->key_type == TEE_TYPE_X448_PUBLIC_KEY) ||
		(param->key_type == TEE_TYPE_ED448_PUBLIC_KEY))
	{
		hsm_km_kbuf_free(&param->key_obj->attr.edx448_pair.edx_key_buf);
		return ret_val;
	}
#endif
	if (param->key_workspace == 1u)
	{
		return hsm_km_key_revoke_optee(param);
	}

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;

	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_DELETE_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.RevokeKeyReq;
	hsm_req->KeyHandle = (uint32_t)p_desc->srv.revoke_req.key_id;
	hsm_req->EraseKeyOptions = HSM_ERASE_NOT_USED;

#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else	
	ret_val = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}
	if(req_msg.Result == HSM_RSP_OK) {
		DMSG("%s:success to handle in hsm\n",__func__);
		ret_val = TEE_SUCCESS;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n", __func__, req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}
	return ret_val;
}
#endif

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief derive a key from hsm
 *
 * @param[in] param of key deriving
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_derive(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
uint32_t hsm_km_key_derive(struct hsm_km_param *param)
{
	// uint8_t 			   hsm_algo;
	uint32_t  			   ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_DeriveKeyReqType   *hsm_req = NULL;
	hb_key_desc            *p_desc = param->pdesc;
	hb_key_derive_req      *host_req = NULL;
	struct hsm_key_buf	   kdf_buf;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));
	memset(&kdf_buf, 0, sizeof(struct hsm_key_buf));

	if (p_desc == NULL) {
		EMSG("%s:fail\n",__func__);
		return TEE_ERROR_GENERIC;
	}

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		return TEE_ERROR_GENERIC;
	}

	host_req = &p_desc->srv.derive_req;
	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_DERIVE_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.DeriveKeyReq;

	ret_val = hsm_km_build_kdf_scheme(hsm_req, host_req, &kdf_buf, param);
	if(ret_val) {
		EMSG("%s:hsm_km_build_kdf_scheme fail %x\n",__func__, ret_val);
		return ret_val;
	}

#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	ret_val = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	if(req_msg.Result == HSM_RSP_OK) {
		//EMSG("%s:success to handle in hsm\n",__func__);
		switch(host_req->kdf_type)
		{
			case HB_KDF_ALGO_PBKDF2HMAC:
			{
				p_desc->srv.derive_req.Sch.pbkdf_scheme.dst_key_id = hsm_req->Sch.PBKDFScheme.DstKeyId;
				param->key_id_target[0] =  hsm_req->Sch.PBKDFScheme.DstKeyId;
				break;
			}
			case HB_KDF_ALGO_ANS_X963:
			{
				p_desc->srv.derive_req.Sch.x963_scheme.dst_key_id[0] = hsm_req->Sch.X963Scheme.DstKeyId[0];
				p_desc->srv.derive_req.Sch.x963_scheme.dst_key_id[1] = hsm_req->Sch.X963Scheme.DstKeyId[1];
				param->key_id_target[0] = hsm_req->Sch.X963Scheme.DstKeyId[0];
				param->key_id_target[1] = hsm_req->Sch.X963Scheme.DstKeyId[1];
				break;
			}
			default:
				ret_val = TEE_ERROR_GENERIC;
		}
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_kbuf_free(&kdf_buf);
	return ret_val;
}
#endif

/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief generate kek material from hsm
 *
 * @param[in] param of key updating
 * @param[out] addr of kek material
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_kek_derive(struct hsm_km_param *param, uint8_t *kekaddr, int32_t enlock)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_kek_derive(struct hsm_km_param *param, uint8_t *kekaddr, int32_t enlock)
{
	uint32_t  			ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType         req_msg;
	Hsm_GenKekReqType   *hsm_req = NULL;
	void *addr;

#ifdef DDR_CACHE_COHERENCY
	cache_operation(TEE_CACHECLEAN, kekaddr, HSM_ROOT_KEK_SIZE);
#endif

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		return TEE_ERROR_GENERIC;
	}

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId = 0;
	if (enlock == 1) {
		req_msg.ReqType = ipc_reqtype;
	} else {
		req_msg.ReqType = HSM_IPC_REQTYPE_SYNC;
	}
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;

	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_GEN_KEK;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.GenKekReq;
	hsm_req->KeyId = HSM_INVALID_KEY_SLOT;
	hsm_req->KeyType = HSM_KEY_TYPE_AES;
	hsm_req->KeyIters = HSM_ROOT_KEK_ITERS;
	hsm_req->KeyMatAddr = (uint32_t)virt_to_phys(kekaddr);
	hsm_req->KeyMatLen  = HSM_ROOT_KEK_SIZE;

#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	if (enlock == 1) {
		ret_val = hsm_ipc_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
	} else {
		ret_val = hsm_ipc_service_request_nolock(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
	}
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		// IMSG("%s:success to handle in hsm\n",__func__);
		param->key_id_target[0] = hsm_req->KeyId;
		addr = phys_to_virt(hsm_req->KeyMatAddr, MEM_AREA_TEE_RAM, 32);
#ifdef DDR_CACHE_COHERENCY
		cache_operation(TEE_CACHEINVALIDATE, kekaddr, HSM_ROOT_KEK_SIZE);
#endif
		memcpy((void *)kekaddr, addr, 32);
		//TODO
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}

	return ret_val;
}
#endif
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief update key material in hsm
 *
 * @param[in] param of key updating
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hsm_km_key_update_edx448(struct hsm_km_param *param, uint8_t hsm_key_type, uint8_t hsm_key_curve)
{
	uint32_t  			 res = TEE_SUCCESS;
	hb_key_desc          *p_desc = param->pdesc;
	hb_key_update_req    *p_req = NULL;

	p_req = &p_desc->srv.update_req;
	if(p_req->key_data_addr == NULL) {
		return TEE_ERROR_GENERIC;
	}

	hsm_km_kbuf_free(&param->key_obj->attr.edx448_pair.edx_key_buf);
	res = hsm_km_set_bin_data(param->key_obj, param->data_addr, param->data_len,
						hsm_key_type, p_req->key_bit_len, hsm_key_curve);
	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief update key material in hsm
 *
 * @param[in] param of key updating
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static uint32_t hsm_km_key_update_raw(struct hsm_km_param *param, uint8_t hsm_key_type, uint8_t hsm_key_curve)
{
	uint32_t  			  res = TEE_SUCCESS;
	Hsm_MsgSrvType        req_msg;
	Hsm_ImportKeyReqType  *hsm_req = NULL;
	hb_key_desc           *p_desc = param->pdesc;
	hb_key_update_req     *p_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

	p_req = &p_desc->srv.update_req;
	if(p_req->key_data_addr == NULL) {
		return TEE_ERROR_GENERIC;
	}

	res = hsm_km_set_bin_data(param->key_obj, param->data_addr, param->data_len,
						hsm_key_type, p_req->key_bit_len, hsm_key_curve);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = (uint32_t)param->session;
	req_msg.ChanId = 0;
	req_msg.ReqType = ipc_reqtype;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	// req_msg.SrcId.MsgOwner = param->part_id;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.ReplySize = 0;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.ImportKeyReq;
	hsm_req->KeyPortFlag &= (~HSM_KF_PORT_KEYINFO);
	hsm_req->KeyPortFlag |= (HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE);
	hsm_req->auth.AuthKeyHandle = HSM_INVALID_KEY_SLOT;
	hsm_req->cipher.CipherKeyHandle = HSM_INVALID_KEY_SLOT;

	hsm_req->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsm_req->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsm_req->KeyInfo.KeyProps.SessionId = 0;
	hsm_req->KeyInfo.KeyProps.KeyBitLen = (uint16_t)p_req->key_bit_len;
	hsm_req->KeyInfo.KeyProps.KeyType = hsm_key_type;
	hsm_req->KeyInfo.KeyProps.m.CurveType = (Hsm_EccCurveType)hsm_key_curve;
	hsm_req->KeyInfo.KeyProps.KeyFlags = param->perm.key_flags;
	hsm_req->KeyInfo.KeyProps.KeyUsage = param->perm.key_usage;
	hsm_req->KeyId = (uint32_t)p_req->key_id;

	res = hsm_km_build_key_container(&hsm_req->KeyContainer, param->key_obj,
					hsm_key_type, hsm_key_curve, p_req->key_bit_len, (uint8_t)~HSM_KM_INFO_CONTAINER);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hsm_km_build_key_container fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

#ifdef CFG_QEMU_EMU
	res = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	res = hsm_ipc_service_request(&req_msg, &req_msg, IPC_SERVICE_NEED_COPY);
#endif
	if(res) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		IMSG("%s:success to handle in hsm\n",__func__);
		res = TEE_SUCCESS;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		res = TEE_ERROR_GENERIC;
	}

out:
	hsm_km_free_bin_buf((struct hsm_key_obj *)param->key_obj, hsm_key_type);
	return res;
}
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief update key material in hsm
 *
 * @param[in] param of key updating
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_key_update(struct hsm_km_param *param)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_key_update(struct hsm_km_param *param)
{
	uint32_t  			res = TEE_SUCCESS;
	uint8_t            hsm_key_type = 0;
	uint8_t            hsm_key_curve = 0;
	uint16_t            hsm_key_flag = 0;
	uint16_t            hsm_key_usage = 0;
	hb_key_desc         *p_desc = param->pdesc;
	hb_key_update_req   *p_req = NULL;
	hb_key_perm *param_perm = &param->perm;
	uint32_t key_type;

	if(p_desc == NULL) {
		EMSG("fail\n");
		return TEE_ERROR_GENERIC;
	}
	if((param->part_id & HSM_CORE_TYPE_MASK) == 0u) {
		EMSG("fail\n");
		return TEE_ERROR_GENERIC;
	}

	if(p_desc->magic != HB_KM_HEAD_MAGIC) {
		EMSG("fail\n");
		return TEE_ERROR_GENERIC;
	}

	p_req = &p_desc->srv.update_req;
	if(param->data_addr == NULL) {
		EMSG("fail\n");
		return TEE_ERROR_GENERIC;
	}
	key_type = p_req->key_type;
	res = hsm_km_kflag_tee2hsm(&hsm_key_usage, &hsm_key_flag,
					param_perm->key_usage, param_perm->key_flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_kflag_tee2hsm fail(0x%x)\n", __func__, res);
		return res;
	}

	param_perm->key_flags = hsm_key_flag;
	param_perm->key_usage = hsm_key_usage;

	res = hsm_km_key_tee2hsm(&hsm_key_type, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm_km_key_tee2hsm fail\n");
		return res;
	}
	res = hsm_km_key2curve(&p_req->key_curve, key_type, p_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		return res;
	}
	res = hsm_km_curve_tee2hsm(&hsm_key_curve, p_req->key_curve, key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm_km_curve_tee2hsm fail(0x%x)\n", res);
		return res;
	}

#if HSM_EDX448_SUPPORT
	if ((key_type == TEE_TYPE_X448_KEYPAIR) ||
		(key_type == TEE_TYPE_ED448_KEYPAIR) ||
		(key_type == TEE_TYPE_X448_PUBLIC_KEY) ||
		(key_type == TEE_TYPE_ED448_PUBLIC_KEY))
	{
		return hsm_km_key_update_edx448(param, hsm_key_type, hsm_key_curve);
	}
#endif

	res = hsm_km_key_update_raw(param, hsm_key_type, hsm_key_curve);

	return res;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
TEE_Result hsm_km_get_unique_key(struct tee_hw_unique_key *hwkey)
{
	uint32_t  			  ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType        req_msg;
	Hsm_GenKekReqType    *hsm_req = NULL;

	memset(&req_msg, 0, sizeof(Hsm_MsgSrvType));

#ifdef DDR_CACHE_COHERENCY
	cache_operation(TEE_CACHECLEAN, hwkey->data, HW_UNIQUE_KEY_LENGTH);
#endif

	req_msg.Magic = HSM_MSG_DATA_MAGIC;
	req_msg.SrvType = (uint32_t)HSM_SRV_KEYM;
	req_msg.Session = 0;
	req_msg.ChanId  = 0;
	req_msg.ReqType = ipc_reqtype;
	req_msg.SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	req_msg.Result  = HSM_RSP_INIT;
	req_msg.HsmSrv.KmReq.Cmd = HSM_KM_CMD_GEN_KEK;

	hsm_req = &req_msg.HsmSrv.KmReq.Srv.GenKekReq;
	hsm_req->KeyId = HSM_INVALID_KEY_SLOT;
	hsm_req->KeyType = HSM_KEY_TYPE_AES;
	hsm_req->KeyIters = HSM_RPMB_KEK_ITERS;
	hsm_req->KeyMatAddr = (uint32_t)virt_to_phys(hwkey->data);
	hsm_req->KeyMatLen  = HW_UNIQUE_KEY_LENGTH;

#ifdef CFG_QEMU_EMU
	ret_val = hsm_km_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#else
	ret_val = hsm_ipc_service_request(&req_msg, &req_msg,IPC_SERVICE_NEED_COPY);
#endif
	if(ret_val) {
		EMSG("%s:hsm_ipc_service_request fail\n",__func__);
		return ret_val;
	}

	if(req_msg.Result == HSM_RSP_OK) {
		IMSG("%s:success to handle in hsm\n",__func__);
#ifdef DDR_CACHE_COHERENCY
		cache_operation(TEE_CACHEINVALIDATE, hwkey->data, HW_UNIQUE_KEY_LENGTH);
#endif
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,req_msg.Result);
		ret_val = TEE_ERROR_GENERIC;
	}

	return ret_val;
}

static TEE_Result hsm_km_get_load_ta_key(struct hsm_km_param *hsm_param, uint32_t key_export_flag, uint8_t *key_data, uint32_t key_data_len)
{
	TEE_Result ret = 0;
	hb_key_desc *p_desc;
	struct hsm_key_obj key_obj;
	key_serial_t keyid;
	uint32_t key_type;

	if(key_data == NULL) {
		EMSG("check NULL data");
		return 1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	p_desc = malloc(sizeof(hb_key_desc));
	if (p_desc == NULL) {
		EMSG("malloc failed");
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memset(p_desc, 0, sizeof(hb_key_desc));
	memset(&key_obj, 0, sizeof(struct hsm_key_obj));

	keyid = (key_serial_t)hsm_param->key_id_target[0];
	key_type = hsm_param->key_type;

	p_desc->magic = HB_KM_HEAD_MAGIC;
	p_desc->srv.export_req.key_id = keyid;
	p_desc->srv.export_req.key_type = key_type;
	p_desc->srv.export_req.key_export_flag = key_export_flag;
	hsm_param->part_id = HSM_CORE_TYPE_MAIN_A78;
	hsm_param->data_addr = key_data;
	hsm_param->data_len = key_data_len;
	hsm_param->key_obj = &key_obj;
	hsm_param->pdesc = p_desc;
	ret = hsm_km_key_export(hsm_param);
	if(ret) {
		EMSG("export key fail 0x%x", ret);
		return 1;
	}

	return ret;
}

TEE_Result hsm_km_get_ta_enc_key(uint8_t *key_data, uint32_t key_data_len)
{
	struct hsm_km_param hsm_param = { 0 };
	TEE_Result ret = 0;

    ret = hsm_km_key_id_get(HSM_KF_FUNC_DECRYPT, HSM_KEY_USAGE_LOAD_TA, &hsm_param);
    if (ret != 0U) {
        EMSG("get key id fail 0x%x", ret);
        return 1;
    }

    if (key_data_len < (hsm_param.key_bit_len / 8u)) {
        EMSG("check key data len fail %d %d", key_data_len, hsm_param.key_bit_len / 8u);
        return 1;
    }

	return hsm_km_get_load_ta_key(&hsm_param, 0U, key_data, key_data_len);
}

TEE_Result hsm_km_get_ta_verify_key(uint8_t *key_data, uint32_t key_data_len, uint32_t *key_bit_len)
{
	struct hsm_km_param hsm_param = { 0 };
	TEE_Result ret = 0;

    ret = hsm_km_key_id_get(HSM_KF_FUNC_VERIFY, HSM_KEY_USAGE_LOAD_TA, &hsm_param);
    if (ret != 0U) {
        EMSG("get key id fail 0x%x", ret);
        return 1;
    }

	*key_bit_len = hsm_param.key_bit_len;

	return hsm_km_get_load_ta_key(&hsm_param, HB_KF_PORT_PUBKEY, key_data, key_data_len);
}

#if 0
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief init km driver
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HSM_KM_TEST
uint32_t hsm_km_init(void)
{
	IMSG("%s %d Success\n", __func__, __LINE__);
	return 0;
}
#else
uint32_t hsm_km_init(void)
{
	uint32_t ret = 0;

	// ret = hsm_ipc_service_init();

	return ret;
}
#endif
#endif

#if 0
/**
 * @NO{S06E08C01I}
 * @ASIL{B}
 * @brief deinit km driver
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t hsm_km_deinit(void)
{
	return 0;
}
#endif