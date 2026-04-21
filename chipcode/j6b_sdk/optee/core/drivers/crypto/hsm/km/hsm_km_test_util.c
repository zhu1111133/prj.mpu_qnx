/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this 
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : IPC
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        : 
 *  Author               : 
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/


/**
 * @file  Ipc.c
 *
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief Ipc Driver
 */


#ifdef __cplusplus
extern "C"{
#endif

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "hsm_km_test_util.h"
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define HSM_KM_DEBUG


/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

static uint8_t Hsm_AadData[16] = {0x0,0x1,0x2,0x3,0x9,0x8,0x7,0x6,0xa,0xb,0x9,0xd,0xc,0xb,0x5,0x6};
static uint8_t Hsm_IvData[16] =  {0x1,0x3,0x2,0x3,0x4,0x3,0x7,0xc,0xa,0xb,0x2,0xd,0x9,0xb,0x0,0x8};
/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/


/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
uint8_t  gKeyMaterialBuf[HSM_KEY_SIZEW_MAX<<2];
uint8_t  gRsaOutBuf[HSM_KM_RSA_MAX_BIT>>3];
/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/
void Crypto_Util_MemCpy8
(
    uint8_t*       pu8Dest,
    const uint8_t* pu8Source,
    uint32_t       u32Size
)
{
    uint8_t*       pu8TmpDest   = pu8Dest;
    const uint8_t* pu8TmpSource = pu8Source;
    uint32_t       u32TmpSize = u32Size;

    while (0U < u32TmpSize--)
    {
        *pu8TmpDest = *pu8TmpSource;
        pu8TmpDest++;
        pu8TmpSource++;
    }
}
void Crypto_uint32_t_Copy(uint32_t *dst, uint32_t *src, uint32_t wordLen)
{
    uint32_t i;

    if(dst != src)
    {
        for(i=0; i<wordLen; i++)
        {
            dst[i] = src[i];
        }
    }
    else
    {;}
}
void Crypto_uint32_t_Clear(uint32_t *a, uint32_t wordLen)
{
#if 1
    volatile uint32_t i = wordLen;

    while(0U != i)
    {
        a[--i] = 0;
    }
#else
    volatile uint32_t i = 0;
    for(i=0;i<wordLen;i++)
    {
        a[i] = 0;
    }
#endif
}
/* function: get real word lenth of big number a of max_words words
 * parameters:
 *     a -------------------------- input, big integer a
 *     max_words ------------------ input, max word length of a
 * return: real word length of big number a
 * caution:
 */
uint32_t Crypto_GetValidWords(uint32_t *a, uint32_t max_words)
{
    uint32_t i;

    for (i = max_words; i > 0U; i--)
    {
        if (0U != a[i - 1U])
        {
            return i;
        }
        else
        {;}
    }

    return 0;
}
/* function: compare big integer a and b
 * parameters:
 *     a -------------------------- input, big integer a
 *     aWordLen ------------------- input, word length of a
 *     b -------------------------- input, big integer b
 *     bWordLen ------------------- input, word length of b
 * return:
 *     0:a=b,   1:a>b,   -1: a<b
 * caution:
 */
int Crypto_uint32_t_BigNumCmp(uint32_t *a, uint32_t aWordLen, uint32_t *b, uint32_t bWordLen)
{
    uint32_t i;

    aWordLen = Crypto_GetValidWords(a, aWordLen);
    bWordLen = Crypto_GetValidWords(b, bWordLen);

    if(aWordLen > bWordLen)
    {
        return 1;
    }
    else if(aWordLen < bWordLen)
    {
        return -1;
    }
    else
    {
        //handle other;
    }

    i = aWordLen;
    while(0U != (i--))
    {
        if(a[i] > b[i])
        {
            return 1;
        }
        else if(a[i] < b[i])
        {
            return -1;
        }
        else
        {
            //handle other;
        }
    }

    return 0;
}

void Crypto_Memcpy(uint8_t *dst, uint8_t *src, uint32_t size)
{
#if 0
    while(size--)
    {
        *dst++ = *src++;
    }
#else
    uint32_t *aa = (uint32_t *)dst;
    uint32_t *bb = (uint32_t *)src;
    uint32_t i, count, tmp;

    if((0U != (CAST2uint32_t(dst) & 3U)) || (0U != (CAST2uint32_t(src) & 3U)))
    {
        while(0U != (size--))
        {
            *dst++ = *src++;
        }
    }
    else
    {
        count = size/4U;
        for(i=0; i<count; i++)
        {
            *aa++ = *bb++;
        }

        tmp = size&3U;
        if(0U != tmp)
        {
            dst = &(dst[size&(~0x03U)]);
            src = &(src[size&(~0x03U)]);
            while(0U != (tmp--))
            {
                *dst++ = *src++;
            }
        }
        else
        {;}
    }
#endif
}

void Crypto_MemSet(uint8_t *dst, uint8_t value, uint32_t size)
{
#if 0
    while(size--)
    {
        *dst++ = value;
    }
#else
    uint32_t i, count, tmp;

    tmp = ((uint32_t)dst) & 3U;
    if(0U != tmp)
    {
        if(size > 4U-tmp)
        {
            for(i=0U; i<4U-tmp; i++)
            {
                *dst++ = value;
            }
            size -= (4U-tmp);
        }
        else
        {
            for(i=0U; i<size; i++)
            {
                *dst++ = value;
            }
            return;
        }
    }
    else
    {;}

    count = size/4U;
    if(0U != count)
    {
        tmp = value;
        tmp = (tmp<<8)|value;
        tmp = (tmp<<8)|value;
        tmp = (tmp<<8)|value;
        for(i=0; i<count; i++)
        {
            *((uint32_t *)dst) = tmp;
            dst=&(dst[4]);
        }
    }
    else
    {;}

    tmp = size&3U;
    if(0U != tmp)
    {
        for(i=0; i<tmp; i++)
        {
            *dst++ = value;
        }
    }
    else
    {;}
#endif
}

uint8_t Crypto_MemCmp(uint8_t *m1, uint8_t *m2, uint32_t size)
{
    uint8_t c;

    while(0U != (size--))
    {
        c = ((*m1++) - (*m2++));
        if((uint8_t)0 != c)
        {
            return c;
        }
        else
        {;}
    }

    return 0;
}
void Crypto_PrintBufU8(uint8_t *buf, uint32_t byteLen, char *name)
{
    uint32_t i;

    (void)IMSG(" %s: 0x%x:0x%x (%d bytes)\n",name, buf,virt_to_phys(buf),byteLen);
#if 1 
    DHEXDUMP(buf,byteLen);
#else 
    for(i=0; i<byteLen; i++)
    {
        if(i%16 == 0 && i>0)
            IMSG("\n");
        //(void)IMSG("%02x", buf[byteLen-1-i]);
        IMSG("%02x ", buf[i]);
    }
#endif
}

void Crypto_PrintBufU32(uint32_t *buf, uint32_t wordLen, char *name)
{
    uint32_t i;

    (void)IMSG("%s: 0x%x\n",name, buf);//fflush(stdout);
#if 1 
    DHEXDUMP(buf,wordLen*4);
#else     
    for(i=0; i<wordLen; i++)
    {
        if(i%16 ==0 && i>0)
            (void)IMSG("\r\n");
        //(void)IMSG("%08x", buf[wordLen-1-i]);
        (void)IMSG("%08x ", buf[i]);//fflush(stdout);
    }
#endif
    (void)IMSG("\r\n");//fflush(stdout);
}

void Crypto_PrintBNBufU32(uint32_t *buf, uint32_t wordLen, char *name)
{
    uint32_t i;

    (void)IMSG("\r\n %08x %s: ", (uint32_t)buf, name);//fflush(stdout);
    for(i=0; i<wordLen; i++)
    {
        if(i%16 ==0 && i>0)
            (void)IMSG("\r\n");
        (void)IMSG("%08x ", buf[wordLen-1U-i]);
    }
    (void)IMSG("\r\n");//fflush(stdout);
}

void Crypto_BreakPoint(char *FuncName, uint32_t LineNum,uint32_t RetVal)
{
    uint32_t i = 0;

    while(i<100)
    {
        IMSG("\r\n %s:%d ret=%d\r\n",FuncName, LineNum,RetVal);
        i++;
    }
}

void Crypto_DumpData(uint8_t *buf, uint32_t byteLen, char *name,uint8_t bytetype)
{
#ifdef HSM_KM_DEBUG
    if(bytetype==1)
        Crypto_PrintBufU8(buf, byteLen, name);
    if(bytetype==4)
        Crypto_PrintBufU32(buf, byteLen, name);    
#endif
}
#if 0
void Crypto_DumpKeyData(uint16_t KeyId)
{
    uint32_t RetVal = HSM_ERROR;
	Hsm_KeyObj ObjPtr;
    Hsm_KeyPropertyType *KeyProps;
    uint16_t PubSizeW;
    uint16_t PriSizeW;
    uint16_t EltW;
    uint16_t ByteLen=0;

#ifndef HSM_KM_DEBUG
    return ;
#endif

	if (KeyId < HSM_KM_SYM_COUNT) {
		RetVal = Hsm_GetSymKeyObj(&ObjPtr, KeyId);
		if(RetVal == HSM_SUCCESS) {
			KeyProps = &ObjPtr.attr.Sym->Properties;
            IMSG("%s:keyByteLen=%d\r\n",__func__,(KeyProps->KeyBitLen>>3));
			Crypto_PrintBufU8(ObjPtr.attr.Sym->Data, (KeyProps->KeyBitLen>>3),"sym");
		}
	} else if (KeyId < HSM_KM_SYM_COUNT+HSM_KM_RSA_COUNT) {
		RetVal = Hsm_GetRsaKeyObj(&ObjPtr, KeyId);
		if(RetVal == HSM_SUCCESS) {
			KeyProps = &ObjPtr.attr.Rsa->Properties;
            RetVal = Hsm_GetRsaKeySize(KeyProps->KeyBitLen, &PubSizeW, &PriSizeW, &EltW);
            if(RetVal != HSM_SUCCESS) {
                IMSG("%s:inalid key size \r\n",__func__);
                return;       
            }
            
            ByteLen = (HSM_RSA_PUB_N_SIZEW_MAX<<2)+(HSM_RSA_PUB_E_SIZEW_MAX<<2)+(HSM_KEY_ELT_SIZE_MAX<<2)*5;
            IMSG("%s:NSize=%d; ESize=%d;Elt=%d;ByteLen=%d\r\n",__func__,PubSizeW<<2,PriSizeW<<2,(EltW<<2),ByteLen);
			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PUB_N_OFFSET], HSM_RSA_PUB_N_SIZEW_MAX, "rsa_n");
			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PUB_E_OFFSET], HSM_RSA_PUB_E_SIZEW_MAX, "rsa_e");
			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PRIV_P_OFFSET], HSM_KEY_ELT_SIZE_MAX, "rsa_p");
			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PRIV_Q_OFFSET], HSM_KEY_ELT_SIZE_MAX, "rsa_q");
			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PRIV_DP_OFFSET], HSM_KEY_ELT_SIZE_MAX, "rsa_dp");
 			Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PRIV_DQ_OFFSET], HSM_KEY_ELT_SIZE_MAX, "rsa_dq");
            Crypto_PrintBufU32(&ObjPtr.attr.Rsa->Data[HSM_RSA_PRIV_QINV_OFFSET], HSM_KEY_ELT_SIZE_MAX, "rsa_qiv");                               
		}
	} else if (KeyId < HSM_KM_SLOT_COUNT) {
		RetVal = Hsm_GetEccKeyObj(&ObjPtr, KeyId);
		if(RetVal == HSM_SUCCESS) {
			KeyProps = &ObjPtr.attr.Ecc->Properties;
            RetVal = Hsm_GetEccKeySize(KeyProps->KeyType, KeyProps->m.CurveType, &PubSizeW, &PriSizeW);
            if(RetVal != HSM_SUCCESS) {
                IMSG("%s:inalid key type \r\n",__func__);
                return;
            }
            ByteLen = HSM_ECC_PUB_SIZEB_MAX+HSM_ECC_PRI_SIZEB_MAX;
            IMSG("%s:PubSize=%d; PriSize=%d;ByteLen=%d\r\n",__func__, PubSizeW<<2, PriSizeW<<2, ByteLen);
            Crypto_PrintBufU8(&ObjPtr.attr.Ecc->Data[HSM_ECC_PUB_OFFSET], (PubSizeW<<2),"ecc_pub");
            Crypto_PrintBufU8(&ObjPtr.attr.Ecc->Data[HSM_ECC_PRI_OFFSET], (PriSizeW<<2),"ecc_pri");            
		}
	} else {
        IMSG("invalid key id=%d\n",KeyId);
    }
}
#endif
void Crypto_DumpKeyInfo(Hsm_KeyPropertyType *KeyProp)
{
    IMSG("KeyType=%d\r\n",KeyProp->KeyType);
    IMSG("CurveType=%d\r\n",KeyProp->m.CurveType);
    IMSG("KeyBitLen=%d\r\n",KeyProp->KeyBitLen);
    IMSG("KeyUsage=0x%x\r\n",KeyProp->KeyUsage);
    IMSG("KeyFlags=0x%x\r\n",KeyProp->KeyFlags);
    IMSG("KeyOwner=0x%x\r\n",KeyProp->KeyOwner);
}
void Crypto_DumpMsgEntry(Hsm_MsgSrvType *MsgEntry,void *PrivData)
{
    IMSG("SrvType=%d\r\n",MsgEntry->SrvType);
}
uint32_t Crypto_Hsm_GetCipherBlockSize(uint32_t algoType, uint32_t *blockSize)
{
	uint32_t size = 0;

	*blockSize = 16;

	return CRYPTO_HSM_SUCCESS;
}
uint32_t Crypto_Hsm_GetHashBlockSize(uint32_t Algo, uint32_t *Size)
{
	switch (Algo) {
	case HSM_HASH_SHA224:
	case HSM_HASH_SHA256:
	case HSM_HASH_SM3_256:
		*Size = 16<<2;
		break;

	case HSM_HASH_SHA384:
	case HSM_HASH_SHA512:
		*Size = 32<<2;
		break;

	case HSM_HASH_SHA3_224:
		*Size = 36<<2;
		break;

	case HSM_HASH_SHA3_256:
		*Size = 34<<2;
		break;

	case HSM_HASH_SHA3_384:
		*Size = 26<<2;
		break;

	case HSM_HASH_SHA3_512:
		*Size = 18<<2;
		break;

	default:
		return CRYPTO_HSM_ERROR;
	}

	return CRYPTO_HSM_SUCCESS;
}

