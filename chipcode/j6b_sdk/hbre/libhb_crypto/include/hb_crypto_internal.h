//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
 
/**
 * @file hb_crypto.h
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#ifndef __HB_CRYPTO_INTERNAL_H__
#define __HB_CRYPTO_INTERNAL_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <hb_st_key_manager.h>
#include <logging.h>

#ifdef LOG_TAG
#undef LOG_TAG
#endif

#define LOG_TAG 				"[libhb_crypto]"

#ifdef Log_Debug
#undef Log_Debug
#endif

#define	DEBUG 1

#ifdef DEBUG
#define Log_Debug(...) 			ALOGD(__VA_ARGS__);
#else
#define Log_Debug
#endif

#ifdef Log_Error
#undef Log_Error
#endif

#define Log_Error(...) 			ALOGE(__VA_ARGS__);

#define HSM_KEY_ID_LENGTH		(uint32_t)sizeof(key_serial_t)

#define HSM_GMAC_LENGTH			16U
#define HSM_AES_BLOCK_SIZE		16U

#define SM3_DIGEST_SIZE			32U

#define ECIES_MAX_PADDING_SIZE	197U
#define ECIES_MAX_HMAC_KEY_SIZE	128U
#define ECIES_MIN_HMAC_KEY_SIZE	10U

#define SM9_ENC_PADDING_SIZE	96U
#define SM9_SIGNATURE_SIZE		97U

#define SZ_1K                   0x400U
#define SZ_4K                   0x1000U
#define SZ_8K                   0x2000U
#define SZ_16K                  0x4000U
#define SZ_64K                  0x10000U
#define SZ_1M                   0x100000U

#define MAX_PROCRSS_SIZE		SZ_4K		/**< maximum length of data processed in one operation */

#define ROUNDUP(x, y)		((((x) + (y) - 1U) / (y)) * (y))
#define ROUNDDOWN(x, y)		(((x) / (y)) * (y))

/**
 *  For coverity.
 */
#undef TEEC_SUCCESS
#undef TEEC_ERROR_STORAGE_NOT_AVAILABLE
#undef TEEC_ERROR_GENERIC
#undef TEEC_ERROR_ACCESS_DENIED
#undef TEEC_ERROR_CANCEL
#undef TEEC_ERROR_ACCESS_CONFLICT
#undef TEEC_ERROR_EXCESS_DATA
#undef TEEC_ERROR_BAD_FORMAT
#undef TEEC_ERROR_BAD_PARAMETERS
#undef TEEC_ERROR_BAD_STATE
#undef TEEC_ERROR_ITEM_NOT_FOUND
#undef TEEC_ERROR_NOT_IMPLEMENTED
#undef TEEC_ERROR_NOT_SUPPORTED
#undef TEEC_ERROR_NO_DATA
#undef TEEC_ERROR_OUT_OF_MEMORY
#undef TEEC_ERROR_BUSY
#undef TEEC_ERROR_COMMUNICATION
#undef TEEC_ERROR_SECURITY
#undef TEEC_ERROR_SHORT_BUFFER
#undef TEEC_ERROR_EXTERNAL_CANCEL
#undef TEEC_ERROR_TARGET_DEAD
#undef TEEC_ERROR_STORAGE_NO_SPACE

/**
 *  Standard defined error codes.
 */
#define TEEC_SUCCESS                       0x00000000U
#define TEEC_ERROR_STORAGE_NOT_AVAILABLE   0xF0100003U
#define TEEC_ERROR_GENERIC                 0xFFFF0000U
#define TEEC_ERROR_ACCESS_DENIED           0xFFFF0001U
#define TEEC_ERROR_CANCEL                  0xFFFF0002U
#define TEEC_ERROR_ACCESS_CONFLICT         0xFFFF0003U
#define TEEC_ERROR_EXCESS_DATA             0xFFFF0004U
#define TEEC_ERROR_BAD_FORMAT              0xFFFF0005U
#define TEEC_ERROR_BAD_PARAMETERS          0xFFFF0006U
#define TEEC_ERROR_BAD_STATE               0xFFFF0007U
#define TEEC_ERROR_ITEM_NOT_FOUND          0xFFFF0008U
#define TEEC_ERROR_NOT_IMPLEMENTED         0xFFFF0009U
#define TEEC_ERROR_NOT_SUPPORTED           0xFFFF000AU
#define TEEC_ERROR_NO_DATA                 0xFFFF000BU
#define TEEC_ERROR_OUT_OF_MEMORY           0xFFFF000CU
#define TEEC_ERROR_BUSY                    0xFFFF000DU
#define TEEC_ERROR_COMMUNICATION           0xFFFF000EU
#define TEEC_ERROR_SECURITY                0xFFFF000FU
#define TEEC_ERROR_SHORT_BUFFER            0xFFFF0010U
#define TEEC_ERROR_EXTERNAL_CANCEL         0xFFFF0011U
#define TEEC_ERROR_TARGET_DEAD             0xFFFF3024U
#define TEEC_ERROR_STORAGE_NO_SPACE        0xFFFF3041U


#ifdef __cplusplus
}
#endif

#endif /* __HB_CRYPTO_INTERNAL_H__ */
