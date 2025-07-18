/*==================================================================================================
*   Project              : RTD AUTOSAR 4.4
*   Platform             : CORTEXM
*   Peripheral           : Crypto
*   Dependencies         : none
*
*   Autosar Version      : 4.4.0
*   Autosar Revision     : ASR_REL_4_4_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 3.0.0
*   Build Version        : S32_RTD_3_0_0_D2112_ASR_REL_4_4_REV_0000_20211221
*
*   (c) Copyright 2021 NXP Semiconductors
*   All Rights Reserved.
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

#ifndef CRYPTO_LLD_API_H
#define CRYPTO_LLD_API_H

#ifdef __cplusplus
extern "C"{
#endif
#include <trace.h>
#include <stdio.h>
#include <string.h>
#include "hsm_interface.h"

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/

/**
*   @brief The service request failed because the service is still busy.
*/
#define CRYPTO_E_BUSY                       ((uint8_t)0x02U)

/**
* @brief The service request failed because the provided buffer is too small to store the Result.
*/
#define CRYPTO_E_SMALL_BUFFER               ((uint8_t)0x03U)

/**
* @brief The service request failed because the entropy of the random number generator is exhausted.
*/
#define CRYPTO_E_ENTROPY_EXHAUSTION         ((uint8_t)0x04U)

/**
* @brief The service request failed because the queue is full.
*/
#define CRYPTO_E_QUEUE_FULL                 ((uint8_t)0x05U)

/**
* @brief   The service request failed because read access failed.
*/
#define CRYPTO_E_KEY_READ_FAIL              ((uint8_t)0x06U)

/**
* @brief The service request failed because write access failed.
*/
#define CRYPTO_E_KEY_WRITE_FAIL             ((uint8_t)0x07U)

/**
* @brief The service request failed because the key is not available.
*/
#define CRYPTO_E_KEY_NOT_AVAILABLE          ((uint8_t)0x08U)

/**
* @brief The service request failed because at least one needed key element is invalid.
*/
#define CRYPTO_E_KEY_NOT_VALID              ((uint8_t)0x09U)

/**
* @brief The service request failed because the key element is not partially accessible and the provided key element length is too short or too long for that key element.
*/
#define CRYPTO_E_KEY_SIZE_MISMATCH          ((uint8_t)0x0AU)

/**
* @brief The service request failed because the Job has been canceled.
*/
#define CRYPTO_E_JOB_CANCELED               ((uint8_t)0x0CU)

/**
* @brief The service request failed because of uninitialized source key element
*/
#define CRYPTO_E_KEY_EMPTY                  ((uint8_t)0x0DU)

#define CRYPTO_RET_SUCCESS                             (0U)
/* The service request failed because timeout occurred */
#define CRYPTO_RET_OPERATION_TIMEOUT                    ((uint8_t)0x80U)
/* The service request failed because it is not supported */
#define CRYPTO_RET_NOT_SUPPORTED                        ((uint8_t)0x81U)
/* The service request failed because at least one parameter is invalid. */
#define CRYPTO_RET_INVALID_PARAM                        ((uint8_t)0x82U)
/* The service request failed because there was no stream available for the job */
#define CRYPTO_RET_STREAM_BUSY                          ((uint8_t)0x83U)

#define CRYPTO_HASH_MSG_WORD_LEN             (32)
#define CRYPTO_HASH_MSG_BYTE_LEN             (CRYPTO_HASH_MSG_WORD_LEN<<2)

#define CAST2uint32_t(a)           ((uint32_t)(a))
#define CRYPTO_GET_WORD_LEN(bitLen)     (((bitLen)+31)/32)
#define CRYPTO_GET_BYTE_LEN(bitLen)     (((bitLen)+7)/8)

/* Indicator of the mode(s)/operation(s) to be performed. Enumeration which operation shall be performed.
   This enumeration is constructed from a bit mask, where the first bit indicates "Start", the second "Update" and the third "Finish".*/
