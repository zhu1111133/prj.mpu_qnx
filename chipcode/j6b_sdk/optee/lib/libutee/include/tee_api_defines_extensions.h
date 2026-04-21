/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2014-2021, Linaro Limited
 * Copyright (c) 2021, SumUp Services GmbH
 */

#ifndef TEE_API_DEFINES_EXTENSIONS_H
#define TEE_API_DEFINES_EXTENSIONS_H

/*
 * API extended result codes as per TEE_Result IDs defined in GPD TEE
 * Internal Core API specification v1.1:
 *
 * 0x70000000 - 0x7FFFFFFF: Reserved for implementation-specific return
 *			    code providing non-error information
 * 0x80000000 - 0x8FFFFFFF: Reserved for implementation-specific errors
 *
 * TEE_ERROR_DEFER_DRIVER_INIT - Device driver failed to initialize because
 * the driver depends on a device not yet initialized.
 */
#define TEE_ERROR_DEFER_DRIVER_INIT	0x80000000

/*
 * TEE_ERROR_NODE_DISABLED - Device driver failed to initialize because it is
 * not allocated for TEE environment.
 */
#define TEE_ERROR_NODE_DISABLED		0x80000001

/*
 * HMAC-based Extract-and-Expand Key Derivation Function (HKDF)
 */

#define TEE_ALG_HKDF_MD5_DERIVE_KEY     0x800010C0
#define TEE_ALG_HKDF_SHA1_DERIVE_KEY    0x800020C0
#define TEE_ALG_HKDF_SHA224_DERIVE_KEY  0x800030C0
#define TEE_ALG_HKDF_SHA256_DERIVE_KEY  0x800040C0
#define TEE_ALG_HKDF_SHA384_DERIVE_KEY  0x800050C0
#define TEE_ALG_HKDF_SHA512_DERIVE_KEY  0x800060C0

#define TEE_TYPE_HKDF_IKM               0xA10000C0

#define TEE_ATTR_HKDF_IKM               0xC00001C0
#define TEE_ATTR_HKDF_SALT              0xD00002C0
#define TEE_ATTR_HKDF_INFO              0xD00003C0
#define TEE_ATTR_HKDF_OKM_LENGTH        0xF00004C0

/*
 * Concatenation Key Derivation Function (Concat KDF)
 * NIST SP 800-56A section 5.8.1
 */

#define TEE_ALG_CONCAT_KDF_SHA1_DERIVE_KEY    0x800020C1
#define TEE_ALG_CONCAT_KDF_SHA224_DERIVE_KEY  0x800030C1
#define TEE_ALG_CONCAT_KDF_SHA256_DERIVE_KEY  0x800040C1
#define TEE_ALG_CONCAT_KDF_SHA384_DERIVE_KEY  0x800050C1
#define TEE_ALG_CONCAT_KDF_SHA512_DERIVE_KEY  0x800060C1

#define TEE_TYPE_CONCAT_KDF_Z                 0xA10000C1

#define TEE_ATTR_CONCAT_KDF_Z                 0xC00001C1
#define TEE_ATTR_CONCAT_KDF_OTHER_INFO        0xD00002C1
#define TEE_ATTR_CONCAT_KDF_DKM_LENGTH        0xF00003C1

/*
 * PKCS #5 v2.0 Key Derivation Function 2 (PBKDF2)
 * RFC 2898 section 5.2
 * https://www.ietf.org/rfc/rfc2898.txt
 */

#define TEE_ALG_PBKDF2_HMAC_SHA1_DERIVE_KEY 0x800020C2

#define TEE_TYPE_PBKDF2_PASSWORD            0xA10000C2

#define TEE_ATTR_PBKDF2_PASSWORD            0xC00001C2
#define TEE_ATTR_PBKDF2_SALT                0xD00002C2
#define TEE_ATTR_PBKDF2_ITERATION_COUNT     0xF00003C2
#define TEE_ATTR_PBKDF2_DKM_LENGTH          0xF00004C2

/*
 * PKCS#1 v1.5 RSASSA pre-hashed sign/verify
 */

#define TEE_ALG_RSASSA_PKCS1_V1_5	0xF0000830

/*
 *  TDEA CMAC (NIST SP800-38B)
 */
#define TEE_ALG_DES3_CMAC	0xF0000613

/*
 *  SM4-XTS
 */
#define TEE_ALG_SM4_XTS 0xF0000414

#define HSM_KEY_ID_LENGTH		sizeof(int64_t)

#define TEE_ALG_AES_CFB                         0x10000510
#define TEE_ALG_AES_OFB                         0x10000610

#define TEE_ALG_AES_GMAC                        0x30000910

#define TEE_ALG_SM4_CFB                         0x10000514
#define TEE_ALG_SM4_OFB                         0x10000614
#define TEE_ALG_SM4_CMAC                        0x30000014
#define TEE_ALG_SM4_GMAC                        0x30000114
#define TEE_ALG_SM4_CCM                         0x40000014
#define TEE_ALG_SM4_GCM                         0x40000114

