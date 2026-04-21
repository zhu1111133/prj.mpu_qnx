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
#include <malloc.h>
#include <platform_config.h>
#include <utee_defines.h>

#include <kernel/user_access.h>
#include <crypto/crypto.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/cache.h>

#include <kernel/cache_helpers.h>
#include "hsm_interface.h"
#include "hsm_ipc_service.h"
#include "hsm_km_drv.h"
#include "hsm_utils_mem.h"
#include "hsm_km_test_util.h"
#include <kernel/delay.h>
#include <utee_syscalls.h>
#include <tee_api.h>
#include <tee_api_types.h>
#include <tee/tee_obj.h>
#include <tee/tee_svc_cryp.h>
#include <tee/tee_cryp_pbkdf2.h>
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
#define HSM_KM_TEST_LOG          1
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
uint8_t  gInKeyDataBuf[HSM_KM_KEY_PORT_MAXB];
uint8_t  gStaticOutKeyDataBuf[HSM_KM_KEY_PORT_MAXB];
//uint8_t  gOutKeyDataBuf[HSM_KM_KEY_PORT_MAXB];
uint8_t  *gOutKeyDataBuf = gStaticOutKeyDataBuf;
Hsm_MsgEntryType gRecvMsgEntry = {0};
/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#if 0
static TEE_Result hsm_km_key_hsm2tee(uint32_t hsm_key_type, uint32_t *tee_key_type)
{
	if (!tee_key_type) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (hsm_key_type) {
		case HSM_KEY_TYPE_AES:
			*tee_key_type = TEE_TYPE_AES;
			break;
		case HSM_KEY_TYPE_SYM:
			*tee_key_type = TEE_TYPE_AES;
			break;
		case HSM_KEY_TYPE_SM4:
			*tee_key_type = TEE_TYPE_SM4;
			break;
		case HSM_KEY_TYPE_SHARED_SECRET:
			*tee_key_type = TEE_TYPE_GENERIC_SECRET;
			break;
		case HSM_KEY_TYPE_HMAC:
			*tee_key_type = TEE_TYPE_HMAC_SM3;
			break;
		case HSM_KEY_TYPE_SM2_PAIR:
			*tee_key_type = TEE_TYPE_SM2_DSA_KEYPAIR;
			break;
		case HSM_KEY_TYPE_SM2_PUB:
			*tee_key_type = TEE_TYPE_SM2_DSA_PUBLIC_KEY;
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
			*tee_key_type = TEE_TYPE_ECDSA_KEYPAIR;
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
			return TEE_ERROR_BAD_PARAMETERS;
			break;
	}

	return TEE_SUCCESS;
}
#endif
static TEE_Result hsm_km_curve_hsm2tee(uint32_t hsm_key_curve, uint32_t *tee_key_curve)
{
	if (!tee_key_curve) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (hsm_key_curve) {
		case HSM_ECC_CURVE_NIST_P256:
			*tee_key_curve = TEE_ECC_CURVE_NIST_P256;
			break;
		case HSM_ECC_CURVE_NIST_P384:
			*tee_key_curve = TEE_ECC_CURVE_NIST_P384;
			break;
		case HSM_ECC_CURVE_NIST_P521:
			*tee_key_curve = TEE_ECC_CURVE_NIST_P521;
			break;
		case HSM_ECC_CURVE_25519:
			*tee_key_curve = TEE_ECC_CURVE_25519;
			break;
		case HSM_ECC_CURVE_SM2:
			*tee_key_curve = TEE_ECC_CURVE_SM2;
			break;
		case HSM_ECC_CURVE_448:
			*tee_key_curve = TEE_ECC_CURVE_448;
			break;
		case HSM_ECC_CURVE_SM9_PKE:
			*tee_key_curve = TEE_ECC_CURVE_SM9_PKE;
			break;
		case HSM_ECC_CURVE_SM9_DSA:
			*tee_key_curve = TEE_ECC_CURVE_SM9_DSA;
			break;
		case HSM_ECC_CURVE_SM9_KEP:
			*tee_key_curve = TEE_ECC_CURVE_SM9_KEP;
			break;
		default:
			DMSG("%s:key_curve:%d:%d\n", __func__, hsm_key_curve, *tee_key_curve);
	}

	return TEE_SUCCESS;
}
static TEE_Result hsm_km_kflag_hsm2tee(uint16_t hsm_keyusage, uint16_t hsm_keyflag,uint16_t *tee_keyusage, uint16_t *tee_keyflag)
{
	if (!tee_keyusage || !tee_keyflag) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (hsm_keyusage) {
		case HSM_KEY_USAGE_KIMAGE_UP:
			*tee_keyusage = HB_KEY_USAGE_KIMAGE_UP;
			break;
		case HSM_KEY_USAGE_SBL_SECBOOT:
			*tee_keyusage = HB_KEY_USAGE_SBL_SECBOOT;
			break;
		case HSM_KEY_USAGE_BL31_SECBOOT:
			*tee_keyusage = HB_KEY_USAGE_BL31_SECBOOT;
			break;
		case HSM_KEY_USAGE_OPTEE_SECBOOT:
			*tee_keyusage = HB_KEY_USAGE_OPTEE_SECBOOT;
			break;
		case HSM_KEY_USAGE_UBOOT_SECBOOT:
			*tee_keyusage = HB_KEY_USAGE_UBOOT_SECBOOT;
			break;
		case HSM_KEY_USAGE_LOAD_BPU:
			*tee_keyusage = HB_KEY_USAGE_LOAD_BPU;
			break;
		case HSM_KEY_USAGE_LOAD_TA:
			*tee_keyusage = HB_KEY_USAGE_LOAD_TA;
			break;
		case HSM_KEY_USAGE_IMPORT_KEY:
			*tee_keyusage = HB_KEY_USAGE_IMPORT_KEY;
			break;
		default:
			*tee_keyusage = HSM_KEY_USAGE_GENERAL;
			break;
	}
	if(hsm_keyflag&HSM_KF_FUNC_ENCRYPT)
	{
		*tee_keyflag |= HB_KF_FUNC_ENCRYPT;
	}
	if(hsm_keyflag&HSM_KF_FUNC_DECRYPT)
	{
		*tee_keyflag |= HB_KF_FUNC_DECRYPT;
	}
	if(hsm_keyflag&HSM_KF_FUNC_SIGN)
	{
		*tee_keyflag |= HB_KF_FUNC_SIGN;
	}
	if(hsm_keyflag&HSM_KF_FUNC_VERIFY)
	{
		*tee_keyflag |= HB_KF_FUNC_VERIFY;
	}
	if(hsm_keyflag&HSM_KF_FUNC_EXCHANGE)
	{
		*tee_keyflag |= HB_KF_FUNC_EXCHANGE;
	}
	if(hsm_keyflag&HSM_KF_FUNC_DERIVE)
	{
		*tee_keyflag |= HB_KF_FUNC_DERIVE;
	}
	if(hsm_keyflag&HSM_KF_ACCESS_HOST_NOT)
	{
		*tee_keyflag |= HB_KF_FUNC_AUTHORIZATION;
	}
	if(hsm_keyflag&HSM_KF_ACCESS_WRITE_PROT)
	{
		*tee_keyflag |= HB_KF_ACCESS_WRITE_PROT;
	}
	if(hsm_keyflag&HSM_KF_ACCESS_DEBUG_PROT)
	{
		*tee_keyflag |= HB_KF_ACCESS_DEBUG_PROT;
	}
	if(hsm_keyflag&HSM_KF_ACCESS_EXPORTABLE)
	{
		*tee_keyflag |= HB_KF_ACCESS_EXPORTABLE;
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
static TEE_Result hsm_km_algo_hsm2tee(uint32_t hsm_algo, uint32_t *tee_algo)
{
	if (!tee_algo) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	switch (hsm_algo) {
		case HSM_HASH_SHA224:
			*tee_algo = TEE_ALG_SHA224;
			break;
		case HSM_HASH_SHA256:
			*tee_algo = TEE_ALG_SHA256;
			break;
		case HSM_HASH_SHA384:
			*tee_algo = TEE_ALG_SHA384;
			break;
		case HSM_HASH_SHA512:
			*tee_algo = TEE_ALG_SHA512;
			break;
		case HSM_HASH_SHA3_224:
			*tee_algo = TEE_ALG_SHA3_224;
			break;
		case HSM_HASH_SHA3_256:
			*tee_algo = TEE_ALG_SHA3_256;
			break;
		case HSM_HASH_SHA3_384:
			*tee_algo = TEE_ALG_SHA3_384;
			break;
		case HSM_HASH_SHA3_512:
			*tee_algo = TEE_ALG_SHA3_512;
			break;
#if 0
		case TEE_ALG_SHA256:
			*tee_algo = HSM_HASH_SM3_256;
			break;
#endif
		default:
			return TEE_ERROR_BAD_PARAMETERS;
			break;
	}

	return TEE_SUCCESS;
}
void hsm_ipc_test_usage(void)
{
	IMSG("test_id=0:pm test\n");
	IMSG("1=<test_id<=0x20:km test");
	IMSG("test_id=1:km generate test");
	IMSG("test_id=2:km import/export test");
	IMSG("test_id=0x20:ram test");
}
uint32_t Crypto_Hsm_KekGenerate(uint32 req_type, void *RecvData,uint32 *DstKeyId, uint8 KeyType, 
                              uint32 KekData, uint32 KekBytes,uint16 Iters)
{
	Hsm_MsgSrvType		 *MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;
	Hsm_GenKekReqType    *hsmReq = NULL;
    uint32_t               RetVal = 0;

	MsgSrv->ReqType = req_type;//HSM_IPC_REQTYPE_ASYNC_POLL;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_GEN_KEK;
	MsgSrv->Session = 0;
	MsgSrv->ChanId  = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result  = HSM_RSP_INIT;	

	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.GenKekReq;
    hsmReq->KeyId = HSM_INVALID_KEY_SLOT;
    hsmReq->KeyIters = Iters;
    hsmReq->KeyMatAddr = KekData;
    hsmReq->KeyMatLen = KekBytes;
    hsmReq->KeyType = KeyType;

	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
        *DstKeyId = MsgSrv->HsmSrv.KmReq.Srv.GenKekReq.KeyId;
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}

	return RetVal;
}
uint32_t Crypto_Hsm_KeyGenerate
(
    uint32_t     req_type,//0
	void         *RecvData,
    uint8_t      KeyType,
    uint16_t     KeyBitLen,
	uint8_t 	 CurveType,
	Hsm_SymModeType mode,
	Hsm_KeyFlagType KeyFlag,
	Hsm_KeyUsageType KeyUsage
)
{
	Hsm_MsgSrvType		 *MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;
	Hsm_GenKeyReqType    *hsmReq = NULL;
    uint32_t               RetVal = 0;

	MsgSrv->ReqType = req_type;//HSM_IPC_REQTYPE_ASYNC_POLL;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_GEN_KEY;
	MsgSrv->Session = 0;
	MsgSrv->ChanId  = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	//WAITTODO part_id=HSM_CORE_TYPE_MAIN_A78
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result  = HSM_RSP_INIT;	

	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.GenKeyReq;
	hsmReq->KeyInfo.KeyProps.KeyFlags = KeyFlag;//default : HSM_KF_USAGE_MASK;
	hsmReq->KeyInfo.KeyProps.KeyUsage = KeyUsage;//default : HSM_KEY_USAGE_GENERAL;
    hsmReq->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	switch (KeyType) {
		case HSM_KEY_TYPE_SYM:
		case HSM_KEY_TYPE_AES:
		case HSM_KEY_TYPE_HMAC:
		case HSM_KEY_TYPE_SM4:
		case HSM_KEY_TYPE_SHARED_SECRET:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen; //128/192/256
			hsmReq->KeyInfo.KeyProps.m.Modes = mode; //default: HSM_CIPHER_BLOCK_MODE_DEF;
			break;

		case HSM_KEY_TYPE_RSA_PUB:
		case HSM_KEY_TYPE_RSA_PAIR:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen;//2048//3072/4096
			break;
		
		case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_ECC_PAIR:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.m.CurveType = CurveType;//HSM_ECC_CURVE_NIST_P256;// ...
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen; //HSM_P384_BIT...
			break;

		case HSM_KEY_TYPE_SM2_PUB:
		case HSM_KEY_TYPE_SM2_PAIR:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.m.CurveType = CurveType;//HSM_ECC_CURVE_SM2;// ...
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen; //不需要填写;private key=32B;public key=65B
			break;

		case HSM_KEY_TYPE_X25519_PAIR:
		case HSM_KEY_TYPE_X25519_PUB:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.m.CurveType = CurveType;//;// ...
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen; //不需要填写;
			break;

		case HSM_KEY_TYPE_ED25519_PUB:
		case HSM_KEY_TYPE_ED25519_PAIR:
			hsmReq->KeyInfo.KeyProps.KeyType = KeyType;
			hsmReq->KeyInfo.KeyProps.m.CurveType = CurveType;//HSM_ECC_CURVE_25519;// ...
			hsmReq->KeyInfo.KeyProps.KeyBitLen = KeyBitLen; //不需要填写;
			break;

		default:
			RetVal = CRYPTO_RET_INVALID_PARAM;
	}

	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}

	return RetVal;
}

uint32_t Crypto_Hsm_KeyDelete
(
    uint32_t  req_type,//0
	void  *RecvData,
    uint32_t KeyId
)
{
	Hsm_EraseKeyReqType	 *hsmReq = NULL;
    uint32_t       RetVal = 0;
    Hsm_MsgSrvType  *MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;

    hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.RevokeKeyReq;

    hsmReq->KeyHandle = KeyId;
	hsmReq->EraseKeyOptions = HSM_ERASE_NOT_USED;
	
    MsgSrv->ReqType = req_type;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_DELETE_KEY;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->ChanId = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result = HSM_RSP_INIT;

	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}
	IMSG("%s_%d:ret=%d\r\n",__func__,__LINE__,RetVal);
	return RetVal;
}
uint32_t Crypto_Hsm_GetKeyInfo
(
    uint32_t req_type,
	void    *RecvData,
    uint32_t  u32HseKeyHandle
)
{
    uint32_t        RetVal = (uint32_t)E_NOT_OK;
	Hsm_GetKeyInfoReqType *hsmReq = NULL;
	Hsm_MsgSrvType *MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;
	
	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.GetKeyInfoReq;
	hsmReq->KeyId = u32HseKeyHandle;
	hsmReq->KeyProps.KeyOwner = HSM_CORE_TYPE_MCU_R52;
	hsmReq->KeyProps.SessionId = 0;

	MsgSrv->ReqType = req_type;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_GET_KEY_INFO;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->ChanId = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result = HSM_RSP_INIT;

	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}
    return RetVal;
}

uint32_t Crypto_Hsm_ExportKey
(
	uint32_t  req_type,
	void   *RecvData, //host侧接收导出的结果
	uint32_t  KeyId, //导出的目标key id;
	Hsm_KfPortType KeyPortFlag, //HSM_KF_PORT_PLAIN
	Hsm_KeyInfoType *KeyInfo,   //NA
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t  *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t  *AuthData,//导出密钥认证数据保存地址
	uint32_t AuthDataLength	//导出密钥认证数据长度
)
{
    uint32_t  RetVal = 0;
	uint32_t  phy_key_data = 0;
	uint32_t  phy_auth_data = 0;
	Hsm_ExportKeyReqType  *hsmReq;
	Hsm_MsgSrvType	*MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;

	cache_operation(TEE_CACHECLEAN,KeyDataPtr,KeyDataLength);

	phy_key_data = hsm_mem_virt2phy(KeyDataPtr);
	if(!phy_key_data)
	{
		EMSG("hsm_mem_virt2phy fail");
		return TEE_ERROR_GENERIC;
	}
	if(AuthData)
	{
		phy_auth_data = hsm_mem_virt2phy(AuthData);
		if(!phy_key_data)
		{
			EMSG("hsm_mem_virt2phy fail");
			return TEE_ERROR_GENERIC;
		}
	}
	MsgSrv->ReqType = req_type;//HSM_IPC_REQTYPE_ASYNC_IRQ;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_EXPORT_KEY;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->ChanId = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result = HSM_RSP_INIT;

	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.ExportKeyReq;
	hsmReq->KeyInfo.KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
	hsmReq->KeyInfo.KeyProps.SessionId = 0;
	hsmReq->KeyId = KeyId;
	hsmReq->KeyContainer.KeyContainerPtr = phy_key_data;
	hsmReq->KeyContainer.KeyContainerLen = KeyDataLength;
	hsmReq->KeyContainer.AuthDataPtr = phy_auth_data;
	hsmReq->KeyContainer.AuthLen = AuthDataLength;
	hsmReq->auth.AuthKeyHandle = AuthKeyHandle;
	hsmReq->cipher.CipherKeyHandle = CipherKeyHandle;
	hsmReq->KeyPortFlag = KeyPortFlag;

	Crypto_Util_MemCpy8(&hsmReq->KeyInfo, KeyInfo, sizeof(Hsm_KeyInfoType));

	if (AuthScheme) {
		Crypto_Util_MemCpy8(&hsmReq->auth.AuthScheme, AuthScheme, sizeof(Hsm_AuthSchemeType));
	} else {
		memset(&hsmReq->auth.AuthScheme, 0, sizeof(Hsm_AuthSchemeType));
	}
	if (CipherScheme) {
		Crypto_Util_MemCpy8(&hsmReq->cipher.CipherScheme, CipherScheme, sizeof(Hsm_CipherSchemeType));
	} else {
		memset(&hsmReq->cipher.CipherScheme, 0, sizeof(Hsm_CipherSchemeType));
	}

	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}

	cache_operation(TEE_CACHEINVALIDATE, KeyDataPtr, KeyDataLength);

    Crypto_Util_MemCpy8(KeyInfo, &hsmReq->KeyInfo, sizeof(Hsm_KeyInfoType));
	return RetVal;
}