typedef enum
{
    CRYPTO_OPERATIONMODE_START       = 0x01U, /* Operation Mode is "Start". The job's state shall be reset, i.e. previous input data and intermediate results shall be deleted. */
    CRYPTO_OPERATIONMODE_UPDATE      = 0x02U, /* Operation Mode is "Update". Used to calculate intermediate results. */
    CRYPTO_OPERATIONMODE_STREAMSTART = 0x03U, /* Operation Mode is "Stream Start". Mixture of "Start" and "Update". Used for streaming. */
    CRYPTO_OPERATIONMODE_FINISH      = 0x04U, /* Operation Mode is "Finish". The calculations shall be finalized */
    CRYPTO_OPERATIONMODE_SINGLECALL  = 0x07U  /* Operation Mode is "Single Call". Mixture of "Start", "Update" and "Finish". */
} Crypto_OperationModeType;

typedef enum
{
    CRYPTO_HSM_SUCCESS = 0,
    CRYPTO_ERR_SLOT_UNAVAILABLE,
    CRYPTO_ERR_INCONSISTENT_REQUEST,
    CRYPTO_ERR_BAD_INDEX,
    CRYPTO_DMA_ERROR,
    CRYPTO_ERR_UNKNOWN_ECC_SUBTYPE,
    CRYPTO_WRONG_TYPE,
    CRYPTO_EXPORT_ERROR,
    CRYPTO_HSM_ERROR = 0xffff,
} CRYPTO_ERR_TYPE;

void Crypto_uint32_t_Copy(uint32_t *dst, uint32_t *src, uint32_t wordLen);
void Crypto_uint32_t_Clear(uint32_t *a, uint32_t wordLen);
int Crypto_uint32_t_BigNumCmp(uint32_t *a, uint32_t aWordLen, uint32_t *b, uint32_t bWordLen);
uint32_t Crypto_Hsm_GetCipherBlockSize(uint32_t algoType, uint32_t *blockSize);
uint32_t Crypto_Hsm_GetHashBlockSize(uint32_t Algo, uint32_t *Size);
uint32_t Crypto_Hsm_GetDigestSize(uint32_t algo, uint32_t *size);
uint32_t Crypto_Hsm_GetRsaKeySize(uint16_t keyBit, uint16_t *nSizew, uint16_t *eSizew,uint16_t *eltSizew);
uint32_t Crypto_Hsm_GetEccKeySize(Hsm_EccCurveType CurveType, uint16_t *pubSizew, uint16_t *priSizew,uint16_t *KeyBitLen);
void Crypto_Memcpy(uint8_t *dst, uint8_t *src, uint32_t size);
void Crypto_MemSet(uint8_t *dst, uint8_t value, uint32_t size);
uint8_t Crypto_MemCmp(uint8_t *m1, uint8_t *m2, uint32_t size);
void Crypto_PrintBufU8(uint8_t *buf, uint32_t byteLen, char *name);
void Crypto_PrintBufU32(uint32_t *buf, uint32_t wordLen, char *name);
void Crypto_PrintBNBufU32(uint32_t *buf, uint32_t wordLen, char *name);
uint32_t Crypto_GetEccKey(uint8_t *Dstkey, Hsm_EccCurveType CurveType, uint32_t *KeyDataLen);
uint32_t Crypto_GetSymKey(uint8_t *Dstkey, uint32_t KeyBitSize, uint32_t *KeyDataLen);
uint32_t Crypto_GetRsaKey(uint8_t *Dstkey, uint32_t KeyBitSize, uint32_t *KeyDataLen);

uint32_t Crypto_Lld_Sm2dsaSignVerity
(
    const uint8_t  IpcInstance,//0
    uint32_t       optionType,
    uint16_t     KeyId,
    Hsm_AlgoType algoType,
    Hsm_SignDirType  authDir,
    uint8_t      *SrcPhyaddr,
	uint32_t 	 SrcLength,
	uint8_t      *DstPhyaddr,
	uint32_t     *DstLength,
	uint8_t	     *sm2_id_phyaddr,
	uint32_t		 sm2_id_length
);