#define TEE_ALG_HMAC_SHA3_224                   0x30000008
#define TEE_ALG_HMAC_SHA3_256                   0x30000009
#define TEE_ALG_HMAC_SHA3_384                   0x3000000A
#define TEE_ALG_HMAC_SHA3_512                   0x3000000B

#define TEE_ALG_ECIES_P256  					0x60000350                  
#define TEE_ALG_ECIES_P384  					0x60000450                   
#define TEE_ALG_ECIES_P521  					0x60000550               

/* Algorithm Identifiers FOR HSM START */
#define TEE_ALG_HSM_TAG                             (0x0E000000U)
#define TEE_ALG_AES_ECB_NOPAD_HSM                   (TEE_ALG_AES_ECB_NOPAD|TEE_ALG_HSM_TAG) //1
#define TEE_ALG_AES_CBC_NOPAD_HSM                   (TEE_ALG_AES_CBC_NOPAD|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_CFB_HSM                         (TEE_ALG_AES_CFB|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_OFB_HSM                         (TEE_ALG_AES_OFB|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_CTR_HSM                         (TEE_ALG_AES_CTR|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_XTS_HSM                         (TEE_ALG_AES_XTS|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_ECB_NOPAD_HSM                   (TEE_ALG_SM4_ECB_NOPAD|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_CBC_NOPAD_HSM                   (TEE_ALG_SM4_CBC_NOPAD|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_CFB_HSM                         (TEE_ALG_SM4_CFB|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_OFB_HSM                         (TEE_ALG_SM4_OFB|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_CTR_HSM                         (TEE_ALG_SM4_CTR|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_XTS_HSM                         (TEE_ALG_SM4_XTS|TEE_ALG_HSM_TAG)//F
#define TEE_ALG_SHA224_HSM                          (TEE_ALG_SHA224|TEE_ALG_HSM_TAG)//5
#define TEE_ALG_SHA256_HSM                          (TEE_ALG_SHA256|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA384_HSM                          (TEE_ALG_SHA384|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA512_HSM                          (TEE_ALG_SHA512|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA3_224_HSM                        (TEE_ALG_SHA3_224|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA3_256_HSM                        (TEE_ALG_SHA3_256|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA3_384_HSM                        (TEE_ALG_SHA3_384|TEE_ALG_HSM_TAG)
#define TEE_ALG_SHA3_512_HSM                        (TEE_ALG_SHA3_512|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM3_HSM                             (TEE_ALG_SM3|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA224_HSM                     (TEE_ALG_HMAC_SHA224|TEE_ALG_HSM_TAG)//3
#define TEE_ALG_HMAC_SHA256_HSM                     (TEE_ALG_HMAC_SHA256|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA384_HSM                     (TEE_ALG_HMAC_SHA384|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA512_HSM                     (TEE_ALG_HMAC_SHA512|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA3_224_HSM                   (TEE_ALG_HMAC_SHA3_224|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA3_256_HSM                   (TEE_ALG_HMAC_SHA3_256|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA3_384_HSM                   (TEE_ALG_HMAC_SHA3_384|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SHA3_512_HSM                   (TEE_ALG_HMAC_SHA3_512|TEE_ALG_HSM_TAG)
#define TEE_ALG_HMAC_SM3_HSM                        (TEE_ALG_HMAC_SM3|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_CMAC_HSM                        (TEE_ALG_AES_CMAC|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_CMAC_HSM                        (TEE_ALG_SM4_CMAC|TEE_ALG_HSM_TAG)
#define TEE_ALG_AES_CCM_HSM                         (TEE_ALG_AES_CCM|TEE_ALG_HSM_TAG)//4
#define TEE_ALG_AES_GCM_HSM                         (TEE_ALG_AES_GCM|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_CCM_HSM                         (TEE_ALG_SM4_CCM|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM4_GCM_HSM                         (TEE_ALG_SM4_GCM|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSASSA_PKCS1_V1_5_SHA256_HSM        (TEE_ALG_RSASSA_PKCS1_V1_5_SHA256|TEE_ALG_HSM_TAG) //7
#define TEE_ALG_RSASSA_PKCS1_V1_5_SHA384_HSM        (TEE_ALG_RSASSA_PKCS1_V1_5_SHA384|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSASSA_PKCS1_V1_5_SHA512_HSM        (TEE_ALG_RSASSA_PKCS1_V1_5_SHA512|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256_HSM    (TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384_HSM    (TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512_HSM    (TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSAES_PKCS1_V1_5_HSM                (TEE_ALG_RSAES_PKCS1_V1_5|TEE_ALG_HSM_TAG) //6
#define TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256_HSM    (TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384_HSM    (TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384|TEE_ALG_HSM_TAG)
#define TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512_HSM    (TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512|TEE_ALG_HSM_TAG)
#define TEE_ALG_ECDSA_P256_HSM                      (TEE_ALG_ECDSA_P256|TEE_ALG_HSM_TAG)
#define TEE_ALG_ECDSA_P384_HSM                      (TEE_ALG_ECDSA_P384|TEE_ALG_HSM_TAG)
#define TEE_ALG_ECDSA_P521_HSM                      (TEE_ALG_ECDSA_P521|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM2_PKE_HSM                         (TEE_ALG_SM2_PKE|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM2_DSA_SM3_HSM                     (TEE_ALG_SM2_DSA_SM3|TEE_ALG_HSM_TAG)
#define TEE_ALG_ED25519_HSM                         (TEE_ALG_ED25519|TEE_ALG_HSM_TAG)
#define TEE_ALG_ED448_HSM                           (TEE_ALG_ED448|TEE_ALG_HSM_TAG)