uint32_t Crypto_Hsm_ExportKeyV2
(
	uint32_t  req_type,
	void   *RecvData, //host侧接收导出的结果
	uint32_t  KeyId, //导出的目标key id;
	Hsm_KfPortType KeyPortFlag, //HSM_KF_PORT_PLAIN
	Hsm_KeyInfoType *KeyInfo,   //NA
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t  *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t  *AuthData,//导出密钥认证数据保存地址
	uint32_t AuthDataLength	//导出密钥认证数据长度
)
{
	uint32_t ret_val = 0;
    hb_key_desc p_desc = {0};
    uint32 tee_key_type = 0;
    uint32 tee_curve_type = 0;
    struct hsm_key_obj key_obj = {0};;
	struct hsm_km_param hsm_param = {0};
    Hsm_MsgSrvType	*MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;

    ret_val = hsm_km_key_hsm2tee(KeyInfo->KeyProps.KeyType, &tee_key_type);
	if(ret_val)
	{
		EMSG("hsm_km_key_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
    ret_val = hsm_km_curve_hsm2tee(KeyInfo->KeyProps.m.CurveType, &tee_curve_type);
	if(ret_val)
	{
		EMSG("hsm_km_curve_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
#if 0
    ret_val = hsm_km_algo_hsm2tee(uint8_t hsm_algo, uint32_t *tee_algo);
	if(ret_val)
	{
		EMSG("hsm_km_key_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
#endif
    p_desc.magic = HB_KM_HEAD_MAGIC;
    p_desc.srv.export_req.key_id = KeyId;
    p_desc.srv.export_req.key_type = tee_key_type; //TEE_TYPE_ECDSA_KEYPAIR
    p_desc.srv.export_req.key_curve = tee_curve_type;
    //p_desc.srv.export_req.key_bit_len = KeyInfo->KeyProps.KeyBitLen;
    //p_desc.srv.export_req.key_data_addr = KeyDataPtr;
    //p_desc.srv.export_req.key_export_flag = HB_KF_PORT_PUBKEY;

    hsm_param.part_id = HSM_CORE_TYPE_MAIN_A78;
    hsm_param.data_addr = KeyDataPtr;
    hsm_param.data_len = KeyDataLength;
    hsm_param.key_obj = &key_obj;
    hsm_param.pdesc = &p_desc;

    ret_val = hsm_km_key_export(&hsm_param);
	if(ret_val)
	{
		EMSG("hsm_km_key_update_raw fail");
		return TEE_ERROR_GENERIC;
	}
    MsgSrv->HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen = hsm_param.data_len;

    return ret_val;
}

uint32_t Crypto_Hsm_ImportKey
(
	uint32_t  req_type,
	void   *RecvData,
	Hsm_KfPortType KeyPortFlag,
	Hsm_KeyInfoType *KeyInfo,
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t   *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t   *AuthData,//导出密钥认证数据保存地址
	uint32_t  AuthDataLength	//导出密钥认证数据长度
)
{
    uint32_t  RetVal = 0;
	uint32_t  phy_key_data = 0;
	uint32_t  phy_auth_data = 0;
	Hsm_ImportKeyReqType  *hsmReq;
	Hsm_MsgSrvType	*MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;
	
	phy_key_data = hsm_mem_virt2phy(KeyDataPtr);
	if(!phy_key_data)
	{
		EMSG("hsm_mem_virt2phy fail");
		return TEE_ERROR_GENERIC;
	}
	if(AuthData)
	{
		phy_auth_data = hsm_mem_virt2phy(AuthData);
		if(!phy_auth_data)
		{
			EMSG("hsm_mem_virt2phy fail");
			return TEE_ERROR_GENERIC;
		}
	}
	MsgSrv->ReqType = req_type;//HSM_IPC_REQTYPE_ASYNC_IRQ;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->ChanId = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result = HSM_RSP_INIT;
	IMSG("KeyDataPtr=0x%x!",KeyDataPtr);
	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.ImportKeyReq;
	hsmReq->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsmReq->KeyContainer.KeyContainerPtr = phy_key_data;
	hsmReq->KeyContainer.KeyContainerLen = KeyDataLength;
	hsmReq->KeyContainer.AuthDataPtr = phy_auth_data;
	hsmReq->KeyContainer.AuthLen = AuthDataLength;
	hsmReq->auth.AuthKeyHandle = AuthKeyHandle;
	hsmReq->cipher.CipherKeyHandle = CipherKeyHandle;
	hsmReq->KeyPortFlag = KeyPortFlag;

    KeyInfo->KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
    
	Crypto_Util_MemCpy8(&hsmReq->KeyInfo.KeyProps, &KeyInfo->KeyProps, sizeof(Hsm_KeyPropertyType));
	
    if (AuthScheme) {
		Crypto_Util_MemCpy8(&hsmReq->auth.AuthScheme, AuthScheme, sizeof(Hsm_AuthSchemeType));
	} else {
		memset(&hsmReq->auth.AuthScheme, 0, sizeof(Hsm_AuthSchemeType));
	}
	if (CipherScheme) {
		Crypto_Util_MemCpy8(&hsmReq->cipher.CipherScheme, CipherScheme, sizeof(Hsm_CipherSchemeType));
	} else {
		memset(&hsmReq->cipher.CipherScheme, 0, sizeof(Hsm_CipherSchemeType));
	}

	//IMSG("%s_%d:ret=%d;keyhandle=0x%x;0x%x\r\n",__func__,__LINE__,RetVal,hsmReq->cipher.CipherKeyHandle,hsmReq->auth.AuthKeyHandle);
#if 1 //panic
	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}
#endif
	return RetVal;
}

uint32_t Crypto_Hsm_UpdateKey
(
	uint32_t  req_type,
	void   *RecvData,
    uint32_t TargetKeyId,
	Hsm_KfPortType KeyPortFlag,
	Hsm_KeyInfoType *KeyInfo,
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t   *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t   *AuthData,//导出密钥认证数据保存地址
	uint32_t  AuthDataLength	//导出密钥认证数据长度
)
{
    uint32_t  RetVal = 0;
	uint32_t  phy_key_data = 0;
	uint32_t  phy_auth_data = 0;
	Hsm_ImportKeyReqType  *hsmReq;
	Hsm_MsgSrvType	*MsgSrv = &((Hsm_MsgEntryType *)RecvData)->MsgEntry;
	
	phy_key_data = hsm_mem_virt2phy(KeyDataPtr);
	if(!phy_key_data)
	{
		EMSG("hsm_mem_virt2phy fail");
		return TEE_ERROR_GENERIC;
	}
	if(AuthData)
	{
		phy_auth_data = hsm_mem_virt2phy(AuthData);
		if(!phy_auth_data)
		{
			EMSG("hsm_mem_virt2phy fail");
			return TEE_ERROR_GENERIC;
		}
	}
	MsgSrv->ReqType = req_type;//HSM_IPC_REQTYPE_ASYNC_IRQ;
	MsgSrv->SrvType = HSM_SRV_KEYM;
	MsgSrv->HsmSrv.KmReq.Cmd = HSM_KM_CMD_IMPORT_KEY;
	MsgSrv->Magic = HSM_MSG_DATA_MAGIC;
	MsgSrv->ChanId = 0;
	MsgSrv->SrcId.ChanType = HSM_MSG_TYPE_IPC;
	MsgSrv->SrcId.MsgId = 0;
	MsgSrv->SrcId.MsgOwner = HSM_CORE_TYPE_MAIN_A78;
	MsgSrv->Result = HSM_RSP_INIT;
	IMSG("KeyDataPtr=0x%x!",KeyDataPtr);
	hsmReq = &MsgSrv->HsmSrv.KmReq.Srv.ImportKeyReq;
	hsmReq->KeyInfo.KeyInfoMagic = HSM_KM_INFO_MAGIC;
	hsmReq->KeyContainer.KeyContainerPtr = phy_key_data;
	hsmReq->KeyContainer.KeyContainerLen = KeyDataLength;
	hsmReq->KeyContainer.AuthDataPtr = phy_auth_data;
	hsmReq->KeyContainer.AuthLen = AuthDataLength;
	hsmReq->auth.AuthKeyHandle = AuthKeyHandle;
	hsmReq->cipher.CipherKeyHandle = CipherKeyHandle;
	hsmReq->KeyPortFlag = KeyPortFlag;
    hsmReq->KeyId = TargetKeyId;

    KeyInfo->KeyProps.KeyOwner = HSM_CORE_TYPE_MAIN_A78;
    
	Crypto_Util_MemCpy8(&hsmReq->KeyInfo.KeyProps, &KeyInfo->KeyProps, sizeof(Hsm_KeyPropertyType));
	
    if (AuthScheme) {
		Crypto_Util_MemCpy8(&hsmReq->auth.AuthScheme, AuthScheme, sizeof(Hsm_AuthSchemeType));
	} else {
		memset(&hsmReq->auth.AuthScheme, 0, sizeof(Hsm_AuthSchemeType));
	}
	if (CipherScheme) {
		Crypto_Util_MemCpy8(&hsmReq->cipher.CipherScheme, CipherScheme, sizeof(Hsm_CipherSchemeType));
	} else {
		memset(&hsmReq->cipher.CipherScheme, 0, sizeof(Hsm_CipherSchemeType));
	}

	//IMSG("%s_%d:ret=%d;keyhandle=0x%x;0x%x\r\n",__func__,__LINE__,RetVal,hsmReq->cipher.CipherKeyHandle,hsmReq->auth.AuthKeyHandle);
#if 1 //panic
	RetVal = hsm_ipc_service_request_nolock(MsgSrv, MsgSrv, IPC_SERVICE_NEED_COPY);
	if(MsgSrv->Result == HSM_RSP_OK) {
		RetVal = 0;
	} else {
		EMSG("%s:fail to handle in hsm (0x%x)\n",__func__,MsgSrv->Result);
		RetVal = TEE_ERROR_GENERIC;
	}
#endif
	return RetVal;
}

uint32_t Crypto_Hsm_UpdateKeyV2
(
	uint32_t  req_type,
	void   *RecvData,
    uint32_t TargetKeyId,
	Hsm_KfPortType KeyPortFlag,
	Hsm_KeyInfoType *KeyInfo,
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t   *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t   *AuthData,//导出密钥认证数据保存地址
	uint32_t  AuthDataLength	//导出密钥认证数据长度
)
{
	uint32_t ret_val = 0;
    uint32_t tee_key_type=0,tee_curve_type=0;
    uint32_t tee_key_usage=0,tee_key_flags=0;
    hb_key_desc p_desc = {0};
    struct hsm_key_obj key_obj = {0};;
	struct hsm_km_param hsm_param = {0};

    ret_val = hsm_km_key_hsm2tee(KeyInfo->KeyProps.KeyType, &tee_key_type);
	if(ret_val)
	{
		EMSG("hsm_km_key_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
    ret_val = hsm_km_curve_hsm2tee(KeyInfo->KeyProps.m.CurveType, &tee_curve_type);
	if(ret_val)
	{
		EMSG("hsm_km_curve_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
    ret_val = hsm_km_kflag_hsm2tee(KeyInfo->KeyProps.KeyUsage,KeyInfo->KeyProps.KeyFlags,
                                    &tee_key_usage,&tee_key_flags);
	if(ret_val)
	{
		EMSG("hsm_km_kflag_hsm2tee fail");
		return TEE_ERROR_GENERIC;
	}
    p_desc.magic = HB_KM_HEAD_MAGIC;
    p_desc.srv.update_req.key_id = TargetKeyId;
    p_desc.srv.update_req.key_type = tee_key_type; //TEE_TYPE_ECDSA_KEYPAIR
    p_desc.srv.update_req.key_curve = tee_curve_type; //TEE_ECC_CURVE_NIST_P256
    p_desc.srv.update_req.key_bit_len = KeyInfo->KeyProps.KeyBitLen;
    p_desc.srv.update_req.key_data_addr = KeyDataPtr;

    hsm_param.part_id = HSM_CORE_TYPE_MAIN_A78;
    hsm_param.data_addr = KeyDataPtr;
    hsm_param.data_len = KeyDataLength;
    hsm_param.key_obj = &key_obj;
    hsm_param.pdesc = &p_desc;
    hsm_param.perm.key_flags = tee_key_flags;
    hsm_param.perm.key_usage = tee_key_usage;
    ret_val = hsm_km_key_update(&hsm_param);
	if(ret_val)
	{
		EMSG("hsm_km_key_update fail(0x%x)\n",ret_val);
		return TEE_ERROR_GENERIC;
	}

	return ret_val;
}

uint32_t Crypto_GetBpuKeyFromHsm(uint32 req_type,uint8_t *key_data, uint32 key_data_len)
{
	uint32_t ret_val = 0;
    hb_key_desc p_desc = {0};;
    struct hsm_key_obj key_obj = {0};
	struct hsm_km_param hsm_param = {0};

    if(!key_data)
    {
        IMSG("%s:%d: fail\r\n", __func__, __LINE__, ret_val);
        return 1;
    }

    //LoadTa(AES256): HSM_KF_FUNC_DECRYPT; HSM_KEY_USAGE_LOAD_TA
    //LoadTa(EC-P256r1): HSM_KF_FUNC_VERIFY; HSM_KEY_USAGE_LOAD_TA
    //SecureStorage(rsa4096): HSM_KF_FUNC_DECRYPT; HSM_KEY_USAGE_IMPORT_KEY
    ret_val = hsm_km_key_id_get(HSM_KF_FUNC_DECRYPT, 
                    HSM_KEY_USAGE_LOAD_BPU, &hsm_param);
    //IMSG("%s:%d:hsm_km_key_id_get=0x%x fail\r\n", __func__, __LINE__, ret_val);
    if(ret_val)
    {
        IMSG("%s:%d:hsm_km_key_id_get=0x%x fail\r\n", __func__, __LINE__, ret_val);
        return 1;
    }
    IMSG("%s:keyid=%d;keytype=%d;curvetype=%d;keybit=%d\n",__func__, hsm_param.key_id_target[0],
            hsm_param.key_type, hsm_param.key_curve, hsm_param.key_bit_len);
    
    if(key_data_len<(hsm_param.key_bit_len/8))
    {
        IMSG("%s:%d: fail\r\n", __func__, __LINE__, ret_val);
        return 1;
    }
#if 1
    uint32 TargetKeyId;
    Hsm_KeyInfoType KeyInfo = {0};
    Crypto_MemSet(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&gRecvMsgEntry, 0, sizeof(Hsm_MsgSrvType));
    Crypto_MemSet(gOutKeyDataBuf, 0, HSM_KM_KEY_PORT_MAXB);
    TargetKeyId = hsm_param.key_id_target[0];
    KeyInfo.KeyProps.KeyType = hsm_param.key_type;
    ret_val = Crypto_Hsm_ExportKeyV2(req_type, &gRecvMsgEntry,
            TargetKeyId,
            HSM_KF_PORT_PLAIN, 
            &KeyInfo,
            HSM_INVALID_KEY_SLOT,0,
            HSM_INVALID_KEY_SLOT,0,
            (uint8_t *)gOutKeyDataBuf,HSM_KM_KEY_PORT_MAXB,
            (uint8_t *)0,0);
    if(ret_val)
    {
        IMSG("%s:export key(%d)type(%d) fail\r\n",__func__,TargetKeyId,KeyInfo.KeyProps.KeyType);
        return ret_val;
    }
    else
    {
        IMSG("%s:export keypair(%d)type(%d)success\r\n",__func__,TargetKeyId,KeyInfo.KeyProps.KeyType);
        Crypto_DumpData(gOutKeyDataBuf,
            gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"keydata",1);
    }
#else
    p_desc.magic = HB_KM_HEAD_MAGIC;
    p_desc.srv.export_req.key_id = hsm_param.key_id_target[0];
    hsm_param.part_id = HSM_CORE_TYPE_MAIN_A78;
    hsm_param.data_addr = key_data;
    hsm_param.key_obj = &key_obj;
    hsm_param.pdesc = &p_desc;
    //IMSG("%s:%d:hsm_km_key_id_get=0x%x fail\r\n", __func__, __LINE__, ret_val);
    ret_val = hsm_km_key_export(&hsm_param);
    if(ret_val)
    {
        IMSG("%s:%d:hsm_km_key_export=0x%x fail\r\n", __func__, __LINE__, ret_val);
        return 1;
    }

    //IMSG("%s:%d:hsm_km_key_id_get=0x%x fail\r\n", __func__, __LINE__, ret_val);
    Crypto_DumpData(hsm_param.data_addr,hsm_param.data_len,"sym",1);
#endif
    return ret_val;
}

uint32 Crypto_Hsm_GetKeyIdTest(uint32_t req_type)
{
    uint32 i,j;
    uint32 RetVal = 0;
    uint32 TargetKeyId = 0;
    uint16 KeyBitLen = 0;
    uint16 pubSizew = 0;
    uint16 priSizew = 0;
    uint16 nSizew;
    uint16 eSizew;
    uint16 eltSizew;
    uint16 KeyOwnerTmp;
    uint16 KeyFlagsTmp,KeyUsageTmp;
    uint32 KeyDataLen = 0;
    hb_key_desc p_desc = {0};;
    struct hsm_key_obj key_obj = {0};
	struct hsm_km_param hsm_param = {0};
    Hsm_KeyInfoType KeyInfo = {0};
    Hsm_KeyUsageType KeyUsage[10]={HSM_KEY_USAGE_KIMAGE_UP,
                                HSM_KEY_USAGE_SBL_SECBOOT,
                                HSM_KEY_USAGE_BL31_SECBOOT,
                                HSM_KEY_USAGE_OPTEE_SECBOOT,
                                HSM_KEY_USAGE_UBOOT_SECBOOT,
                                HSM_KEY_USAGE_LOAD_BPU,
                                HSM_KEY_USAGE_LOAD_TA,
                                HSM_KEY_USAGE_IMPORT_KEY,
                                HSM_KEY_USAGE_HOST_RCA};
    Hsm_KeyFlagType  KeyFlags[10]={HSM_KF_FUNC_DECRYPT,
                                  HSM_KF_FUNC_VERIFY};
                                
    //0x28a-bit1,3,7,9;0x2ca=bit1,3,6,7,9
    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            if(KeyUsage[i] == 0 || KeyFlags[j]==0)
            {
                //IMSG("Test KeyUsage[%d]=%d;KeyFlags[%d]=%d,continue\r\n", i,KeyUsage[i],j,KeyFlags[j]);
                continue;
            }
            //IMSG("#####Test KeyUsage[%d]=%d;KeyFlags[%d]=%d#####\r\n", i,KeyUsage[i],j,KeyFlags[j]);
            KeyInfo.KeyProps.KeyFlags = KeyFlags[j];
            KeyInfo.KeyProps.KeyUsage = KeyUsage[i];
            RetVal = hsm_km_key_id_get(KeyFlags[j],KeyUsage[i], &hsm_param);           
            if(RetVal)
            {
                IMSG("Crypto_Hsm_GetKeyId=0x%x(keyusage:0x%x:0x%x) fail,maybe no keyimage,continue\r\n", RetVal,KeyUsage[i],j,KeyFlags[j]);
                continue;
            }
            TargetKeyId = hsm_param.key_id_target[0];
            KeyInfo.KeyProps.KeyType = hsm_param.key_type;
            KeyInfo.KeyProps.m.CurveType = hsm_param.key_curve;
            KeyInfo.KeyProps.KeyBitLen = hsm_param.key_bit_len;
            IMSG("#####hsm_km_key_id_get:TargetKeyId=%d;keytype=%d;curvetype=%d;keybit=%d(keyusage:0x%x:0x%x) success\r\n", 
                TargetKeyId,KeyInfo.KeyProps.KeyType,KeyInfo.KeyProps.m.CurveType,KeyInfo.KeyProps.KeyBitLen,
                KeyInfo.KeyProps.KeyUsage,KeyInfo.KeyProps.KeyFlags);
            KeyBitLen = KeyInfo.KeyProps.KeyBitLen;

            if(KeyInfo.KeyProps.KeyType == HSM_KEY_TYPE_RSA_PAIR ||
               KeyInfo.KeyProps.KeyType == HSM_KEY_TYPE_RSA_PUB)
            {
                RetVal = Crypto_Hsm_GetRsaKeySize(KeyBitLen, &nSizew, &eSizew, &eltSizew);
                if (RetVal)
                {
                    return RetVal;
                }
                nSizew = (nSizew<<2);
                eSizew = (eSizew<<2);
                eltSizew = (eltSizew<<2);
                Crypto_GetRsaKey(gInKeyDataBuf, KeyBitLen, &KeyDataLen);
#if 0
                IMSG("Crypto_GetRsaKey:len=0x%x for update\r\n",KeyDataLen);
                Crypto_DumpData(gInKeyDataBuf,(nSizew>>2),"rsa_n",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew], (eSizew>>2),"rsa_e",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew + eSizew], (eltSizew>>2),"rsa_p",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew + eSizew + eltSizew], (eltSizew>>2),"rsa_q",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew + eSizew + eltSizew * 2], (eltSizew>>2),"rsa_dp",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew + eSizew + eltSizew * 3], (eltSizew>>2),"rsa_dq",4);
                Crypto_DumpData(&gInKeyDataBuf[nSizew + eSizew + eltSizew * 4], (eltSizew>>2),"rsa_qinv",4);
#endif            
            }
            else if (KeyInfo.KeyProps.KeyType == HSM_KEY_TYPE_SM4 ||
                     KeyInfo.KeyProps.KeyType == HSM_KEY_TYPE_SYM ||
                     KeyInfo.KeyProps.KeyType == HSM_KEY_TYPE_AES )
            {
                Crypto_GetSymKey(gInKeyDataBuf, KeyBitLen, &KeyDataLen);
                //IMSG("Crypto_GetSymKey:len=%d for update\r\n",KeyDataLen);
                //Crypto_DumpData(gInKeyDataBuf,KeyDataLen,"sym",1);
            }
            else
            {
                RetVal = Crypto_Hsm_GetEccKeySize(KeyInfo.KeyProps.m.CurveType, &pubSizew, &priSizew, &KeyBitLen);
                if (RetVal)
                {
                    return RetVal;
                }
                Crypto_GetEccKey(gInKeyDataBuf, KeyInfo.KeyProps.m.CurveType, &KeyDataLen);
                //IMSG("Crypto_GetEccKey:len=0x%x for import\r\n",KeyDataLen);
                //Crypto_DumpData(gInKeyDataBuf,(pubSizew*4),"ecc_pub",1);
                //Crypto_DumpData(&gInKeyDataBuf[(pubSizew*4)],(priSizew*4),"ecc_pri",1);
            }
            //update plain text
            //Crypto_MemSet(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));
            Crypto_MemSet(&gRecvMsgEntry, 0, sizeof(Hsm_MsgEntryType));

            //KeyInfo.KeyProps.KeyType = KeyType;
            //KeyInfo.KeyProps.KeyBitLen = 0;
            KeyInfo.KeyProps.KeyFlags = KeyFlags[j];
            KeyInfo.KeyProps.KeyUsage = KeyUsage[i];
            //KeyInfo.KeyProps.m.CurveType = CurveType;
            RetVal = Crypto_Hsm_UpdateKey(req_type, &gRecvMsgEntry,
                    TargetKeyId,
                    HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                    &KeyInfo,
                    HSM_INVALID_KEY_SLOT,0,
                    HSM_INVALID_KEY_SLOT,0,
                    gInKeyDataBuf,KeyDataLen,
                    0,0);                    
            if(RetVal) {
                IMSG("update key(%d)type(%d)(keyusage:0x%x:0x%x) should be fail,success\r\n",TargetKeyId,
                    KeyInfo.KeyProps.KeyType,KeyUsage[i],KeyFlags[j]);
            }
            else
            {
                IMSG("update key(%d)type(%d)(keyusage:0x%x:0x%x) should not be success,fail\r\n",TargetKeyId,
                    KeyInfo.KeyProps.KeyType,KeyUsage[i],KeyFlags[j]);
                return 1;
            }    
 
            Crypto_MemSet(&gRecvMsgEntry, 0, sizeof(Hsm_MsgSrvType));
            RetVal = Crypto_Hsm_GetKeyInfo(req_type, &gRecvMsgEntry, TargetKeyId);
            if(RetVal) {
                IMSG("Crypto_Hsm_GetKeyInfo fail\n");
                return 1;
            }
            KeyOwnerTmp = gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps.KeyOwner;
            KeyFlagsTmp = gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps.KeyFlags;
            KeyUsageTmp = gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps.KeyUsage;

            //IMSG("Crypto_Hsm_GetKeyInfo=0x%x;dump_keyid=%d\r\n",RetVal,TargetKeyId);
            //Crypto_DumpKeyInfo(&gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
            //EXPORT PUB TEXT
            Crypto_MemSet(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
            Crypto_MemSet(&gRecvMsgEntry, 0, sizeof(Hsm_MsgSrvType));
            Crypto_MemSet(gOutKeyDataBuf, 0, HSM_KM_KEY_PORT_MAXB);

            RetVal = Crypto_Hsm_ExportKey(req_type, &gRecvMsgEntry,
                    TargetKeyId,
                    HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                    &KeyInfo,
                    HSM_INVALID_KEY_SLOT,0,
                    HSM_INVALID_KEY_SLOT,0,
                    (uint8_t *)gOutKeyDataBuf,HSM_KM_KEY_PORT_MAXB,
                    (uint8_t *)0,0);                    
            if(RetVal)
            {
                //if(KeyFlags[j]&HSM_KF_ACCESS_EXPORTABLE)
                {
                    IMSG("export pubkey(%d)type(%d)(keyusage:0x%x:0x%x) fail\r\n",TargetKeyId,
                        KeyInfo.KeyProps.KeyType,KeyUsage[i],KeyFlags[j]);
                    //return RetVal;
                }
            }
            else
            {
                //if(KeyFlags[j]&HSM_KF_ACCESS_EXPORTABLE)
                {
                    IMSG("export pubkey(%d)type(%d)(keyusage:0x%x:0x%x:0x%x:0x%x:0x%x) success\r\n",
                        TargetKeyId,KeyInfo.KeyProps.KeyType,KeyInfo.KeyProps.KeyUsage,KeyInfo.KeyProps.KeyFlags,KeyUsageTmp,KeyFlagsTmp,KeyOwnerTmp);
                    Crypto_DumpData(gOutKeyDataBuf,gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"keypub",1);
                }
            }
#endif
#if 1
            //EXPORT PUB&Priv TEXT
            Crypto_MemSet(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
            Crypto_MemSet(&gRecvMsgEntry, 0, sizeof(Hsm_MsgSrvType));
            Crypto_MemSet(gOutKeyDataBuf, 0, HSM_KM_KEY_PORT_MAXB);

            RetVal = Crypto_Hsm_ExportKey(req_type, &gRecvMsgEntry,
                    TargetKeyId,
                    HSM_KF_PORT_PLAIN, 
                    &KeyInfo,
                    HSM_INVALID_KEY_SLOT,0,
                    HSM_INVALID_KEY_SLOT,0,
                    (uint8_t *)gOutKeyDataBuf,HSM_KM_KEY_PORT_MAXB,
                    (uint8_t *)0,0);                    
            if(RetVal)
            {
                if((KeyFlagsTmp&HSM_KF_ACCESS_EXPORTABLE)&&(KeyOwnerTmp&HSM_CORE_TYPE_MAIN_A78))
                {
                    IMSG("export keypair(%d)type(%d)(keyusage:0x%x:0x%x:0x%x:0x%x) fail\r\n",TargetKeyId,
                        KeyInfo.KeyProps.KeyType,KeyUsage[i],KeyFlags[j],KeyFlagsTmp,KeyOwnerTmp);
                    return RetVal;
                }
                else
                {
                    IMSG("export keypair(%d)type(%d)(keyusage:0x%x:0x%x) should be fail,success\r\n",TargetKeyId,
                        KeyInfo.KeyProps.KeyType,KeyUsage[i],KeyFlags[j]);
                }
            }
            else
            {
                if((KeyFlagsTmp&HSM_KF_ACCESS_EXPORTABLE)&&(KeyOwnerTmp&HSM_CORE_TYPE_MAIN_A78))
                {
                    IMSG("export keypair(%d)type(%d)(keyusage:0x%x:0x%x) success\r\n",
                        TargetKeyId,KeyInfo.KeyProps.KeyType,KeyInfo.KeyProps.KeyUsage,KeyInfo.KeyProps.KeyFlags);
                    Crypto_DumpData(gOutKeyDataBuf,gRecvMsgEntry.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"keypair",1);
                }
                else
                {
                    IMSG("export keypair(%d)type(%d)(keyusage:0x%x:0x%x:0x%x) should not be success,fail\r\n",TargetKeyId,
                        KeyInfo.KeyProps.KeyType,KeyInfo.KeyProps.KeyUsage,KeyInfo.KeyProps.KeyFlags,KeyFlagsTmp);
                    return 1;
                }
            }
#endif        
        }
    }
    return 0;
}

uint32_t sym_get_key_test(uint32_t req_type,uint8_t KeyType,uint16_t KeyBitLen)
{
    char *curve_name = "sym";
    uint32_t RetVal;
    uint32_t TargetKeyId;
	uint8_t  CurveType = 0;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};

	//generate a key start
    memset(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

	/////get key info start
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfo=0x%x;keyid=%d\r\n",RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
    //Crypto_DumpKeyData(TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType)); 
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    return RetVal;
}
uint32_t secp384r1_get_key_test(uint32 req_type)
{
    //standard private key and public key
    uint8_t std_prikey[48]={
        0xDE,0x81,0x20,0x32,0x34,0xC0,0xC8,0xE0,0x10,0x11,0xE9,0xAE,0x1F,0xD8,0x75,0x29,
        0x96,0xA8,0xD4,0x71,0x4F,0xA6,0x11,0x7A,0xD8,0xD8,0x29,0x9D,0xD5,0xFD,0xE8,0xD0,
        0x32,0x9B,0xD1,0x24,0xBE,0x92,0xD9,0x17,0x79,0x59,0x2B,0x91,0xCC,0xBB,0xEA,0xAF,
    };
    uint8_t std_pubkey[96]={
        0xC3,0x30,0xC9,0x17,0xEE,0x58,0x8A,0x3E,0xCD,0x02,0xAB,0x89,0x76,0xFA,0x8F,0xA0,
        0xB1,0xCB,0x33,0x5F,0x49,0x27,0x1A,0x01,0x99,0x47,0x4B,0xC1,0xF4,0x81,0xA1,0x22,
        0x2B,0xEC,0x16,0x49,0xD0,0x84,0x22,0x21,0x6A,0x76,0x07,0x39,0x3A,0xD7,0x71,0x12,
        0xB4,0xA4,0x79,0x97,0xCB,0xF4,0x5D,0xD1,0x25,0xE4,0x54,0xFA,0xA0,0x27,0x96,0xFA,
        0x86,0x9C,0x8F,0x9E,0xFA,0x5A,0xEA,0x06,0x22,0x48,0x2D,0xDD,0xC2,0xCA,0x70,0x64,
        0x57,0xC4,0xB0,0x57,0xF3,0x9E,0xD7,0xA7,0x8F,0x7B,0x7E,0x23,0x4A,0x8A,0xA3,0xB9,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0x36,0x17,0xDE,0x4A,0x96,0x26,0x2C,0x6F,0x5D,0x9E,0x98,0xBF,0x92,0x92,0xDC,0x29,
        0xF8,0xF4,0x1D,0xBD,0x28,0x9A,0x14,0x7C,0xE9,0xDA,0x31,0x13,0xB5,0xF0,0xB8,0xC0,
        0x0A,0x60,0xB1,0xCE,0x1D,0x7E,0x81,0x9D,0x7A,0x43,0x1D,0x7C,0x90,0xEA,0x0E,0x5F,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x8E,0x80,0xF1,0xFA,0x5B,0x1B,0x3C,0xED,0xB7,0xBF,0xE8,0xDF,0xFD,0x6D,0xBA,0x74,
        0xB2,0x75,0xD8,0x75,0xBC,0x6C,0xC4,0x3E,0x90,0x4E,0x50,0x5F,0x25,0x6A,0xB4,0x25,
        0x5F,0xFD,0x43,0xE9,0x4D,0x39,0xE2,0x2D,0x61,0x50,0x1E,0x70,0x0A,0x94,0x0E,0x80,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x71,0x7F,0x0E,0x05,0xA4,0xE4,0xC3,0x12,0x48,0x40,0x17,0x20,0x02,0x92,0x45,0x8B,
        0x4D,0x8A,0x27,0x8A,0x43,0x93,0x3B,0xC1,0x6F,0xB1,0xAF,0xA0,0xDA,0x95,0x4B,0xD9,
        0xA0,0x02,0xBC,0x15,0xB2,0xC6,0x1D,0xD2,0x9E,0xAF,0xE1,0x90,0xF5,0x6B,0xF1,0x7F,
    };

    //public key for the case private key is n-1
    uint8_t pubkey_n_minus_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0xC9,0xE8,0x21,0xB5,0x69,0xD9,0xD3,0x90,0xA2,0x61,0x67,0x40,0x6D,0x6D,0x23,0xD6,
        0x07,0x0B,0xE2,0x42,0xD7,0x65,0xEB,0x83,0x16,0x25,0xCE,0xEC,0x4A,0x0F,0x47,0x3E,
        0xF5,0x9F,0x4E,0x30,0xE2,0x81,0x7E,0x62,0x85,0xBC,0xE2,0x84,0x6F,0x15,0xF1,0xA0,
    };

    char *curve_name = "secp384r1";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    uint8_t      KeyType = HSM_KEY_TYPE_ECC_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_NIST_P384;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

 #if 1
    //EXPORT PLAIN TEXT
    Hsm_KeyInfoType KeyInfo = {0};
    uint8_t  KeyData[HSM_KM_KEY_PORT_MAXB];
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);                  
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   
    Crypto_DumpData(KeyData,200,"ecc",1);
#endif

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType)); 
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x\r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    
    return RetVal;
}