uint32_t Crypto_Lld_EcdsaSignVerity
(
    const uint8_t  IpcInstance,//0
    uint32_t       optionType,
    uint16_t     KeyId,
    Hsm_AlgoType algoType,
	Hsm_EccCurveType CurveType,    
    Hsm_SignDirType  authDir,
    uint8_t      *SrcPhyaddr,
	uint32_t 	   SrcLength,
	uint8_t      *DstPhyaddr,
	uint32_t     *DstLength
);

uint32_t Crypto_Lld_Ed25519SignVerity
(
    const uint8_t  IpcInstance,//0
    uint32_t       optionType,
    uint16_t     KeyId,
    Hsm_AlgoType algoType,
    Hsm_SignDirType  authDir,
    uint8_t      *SrcPhyaddr,
	uint32_t 	   SrcLength,
	uint8_t      *DstPhyaddr,
	uint32_t     *DstLength,
	uint32_t		 ed25519_context_length,
	uint8_t      *ed25519_context,
	Hsm_EddsaMode	ed25519_mode
);

uint32_t Crypto_Lld_RsaSignVerity
(
    const uint8_t  IpcInstance,//0
    uint32_t     KeyId,
    uint32_t     KeyBitLen,
    Hsm_AlgoType algoType,
    Hsm_HashAlgoType hashType,
    Hsm_SignDirType  authDir,
    uint32_t     *SrcPhyaddr,
	uint32_t 	   SrcLength,
	uint32_t     *DstPhyaddr,
	uint32_t     DstLength,
    uint32_t     SaltLength
);

uint32_t Crypto_Hsm_KeyGenerate
(
    uint32_t  req_type,//0
	void         *RecvData,
    uint8_t      KeyType,
    uint16_t     KeyBitLen,
	uint8_t 	 CurveType,
	Hsm_SymModeType mode,
	Hsm_KeyFlagType KeyFlag,
	Hsm_KeyUsageType KeyUsage
);
uint32_t Crypto_Hsm_KeyDelete
(
    uint32_t  req_type,//0
	void  *RecvData,
    uint32_t KeyId
);
uint32_t Crypto_Hsm_GetKeyInfo
(
    uint32_t  req_type,
	void    *RecvData,
    uint32_t  u32HseKeyHandle
);

uint32_t Crypto_Hsm_CalcSecret
(
	uint32_t  req_type,
	void   *RecvData,
	Hsm_EccCurveType  CurveType,
	uint32_t PriOwnerKeyId,
	uint32_t PubPeerKeyId,
	Hsm_Sm2Sm9KepCtx *Sm2Kep
);

uint32_t Crypto_Hsm_KeyDerive
(
	uint32_t  req_type,
	void   *RecvData,
	Hsm_DeriveKeyReqType *DeriveReq
);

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
);

uint32_t Crypto_Hsm_ExportKey
(
	uint32_t  req_type,
	void   *RecvData,
	uint32_t KeyId, //导出的目标key id;
	Hsm_KfPortType KeyPortFlag,
	Hsm_KeyInfoType *KeyInfo,
	uint32_t CipherKeyHandle, //用这把key将导出的key加密,如果 HSM_INVALID_KEY_SLOT,表示明文导出,只有public支持明文导出
	Hsm_CipherSchemeType *CipherScheme, //导出key时，按此规则进行加密;
	uint32_t AuthKeyHandle, //对导出的key进行认证，HSM_INVALID_KEY_SLOT表示不需要认证
	Hsm_AuthSchemeType   *AuthScheme,//导出key时，按此规则签名或打tag;
	uint8_t  *KeyDataPtr, //导出密钥内容保存地址
	uint32_t  KeyDataLength,//导出密钥内容长度
	uint8_t  *AuthData,//导出密钥认证数据保存地址
	uint32_t AuthDataLength	//导出密钥认证数据长度
);