uint32_t Crypto_Hsm_GetDigestSize(uint32_t algo, uint32_t *size)
{
	uint32_t digest_size = 0;

	switch (algo) {
	case HSM_HASH_SHA224:
	case HSM_HASH_SHA3_224:
		digest_size = 28;		
	case HSM_HASH_SHA256:
	case HSM_HASH_SHA3_256:
		digest_size = 32;
		break;
	case HSM_HASH_SHA384:
	case HSM_HASH_SHA3_384:
		digest_size =  48;
		break;
	case HSM_HASH_SHA512:
	case HSM_HASH_SHA3_512:
		digest_size =  64;
		break;
	case HSM_HASH_SM3_256:
		digest_size = 32;
		break;
	/*case TEE_ALG_AES_CBC_MAC_NOPAD:
	case TEE_ALG_AES_CBC_MAC_PKCS5:
	case TEE_ALG_AES_CMAC:
		digest_size = TEE_AES_BLOCK_SIZE;
		break;*/
	default:
		digest_size = 0;
		break;
	}

	if (!digest_size)
		return -1;

	*size = digest_size;

	return CRYPTO_HSM_SUCCESS;
}

/** 
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief: Eable device
 *
 * @param[in] Ipc_DeviceId: device id
 * @retval E_OK: Success
 * @retval 0x1: Failure
 * @data_read Ipc_DeviceEnable: Array whick marks whether the device is ebled.
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t Crypto_Hsm_GetRsaKeySize(uint16_t keyBit, uint16_t *nSizew, uint16_t *eSizew,uint16_t *eltSizew)
{
	uint32_t ret = 0;

    switch(keyBit) {
		case 4096:
			*eSizew   = HSM_RSA_PUB_E_SIZEW_MAX;
			*eltSizew = 64;
			*nSizew = *eltSizew*2;
            break;
		case 3072:
			*eSizew   = HSM_RSA_PUB_E_SIZEW_MAX;
			*eltSizew = 48;
			*nSizew = *eltSizew*2;
            break;
		case 2048:
			*eSizew   = HSM_RSA_PUB_E_SIZEW_MAX;
			*eltSizew = 32;
			*nSizew = *eltSizew*2;
            break;

        default:
			ret = 0x1;
    }
	
	return ret;
}
/** 
 * @NO{S01E29C01}
 * @ASIL{D}
 * @brief: Eable device
 *
 * @param[in] Ipc_DeviceId: device id
 * @retval E_OK: Success
 * @retval 0x1: Failure
 * @data_read Ipc_DeviceEnable: Array whick marks whether the device is ebled.
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t Crypto_Hsm_GetEccKeySize(Hsm_EccCurveType CurveType, uint16_t *pubSizew, uint16_t *priSizew,uint16_t *KeyBitLen)
{
	uint32_t ret = 0;

    switch(CurveType) {
		case HSM_ECC_CURVE_25519:
			*pubSizew = HSM_ED25519_PUB_KEY_SIZEW;
			*priSizew = HSM_ED25519_PRIV_KEY_SIZEW;
			*KeyBitLen = HSM_ED25519_KEY_SIZEB*8;
            break; 	
        case HSM_ECC_CURVE_SM2:
			*pubSizew = HSM_SM2_PUB_SIZEW;
			*priSizew = HSM_SM2_PRI_SIZEW;		
			*KeyBitLen = HSM_SM2_PRI_SIZEB*8;
            break;
        case HSM_ECC_CURVE_NIST_P256:
			*priSizew = HSM_P256_SIZEW;
			*pubSizew = HSM_P256_SIZEW*2;		
			*KeyBitLen = HSM_P256_BIT;
			break;
        case HSM_ECC_CURVE_NIST_P384:
			*priSizew = HSM_P384_SIZEW;
			*pubSizew = HSM_P384_SIZEW*2;		
			*KeyBitLen = HSM_P384_BIT;
			break;
        case HSM_ECC_CURVE_NIST_P521:
			*priSizew = HSM_P521_SIZEW;
			*pubSizew = HSM_P521_SIZEW*2;
			*KeyBitLen = HSM_P521_BIT;
			break;
        default:
			ret = 0x1;
    }
	return ret;
}

uint32_t Crypto_Hsm_KeyIdCheck(uint32_t KeyId)
{
	if(KeyId < HSM_KM_FIX_SLOT_NUM ||
	  (HSM_KM_SLOT_COUNT <= KeyId)) {
		return 1;
	}

	return 0;
}

void Crypto_Hsm_ProcessChannelResponse
(
    uint8_t            IpcInstance,
    uint8_t            IpcChanId,
    Hsm_MsgEntryType   *ResponseMsg,
    void*            CallBackParam
)
{
    Hsm_MsgEntryType *OutMsg = (Hsm_MsgEntryType *)CallBackParam;
    uint32_t ReqType;
    
    if (!ResponseMsg || !CallBackParam) {
        return ;
    }

	if(ResponseMsg->MsgEntry.ReplySize > sizeof(ResponseMsg->MsgEntry.HsmSrv)) {
		return HSM_RSP_IPC_REPLY_SIZE;
	}

	if(ResponseMsg->MsgEntry.ReplySize == 0) {
		Crypto_Memcpy((uint8_t *)OutMsg, (uint8_t *)ResponseMsg, sizeof(Hsm_MsgEntryType));
	}
    else {
        Crypto_Memcpy((uint8_t *)&OutMsg->MsgEntry.HsmSrv.CryptoReply, 
               (uint8_t *)&ResponseMsg->MsgEntry.HsmSrv.CryptoReply, 
               sizeof(Hsm_CryptoReply));
    }
	ReqType = ResponseMsg->MsgEntry.SrvType;
	switch (ReqType) {
		case HSM_SRV_KEYM:
			break;
		case HSM_SRV_CRYPTO:
			break;
		case HSM_SRV_TRNG:
        case HSM_SRV_INIT:
		case HSM_SRV_RECOVER:
		case HSM_SRV_SYS_AUTH:
		case HSM_SRV_RESPONSE:
		case HSM_SRV_EFUSE:
		case HSM_SRV_LIFECYCLE:
		case HSM_SRV_AUTOSENSE:
		case HSM_SRV_FWUPDATE:
		case HSM_SRV_HSMPT:
		case HSM_SRV_HOSTPT:
		case HSM_SRV_FUSA:
		case HSM_SRV_OTFCRC:
		case HSM_SRV_FREEZE_REQ:
			break;
		default:
            OutMsg->MsgEntry.Result = HSM_RSP_NOT_SUPPORTED;
			break;
	}

    return ;
}
#ifdef __cplusplus
}
#endif