uint32_t secp256r1_get_key_test(uint32 req_type)
{
    //standard private key and public key
    uint8_t std_prikey[32]={
        0x58,0xC9,0x23,0x9F,0x54,0xB9,0xA0,0xA7,0x87,0x69,0x26,0x75,0x7D,0x68,0x30,0xFC,
        0xD8,0xF3,0x9C,0x5E,0xB3,0x17,0x7E,0x57,0xE5,0xCC,0x58,0x7F,0xAD,0x0E,0x83,0xD2,
    };
    uint8_t std_pubkey[64]={
        0x8F,0x82,0xEE,0x92,0x71,0x28,0xA6,0xA2,0x07,0x36,0xA3,0xC8,0x99,0xB2,0xC6,0xCB,
        0xF8,0x53,0x1F,0x6D,0x4D,0x8F,0x47,0x4C,0xA6,0x52,0x93,0x86,0xEA,0x54,0x8A,0xA6,
        0x6C,0x2F,0x37,0x89,0x4E,0x3A,0xB0,0x5D,0x17,0xBB,0x2B,0xA7,0x63,0xFF,0xB6,0x9C,
        0x8D,0x52,0x46,0x98,0xD2,0xFD,0xCA,0xC6,0x42,0xDA,0x3B,0x27,0x6F,0xBA,0x47,0xA2,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[64]={
        0x6B,0x17,0xD1,0xF2,0xE1,0x2C,0x42,0x47,0xF8,0xBC,0xE6,0xE5,0x63,0xA4,0x40,0xF2,
        0x77,0x03,0x7D,0x81,0x2D,0xEB,0x33,0xA0,0xF4,0xA1,0x39,0x45,0xD8,0x98,0xC2,0x96,
        0x4F,0xE3,0x42,0xE2,0xFE,0x1A,0x7F,0x9B,0x8E,0xE7,0xEB,0x4A,0x7C,0x0F,0x9E,0x16,
        0x2B,0xCE,0x33,0x57,0x6B,0x31,0x5E,0xCE,0xCB,0xB6,0x40,0x68,0x37,0xBF,0x51,0xF5,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[64]={
        0x7C,0xF2,0x7B,0x18,0x8D,0x03,0x4F,0x7E,0x8A,0x52,0x38,0x03,0x04,0xB5,0x1A,0xC3,
        0xC0,0x89,0x69,0xE2,0x77,0xF2,0x1B,0x35,0xA6,0x0B,0x48,0xFC,0x47,0x66,0x99,0x78,
        0x07,0x77,0x55,0x10,0xDB,0x8E,0xD0,0x40,0x29,0x3D,0x9A,0xC6,0x9F,0x74,0x30,0xDB,
        0xBA,0x7D,0xAD,0xE6,0x3C,0xE9,0x82,0x29,0x9E,0x04,0xB7,0x9D,0x22,0x78,0x73,0xD1,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[64]={
        0x7C,0xF2,0x7B,0x18,0x8D,0x03,0x4F,0x7E,0x8A,0x52,0x38,0x03,0x04,0xB5,0x1A,0xC3,
        0xC0,0x89,0x69,0xE2,0x77,0xF2,0x1B,0x35,0xA6,0x0B,0x48,0xFC,0x47,0x66,0x99,0x78,
        0xF8,0x88,0xAA,0xEE,0x24,0x71,0x2F,0xC0,0xD6,0xC2,0x65,0x39,0x60,0x8B,0xCF,0x24,
        0x45,0x82,0x52,0x1A,0xC3,0x16,0x7D,0xD6,0x61,0xFB,0x48,0x62,0xDD,0x87,0x8C,0x2E,
    };

    //public key for the case private key is n-1
    uint8_t pubkey_n_minus_1[64]={
        0x6B,0x17,0xD1,0xF2,0xE1,0x2C,0x42,0x47,0xF8,0xBC,0xE6,0xE5,0x63,0xA4,0x40,0xF2,
        0x77,0x03,0x7D,0x81,0x2D,0xEB,0x33,0xA0,0xF4,0xA1,0x39,0x45,0xD8,0x98,0xC2,0x96,
        0xB0,0x1C,0xBD,0x1C,0x01,0xE5,0x80,0x65,0x71,0x18,0x14,0xB5,0x83,0xF0,0x61,0xE9,
        0xD4,0x31,0xCC,0xA9,0x94,0xCE,0xA1,0x31,0x34,0x49,0xBF,0x97,0xC8,0x40,0xAE,0x0A,
    };

    char * curve_name = "secp256r1";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_ECC_PAIR;
    uint16_t     KeyBitLen = 256;
	uint8_t 	 CurveType = HSM_ECC_CURVE_NIST_P256;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }

    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:%d,ret=0x%x\n",__func__,__LINE__,RetVal);
        return 1;
    }
	IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

	Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x\r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    return RetVal;
}

uint32_t secp521r1_get_key_test(uint32 req_type)
{
    //standard private key and public key
    uint8_t std_prikey[66]={
        0x01,0xC1,0x39,0x28,0x91,0x6A,0x5B,0xB6,0x65,0x7C,0x72,0x96,0x31,0x3A,0x2E,0x33,
        0x7D,0xC7,0x38,0xD2,0xBD,0x24,0x1F,0xE2,0xEA,0x52,0x14,0x48,0x24,0xDA,0x86,0x5B,
        0x30,0xB2,0xE8,0xC9,0xDB,0xDF,0xC8,0x65,0x72,0x88,0x48,0xD6,0x7F,0xC2,0xBB,0x96,
        0xCD,0xC3,0x15,0x6E,0x43,0x7A,0xE9,0x87,0x9F,0xB4,0xF2,0x89,0x6E,0x68,0xBE,0x83,
        0x1E,0x88,
    };
    uint8_t std_pubkey[132]={
        0x00,0x87,0x62,0xA2,0x6C,0xEE,0x03,0x91,0xF5,0xF2,0xF3,0xE8,0xB3,0xE9,0x46,0x92,
        0x7E,0x30,0x3A,0x43,0xAC,0xCA,0x30,0xD6,0x84,0xBA,0xBB,0x18,0x6C,0x82,0x63,0x4A,
        0x0D,0x63,0x99,0xB3,0x40,0x1A,0x5A,0x7F,0xBF,0xCF,0x8C,0x46,0xBA,0x86,0x9C,0xC7,
        0x9F,0x11,0x3A,0xE8,0xAB,0x6A,0x8E,0x66,0x17,0x85,0x18,0x13,0x04,0xE9,0x55,0x96,
        0xFD,0x19,0x01,0xC2,0xDA,0x68,0x79,0x2C,0x4C,0x8C,0xE6,0x2B,0x76,0x76,0xB3,0x0F,
        0xAC,0x77,0x10,0x4A,0xA3,0x9D,0x5C,0xB8,0x5D,0x5E,0x92,0x73,0xAF,0x52,0x49,0x74,
        0x9A,0x5C,0xBF,0x4E,0x83,0x5A,0x02,0xB8,0xCA,0x7B,0xB7,0x50,0x32,0x96,0x14,0xF3,
        0x81,0xB8,0xC5,0x3D,0xE1,0xD2,0x8B,0xF6,0x10,0x72,0x50,0xA9,0x0C,0x0C,0x88,0xFA,
        0x35,0xE7,0x10,0x2E,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[132]={
        0x00,0xC6,0x85,0x8E,0x06,0xB7,0x04,0x04,0xE9,0xCD,0x9E,0x3E,0xCB,0x66,0x23,0x95,
        0xB4,0x42,0x9C,0x64,0x81,0x39,0x05,0x3F,0xB5,0x21,0xF8,0x28,0xAF,0x60,0x6B,0x4D,
        0x3D,0xBA,0xA1,0x4B,0x5E,0x77,0xEF,0xE7,0x59,0x28,0xFE,0x1D,0xC1,0x27,0xA2,0xFF,
        0xA8,0xDE,0x33,0x48,0xB3,0xC1,0x85,0x6A,0x42,0x9B,0xF9,0x7E,0x7E,0x31,0xC2,0xE5,
        0xBD,0x66,0x01,0x18,0x39,0x29,0x6A,0x78,0x9A,0x3B,0xC0,0x04,0x5C,0x8A,0x5F,0xB4,
        0x2C,0x7D,0x1B,0xD9,0x98,0xF5,0x44,0x49,0x57,0x9B,0x44,0x68,0x17,0xAF,0xBD,0x17,
        0x27,0x3E,0x66,0x2C,0x97,0xEE,0x72,0x99,0x5E,0xF4,0x26,0x40,0xC5,0x50,0xB9,0x01,
        0x3F,0xAD,0x07,0x61,0x35,0x3C,0x70,0x86,0xA2,0x72,0xC2,0x40,0x88,0xBE,0x94,0x76,
        0x9F,0xD1,0x66,0x50,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[132]={
        0x00,0x43,0x3C,0x21,0x90,0x24,0x27,0x7E,0x7E,0x68,0x2F,0xCB,0x28,0x81,0x48,0xC2,
        0x82,0x74,0x74,0x03,0x27,0x9B,0x1C,0xCC,0x06,0x35,0x2C,0x6E,0x55,0x05,0xD7,0x69,
        0xBE,0x97,0xB3,0xB2,0x04,0xDA,0x6E,0xF5,0x55,0x07,0xAA,0x10,0x4A,0x3A,0x35,0xC5,
        0xAF,0x41,0xCF,0x2F,0xA3,0x64,0xD6,0x0F,0xD9,0x67,0xF4,0x3E,0x39,0x33,0xBA,0x6D,
        0x78,0x3D,0x00,0xF4,0xBB,0x8C,0xC7,0xF8,0x6D,0xB2,0x67,0x00,0xA7,0xF3,0xEC,0xEE,
        0xEE,0xD3,0xF0,0xB5,0xC6,0xB5,0x10,0x7C,0x4D,0xA9,0x77,0x40,0xAB,0x21,0xA2,0x99,
        0x06,0xC4,0x2D,0xBB,0xB3,0xE3,0x77,0xDE,0x9F,0x25,0x1F,0x6B,0x93,0x93,0x7F,0xA9,
        0x9A,0x32,0x48,0xF4,0xEA,0xFC,0xBE,0x95,0xED,0xC0,0xF4,0xF7,0x1B,0xE3,0x56,0xD6,
        0x61,0xF4,0x1B,0x02,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[132]={
        0x00,0x43,0x3C,0x21,0x90,0x24,0x27,0x7E,0x7E,0x68,0x2F,0xCB,0x28,0x81,0x48,0xC2,
        0x82,0x74,0x74,0x03,0x27,0x9B,0x1C,0xCC,0x06,0x35,0x2C,0x6E,0x55,0x05,0xD7,0x69,
        0xBE,0x97,0xB3,0xB2,0x04,0xDA,0x6E,0xF5,0x55,0x07,0xAA,0x10,0x4A,0x3A,0x35,0xC5,
        0xAF,0x41,0xCF,0x2F,0xA3,0x64,0xD6,0x0F,0xD9,0x67,0xF4,0x3E,0x39,0x33,0xBA,0x6D,
        0x78,0x3D,0x01,0x0B,0x44,0x73,0x38,0x07,0x92,0x4D,0x98,0xFF,0x58,0x0C,0x13,0x11,
        0x11,0x2C,0x0F,0x4A,0x39,0x4A,0xEF,0x83,0xB2,0x56,0x88,0xBF,0x54,0xDE,0x5D,0x66,
        0xF9,0x3B,0xD2,0x44,0x4C,0x1C,0x88,0x21,0x60,0xDA,0xE0,0x94,0x6C,0x6C,0x80,0x56,
        0x65,0xCD,0xB7,0x0B,0x15,0x03,0x41,0x6A,0x12,0x3F,0x0B,0x08,0xE4,0x1C,0xA9,0x29,
        0x9E,0x0B,0xE4,0xFD,
    };

    //public key for the case private key is n-1
    uint8_t pubkey_n_minus_1[132]={
        0x00,0xC6,0x85,0x8E,0x06,0xB7,0x04,0x04,0xE9,0xCD,0x9E,0x3E,0xCB,0x66,0x23,0x95,
        0xB4,0x42,0x9C,0x64,0x81,0x39,0x05,0x3F,0xB5,0x21,0xF8,0x28,0xAF,0x60,0x6B,0x4D,
        0x3D,0xBA,0xA1,0x4B,0x5E,0x77,0xEF,0xE7,0x59,0x28,0xFE,0x1D,0xC1,0x27,0xA2,0xFF,
        0xA8,0xDE,0x33,0x48,0xB3,0xC1,0x85,0x6A,0x42,0x9B,0xF9,0x7E,0x7E,0x31,0xC2,0xE5,
        0xBD,0x66,0x00,0xE7,0xC6,0xD6,0x95,0x87,0x65,0xC4,0x3F,0xFB,0xA3,0x75,0xA0,0x4B,
        0xD3,0x82,0xE4,0x26,0x67,0x0A,0xBB,0xB6,0xA8,0x64,0xBB,0x97,0xE8,0x50,0x42,0xE8,
        0xD8,0xC1,0x99,0xD3,0x68,0x11,0x8D,0x66,0xA1,0x0B,0xD9,0xBF,0x3A,0xAF,0x46,0xFE,
        0xC0,0x52,0xF8,0x9E,0xCA,0xC3,0x8F,0x79,0x5D,0x8D,0x3D,0xBF,0x77,0x41,0x6B,0x89,
        0x60,0x2E,0x99,0xAF,
    };

    char * curve_name = "secp521r1";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_ECC_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_NIST_P521;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));    
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
	
    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
    //Crypto_DumpKeyData(TargetKeyId);
    
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDeletey fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x \r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    return RetVal;
}

uint32_t sm2_get_key_test(uint32 req_type)
{
    //standard private key and public key
    uint8_t prikey[32]={
        0x39,0x45,0x20,0x8F,0x7B,0x21,0x44,0xB1,0x3F,0x36,0xE3,0x8A,0xC6,0xD3,0x9F,0x95,
        0x88,0x93,0x93,0x69,0x28,0x60,0xB5,0x1A,0x42,0xFB,0x81,0xEF,0x4D,0xF7,0xC5,0xB8,
    };
    uint8_t pubkey[65]={
        0x04,0x09,0xF9,0xDF,0x31,0x1E,0x54,0x21,0xA1,0x50,0xDD,0x7D,0x16,0x1E,0x4B,0xC5,
        0xC6,0x72,0x17,0x9F,0xAD,0x18,0x33,0xFC,0x07,0x6B,0xB0,0x8F,0xF3,0x56,0xF3,0x50,
        0x20,0xCC,0xEA,0x49,0x0C,0xE2,0x67,0x75,0xA5,0x2D,0xC6,0xEA,0x71,0x8C,0xC1,0xAA,
        0x60,0x0A,0xED,0x05,0xFB,0xF3,0x5E,0x08,0x4A,0x66,0x32,0xF6,0x07,0x2D,0xA9,0xAD,
        0x13,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[65]={
        0x04,0x32,0xC4,0xAE,0x2C,0x1F,0x19,0x81,0x19,0x5F,0x99,0x04,0x46,0x6A,0x39,0xC9,
        0x94,0x8F,0xE3,0x0B,0xBF,0xF2,0x66,0x0B,0xE1,0x71,0x5A,0x45,0x89,0x33,0x4C,0x74,
        0xC7,0xBC,0x37,0x36,0xA2,0xF4,0xF6,0x77,0x9C,0x59,0xBD,0xCE,0xE3,0x6B,0x69,0x21,
        0x53,0xD0,0xA9,0x87,0x7C,0xC6,0x2A,0x47,0x40,0x02,0xDF,0x32,0xE5,0x21,0x39,0xF0,
        0xA0,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0x31,0xB7,0xE7,0xE6,0xCC,0x81,0x89,0xF6,0x68,0x53,0x5C,0xE0,0xF8,0xEA,0xF1,
        0xBD,0x6D,0xE8,0x4C,0x18,0x2F,0x6C,0x8E,0x71,0x6F,0x78,0x0D,0x3A,0x97,0x0A,0x23,
        0xC3,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0xCE,0x48,0x18,0x18,0x33,0x7E,0x76,0x09,0x97,0xAC,0xA3,0x1F,0x07,0x15,0x0E,
        0x42,0x92,0x17,0xB3,0xE6,0xD0,0x93,0x71,0x8F,0x90,0x87,0xF2,0xC5,0x68,0xF5,0xDC,
        0x3C,
    };

    char * curve_name = "sm2";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_SM2_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_SM2;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    //IMSG("\r\n -------------- SM2 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);    

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

	IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail\r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    return RetVal;
}

uint32_t x25519_get_key_corner_test(uint32 req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x2F,0xE5,0x7D,0xA3,0x47,0xCD,0x62,0x43,0x15,0x28,0xDA,0xAC,0x5F,0xBB,0x29,0x07,
        0x30,0xFF,0xF6,0x84,0xAF,0xC4,0xCF,0xC2,0xED,0x90,0x99,0x5F,0x58,0xCB,0x3B,0x74
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x84,0x7C,0x0D,0x2C,0x37,0x52,0x34,0xF3,0x65,0xE6,0x60,0x95,0x51,0x87,0xA3,0x73,
        0x5A,0x0F,0x76,0x13,0xD1,0x60,0x9D,0x3A,0x6A,0x4D,0x8C,0x53,0xAE,0xAA,0x5A,0x22
    };

    char * curve_name = "x25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_X25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    //IMSG("\r\n -------------- x25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);     

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));    
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
	
    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x\r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    return RetVal;
}
uint32_t ed25519_get_key_corner_test(uint32 req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x3B,0x6A,0x27,0xBC,0xCE,0xB6,0xA4,0x2D,0x62,0xA3,0xA8,0xD0,0x2A,0x6F,0x0D,0x73,
        0x65,0x32,0x15,0x77,0x1D,0xE2,0x43,0xA6,0x3A,0xC0,0x48,0xA1,0x8B,0x59,0xDA,0x29
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x76,0xA1,0x59,0x20,0x44,0xA6,0xE4,0xF5,0x11,0x26,0x5B,0xCA,0x73,0xA6,0x04,0xD9,
        0x0B,0x05,0x29,0xD1,0xDF,0x60,0x2B,0xE3,0x0A,0x19,0xA9,0x25,0x76,0x60,0xD1,0xF5
    };

    char * curve_name = "ed25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_ED25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    //IMSG("\r\n -------------- ed25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);     
    
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
    
    IMSG("%s:%d,ret=0x%x;keyid=%d \r\n",__func__,__LINE__,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x \r\n",__func__,RetVal);
    }

    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    return RetVal;
}

