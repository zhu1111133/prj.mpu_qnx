/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 /**
 * @file hsm_provider.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_H
#define HSM_PROVIDER_H

#ifdef __cplusplus
	extern "C" {
#endif

#define SN_sm4_gcm              "SM4-GCM"				 /**< SN sm4 gcm */
#define LN_sm4_gcm              "sm4-gcm"				 /**< LN sm4 gcm */
#define NID_sm4_gcm             1195					 /**< NID sm4 gcm */
#define OBJ_sm4_gcm             OBJ_sm_scheme,104L,8L	 /**< OBJ sm4 gcm */

#define SN_sm4_ccm              "SM4-CCM"				 /**< SN sm4 ccm */
#define LN_sm4_ccm              "sm4-ccm"				 /**< LN sm4 ccm */
#define NID_sm4_ccm             1196					 /**< NID sm4 ccm */
#define OBJ_sm4_ccm             OBJ_sm_scheme,104L,9L	 /**< OBJ sm4 ccm */

#define SN_sm4_xts              "SM4-XTS"				 /**< SN sm4 xts */
#define LN_sm4_xts              "sm4-xts"				 /**< LN sm4 xts */
#define NID_sm4_xts             1197					 /**< NID sm4 xts */
#define OBJ_sm4_xts             OBJ_sm_scheme,104L,10L	 /**< OBJ sm4 xts */

#define HSM_PROVIDER_DGST_SHA224            "SHA2-224"	 /**< hsm povider digest sha224 */
#define HSM_PROVIDER_DGST_SHA256            "SHA2-256"	 /**< hsm povider digest sha256 */
#define HSM_PROVIDER_DGST_SHA384            "SHA2-384"	 /**< hsm povider digest sha384 */
#define HSM_PROVIDER_DGST_SHA512            "SHA2-512"	 /**< hsm povider digest sha512 */
#define HSM_PROVIDER_DGST_SHA3_224          "SHA3-224"	 /**< hsm povider digest sha3 224 */
#define HSM_PROVIDER_DGST_SHA3_256          "SHA3-256"	 /**< hsm povider digest sha3 256 */
#define HSM_PROVIDER_DGST_SHA3_384          "SHA3-384"	 /**< hsm povider digest sha3 384 */
#define HSM_PROVIDER_DGST_SHA3_512          "SHA3-512"	 /**< hsm povider digest sha3 512 */
#define HSM_PROVIDER_DGST_SM3               "SM3"		 /**< hsm povider digest sm3 */

#define HSM_PROVIDER_CCM_AES_128            "AES-128-CCM"	 /**< hsm povider ccm aes 128 */
#define HSM_PROVIDER_CCM_AES_192            "AES-192-CCM"	 /**< hsm povider ccm aes 192 */
#define HSM_PROVIDER_CCM_AES_256            "AES-256-CCM"	 /**< hsm povider ccm aes 256 */
#define HSM_PROVIDER_CCM_AES_SM4            "AES-SM4-CCM"	 /**< hsm povider ccm aes sm4 */

#define HSM_PROVIDER_GCM_AES_128            "AES-128-GCM"	 /**< hsm povider gcm aes 128 */
#define HSM_PROVIDER_GCM_AES_192            "AES-192-GCM"	 /**< hsm povider gcm aes 192 */
#define HSM_PROVIDER_GCM_AES_256            "AES-256-GCM"	 /**< hsm povider gcm aes 256 */
#define HSM_PROVIDER_GCM_AES_SM4            "AES-SM4-GCM"	 /**< hsm povider gcm aes sm4 */