uint32_t Crypto_Lld_HmacGenerate
(
    const uint8_t  IpcInstance,//0
	
    uint32_t       KeyId,
    Hsm_HashAlgoType hashType,
    uint32_t     *SrcMsg,
	uint32_t	   SrcMsgByteLen,
	uint32_t     *MacData,
	uint32_t     MacLength
);

uint32_t Crypto_Hsm_CmacGernerate(uint32_t KeyId,Hsm_MacCipherType algoType, 
				const uint8_t *std_msg, uint32_t msg_bytes,
       			const uint8_t *MacData, uint8_t *mac_bytes);

uint32_t Crypto_Hsm_GmacGernerate
(
    const uint32_t KeyId,
    Hsm_MacCipherType CipherAlgo,//CMac
	uint8_t      *IvAddr, //gmac
	uint32_t     IvLength,//gmac
	uint8_t    *std_msg,
	uint32_t   msg_bytes,
	uint8_t    *MacData,
	uint32_t   *mac_bytes
);

uint32_t Crypto_Lld_HashGenerate
(
    const uint8_t  IpcInstance,//0
    Hsm_HashAlgoType hashType,
    uint32_t     *SrcMsg,
	uint32_t	   SrcMsgByteLen,
	uint32_t     *MacData,
	uint32_t     MacLength
);

uint32_t Crypto_Lld_SymEncDec
(
    const uint8_t  IpcInstance,//0
    uint32_t       KeyId,
	uint32_t       TweakKeyId,
    uint32_t       algoType,
	uint32_t       ModeType,
    uint8_t      isEncrypt,
	uint8_t        *IvData,
	uint32_t       IvLength, //fix 16
    uint8_t      *std_in,
	uint32_t 	 p_bytes,//blocksize对齐
	uint8_t      *std_out
);
uint32_t Crypto_Hsm_GcmEnc
(
    const uint8_t  IpcInstance,//0
    uint16_t     KeyId, 
    uint32_t     algoType,
	uint32_t     AuthMode,
    Hsm_CipherDirType cipherDir,
    uint8_t     *std_plain, //input：明文地址
	uint32_t 	   p_c_bytes, 
	uint8_t     *std_cipher,//output:密文地址16bytes对齐
	uint8_t     *std_iv,
	uint32_t	   iv_bytes, 
	uint8_t	   *std_aad, 
	uint32_t	   aad_bytes, 
	uint8_t	   *std_mac, //output:mac地址 最大16bytes
	uint32_t	   mac_bytes
);
uint32_t Crypto_Hsm_CcmEnc
(
    const uint8_t  IpcInstance,//0
    uint16_t     KeyId, 
    uint32_t     algoType,
	uint32_t     AuthMode,
    Hsm_CipherDirType cipherDir,
    uint8_t     *std_plain, //input：明文地址
	uint32_t 	   p_c_bytes, 
	uint8_t     *std_cipher,//output:密文地址16bytes对齐
	uint8_t     *std_iv,
	uint32_t	   iv_bytes, 
	uint8_t	   *std_aad, 
	uint32_t	   aad_bytes, 
	uint8_t	   *std_mac, //output:mac地址 最大16bytes
	uint32_t	   mac_bytes
);

void Crypto_Hsm_ProcessChannelResponse
(
    uint8_t            IpcInstance,
    uint8_t            IpcChanId,
    Hsm_MsgEntryType   *ResponseMsg,
    void*            CallBackParam
);

void Crypto_Hsm_WaitResponse
(
    uint32_t TimeOutUs,
    uint32_t TimeIntervalUs,
    void   *ResponseData
);
void Crypto_DumpKeyInfo(Hsm_KeyPropertyType *KeyProp);
void Crypto_DumpKeyData(uint16_t KeyId);
void Crypto_DumpData(uint8_t *buf, uint32_t byteLen, char *name,uint8_t bytetype);
void Crypto_MemSet(uint8_t *dst, uint8_t value, uint32_t size);
void Crypto_Util_MemCpy8
(
    uint8_t*       pu8Dest,
    const uint8_t* pu8Source,
    uint32_t       u32Size
);
#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_LLD_TEST_H */