uint32_t rsa_get_crt_key_traversal_test(uint32 req_type,uint16_t KeyBitLen)
{
    uint32_t e[128]={0};
    //uint32_t d[128];
    uint32_t n[128];
    uint32_t p[64];
    uint32_t q[64];
    uint32_t dp[64];
    uint32_t dq[64];
    uint32_t u[64];
    uint32_t in[128];
    uint32_t out[128];
    uint32_t out2[128];
    uint32_t eBitLen=17;
    uint32_t eWordLen;
    uint32_t nWordLen;
    uint32_t pWordLen;

    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_RSA_PAIR;
	uint8_t 	 CurveType = 0;
	Hsm_SymModeType Modes = 0;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_KeyInfoType KeyInfo;
    uint8_t  KeyData[HSM_KM_KEY_PORT_MAXB];
    //IMSG("\r\n -------------- rsa get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId); 

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
#if 0
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = HSM_KEY_TYPE_RSA_PAIR;
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,TargetKeyId, 
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey fail\n");
        return 1;
    }

#endif
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
    
    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyDelete(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("%s:Crypto_Hsm_GetKeyInfo fail:0x%x\r\n",__func__,RetVal);
    }

#if 0 
    pWordLen=CRYPTO_GET_WORD_LEN(KeyBitLen/2);
    Crypto_PrintBNBufU32(in, nWordLen, "in");
    Crypto_PrintBNBufU32(out, nWordLen, "out");
    Crypto_PrintBNBufU32(out2, nWordLen, "out2");
    Crypto_PrintBNBufU32(e, eWordLen, "e");
    Crypto_PrintBNBufU32(p, pWordLen, "p");
    Crypto_PrintBNBufU32(q, pWordLen, "q");
    Crypto_PrintBNBufU32(dp, pWordLen, "dp");
    Crypto_PrintBNBufU32(dq, pWordLen, "dq");
    Crypto_PrintBNBufU32(u, pWordLen, "u");
    Crypto_PrintBNBufU32(n, nWordLen, "n");