#define TEE_ALG_ECDH_P256_HSM                       (TEE_ALG_ECDH_P256|TEE_ALG_HSM_TAG)
#define TEE_ALG_ECDH_P384_HSM                       (TEE_ALG_ECDH_P384|TEE_ALG_HSM_TAG)
#define TEE_ALG_ECDH_P521_HSM                       (TEE_ALG_ECDH_P521|TEE_ALG_HSM_TAG)
#define TEE_ALG_SM2_KEP_HSM                         (TEE_ALG_SM2_KEP|TEE_ALG_HSM_TAG)
#define TEE_ALG_X25519_HSM                          (TEE_ALG_X25519|TEE_ALG_HSM_TAG)
#define TEE_ALG_X448_HSM                            (TEE_ALG_X448|TEE_ALG_HSM_TAG)

/* Algorithm Identifiers FOR HSM END */

#define TEE_TYPE_SM9_DSA_PUBLIC_KEY         0xA000004a
#define TEE_TYPE_SM9_DSA_KEYPAIR            0xA100004a
#define TEE_TYPE_SM9_KEP_PUBLIC_KEY         0xA000004b
#define TEE_TYPE_SM9_KEP_KEYPAIR            0xA100004b
#define TEE_TYPE_SM9_PKE_PUBLIC_KEY         0xA000004c
#define TEE_TYPE_SM9_PKE_KEYPAIR            0xA100004c
#define TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY     0xA000004d
#define TEE_TYPE_SM9_TEM_KEP_KEYPAIR        0xA100004d

#define TEE_TYPE_FDE_DERIVE_KEY             0xA00000EE

#define TEE_ATTR_RSA_KEYID        			0xF0000330

#define TEE_ATTR_ECC_KEYID           		0xF0000341

#define TEE_ATTR_SM2_DSA_ID                 0xD0000646

#define TEE_ATTR_ECC_EPHEMERAL_PUBLIC_KEYID   0xF0000B46

#define TEE_ATTR_ED25519_KEYID       		0xF0000843

#define TEE_ATTR_X25519_KEYID        		0xF0000A44

#define TEE_ATTR_ED448_PUBLIC_VALUE       	0xD0000C51
#define TEE_ATTR_ED448_KEYID       			0xF0000D51
#define TEE_ATTR_ED448_PRIVATE_VALUE      	0xC0000D51

#define TEE_ATTR_X448_KEYID        			0xF0001052

#define TEE_ATTR_HSM_CRYPTO             	0xF0001000
#define TEE_ATTR_OPTEE_KEYID             	0xF0001001
/*
 * Implementation-specific object storage constants
 */

/* Storage is provided by the Rich Execution Environment (REE) */
#define TEE_STORAGE_PRIVATE_REE	 0x80000000
/* Storage is the Replay Protected Memory Block partition of an eMMC device */
#define TEE_STORAGE_PRIVATE_RPMB 0x80000100
/* Was TEE_STORAGE_PRIVATE_SQL, which isn't supported any longer */
#define TEE_STORAGE_PRIVATE_SQL_RESERVED  0x80000200

/*
 * Extension of "Memory Access Rights Constants"
 * #define TEE_MEMORY_ACCESS_READ             0x00000001
 * #define TEE_MEMORY_ACCESS_WRITE            0x00000002
 * #define TEE_MEMORY_ACCESS_ANY_OWNER        0x00000004
 *
 * TEE_MEMORY_ACCESS_NONSECURE : if set TEE_CheckMemoryAccessRights()
 * successfully returns only if target vmem range is mapped non-secure.
 *
 * TEE_MEMORY_ACCESS_SECURE : if set TEE_CheckMemoryAccessRights()
 * successfully returns only if target vmem range is mapped secure.

 */
#define TEE_MEMORY_ACCESS_NONSECURE          0x10000000
#define TEE_MEMORY_ACCESS_SECURE             0x20000000

/*
 * Implementation-specific login types
 */

/* Private login method for REE kernel clients */
#define TEE_LOGIN_REE_KERNEL		0x80000000

#endif /* TEE_API_DEFINES_EXTENSIONS_H */
