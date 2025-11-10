/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        smmu_v3.h
 * @brief       header file template
 * @details     header file to reference
 * @todo
 * @author      yan.xiu@horizon.ai
 * @date        2022-11-15
 * @version     v1.0.0
 */

#ifndef _HSM_KEY_IMAGE_H_
#define _HSM_KEY_IMAGE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

#include "hsm/hsm_km_interface.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
typedef struct {
	Hsm_KeyType KeyType;   	    /**< Key type */
	union {
		Hsm_EccCurveType  CurveType;   /**< Curve type needed by Ecc algo */
		Hsm_HashAlgoType  HmacMode;    /**< Hash algo needed by hmac;NA */
		Hsm_SymModeType   Modes;       /**< Mode for symmetric;NA */
	} m;
	uint16_t          KeyBitLen;    /**< Length in bit of key */
	uint8_t           Pad[3];
	Hsm_KeyUsageType     KeyUsage;
    Hsm_KeyFlagType     KeyFlags;     /**< Flags of key rights */
	Hsm_CoreTypeType  KeyOwner;     /**< Owner core of key */
	uint32_t          SessionId;    /**< Owner channel of key */
	uint8_t           Reserve[4];   /**< Reserve for future */
} Hsm_KeyPropertyType11;

/**
 * @struct Hsm_KImageHeadType
 * @brief KeyImage Header
 * @NO{S06E11C01}
 */
typedef struct
{
	uint32_t MagicNo; /**< 0x1001 */
	uint32_t Version; /**< 0x00 */
    uint32_t KeyNum;  /* key count in the key image */
    uint32_t DataOffset;   /* start addr of key material;align 4 bytes */
    uint32_t DataLen;
	uint32_t DataTagOffset;    /* start addr of key image tag */
    uint32_t DataTagLen;
} Hsm_KImageHeadType;
/**
 * @struct Hsm_KImageDataType
 * @brief KeyData Header in key image
 * @NO{S06E11C01}
 */
typedef struct
{
	uint32_t MagicNo; /**< 0x2001 */
    uint32_t KeyNo;
    Hsm_KeyType KeyType;
    Hsm_EccCurveType  CurveType;
    uint16_t          KeyBitLen;    /**< Length in bit of key */
    uint16_t          KeyElmLen[3]; /**<          INPUT: Length of key element.
								     *           A asymmetric private key should always be imported together with the public key.
								     *           - KeyElmLen[0]:
								     *              - RSA public modulus n (big-endian).n=HSM_RSA_PUB_N_SIZEW_MAX
								     *              - ECC the x- and y-coordinate of the public key must be passed one after another
								     *                    (the byte length of the stored value of the public key must be twice the byte length of the prime p)
								     *              - ED25519 point x.
								     *           - KeyElmLen[1]: HSM_RSA_PUB_E_SIZEW_MAX
								     *              - RSA public exponent e (big-endian).
								     *				- RSA e=HSM_RSA_PUB_E_SIZEW_MAX
								     *              - ECC/ED25519 private scalar (big-endian).
								     *           - KeyElmLen[2]:
								     *              - RSA private exponent d (big-endian).HSM_RSA_PRIV_P_SIZEW_MAX
								     *				- RSA p/q/dp/dq/qinv=HSM_RSA_PRIV_P_SIZEW_MAX|HSM_RSA_PRIV_Q_SIZEW_MAX|HSM_RSA_PRIV_DP_SIZEW_MAX|HSM_RSA_PRIV_DQ_SIZEW_MAX|HSM_RSA_PRIV_QINV_OFFSET
								     *              - The symmetric key (e.g AES, HMAC).
								     */
	Hsm_KeyUsageType     KeyUsage;
    Hsm_KeyFlagType     KeyFlags;     /**< Flags of key rights */
	Hsm_CoreTypeType  KeyOwner;     /**< Owner core of key;NA */
    uint8_t           KeyMaterial[0];
} Hsm_KImageDataType;
/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

#endif  // _HSM_KEY_IMAGE_H_