#endif
    return 0;
}

uint32_t Hsm_KmCommonTest(uint32 req_type)
{
	uint32_t RetVal = HSM_SUCCESS;

    RetVal = sym_get_key_test(req_type, HSM_KEY_TYPE_AES,128);
	IMSG("#######%s:%d:sym_get_key_test_aes_128=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = sym_get_key_test(req_type, HSM_KEY_TYPE_AES,192);
	IMSG("#######%s:%d:sym_get_key_test_aes_192=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = sym_get_key_test(req_type, HSM_KEY_TYPE_AES,256);
	IMSG("#######%s:%d:sym_get_key_test_aes_256=0x%x\r\n",__func__,__LINE__,RetVal);

	RetVal = sym_get_key_test(req_type, HSM_KEY_TYPE_SM4,128);
	IMSG("#######%s:%d:sym_get_key_test_sm4_128=0x%x\r\n",__func__,__LINE__,RetVal);
#if 1
	RetVal = secp256r1_get_key_test(req_type);
	IMSG("#######%s:%d:secp256r1_get_key_test=0x%x\r\n",__func__,__LINE__,RetVal);
	
    RetVal = secp384r1_get_key_test(req_type);
	IMSG("#######%s:%d:secp384r1_get_key_test=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = secp521r1_get_key_test(req_type);
	IMSG("#######%s:%d:secp521r1_get_key_test=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = sm2_get_key_test(req_type);
	IMSG("#######%s:%d:sm2_get_key_test=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = x25519_get_key_corner_test(req_type);
	IMSG("#######%s:%d:x25519_get_key_corner_test=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = ed25519_get_key_corner_test(req_type);
	IMSG("#######%s:%d:ed25519_get_key_corner_test=0x%x\r\n",__func__,__LINE__,RetVal);

    RetVal = rsa_get_crt_key_traversal_test(req_type,4096);
	IMSG("#######%s:%d:rsa_get_crt_key_traversal_test4096=0x%x\r\n",__func__,__LINE__,RetVal);
    
    RetVal = rsa_get_crt_key_traversal_test(req_type,3072);

	IMSG("#######%s:%d:rsa_get_crt_key_traversal_test3072=0x%x\r\n",__func__,__LINE__,RetVal);
    
    RetVal = rsa_get_crt_key_traversal_test(req_type,2048);
	IMSG("#######%s:%d:rsa_get_crt_key_traversal_test2048=0x%x\r\n",__func__,__LINE__,RetVal);
#endif
    return RetVal;
}

uint32_t secp384r1_port_key_test(uint32_t req_type)
{
    //standard private key and public key
    uint8_t std_prikey[48]={
        0xDE,0x81,0x20,0x32,0x34,0xC0,0xC8,0xE0,0x10,0x11,0xE9,0xAE,0x1F,0xD8,0x75,0x29,
        0x96,0xA8,0xD4,0x71,0x4F,0xA6,0x11,0x7A,0xD8,0xD8,0x29,0x9D,0xD5,0xFD,0xE8,0xD0,
        0x32,0x9B,0xD1,0x24,0xBE,0x92,0xD9,0x17,0x79,0x59,0x2B,0x91,0xCC,0xBB,0xEA,0xAF,
    };
    uint8_t std_pubkey[96]={
        0xC3,0x30,0xC9,0x17,0xEE,0x58,0x8A,0x3E,0xCD,0x02,0xAB,0x89,0x76,0xFA,0x8F,0xA0,
        0xB1,0xCB,0x33,0x5F,0x49,0x27,0x1A,0x01,0x99,0x47,0x4B,0xC1,0xF4,0x81,0xA1,0x22,
        0x2B,0xEC,0x16,0x49,0xD0,0x84,0x22,0x21,0x6A,0x76,0x07,0x39,0x3A,0xD7,0x71,0x12,
        0xB4,0xA4,0x79,0x97,0xCB,0xF4,0x5D,0xD1,0x25,0xE4,0x54,0xFA,0xA0,0x27,0x96,0xFA,
        0x86,0x9C,0x8F,0x9E,0xFA,0x5A,0xEA,0x06,0x22,0x48,0x2D,0xDD,0xC2,0xCA,0x70,0x64,
        0x57,0xC4,0xB0,0x57,0xF3,0x9E,0xD7,0xA7,0x8F,0x7B,0x7E,0x23,0x4A,0x8A,0xA3,0xB9,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0x36,0x17,0xDE,0x4A,0x96,0x26,0x2C,0x6F,0x5D,0x9E,0x98,0xBF,0x92,0x92,0xDC,0x29,
        0xF8,0xF4,0x1D,0xBD,0x28,0x9A,0x14,0x7C,0xE9,0xDA,0x31,0x13,0xB5,0xF0,0xB8,0xC0,
        0x0A,0x60,0xB1,0xCE,0x1D,0x7E,0x81,0x9D,0x7A,0x43,0x1D,0x7C,0x90,0xEA,0x0E,0x5F,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x8E,0x80,0xF1,0xFA,0x5B,0x1B,0x3C,0xED,0xB7,0xBF,0xE8,0xDF,0xFD,0x6D,0xBA,0x74,
        0xB2,0x75,0xD8,0x75,0xBC,0x6C,0xC4,0x3E,0x90,0x4E,0x50,0x5F,0x25,0x6A,0xB4,0x25,
        0x5F,0xFD,0x43,0xE9,0x4D,0x39,0xE2,0x2D,0x61,0x50,0x1E,0x70,0x0A,0x94,0x0E,0x80,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x71,0x7F,0x0E,0x05,0xA4,0xE4,0xC3,0x12,0x48,0x40,0x17,0x20,0x02,0x92,0x45,0x8B,
        0x4D,0x8A,0x27,0x8A,0x43,0x93,0x3B,0xC1,0x6F,0xB1,0xAF,0xA0,0xDA,0x95,0x4B,0xD9,
        0xA0,0x02,0xBC,0x15,0xB2,0xC6,0x1D,0xD2,0x9E,0xAF,0xE1,0x90,0xF5,0x6B,0xF1,0x7F,
    };

    //public key for the case private key is n-1
    uint8_t pubkey_n_minus_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0xC9,0xE8,0x21,0xB5,0x69,0xD9,0xD3,0x90,0xA2,0x61,0x67,0x40,0x6D,0x6D,0x23,0xD6,
        0x07,0x0B,0xE2,0x42,0xD7,0x65,0xEB,0x83,0x16,0x25,0xCE,0xEC,0x4A,0x0F,0x47,0x3E,
        0xF5,0x9F,0x4E,0x30,0xE2,0x81,0x7E,0x62,0x85,0xBC,0xE2,0x84,0x6F,0x15,0xF1,0xA0,
    };

    char *curve_name = "secp384r1";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    uint8_t      KeyType = HSM_KEY_TYPE_ECC_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_NIST_P384;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
		return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
		return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d\r\n",RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

 #if 1
    //EXPORT PLAIN TEXT
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pub fail\n",RetVal);

		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_generatekeypub=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,200,"ecc_pub",1);
#endif
 #if 1
    //EXPORT PLAIN TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pair fail\n",RetVal);

		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,200,"ecc_pair",1);
#endif
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, HSM_ECC_CURVE_NIST_P384, &KeyDataLen);
	IMSG("Crypto_GetEccKey=0x%x\r\n",RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"ecc",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = HSM_KEY_TYPE_ECC_PAIR;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = HSM_ECC_CURVE_NIST_P384;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    IMSG("%s:%d,Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");

		return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");

		return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pub fail\n",RetVal);

		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_importkeypub=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    
   
    Crypto_DumpData(KeyData,200,"ecc_pub",1);
#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pair fail\n",RetVal);

		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_importkeypair=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    
   
    Crypto_DumpData(KeyData,200,"ecc_pair",1);
#endif
    return RetVal;
}
uint32_t ecdsa_port_key_test(uint32 req_type,uint8 KeyType,uint8 CurveType)
{
    uint32 RetVal;
    uint32 TargetKeyId;
    uint16_t     KeyBitLen = 0;
    uint16_t     pubSizew = 0;
    uint16_t     priSizew = 0;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    Hsm_KeyInfoType KeyInfo = {0};
	uint32 KeyDataLen = 0;
    uint8  KeyData[HSM_KM_ECC_DATA_MAX];
    uint8  KeyOutData[HSM_KM_ECC_DATA_MAX];
    RetVal = Crypto_Hsm_GetEccKeySize(CurveType, &pubSizew, &priSizew, &KeyBitLen);
    if (RetVal)
    {
        return RetVal;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    IMSG("#####%s:%d,Crypto_Hsm_KeyGenerate(%d)=0x%x,keyid=%d \r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgSrvType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_GetKeyInfo(%d)=0x%x;dump_generatekeyid=%d\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

 #if 1
    //EXPORT PLAIN TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgSrvType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyData,BYTE_ALIGN((pubSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey(%d) ecc pub fail(0x%x)\n",__func__,__LINE__,TargetKeyId,RetVal);
        return 1;
    }
    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypub=%d(len=%d);pub=%d;success\r\n",
            __func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,BYTE_ALIGN((pubSizew*4),16));                 

    Crypto_DumpData(KeyData,(pubSizew*4),"ecc_pub",1);
#endif

#if 1
    //EXPORT PLAIN&PRIVATE TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgSrvType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyData,BYTE_ALIGN((pubSizew*4+priSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey(%d) ecc_pair fail(0x%x)\n",__func__,__LINE__,TargetKeyId,RetVal);
        //return 1;
    }
    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypair=%d(len=%d);pub=%d;eccpair success\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,BYTE_ALIGN((pubSizew*4),16));                 

    Crypto_DumpData(KeyData,(pubSizew*4+priSizew*4),"ecc_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey:len=0x%x for import\r\n",__func__,__LINE__,KeyDataLen);
	Crypto_DumpData(KeyData,(pubSizew*4),"ecc_pub",1);
	Crypto_DumpData(&KeyData[(pubSizew*4)],(priSizew*4),"ecc_pri",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
	RetVal = cache_operation(TEE_CACHEFLUSH, KeyData, KeyDataLen);
    if(RetVal) {
        IMSG("cache_operation clean fail(0x%x)",RetVal);
        return 1;
    }
	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }

	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    //IMSG("#####%s:%d,Crypto_Hsm_ImportKey(%d)=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    Crypto_MemSet(KeyOutData, 0, HSM_KM_ECC_DATA_MAX);
    
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyOutData,BYTE_ALIGN((pubSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_importkeypub=%d(len=%d)\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    

    RetVal = Crypto_MemCmp(KeyOutData,KeyData,(pubSizew*4));
    if(RetVal)
    {
        Crypto_DumpData(KeyOutData,(pubSizew*4),"ecc_pub",1);
        IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d fail\r\n",__func__,__LINE__,CurveType,RetVal);
        return RetVal;
    }
    IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d ecc_pub success\r\n",__func__,__LINE__,CurveType,RetVal);

#endif
#if 1
    //EXPORT pub&pri TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    Crypto_MemSet(KeyOutData, 0, HSM_KM_ECC_DATA_MAX);
    
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyOutData,BYTE_ALIGN((pubSizew*4+priSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_importkeypair=%d(len=%d)\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    

    RetVal = Crypto_MemCmp(KeyOutData,KeyData,(pubSizew*4+priSizew*4));
    if(RetVal)
    {
        Crypto_DumpData(KeyOutData,(pubSizew*4+priSizew*4),"ecc_pair",1);
        IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d fail\r\n",__func__,__LINE__,CurveType,RetVal);
        return RetVal;
    }
    Crypto_DumpData(KeyOutData,(pubSizew*4+priSizew*4),"ecc_pair",1);
    IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d ecc_pair success\r\n",__func__,__LINE__,CurveType,RetVal);
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#endif
    return RetVal;
}

uint32_t rsa_port_crt_key_traversal_test(uint32_t req_type,uint16_t KeyBitLen)
{
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_RSA_PAIR;
	uint8_t 	 CurveType = 0;
	Hsm_SymModeType Modes = 0;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_KeyInfoType KeyInfo={0};
    uint8_t  KeyData[HSM_KM_KEY_PORT_MAXB];
    uint16 nSizew;
    uint16 eSizew;
    uint16 eltSizew;

    RetVal = Crypto_Hsm_GetRsaKeySize(KeyBitLen, &nSizew, &eSizew, &eltSizew);
    if (RetVal)
    {
        return RetVal;
    }
    nSizew = (nSizew<<2);
    eSizew = (eSizew<<2);
    eltSizew = (eltSizew<<2);

    IMSG("\r\n -------------- rsa(%d) get key test -------------- \n",KeyBitLen);
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId); 
    
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
#if HSM_KM_TEST_LOG    
    IMSG("%s:%d,ret=0x%x;keyid=%d;%d-%d\r\n",__func__,__LINE__,
			RetVal,TargetKeyId,HSM_KM_RSA_DATA_MAX,HSM_KM_KEY_PORT_MAXB);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
#endif
#if 1
    //EXPORT PLAIN TEXT
	uint32_t KeyDataLen = 0;
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypub=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  
   
    Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX,"rsa_pub",4);
#endif
#endif
#if 1
    //EXPORT priv&Pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  

    Crypto_DumpData(KeyData,(nSizew>>2),"rsa_n",4);
    Crypto_DumpData(&KeyData[nSizew], (eSizew>>2),"rsa_e",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew], (eltSizew>>2),"rsa_p",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew], (eltSizew>>2),"rsa_q",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 2], (eltSizew>>2),"rsa_dp",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 3], (eltSizew>>2),"rsa_dq",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 4], (eltSizew>>2),"rsa_qinv",4);
#endif
    //Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX*4,"rsa_pub",4);
#endif
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetRsaKey(KeyData, KeyBitLen, &KeyDataLen);
#if HSM_KM_TEST_LOG
	IMSG("\r\n%s:%d:Crypto_GetRsaKey(%d)=0x%x\r\n",__func__,__LINE__,KeyBitLen,RetVal);
	Crypto_DumpData(KeyData,(KeyDataLen>>2),"rsa",4);
#endif
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = KeyBitLen;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;

	KeyInfo.KeyProps.m.CurveType = 0;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    IMSG("%s:%d,Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
#endif
#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_importkeypub=%d(len=%d)\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX,"rsa_pub",4);
#endif
#endif
#if 1
    //EXPORT Priv&Pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_importkeypair=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    //Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX*4,"rsa_pub",4);
    Crypto_DumpData(KeyData,(nSizew>>2),"rsa_n",4);
    Crypto_DumpData(&KeyData[nSizew], (eSizew>>2),"rsa_e",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew], (eltSizew>>2),"rsa_p",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew], (eltSizew>>2),"rsa_q",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 2], (eltSizew>>2),"rsa_dp",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 3], (eltSizew>>2),"rsa_dq",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 4], (eltSizew>>2),"rsa_qinv",4);
#endif
#endif
    return 0;
}

uint32_t sym_port_key_test(uint32 req_type,uint8_t KeyType,uint16_t KeyBitLen)
{
    char *curve_name = "sym";
    uint32_t RetVal = 0;
    uint32_t TargetKeyId;
	uint8_t  CurveType = 0;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    Hsm_KeyInfoType KeyInfo = {0};
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail(0x%x)",RetVal);
        return 1;
    }

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
	IMSG("Crypto_Hsm_KeyGenerate=0x%x,keyid=%d\n",RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail(0x%x)",RetVal);
        return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d;%d-%d\r\n",
			RetVal,TargetKeyId,HSM_KM_SYM_PORT_MAXB,HSM_KM_ECC_DATA_MAX);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey sym fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatesym=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,200,"sym",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));