#define HSM_PROVIDER_ECC_ECDSA_P256         "HSM-ECC-ECDSA-P256"	 /**< hsm povider ecc ecdsa p256 */
#define HSM_PROVIDER_ECC_ECDSA_P384         "HSM-ECC-ECDSA-P384"	 /**< hsm povider ecc ecdsa p384 */
#define HSM_PROVIDER_ECC_ECDSA_P521         "HSM-ECC-ECDSA-P521"	 /**< hsm povider ecc ecdsa p521 */
#define HSM_PROVIDER_ECC_ECDH_P256          "HSM-ECC-ECDH-P256"		 /**< hsm povider ecc ecdh p256 */
#define HSM_PROVIDER_ECC_ECDH_P384          "HSM-ECC-ECDH-P384"		 /**< hsm povider ecc ecdh p384 */
#define HSM_PROVIDER_ECC_ECDH_P521          "HSM-ECC-ECDH-P521"		 /**< hsm povider ecc ecdh p521 */
#define HSM_PROVIDER_ECC_SM2                "HSM-ECC-SM2"	         /**< hsm povider ecc sm2 */

#define HSM_PROVIDER_ECX_X25519             "HSM-ECX-X25519"	 /**< hsm povider ecx x25519 */
#define HSM_PROVIDER_ECX_X448               "HSM-ECX-X448"		 /**< hsm povider ecx x448 */

#define HSM_PROVIDER_RSA                    "HSM-RSA"			 /**< hsm povider rsa */

#define HSM_PROVIDER_CMAC_AES_128           "HSM-CMAC-AES-128"	 /**< hsm povider aes 128 */
#define HSM_PROVIDER_CMAC_AES_192           "HSM-CMAC-AES-192"	 /**< hsm povider aes 192 */
#define HSM_PROVIDER_CMAC_AES_256           "HSM-CMAC-AES-256"	 /**< hsm povider aes 256 */
#define HSM_PROVIDER_CMAC_AES_SM4           "HSM-CMAC-AES-SM4"	 /**< hsm povider aes sm4 */

#define HSM_PROVIDER_HMAC_SHA224            "HSM-HMAC-SHA224"	 /**< hsm povider hmac sha224 */
#define HSM_PROVIDER_HMAC_SHA256            "HSM-HMAC-SHA256"	 /**< hsm povider hmac sha256 */
#define HSM_PROVIDER_HMAC_SHA384            "HSM-HMAC-SHA384"	 /**< hsm povider hmac sha384 */
#define HSM_PROVIDER_HMAC_SHA512            "HSM-HMAC-SHA512"	 /**< hsm povider hmac sha512 */
#define HSM_PROVIDER_HMAC_SHA3_224          "HSM-HMAC-SHA3-224"	 /**< hsm povider hmac sha3 224 */
#define HSM_PROVIDER_HMAC_SHA3_256          "HSM-HMAC-SHA3-256"	 /**< hsm povider hmac sha3 256*/
#define HSM_PROVIDER_HMAC_SHA3_384          "HSM-HMAC-SHA3-384"	 /**< hsm povider hmac sha3 384*/
#define HSM_PROVIDER_HMAC_SHA3_512          "HSM-HMAC-SHA3-512"	 /**< hsm povider hmac sha3 512*/
#define HSM_PROVIDER_HMAC_SM3               "HSM-HMAC-SM3"		 /**< hsm povider hmac sha sm3 */

#define HSM_PROVIDER_EDDSA_ED25519          "HSM-EDDSA-ED25519"	 /**< hsm povider eddsa ed25519 */
#define HSM_PROVIDER_EDDSA_ED448            "HSM-EDDSA-ED448"	 /**< hsm povider eddsa ed448 */