#if 0
#else //error
	Crypto_GetSymKey(KeyData, KeyBitLen, &KeyDataLen);
//#else //ok
	KeyDataLen=(KeyBitLen>>3);
	IMSG("Crypto_GetSymKey=0x%x;keylen=%d;\n",RetVal,KeyDataLen);
	Crypto_DumpData(KeyData,KeyDataLen,"sym",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = KeyBitLen;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = 0;

	RetVal = cache_operation(TEE_CACHEFLUSH, KeyData, 256);
    if(RetVal) {
        IMSG("cache_operation clean fail(0x%x)",RetVal);
        return 1;
    }

    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
#endif	

	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    //RetVal = cache_operation(TEE_CACHEINVALIDATE, KeyData, 256);
    if(RetVal) {
        IMSG("cache_operation clean fail(0x%x)",RetVal);
        return 1;
    }	
	IMSG("Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d(0x%x)\r\n",RetVal,TargetKeyId,KeyData);

	if(RetVal) {
        IMSG("Import key fail(0x%x)",RetVal);
        return 1;
    }
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
	while(0){ //ok
		IMSG("Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d(0x%x)\r\n",RetVal,TargetKeyId,KeyData);
		mdelay(1000);
	}
    return RetVal;
}

uint32_t sm2_port_key_test(uint32_t req_type)
{
    //standard private key and public key
    uint8_t prikey[32]={
        0x39,0x45,0x20,0x8F,0x7B,0x21,0x44,0xB1,0x3F,0x36,0xE3,0x8A,0xC6,0xD3,0x9F,0x95,
        0x88,0x93,0x93,0x69,0x28,0x60,0xB5,0x1A,0x42,0xFB,0x81,0xEF,0x4D,0xF7,0xC5,0xB8,
    };
    uint8_t pubkey[65]={
        0x04,0x09,0xF9,0xDF,0x31,0x1E,0x54,0x21,0xA1,0x50,0xDD,0x7D,0x16,0x1E,0x4B,0xC5,
        0xC6,0x72,0x17,0x9F,0xAD,0x18,0x33,0xFC,0x07,0x6B,0xB0,0x8F,0xF3,0x56,0xF3,0x50,
        0x20,0xCC,0xEA,0x49,0x0C,0xE2,0x67,0x75,0xA5,0x2D,0xC6,0xEA,0x71,0x8C,0xC1,0xAA,
        0x60,0x0A,0xED,0x05,0xFB,0xF3,0x5E,0x08,0x4A,0x66,0x32,0xF6,0x07,0x2D,0xA9,0xAD,
        0x13,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[65]={
        0x04,0x32,0xC4,0xAE,0x2C,0x1F,0x19,0x81,0x19,0x5F,0x99,0x04,0x46,0x6A,0x39,0xC9,
        0x94,0x8F,0xE3,0x0B,0xBF,0xF2,0x66,0x0B,0xE1,0x71,0x5A,0x45,0x89,0x33,0x4C,0x74,
        0xC7,0xBC,0x37,0x36,0xA2,0xF4,0xF6,0x77,0x9C,0x59,0xBD,0xCE,0xE3,0x6B,0x69,0x21,
        0x53,0xD0,0xA9,0x87,0x7C,0xC6,0x2A,0x47,0x40,0x02,0xDF,0x32,0xE5,0x21,0x39,0xF0,
        0xA0,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0x31,0xB7,0xE7,0xE6,0xCC,0x81,0x89,0xF6,0x68,0x53,0x5C,0xE0,0xF8,0xEA,0xF1,
        0xBD,0x6D,0xE8,0x4C,0x18,0x2F,0x6C,0x8E,0x71,0x6F,0x78,0x0D,0x3A,0x97,0x0A,0x23,
        0xC3,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0xCE,0x48,0x18,0x18,0x33,0x7E,0x76,0x09,0x97,0xAC,0xA3,0x1F,0x07,0x15,0x0E,
        0x42,0x92,0x17,0xB3,0xE6,0xD0,0x93,0x71,0x8F,0x90,0x87,0xF2,0xC5,0x68,0xF5,0xDC,
        0x3C,
    };

    char * curve_name = "sm2";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_SM2_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_SM2;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    //IMSG("\r\n -------------- SM2 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);        
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

	IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT pub TEXT
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekey=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,200,"sm2_pub",1);
#endif
#if 1
    //EXPORT pub&priv TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,200,"sm2_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"sm2",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    IMSG("%s:%d,Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypub=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                   
   
    Crypto_DumpData(KeyData,200,"sm2_pub",1);
#endif
#if 1
    //EXPORT pub&priv TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypair=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                   
   
    Crypto_DumpData(KeyData,200,"sm2_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}

uint32_t x25519_port_key_corner_test(uint32_t req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x2F,0xE5,0x7D,0xA3,0x47,0xCD,0x62,0x43,0x15,0x28,0xDA,0xAC,0x5F,0xBB,0x29,0x07,
        0x30,0xFF,0xF6,0x84,0xAF,0xC4,0xCF,0xC2,0xED,0x90,0x99,0x5F,0x58,0xCB,0x3B,0x74
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x84,0x7C,0x0D,0x2C,0x37,0x52,0x34,0xF3,0x65,0xE6,0x60,0x95,0x51,0x87,0xA3,0x73,
        0x5A,0x0F,0x76,0x13,0xD1,0x60,0x9D,0x3A,0x6A,0x4D,0x8C,0x53,0xAE,0xAA,0x5A,0x22
    };

    char * curve_name = "x25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_X25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    //IMSG("\r\n -------------- x25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId); 
    
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));    
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
	
    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT PLAIN TEXT
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
     if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypub=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);               
   
    Crypto_DumpData(KeyData,200,"x25519_pub",1);
#endif
#if 1
    //EXPORT PLAIN TEXT

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);               
   
    Crypto_DumpData(KeyData,200,"x25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"x25519",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    IMSG("%s:%d,Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
     if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypub=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  
   
    Crypto_DumpData(KeyData,200,"x25519_pub",1);
#endif
#if 1
    //EXPORT priv&pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  
   
    Crypto_DumpData(KeyData,200,"x25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}
uint32_t ed25519_port_key_corner_test(uint32_t req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x3B,0x6A,0x27,0xBC,0xCE,0xB6,0xA4,0x2D,0x62,0xA3,0xA8,0xD0,0x2A,0x6F,0x0D,0x73,
        0x65,0x32,0x15,0x77,0x1D,0xE2,0x43,0xA6,0x3A,0xC0,0x48,0xA1,0x8B,0x59,0xDA,0x29
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x76,0xA1,0x59,0x20,0x44,0xA6,0xE4,0xF5,0x11,0x26,0x5B,0xCA,0x73,0xA6,0x04,0xD9,
        0x0B,0x05,0x29,0xD1,0xDF,0x60,0x2B,0xE3,0x0A,0x19,0xA9,0x25,0x76,0x60,0xD1,0xF5
    };

    char * curve_name = "ed25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_ED25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK;
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;

    //IMSG("\r\n -------------- ed25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);     

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
    
    IMSG("%s:%d,ret=0x%x;keyid=%d \r\n",__func__,__LINE__,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT PLAIN TEXT
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKeypub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypub=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,200,"ed25519_pub",1);
#endif
#if 1
    //EXPORT priv_pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
     if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,200,"ed25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"ed25519",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = HSM_KF_USAGE_MASK;
	KeyInfo.KeyProps.KeyUsage = HSM_KEY_USAGE_GENERAL;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_ImportKey(req_type, &RecvMsg,
                        HSM_KF_PORT_PLAIN,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
	TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ImportKeyReq.KeyId;
    IMSG("%s:%d,Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypub=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   
    Crypto_DumpData(KeyData,200,"ed25519_pub",1);
#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypair=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   
    Crypto_DumpData(KeyData,200,"ed25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}

uint32_t Crypto_KekGenerateTest(uint32 req_type)
{
    uint32 i,RetVal;
    uint32 TargetKeyId;
    uint8  KeyData[HSM_MAX_KEKDF_SIZE];
	uint32 KeyDataLen[2];
    uint16 Iters[2];
    Hsm_KeyType  KeyType=HSM_KEY_TYPE_AES;
    Hsm_KeyPropertyType KeyProps;
    Hsm_MsgEntryType RecvMsg = {0};
    //HSM:memset(KeyData,0x52,16);
    uint8 stdkek16[16] = {0x54, 0x1e, 0x68, 0x49, 0x90, 0x3b, 0x2f, 0xc9, 0x1a, 0x42, 0x5a, 0xfa, 0xa1, 0x75, 0x6a, 0xec};    
    uint8 stdkek32[32] ={0x1d, 0x78, 0x1a, 0x65, 0xdc, 0x38, 0xf2, 0xc1, 0xfd, 0xa4, 0x10, 0x9a, 0xb7, 0x21, 0x80, 0x17,
                           0xb6, 0x40, 0x94, 0x70, 0x9c, 0x45, 0x37, 0x6b, 0x07, 0x1c, 0xd4, 0xc6, 0xfe, 0xff, 0xfa, 0x33
                           };
    uint8 *std_kek[2]; 

    KeyDataLen[0] = 16;
    KeyDataLen[1] = HSM_MAX_KEKDF_SIZE;
    
    Iters[0] = 3;
    Iters[1] = 6;

    std_kek[0] = stdkek16;
    std_kek[1] = stdkek32;

    for(i = 0; i < 2; i++)
    {
        Crypto_MemSet(KeyData, 0, HSM_MAX_KEKDF_SIZE);
        RetVal = Crypto_Hsm_KekGenerate(req_type, &RecvMsg, &TargetKeyId, KeyType,
                                    KeyData, KeyDataLen[i], Iters[i]);
        if(RetVal)
        {
            IMSG("#######%s:%d:Crypto_Hsm_KekGenerate=0x%x fail\r\n", __func__, __LINE__, RetVal);
            return 1;
        }

        Crypto_MemSet(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps, 0, sizeof(Hsm_KeyPropertyType));
        RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg,TargetKeyId);
        if(RetVal) {
            IMSG("%s:%d:Crypto_Hsm_GetKeyInfo fail\n",__func__,__LINE__);
            return 1;
        }
        RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
        if(RetVal) {
            IMSG("Crypto_Hsm_KeyDelete fail\n");
            return 1;
        }
        //RetVal = Crypto_MemCmp(KeyData,std_kek[i],KeyDataLen[i]);
        if(RetVal){
            IMSG("#####%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_kekid=%d;fail\r\n",
                    __func__,__LINE__,RetVal,TargetKeyId);
            IMSG("%s:%d:Iters[%d]=%d;keybytes=%d;kekid=%d;fail\r\n",__func__,__LINE__,i,Iters[i],KeyDataLen[i],TargetKeyId);
            Crypto_DumpData(KeyData, KeyDataLen[i],"kek",1);
            continue;
        }
        //Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
        IMSG("%s:%d:Iters[%d]=%d;keybytes=%d;kekid=%d test success\r\n",__func__,__LINE__,i,Iters[i],KeyDataLen[i],TargetKeyId);
    }

    return RetVal;
}
uint32_t secp384r1_update_key_test(uint32_t req_type)
{
    //standard private key and public key
    uint8_t std_prikey[48]={
        0xDE,0x81,0x20,0x32,0x34,0xC0,0xC8,0xE0,0x10,0x11,0xE9,0xAE,0x1F,0xD8,0x75,0x29,
        0x96,0xA8,0xD4,0x71,0x4F,0xA6,0x11,0x7A,0xD8,0xD8,0x29,0x9D,0xD5,0xFD,0xE8,0xD0,
        0x32,0x9B,0xD1,0x24,0xBE,0x92,0xD9,0x17,0x79,0x59,0x2B,0x91,0xCC,0xBB,0xEA,0xAF,
    };
    uint8_t std_pubkey[96]={
        0xC3,0x30,0xC9,0x17,0xEE,0x58,0x8A,0x3E,0xCD,0x02,0xAB,0x89,0x76,0xFA,0x8F,0xA0,
        0xB1,0xCB,0x33,0x5F,0x49,0x27,0x1A,0x01,0x99,0x47,0x4B,0xC1,0xF4,0x81,0xA1,0x22,
        0x2B,0xEC,0x16,0x49,0xD0,0x84,0x22,0x21,0x6A,0x76,0x07,0x39,0x3A,0xD7,0x71,0x12,
        0xB4,0xA4,0x79,0x97,0xCB,0xF4,0x5D,0xD1,0x25,0xE4,0x54,0xFA,0xA0,0x27,0x96,0xFA,
        0x86,0x9C,0x8F,0x9E,0xFA,0x5A,0xEA,0x06,0x22,0x48,0x2D,0xDD,0xC2,0xCA,0x70,0x64,
        0x57,0xC4,0xB0,0x57,0xF3,0x9E,0xD7,0xA7,0x8F,0x7B,0x7E,0x23,0x4A,0x8A,0xA3,0xB9,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0x36,0x17,0xDE,0x4A,0x96,0x26,0x2C,0x6F,0x5D,0x9E,0x98,0xBF,0x92,0x92,0xDC,0x29,
        0xF8,0xF4,0x1D,0xBD,0x28,0x9A,0x14,0x7C,0xE9,0xDA,0x31,0x13,0xB5,0xF0,0xB8,0xC0,
        0x0A,0x60,0xB1,0xCE,0x1D,0x7E,0x81,0x9D,0x7A,0x43,0x1D,0x7C,0x90,0xEA,0x0E,0x5F,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x8E,0x80,0xF1,0xFA,0x5B,0x1B,0x3C,0xED,0xB7,0xBF,0xE8,0xDF,0xFD,0x6D,0xBA,0x74,
        0xB2,0x75,0xD8,0x75,0xBC,0x6C,0xC4,0x3E,0x90,0x4E,0x50,0x5F,0x25,0x6A,0xB4,0x25,
        0x5F,0xFD,0x43,0xE9,0x4D,0x39,0xE2,0x2D,0x61,0x50,0x1E,0x70,0x0A,0x94,0x0E,0x80,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[96]={
        0x08,0xD9,0x99,0x05,0x7B,0xA3,0xD2,0xD9,0x69,0x26,0x00,0x45,0xC5,0x5B,0x97,0xF0,
        0x89,0x02,0x59,0x59,0xA6,0xF4,0x34,0xD6,0x51,0xD2,0x07,0xD1,0x9F,0xB9,0x6E,0x9E,
        0x4F,0xE0,0xE8,0x6E,0xBE,0x0E,0x64,0xF8,0x5B,0x96,0xA9,0xC7,0x52,0x95,0xDF,0x61,
        0x71,0x7F,0x0E,0x05,0xA4,0xE4,0xC3,0x12,0x48,0x40,0x17,0x20,0x02,0x92,0x45,0x8B,
        0x4D,0x8A,0x27,0x8A,0x43,0x93,0x3B,0xC1,0x6F,0xB1,0xAF,0xA0,0xDA,0x95,0x4B,0xD9,
        0xA0,0x02,0xBC,0x15,0xB2,0xC6,0x1D,0xD2,0x9E,0xAF,0xE1,0x90,0xF5,0x6B,0xF1,0x7F,
    };

    //public key for the case private key is n-1
    uint8_t pubkey_n_minus_1[96]={
        0xAA,0x87,0xCA,0x22,0xBE,0x8B,0x05,0x37,0x8E,0xB1,0xC7,0x1E,0xF3,0x20,0xAD,0x74,
        0x6E,0x1D,0x3B,0x62,0x8B,0xA7,0x9B,0x98,0x59,0xF7,0x41,0xE0,0x82,0x54,0x2A,0x38,
        0x55,0x02,0xF2,0x5D,0xBF,0x55,0x29,0x6C,0x3A,0x54,0x5E,0x38,0x72,0x76,0x0A,0xB7,
        0xC9,0xE8,0x21,0xB5,0x69,0xD9,0xD3,0x90,0xA2,0x61,0x67,0x40,0x6D,0x6D,0x23,0xD6,
        0x07,0x0B,0xE2,0x42,0xD7,0x65,0xEB,0x83,0x16,0x25,0xCE,0xEC,0x4A,0x0F,0x47,0x3E,
        0xF5,0x9F,0x4E,0x30,0xE2,0x81,0x7E,0x62,0x85,0xBC,0xE2,0x84,0x6F,0x15,0xF1,0xA0,
    };

    char *curve_name = "secp384r1";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    uint8_t      KeyType = HSM_KEY_TYPE_ECC_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_NIST_P384;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
		return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
		return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d\r\n",RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT PLAIN TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pair fail\n",RetVal);

		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"ecc_pair",1);
#endif
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, HSM_ECC_CURVE_NIST_P384, &KeyDataLen);
	IMSG("Crypto_GetEccKey=0x%x\r\n",RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"ecc",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = HSM_KEY_TYPE_ECC_PAIR;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = HSM_ECC_CURVE_NIST_P384;
    RetVal = Crypto_Hsm_UpdateKey(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    IMSG("%s:%d,Crypto_Hsm_UpdateKey=0x%x;dump_keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");

		return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");

		return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_ExportKey pair fail\n",RetVal);
		return 1;
    }
    IMSG("Crypto_Hsm_ExportKey=0x%x;export_updatekeypair=%d(len=%d) success\r\n",RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"ecc_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}
uint32_t ecdsa_update_key_test(uint32 req_type,uint8 KeyType,uint8 CurveType)
{
    uint32 RetVal;
    uint32 TargetKeyId;
    uint16_t     KeyBitLen = 0;
    uint16_t     pubSizew = 0;
    uint16_t     priSizew = 0;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    Hsm_KeyInfoType KeyInfo = {0};
	uint32 KeyDataLen = 0;
    uint8  KeyData[HSM_KM_ECC_DATA_MAX];
    uint8  KeyOutData[HSM_KM_ECC_DATA_MAX];

    RetVal = Crypto_Hsm_GetEccKeySize(CurveType, &pubSizew, &priSizew, &KeyBitLen);
    if (RetVal)
    {
        return RetVal;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    IMSG("#####%s:%d,Crypto_Hsm_KeyGenerate(%d)=0x%x,keyid=%d \r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgSrvType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_GetKeyInfo(%d)=0x%x;dump_generatekeyid=%d\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT PLAIN&PRIVATE TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgSrvType));
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyData,BYTE_ALIGN((pubSizew*4+priSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey(%d) ecc_pair fail(0x%x)\n",__func__,__LINE__,TargetKeyId,RetVal);
        //return 1;
    }
    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypair=%d(len=%d);pub=%d;eccpair success\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,BYTE_ALIGN((pubSizew*4),16));                 

    Crypto_DumpData(KeyData,(pubSizew*4+priSizew*4),"ecc_pair",1);
#endif

#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey:len=0x%x for import\r\n",__func__,__LINE__,KeyDataLen);
	Crypto_DumpData(KeyData,(pubSizew*4),"ecc_pub",1);
	Crypto_DumpData(&KeyData[(pubSizew*4)],(priSizew*4),"ecc_pri",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_UpdateKeyV2(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    if(RetVal) {
        IMSG("Crypto_Hsm_UpdateKeyV2 fail\n");
        return 1;
    }

    //IMSG("#####%s:%d,Crypto_Hsm_ImportKey(%d)=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_GetKeyInfoUpdate=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif

#if 1
    //EXPORT pub&pri TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    Crypto_MemSet(KeyOutData, 0, HSM_KM_ECC_DATA_MAX);
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;    
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8 *)KeyOutData,BYTE_ALIGN((pubSizew*4+priSizew*4), 16),
                        (uint8 *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }

    IMSG("#####%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_updatekeypair=%d(len=%d)\r\n",__func__,__LINE__,CurveType,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                    

    RetVal = Crypto_MemCmp(KeyOutData,KeyData,(pubSizew*4+priSizew*4));
    if(RetVal)
    {
        Crypto_DumpData(KeyOutData,(pubSizew*4+priSizew*4),"ecc_pair",1);
        IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d fail\r\n",__func__,__LINE__,CurveType,RetVal);
        return RetVal;
    }
    Crypto_DumpData(KeyOutData,(pubSizew*4+priSizew*4),"ecc_pair",1);
    IMSG("\r\n#####%s:%d;curve=%d:Crypto_MemCmp=%d ecc_pair success\r\n",__func__,__LINE__,CurveType,RetVal);
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
#endif
    return RetVal;
}

uint32_t rsa_update_crt_key_traversal_test(uint32_t req_type,uint16_t KeyBitLen)
{
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_RSA_PAIR;
	uint8_t 	 CurveType = 0;
	Hsm_SymModeType Modes = 0;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_KeyInfoType KeyInfo={0};
    uint8_t  KeyData[HSM_KM_KEY_PORT_MAXB];
    uint16 nSizew;
    uint16 eSizew;
    uint16 eltSizew;
	uint32_t KeyDataLen = 0;

    RetVal = Crypto_Hsm_GetRsaKeySize(KeyBitLen, &nSizew, &eSizew, &eltSizew);
    if (RetVal)
    {
        return RetVal;
    }
    nSizew = (nSizew<<2);
    eSizew = (eSizew<<2);
    eltSizew = (eltSizew<<2);

    IMSG("\r\n -------------- rsa(%d) get key test -------------- \n",KeyBitLen);
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId); 
    
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
#if HSM_KM_TEST_LOG    
    IMSG("%s:%d,ret=0x%x;keyid=%d;%d-%d\r\n",__func__,__LINE__,
			RetVal,TargetKeyId,HSM_KM_RSA_DATA_MAX,HSM_KM_KEY_PORT_MAXB);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
#endif
#if 1
    //EXPORT PLAIN TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;    
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypub=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  
   
    Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX,"rsa_pub",4);
#endif
#endif
#if 1
    //EXPORT priv&Pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;    
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  

    Crypto_DumpData(KeyData,(nSizew>>2),"rsa_n",4);
    Crypto_DumpData(&KeyData[nSizew], (eSizew>>2),"rsa_e",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew], (eltSizew>>2),"rsa_p",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew], (eltSizew>>2),"rsa_q",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 2], (eltSizew>>2),"rsa_dp",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 3], (eltSizew>>2),"rsa_dq",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 4], (eltSizew>>2),"rsa_qinv",4);
#endif
    //Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX*4,"rsa_pub",4);
#endif
#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetRsaKey(KeyData, KeyBitLen, &KeyDataLen);
#if HSM_KM_TEST_LOG
	IMSG("\r\n%s:%d:Crypto_GetRsaKey(%d)=0x%x\r\n",__func__,__LINE__,KeyBitLen,RetVal);
	Crypto_DumpData(KeyData,(KeyDataLen>>2),"rsa",4);
#endif
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = KeyBitLen;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;

	KeyInfo.KeyProps.m.CurveType = 0;
    RetVal = Crypto_Hsm_UpdateKeyV2(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    IMSG("%s:%d,Crypto_Hsm_UpdateKeyV2=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_UpdateKeyV2 fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_GetKeyInfoUpdate=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
#endif
#endif
#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKeyV2 pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKeyV2(%d)=0x%x;export_updatekeypub=%d(len=%d)\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX,"rsa_pub",4);
#endif
#endif
#if 1
    //EXPORT Priv&Pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,HSM_KM_KEY_PORT_MAXB,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
#if HSM_KM_TEST_LOG
    IMSG("%s:%d,Crypto_Hsm_ExportKey(%d)=0x%x;export_updatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,KeyBitLen,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    //Crypto_DumpData(KeyData,HSM_RSA_PUB_N_SIZEW_MAX*4,"rsa_pub",4);
    Crypto_DumpData(KeyData,(nSizew>>2),"rsa_n",4);
    Crypto_DumpData(&KeyData[nSizew], (eSizew>>2),"rsa_e",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew], (eltSizew>>2),"rsa_p",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew], (eltSizew>>2),"rsa_q",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 2], (eltSizew>>2),"rsa_dp",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 3], (eltSizew>>2),"rsa_dq",4);
    Crypto_DumpData(&KeyData[nSizew + eSizew + eltSizew * 4], (eltSizew>>2),"rsa_qinv",4);
#endif
#endif
    return 0;
}

uint32_t sym_update_key_test(uint32 req_type,uint8_t KeyType,uint16_t KeyBitLen)
{
    char *curve_name = "sym";
    uint32_t RetVal = 0;
    uint32_t TargetKeyId;
	uint8_t  CurveType = 0;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_MsgEntryType RecvMsg = {0};
    Hsm_KeyInfoType KeyInfo = {0};
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail(0x%x)",RetVal);
        return 1;
    }

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
	IMSG("Crypto_Hsm_KeyGenerate=0x%x,keyid=%d\n",RetVal,TargetKeyId);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail(0x%x)",RetVal);
        return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d;%d-%d\r\n",
			RetVal,TargetKeyId,HSM_KM_SYM_PORT_MAXB,HSM_KM_ECC_DATA_MAX);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey sym fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatesym=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"sym",1);
#endif
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));
#if 0
#else //error
	Crypto_GetSymKey(KeyData, KeyBitLen, &KeyDataLen);
//#else //ok
	KeyDataLen=(KeyBitLen>>3);
	IMSG("Crypto_GetSymKey=0x%x;keylen=%d;\n",RetVal,KeyDataLen);
	Crypto_DumpData(KeyData,KeyDataLen,"sym",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = KeyBitLen;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = 0;

	RetVal = cache_operation(TEE_CACHEFLUSH, KeyData, 256);
    if(RetVal) {
        IMSG("cache_operation clean fail(0x%x)",RetVal);
        return 1;
    }

    RetVal = Crypto_Hsm_UpdateKeyV2(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
#endif

    if(RetVal) {
        IMSG("Crypto_Hsm_UpdateKeyV2 fail(0x%x)",RetVal);
        return 1;
    }

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail(0x%x)",RetVal);
        return 1;
    }

    IMSG("Crypto_Hsm_GetKeyInfoUpdate=0x%x;dump_generatekeyid=%d;%d-%d\r\n",
			RetVal,TargetKeyId,HSM_KM_SYM_PORT_MAXB,HSM_KM_ECC_DATA_MAX);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);
#if 1
    //EXPORT pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKeyV2 sym fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKeyV2=0x%x;export_updatesym=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"sym",1);
#endif

    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
	while(0){ //ok
		IMSG("Crypto_Hsm_ImportKey=0x%x;dump_importkeyid=%d(0x%x)\r\n",RetVal,TargetKeyId,KeyData);
		mdelay(1000);
	}
    return RetVal;
}

uint32_t sm2_update_key_test(uint32_t req_type)
{
    //standard private key and public key
    uint8_t prikey[32]={
        0x39,0x45,0x20,0x8F,0x7B,0x21,0x44,0xB1,0x3F,0x36,0xE3,0x8A,0xC6,0xD3,0x9F,0x95,
        0x88,0x93,0x93,0x69,0x28,0x60,0xB5,0x1A,0x42,0xFB,0x81,0xEF,0x4D,0xF7,0xC5,0xB8,
    };
    uint8_t pubkey[65]={
        0x04,0x09,0xF9,0xDF,0x31,0x1E,0x54,0x21,0xA1,0x50,0xDD,0x7D,0x16,0x1E,0x4B,0xC5,
        0xC6,0x72,0x17,0x9F,0xAD,0x18,0x33,0xFC,0x07,0x6B,0xB0,0x8F,0xF3,0x56,0xF3,0x50,
        0x20,0xCC,0xEA,0x49,0x0C,0xE2,0x67,0x75,0xA5,0x2D,0xC6,0xEA,0x71,0x8C,0xC1,0xAA,
        0x60,0x0A,0xED,0x05,0xFB,0xF3,0x5E,0x08,0x4A,0x66,0x32,0xF6,0x07,0x2D,0xA9,0xAD,
        0x13,
    };

    //public key for the case private key is 1
    uint8_t pubkey_1[65]={
        0x04,0x32,0xC4,0xAE,0x2C,0x1F,0x19,0x81,0x19,0x5F,0x99,0x04,0x46,0x6A,0x39,0xC9,
        0x94,0x8F,0xE3,0x0B,0xBF,0xF2,0x66,0x0B,0xE1,0x71,0x5A,0x45,0x89,0x33,0x4C,0x74,
        0xC7,0xBC,0x37,0x36,0xA2,0xF4,0xF6,0x77,0x9C,0x59,0xBD,0xCE,0xE3,0x6B,0x69,0x21,
        0x53,0xD0,0xA9,0x87,0x7C,0xC6,0x2A,0x47,0x40,0x02,0xDF,0x32,0xE5,0x21,0x39,0xF0,
        0xA0,
    };

    //public key for the case private key is 2
    uint8_t pubkey_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0x31,0xB7,0xE7,0xE6,0xCC,0x81,0x89,0xF6,0x68,0x53,0x5C,0xE0,0xF8,0xEA,0xF1,
        0xBD,0x6D,0xE8,0x4C,0x18,0x2F,0x6C,0x8E,0x71,0x6F,0x78,0x0D,0x3A,0x97,0x0A,0x23,
        0xC3,
    };

    //public key for the case private key is n-2
    uint8_t pubkey_n_minus_2[65]={
        0x04,0x56,0xCE,0xFD,0x60,0xD7,0xC8,0x7C,0x00,0x0D,0x58,0xEF,0x57,0xFA,0x73,0xBA,
        0x4D,0x9C,0x0D,0xFA,0x08,0xC0,0x8A,0x73,0x31,0x49,0x5C,0x2E,0x1D,0xA3,0xF2,0xBD,
        0x52,0xCE,0x48,0x18,0x18,0x33,0x7E,0x76,0x09,0x97,0xAC,0xA3,0x1F,0x07,0x15,0x0E,
        0x42,0x92,0x17,0xB3,0xE6,0xD0,0x93,0x71,0x8F,0x90,0x87,0xF2,0xC5,0x68,0xF5,0xDC,
        0x3C,
    };

    char * curve_name = "sm2";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_SM2_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_SM2;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    //IMSG("\r\n -------------- SM2 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);        
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;
    
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

	IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_generatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT pub TEXT
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;    
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_PUBKEY, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pub fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekey=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"sm2_pub",1);
#endif
#if 1
    //EXPORT pub&priv TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);      
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"sm2_pair",1);
#endif

#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"sm2",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_UpdateKeyV2(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    IMSG("%s:%d,Crypto_Hsm_UpdateKeyV2=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d Crypto_Hsm_GetKeyInfoUpdate=0x%x;dump_importkeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif

#if 1
    //EXPORT pub&priv TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    KeyInfo.KeyProps.KeyType = KeyType;
    KeyInfo.KeyProps.m.CurveType = CurveType;    
    RetVal = Crypto_Hsm_ExportKeyV2(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_importkeypair=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                   
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"sm2_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}

uint32_t x25519_update_key_corner_test(uint32_t req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x2F,0xE5,0x7D,0xA3,0x47,0xCD,0x62,0x43,0x15,0x28,0xDA,0xAC,0x5F,0xBB,0x29,0x07,
        0x30,0xFF,0xF6,0x84,0xAF,0xC4,0xCF,0xC2,0xED,0x90,0x99,0x5F,0x58,0xCB,0x3B,0x74
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x84,0x7C,0x0D,0x2C,0x37,0x52,0x34,0xF3,0x65,0xE6,0x60,0x95,0x51,0x87,0xA3,0x73,
        0x5A,0x0F,0x76,0x13,0xD1,0x60,0x9D,0x3A,0x6A,0x4D,0x8C,0x53,0xAE,0xAA,0x5A,0x22
    };

    char * curve_name = "x25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_X25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];

    //IMSG("\r\n -------------- x25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId); 
    
    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));    
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
	
    IMSG("%s:%d,ret=0x%x;keyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT PLAIN TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);               
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"x25519_pair",1);
#endif

#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"x25519",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_UpdateKey(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);

    IMSG("%s:%d,Crypto_Hsm_UpdateKey=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Import key fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif

#if 1
    //EXPORT priv&pub TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_updatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                  
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"x25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}
uint32_t ed25519_update_key_corner_test(uint32_t req_type)
{
    //prikey is all 0
    uint8_t const pubkey1[32]={
        0x3B,0x6A,0x27,0xBC,0xCE,0xB6,0xA4,0x2D,0x62,0xA3,0xA8,0xD0,0x2A,0x6F,0x0D,0x73,
        0x65,0x32,0x15,0x77,0x1D,0xE2,0x43,0xA6,0x3A,0xC0,0x48,0xA1,0x8B,0x59,0xDA,0x29
    };

    //prikey is all 1
    uint8_t const pubkey2[32]={
        0x76,0xA1,0x59,0x20,0x44,0xA6,0xE4,0xF5,0x11,0x26,0x5B,0xCA,0x73,0xA6,0x04,0xD9,
        0x0B,0x05,0x29,0xD1,0xDF,0x60,0x2B,0xE3,0x0A,0x19,0xA9,0x25,0x76,0x60,0xD1,0xF5
    };

    char * curve_name = "ed25519";
    uint32_t RetVal;
    uint32_t TargetKeyId;
    Hsm_MsgEntryType RecvMsg = {0};
    uint8_t      KeyType = HSM_KEY_TYPE_ED25519_PAIR;
    uint16_t     KeyBitLen = 0;
	uint8_t 	 CurveType = HSM_ECC_CURVE_25519;
	Hsm_SymModeType Modes = HSM_CIPHER_BLOCK_MODE_DEF;
	Hsm_KeyFlagType KeyFlags = HSM_KF_USAGE_MASK&(~HSM_KF_ACCESS_WRITE_PROT);
	Hsm_KeyUsageType KeyUsage = HSM_KEY_USAGE_GENERAL;
    Hsm_KeyInfoType KeyInfo = {0};
	uint32_t KeyDataLen = 0;
    uint8_t  KeyData[HSM_KM_ECC_DATA_MAX];
    //IMSG("\r\n -------------- ed25519 get key test -------------- ");
    RetVal = Crypto_Hsm_KeyGenerate(req_type,&RecvMsg,
                            KeyType,
                            KeyBitLen,
                            CurveType,
                            Modes,
                            KeyFlags,
                            KeyUsage);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyGenerate fail\n");
        return 1;
    }
    //IMSG("%s:%d,ret=0x%x,keyid=%d\n",__func__,__LINE__,RetVal,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId);     

    TargetKeyId = RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GenKeyReq.KeyId;

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type,&RecvMsg,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }
    
    IMSG("%s:%d,ret=0x%x;keyid=%d \r\n",__func__,__LINE__,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#if 1
    //EXPORT priv_pub TEXT
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
     if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_generatekeypair=%d(len=%d) success\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"ed25519_pair",1);
#endif