#define HSM_PROVIDER_CIPHER_ECB_AES_128     "AES-128-ECB"	 /**< hsm povider cipher ecb aes 128 */
#define HSM_PROVIDER_CIPHER_ECB_AES_192     "AES-192-ECB"	 /**< hsm povider cipher ecb aes 192 */
#define HSM_PROVIDER_CIPHER_ECB_AES_256     "AES-256-ECB"	 /**< hsm povider cipher ecb aes 256 */
#define HSM_PROVIDER_CIPHER_CBC_AES_128     "AES-128-CBC"	 /**< hsm povider cipher cbc aes 128 */
#define HSM_PROVIDER_CIPHER_CBC_AES_192     "AES-192-CBC"	 /**< hsm povider cipher cbc aes 192 */
#define HSM_PROVIDER_CIPHER_CBC_AES_256     "AES-256-CBC"	 /**< hsm povider cipher cbc aes 256 */
#define HSM_PROVIDER_CIPHER_CTR_AES_128     "AES-128-CTR"	 /**< hsm povider cipher ctr aes 128 */
#define HSM_PROVIDER_CIPHER_CTR_AES_192     "AES-192-CTR"	 /**< hsm povider cipher ctr aes 192 */
#define HSM_PROVIDER_CIPHER_CTR_AES_256     "AES-256-CTR"	 /**< hsm povider cipher ctr aes 256 */
#define HSM_PROVIDER_CIPHER_CFB_AES_128     "AES-128-CFB"	 /**< hsm povider cipher cfb aes 128 */
#define HSM_PROVIDER_CIPHER_CFB_AES_192     "AES-192-CFB"	 /**< hsm povider cipher cfb aes 192 */
#define HSM_PROVIDER_CIPHER_CFB_AES_256     "AES-256-CFB"	 /**< hsm povider cipher cfb aes 256 */
#define HSM_PROVIDER_CIPHER_OFB_AES_128     "AES-128-OFB"	 /**< hsm povider cipher ofb aes 128 */
#define HSM_PROVIDER_CIPHER_OFB_AES_192     "AES-192-OFB"	 /**< hsm povider cipher ofb aes 192 */
#define HSM_PROVIDER_CIPHER_OFB_AES_256     "AES-256-OFB"	 /**< hsm povider cipher ofb aes 256 */
#define HSM_PROVIDER_CIPHER_XTS_AES_128     "AES-128-XTS"	 /**< hsm povider cipher xts aes 128 */
#define HSM_PROVIDER_CIPHER_XTS_AES_256     "AES-256-XTS"	 /**< hsm povider cipher xts aes 256 */
#define HSM_PROVIDER_CIPHER_ECB_SM4         "SM4-ECB"		 /**< hsm povider cipher ecb sm4 */
#define HSM_PROVIDER_CIPHER_CBC_SM4         "SM4-CBC"		 /**< hsm povider cipher cbc sm4 */
#define HSM_PROVIDER_CIPHER_CTR_SM4         "SM4-CTR"		 /**< hsm povider cipher ctr sm4 */
#define HSM_PROVIDER_CIPHER_CFB_SM4         "SM4-CFB"		 /**< hsm povider cipher cfb sm4 */
#define HSM_PROVIDER_CIPHER_OFB_SM4         "SM4-OFB"		 /**< hsm povider cipher ofb sm4 */
#define HSM_PROVIDER_CIPHER_XTS_SM4         "SM4-XTS"		 /**< hsm povider cipher xts sm4 */

#define OSSL_HSM_EDDSA_CONTEXT          "eddsa-context"	 	/**< hsm eddsa context */
#define OSSL_HSM_EDDSA_PHFLAG           "eddsa-phflag"	 	/**< hsm eddsa ph flag */
#define OSSL_HSM_CIPHER_STREAM          "cipher-stream"		/**< hsm cipher stream */
#define OSSL_HSM_ECC_SM2_UID             "sm2-user-id"		/**< hsm sm2 user id */
#define OSSL_HSM_ECC_SM2_LOCAL_EPH_KEY   "sm2-local-eph-keyid,"		/**< hsm local eph key id */
#define OSSL_HSM_ECC_SM2_PEER_EPH_KEY    "sm2-peer-eph-keyid"		/**< hsm peer eph key id */
#define OSSL_HSM_ECC_SM2_INITIATOR_ID    "sm2-initiator-id"		    /**< hsm sm2 initiator id */
#define OSSL_HSM_ECC_SM2_RESPONDER_ID    "sm2-responder-id"		    /**< hsm sm2 responder id */
#define OSSL_HSM_ECC_SM2_ROLE            "sm2-role"		            /**< hsm sm2 role id */

#define SM2_INITIATOR        0		/**< initiator role of SM2 key exchange */
#define SM2_RESPONDER        1		/**< responder role of SM2 key exchange */

const EVP_CIPHER *EVP_sm4_xts(void);
const EVP_CIPHER *EVP_sm4_gcm(void);
const EVP_CIPHER *EVP_sm4_ccm(void);

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_COMMON_H */