#if 1
	//import plain text
	memset(&KeyInfo, 0 ,sizeof(Hsm_KeyInfoType));

	Crypto_GetEccKey(KeyData, CurveType, &KeyDataLen);
	IMSG("\r\n%s:%d:Crypto_GetEccKey=0x%x\r\n",__func__,__LINE__,RetVal);
	Crypto_DumpData(KeyData,KeyDataLen,"ed25519",1);

    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));

	KeyInfo.KeyProps.KeyType = KeyType;
	KeyInfo.KeyProps.KeyBitLen = 0;
	KeyInfo.KeyProps.KeyFlags = KeyFlags;
	KeyInfo.KeyProps.KeyUsage = KeyUsage;
	KeyInfo.KeyProps.m.CurveType = CurveType;
    RetVal = Crypto_Hsm_UpdateKey(req_type, &RecvMsg,TargetKeyId,
                        HSM_KF_PORT_PLAIN|HSM_KF_PORT_UPDATE,
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        KeyData,KeyDataLen,
                        0,0);
    IMSG("%s:%d,Crypto_Hsm_UpdateKey=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_UpdateKey fail\n");
        return 1;
    }
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_GetKeyInfo(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_GetKeyInfo fail\n");
        return 1;
    }

    IMSG("%s:%d,Crypto_Hsm_GetKeyInfo=0x%x;dump_updatekeyid=%d\r\n",__func__,__LINE__,RetVal,TargetKeyId);
    Crypto_DumpKeyInfo(&RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.GetKeyInfoReq.KeyProps);

#endif

#if 1
    //EXPORT PLAIN TEXT
	memset(&KeyInfo,0,sizeof(Hsm_KeyInfoType));
    Crypto_MemSet(&RecvMsg, 0, sizeof(Hsm_MsgEntryType));
    RetVal = Crypto_Hsm_ExportKey(req_type, &RecvMsg,
                        TargetKeyId,
                        HSM_KF_PORT_PLAIN, 
                        &KeyInfo,
                        HSM_INVALID_KEY_SLOT,0,
                        HSM_INVALID_KEY_SLOT,0,
                        (uint8_t *)KeyData,200,
                        (uint8_t *)0,0);
    IMSG("%s:%d,Crypto_Hsm_ExportKey=0x%x;export_updatekeypair=%d(len=%d)\r\n",__func__,__LINE__,RetVal,TargetKeyId,
			RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen);                 
    if(RetVal) {
        IMSG("%s:%d Crypto_Hsm_ExportKey pair fail\n",__func__,__LINE__,RetVal);
        return 1;
    }
   
    Crypto_DumpData(KeyData,RecvMsg.MsgEntry.HsmSrv.KmReq.Srv.ExportKeyReq.KeyContainer.KeyContainerLen,"ed25519_pair",1);
#endif
    RetVal = Crypto_Hsm_KeyDelete(req_type, &RecvMsg, TargetKeyId);
    if(RetVal) {
        IMSG("Crypto_Hsm_KeyDelete fail\n");
        return 1;
    }
    return RetVal;
}
uint32_t Hsm_KmUpdateTest(uint32_t req_type)
{
	uint32_t RetVal = 0;
#if 1
    RetVal = sym_update_key_test(req_type,HSM_KEY_TYPE_AES,256);
    if(RetVal)
    {
        IMSG("#######%s:%d:sym_update_key_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("#######sym_update_key_test_AES_256=0x%x success",RetVal);

    RetVal = ecdsa_update_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P256);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_update_key_test(p256)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_update_key_test(p256)=0x%x success",RetVal);
    RetVal = ecdsa_update_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P384);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_update_key_test(p384)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_update_key_test(p384)=0x%x success",RetVal);
    RetVal = ecdsa_update_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P521);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_update_key_test(p521)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_update_key_test(p521)=0x%x success",RetVal);
    RetVal = sm2_update_key_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:sm2_update_key_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######sm2_update_key_test=0x%x success\r\n",RetVal);

    RetVal = x25519_update_key_corner_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:x25519_update_key_corner_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######x25519_update_key_corner_test=0x%x success\r\n",RetVal);

    RetVal = ed25519_update_key_corner_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:ed25519_update_key_corner_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######ed25519_update_key_corner_test=0x%x success\r\n",RetVal);
#if 0
    RetVal = rsa_update_crt_key_traversal_test(req_type,2048);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_update_crt_key_traversal_test(2048)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_update_crt_key_traversal_test(2048)=0x%x success\r\n",RetVal);
    RetVal = rsa_update_crt_key_traversal_test(req_type,3072);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_update_crt_key_traversal_test(3072)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_update_crt_key_traversal_test(3072)=0x%x success\r\n",RetVal);
#else    
    RetVal = rsa_update_crt_key_traversal_test(req_type,4096);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_update_crt_key_traversal_test(4096)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_update_crt_key_traversal_test4096=0x%x success\r\n",RetVal);
#endif
#endif
    return RetVal;
}

uint32_t Hsm_KmPortTest(uint32_t req_type)
{
	uint32_t RetVal = 0;

    RetVal = Crypto_KekGenerateTest(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:Crypto_KekGenerateTest=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######%s:%d:Crypto_KekGenerateTest=0x%x success\r\n",__func__,__LINE__,RetVal);

    RetVal = sym_port_key_test(req_type,HSM_KEY_TYPE_AES,256);
    if(RetVal)
    {
        IMSG("#######%s:%d:sym_port_key_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("#######sym_port_key_test_AES_256=0x%x success",RetVal);

    RetVal = ecdsa_port_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P256);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_port_key_test(p256)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_port_key_test(p256)=0x%x success",RetVal);
    RetVal = ecdsa_port_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P384);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_port_key_test(p384)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_port_key_test(p384)=0x%x success",RetVal);
    RetVal = ecdsa_port_key_test(req_type,HSM_KEY_TYPE_ECC_PAIR,HSM_ECC_CURVE_NIST_P521);
    if(RetVal)
    {
        IMSG("#######%s:%d:ecdsa_port_key_test(p521)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
    IMSG("#######ecdsa_port_key_test(p521)=0x%x success",RetVal);
    RetVal = sm2_port_key_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:sm2_port_key_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######sm2_port_key_test=0x%x success\r\n",RetVal);

    RetVal = x25519_port_key_corner_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:x25519_port_key_corner_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######x25519_port_key_corner_test=0x%x success\r\n",RetVal);

    RetVal = ed25519_port_key_corner_test(req_type);
    if(RetVal)
    {
        IMSG("#######%s:%d:ed25519_port_key_corner_test=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######ed25519_port_key_corner_test=0x%x success\r\n",RetVal);
#if 0
    RetVal = rsa_port_crt_key_traversal_test(req_type,2048);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_port_crt_key_traversal_test(2048)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_port_crt_key_traversal_test_2048=0x%x success\r\n",RetVal);
    RetVal = rsa_port_crt_key_traversal_test(req_type,3072);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_port_crt_key_traversal_test(3072)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_port_crt_key_traversal_test_3072=0x%x success\r\n",RetVal);
#else    
    RetVal = rsa_port_crt_key_traversal_test(req_type,4096);
    if(RetVal)
    {
        IMSG("#######%s:%d:rsa_port_crt_key_traversal_test(4096)=0x%x fail\r\n", __func__, __LINE__, RetVal);
        return 1;
    }
	IMSG("\r\n#######rsa_port_crt_key_traversal_test_4096=0x%x success\r\n",RetVal);
#endif

    return RetVal;
}

uint32_t hsm_ipc_km_test(uint32_t req_type, uint32_t test_id)
{
	uint32_t  			ret_val = TEE_SUCCESS;
	Hsm_MsgSrvType      req_msg  = {0};
	//IMSG("hsm_ipc_km_test %d-%d;\n",req_type,test_id);
	if(test_id == 1)
	{
		//generate/del/getinfo
		ret_val = Hsm_KmCommonTest(req_type);
        if(ret_val)
        {
		    IMSG("Hsm_KmCommonTest=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("Hsm_KmCommonTest=0x%x success\r\n",ret_val);
        }
	}
	else if(test_id == 2)
	{
		ret_val = Hsm_KmPortTest(req_type);
        if(ret_val)
        {
		    IMSG("Hsm_KmPortTest=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("Hsm_KmPortTest=0x%x success\r\n",ret_val);
        }
	}
	else if(test_id == 3)
	{
		ret_val = Hsm_KmUpdateTest(req_type);
        if(ret_val)
        {
		    IMSG("Hsm_KmUpdateTest=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("Hsm_KmUpdateTest=0x%x success\r\n",ret_val);
        }
	}
	else if(test_id == 4)
	{
        uint8_t key_data[32]={0};

        gOutKeyDataBuf = (uint8_t *)sram_mempool_alloc(HSM_KM_KEY_PORT_MAXB);
        DMSG("sram_mempool_alloc(%d)=0x%x(phy=0x%x)###",HSM_KM_KEY_PORT_MAXB,gOutKeyDataBuf,virt_to_phys(gOutKeyDataBuf));
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
        
		ret_val = Crypto_GetBpuKeyFromHsm(req_type,key_data,32);
        if(ret_val)
        {
		    IMSG("Crypto_GetBpuKeyFromHsm=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("Crypto_GetBpuKeyFromHsm=0x%x success\r\n",ret_val);
        }
		
        ret_val = Crypto_Hsm_GetKeyIdTest(req_type);
        if(ret_val)
        {
		    IMSG("Crypto_Hsm_GetKeyIdTest=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("Crypto_Hsm_GetKeyIdTest=0x%x success\r\n",ret_val);
        }
        sram_mempool_free(gOutKeyDataBuf);
        DMSG("sram_mempool_free(0x%x)(phy=0x%x) %d###",gOutKeyDataBuf,virt_to_phys(gOutKeyDataBuf),HSM_KM_KEY_PORT_MAXB);
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
	}
	else
	{
		hsm_ipc_test_usage();
		IMSG("test_id error\n");
	}
	
	return ret_val;
}
void hsm_ram_access_test(paddr_t phyaddr,uint32_t virtaddr,size_t len)
{
	DMSG("phyaddr=0x%x;virtaddr=0x%x;virt_to_phys=0x%x",
			phyaddr,virtaddr,virt_to_phys(virtaddr));
	DMSG("phyaddr=0x%x;phys_TEE_RAM=0x%x:phys_IO_SEC=0x%x",phyaddr,
		phys_to_virt(phyaddr,MEM_AREA_TEE_RAM,len), 
		phys_to_virt(phyaddr,MEM_AREA_IO_SEC,len));

	//DMSG("phyaddr=0x%x;value=0x%x",phyaddr,*(uint32 *)phyaddr);
	//*(uint32_t *)phyaddr = 0x23456789;
	//DMSG("phyaddr=0x%x;value=0x%x",phyaddr,*(uint32 *)phyaddr);

	uint32 *testaddr;
	testaddr = (uint32 *)virtaddr;
	DMSG("virtaddr=0x%x;value=0x%x;",testaddr,*testaddr);
	*testaddr = 0x10203045;
	DMSG("virtaddr=0x%x;value=0x%x;",testaddr,*testaddr);
}

uint32 hsm_ipc_ram_test(void)
{
	paddr_t mcu_phyaddr;
	uint32  mcu_virtaddr;
	size_t len;

	mcu_phyaddr = 0xc9f5800;
	len = 0xA00;

	DMSG("phyaddr=0x%x;size=0x%x",mcu_phyaddr,len);
	mcu_virtaddr = core_mmu_add_mapping(MEM_AREA_TEE_RAM,mcu_phyaddr,len);
	if (mcu_virtaddr == NULL) {
		EMSG("core_mmu_add_mapping failed");
		return TEE_ERROR_NOT_IMPLEMENTED;
	}
	hsm_ram_access_test(mcu_phyaddr,mcu_virtaddr,len);
#if 0	
	//cache_get_max_line_size
	//cache_operation(TEE_CACHECLEAN, Ipc_Config->Ipc_InstanceConfigPtr[i].LocalShmAddr,64);
	DMSG("phyaddr=0x%x;virtaddr=0x%x;virt_to_phys=0x%x",
		mcu_phyaddr,mcu_virtaddr,virt_to_phys(mcu_virtaddr));
	DMSG("phyaddr=0x%x;phys_to_virt=0x%x:0x%x",mcu_phyaddr,
		phys_to_virt(mcu_phyaddr,MEM_AREA_TEE_RAM,len), 
		phys_to_virt(mcu_phyaddr,MEM_AREA_IO_SEC,len));	
	DMSG("phyaddr=0x%x;value=0x%x",mcu_phyaddr,*(uint32 *)mcu_phyaddr);

	uint32 *testaddr;
	testaddr = (uint32 *)mcu_virtaddr;
	DMSG("virtaddr=0x%x;value=0x%x;",testaddr,*testaddr);
	*testaddr = 0x10203045;
	DMSG("virtaddr=0x%x;value=0x%x;",testaddr,*testaddr);
#endif

	return TEE_SUCCESS;
}
uint32_t hsm_sram_alloc_free_test(void)
{
    uint32_t i = 0;
    uint32_t test_size;
    uint32_t test_start = 1;
    uint32_t test_inc = 333;
    uint32_t test_count = 10;
    uint32_t *p_addr;

    sram_mempool_stats(1);
    malloc_mempool_stats(2);

    p_addr = sram_mempool_alloc(4);
    hsm_ram_access_test(virt_to_phys(p_addr),p_addr,4);
    sram_mempool_free(p_addr);
    
    for(i = 0; i < test_count; i++)
    {
        test_size = test_start+test_inc*i;
        p_addr = sram_mempool_alloc(test_size);
        IMSG("[sram %d]sram_mempool_alloc(%d)=0x%x(phy=0x%x)###",i,test_size,p_addr,virt_to_phys(p_addr));
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
        
        sram_mempool_free(p_addr);
        IMSG("[sram %d]sram_mempool_free(0x%x)(phy=0x%x) %d###",i,p_addr,virt_to_phys(p_addr),test_size);
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
    }
    return 0;
}
uint32_t hsm_tee_mem_alloc_free_test(void)
{
    uint32_t i = 0;
    uint32_t test_size_bits;
    uint32_t test_start = 1;
    uint32_t test_inc = 333;
    uint32_t test_count = 10;
    uint32_t *p_addr;
    TEE_MEM  *tm;

    sram_mempool_stats(1);
    malloc_mempool_stats(2);

    for(i = 0; i < test_count; i++)
    {
        test_size_bits = (test_start+test_inc*i)*8;
        tm = tee_mem_allocate(test_size_bits, 1);
        if(!tm)
        {
            return 1;
        }
        IMSG("[teemem %d]tee_mem_allocate(%d)=0x%x(%d:0x%x:%d)###",i,test_size_bits,
                tm,tm->use_sram,tm->mem,tm->size);
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
        
        tee_mem_clear(tm);
        IMSG("tee_mem_clear(0x%x)(%d:0x%x:%d)",tm,tm->use_sram,tm->mem,tm->size);

        tee_mem_free(tm);
        IMSG("[teemem %d]tee_mem_free(0x%x)(%d:0x%x:%d)###",i,tm,tm->use_sram,tm->mem,tm->size);
        sram_mempool_stats(1);
        malloc_mempool_stats(2);
    }

    return 0;
}

uint32_t hsm_ram_test(uint32_t req_type, uint32_t test_id)
{
	uint32_t  			ret_val = TEE_SUCCESS;
	
    IMSG("hsm_ram_test %d-%d;\n",req_type,test_id);
	if(test_id == 0x20)
	{
		ret_val = hsm_sram_alloc_free_test();
        if(ret_val)
        {
		    IMSG("hsm_ram_alloc_free_test=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("hsm_ram_alloc_free_test=0x%x success\r\n",ret_val);
        }
		ret_val = hsm_tee_mem_alloc_free_test();
        if(ret_val)
        {
		    IMSG("hsm_tee_mem_alloc_free_test=0x%x fail\r\n",ret_val);
        }
        else
        {
            IMSG("hsm_tee_mem_alloc_free_test=0x%x success\r\n",ret_val);
        }
	}
	else if(test_id == 0x21)
	{
        IMSG("test_id=%d\n",test_id);
	}
	else
	{
		hsm_ipc_test_usage();
		IMSG("test_id error\n");
	}
	
	return ret_val;
}
uint32_t hsm_ipc_service_test(uint32_t req_type, uint32_t test_id)
{
	uint32_t   ret_val = 0;
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;

	IMSG("hsm_ipc_service_test start(%d:%d)\n",req_type,test_id);
	//TODO
	part_type = HSM_CORE_TYPE_MAIN_A78;
#if 0
	ret_val = hsm_ipc_check_remoteready(instance_id);
	if (ret_val)
	{
		 IMSG(" fail(%d)\n",ret_val);
		 return ret_val;
	}
#endif
	if(test_id == 0)
	{
		//ret_val = hsm_ipc_pm_test(req_type, test_id);
		if(ret_val == TEE_SUCCESS) {
			IMSG("success\n");
			ret_val = TEE_SUCCESS;
		} else {
			EMSG("hsm_ipc_pm_request fail (0x%x)\n",ret_val);
			ret_val = TEE_ERROR_GENERIC;
		}
	} 
	else if(test_id < 0x20)
	{
		ret_val = hsm_ipc_km_test(req_type, test_id);
		if(ret_val == TEE_SUCCESS) {
            EMSG("hsm_ipc_km_test success (0x%x)\n",ret_val);
			ret_val = TEE_SUCCESS;
		} else {
			EMSG("hsm_ipc_km_test fail (0x%x)\n",ret_val);
			ret_val = TEE_ERROR_GENERIC;
		}
	}
	else if(test_id < 0x40)
	{
		ret_val = hsm_ram_test(req_type, test_id);
		if(ret_val == TEE_SUCCESS) {
			ret_val = TEE_SUCCESS;
		} else {
			EMSG("hsm_ipc_km_test fail (0x%x)\n",ret_val);
			ret_val = TEE_ERROR_GENERIC;
		}
	}
	else
	{
		hsm_ipc_test_usage();
		IMSG("test_id error\n");
	}

	return ret_val;
}