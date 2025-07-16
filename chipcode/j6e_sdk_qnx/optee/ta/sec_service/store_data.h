/************************************************************************
 * FILE         : store_data.h
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : header of data storage
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef TA_SEC_SERVICE_STORE_DATA_H_
#define TA_SEC_SERVICE_STORE_DATA_H_

#include <inttypes.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#define SEC_SERVICE_MAX_BUFFER_SIZE 4096
#define PUBLIC_KEY_ID 0x14
#define PUBLIC_KEY_LEN 292
#define PUBLIC_KEY_CHECKSUM_LEN 32

#define VBF_DIGEST_LEN 32
#define VBF_SIG_LEN 256
#define VBF_VERIFY_DATA_LEN VBF_DIGEST_LEN + VBF_SIG_LEN
#define RSA_MODULUS_SIZE 256  // 2048 bit modulus => 256 bytes
#define RSA_EXPONENT_SIZE 4   // e (exponent)

#define USE_REE_STORAGE 1
#define REWRITE_ENABLE 1

#define SEC_DATA_EXISTS 0x01
#define SEC_DATA_NOT_EXISTS 0x00
#define ERR_SEC_DATA_REWRITE 0x02

#define DEV_ROOT_CA_ID 0x1A
#define PROD_ROOT_CA_ID 0x1B

#define TLS_DIGEST_LEN 32
#define TLS_SIG_LEN 256
#define TLS_KEY_ID 0x16

#define TLS_KEY_NAME "SEC_TLS_KEY"
#define KEY_STORAGE_LABLE "SEC_KEY_"

#define HSM_LIFECYCLE_OHP 4

/**
 * @brief Internal Interface of Check Secure Data Exists.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] label: storage file label
 * @return 0 for success, others for failure
 */
TEE_Result CheckSecFileExists(uint32_t storage_type, const char *label);

/**
 * @brief Internal Interface of Get Secure Data Size.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] label: storage file label
 * @param [out] file_size: output data length
 * @return 0 for success, others for failure
 */
TEE_Result GetSecFileSize(uint32_t storage_type, const char *lable,
                          uint32_t *file_size);

// TEE_Result EraseSFSFile(const char *label);

/**
 * @brief Internal Interface of Read Secure Data.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] label: storage file label
 * @param [out] data: output data buffer
 * @param [out] data_len: output data length
 * @return 0 for success, others for failure
 */
TEE_Result ReadSecDataInternal(uint32_t storage_type, const char *label,
                               void *data, uint32_t *data_len);

/**
 * @brief Internal Interface of Read Secure Data.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] label: storage file label
 * @param [out] data: output data buffer
 * @param [out] data_len: output data length
 * @return 0 for success, others for failure
 */
TEE_Result ReadSecDataInternalWithoutLog(uint32_t storage_type,
                                         const char *label, void *data,
                                         uint32_t *data_len);
/**
 * @brief Internal Interface of Store Secure Data.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] label: storage file label
 * @param [in] data: input data buffer
 * @param [in] data_len: input data length
 * @return 0 for success, others for failure
 */
TEE_Result WriteSecDataInternal(uint32_t storage_type, const char *label,
                                const void *data, const uint32_t data_sz);

/**
 * @brief Function of Store Secure Data.
 * @param [inout] inout_value: in: storage_type; out: return status.
 * @param [in] key_id: key storage index
 * @param [in] rewrite_flag: 1:enable; 0: disable
 * @param [in] data: input data buffer
 * @param [in] data_len: input data length
 * @return 0 for success, others for failure
 */
TEE_Result StoreSecData(uint32_t *inout_value, uint32_t key_id,
                        uint32_t rewrite_flag, const void *data,
                        const uint32_t data_sz);

/**
 * @brief Function of Get Secure Data, Debug Only
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] key_id: key storage index
 * @param [out] data: output data buffer
 * @param [out] data_len: output data length
 * @return 0 for success, others for failure
 */
TEE_Result GetSecData(uint32_t storage_type, uint32_t key_id, void *data,
                      uint32_t *data_len);

/**
 * @brief Function of Get Secure Data without any log printed, Debug Only
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] key_id: key storage index
 * @param [out] data: output data buffer
 * @param [out] data_len: output data length
 * @return 0 for success, others for failure
 */
TEE_Result GetSecDataWithoutLog(uint32_t storage_type, uint32_t key_id,
                                void *data, uint32_t *data_len);
/**
 * @brief Function of Get Public Key Checksum.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] key_id: key storage index
 * @param [out] data: output data buffer
 * @param [out] data_len: output data length
 * @return 0 for success, others for failure
 */
TEE_Result GetPubkeyCheckSum(uint32_t storage_type, uint32_t key_id, void *data,
                             uint32_t *data_len);

/**
 * @brief Function of Get secure data status.
 * @param [inout] inout_value: in: storage_type; out: return status.
 * @param [in] key_id: key storage index
 * @return 0 for success, others for failure
 */
TEE_Result GetSecDataStatus(uint32_t *inout_value, uint32_t key_id);

/**
 * @brief Function of Verify Signature by GP.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] key_id: key storage index
 * @param [in] data: input data buffer
 * @param [in] data_len: input data length
 * @return 0 for success, others for failure
 */
TEE_Result VerifyVBFSignature(uint32_t storage_type, uint32_t key_id,
                              uint32_t __unused algo, const void *data,
                              uint32_t data_len);

/**
 * @brief Function of Verify Signature by KMS.
 * @param [in] storage_type: 1:REE, 0:RPMB
 * @param [in] key_id: key storage index
 * @param [in] data: input data buffer
 * @param [in] data_len: input data length
 * @return 0 for success, others for failure
 */
TEE_Result VerifyVBFSignatureByKMS(uint32_t storage_type, uint32_t key_id,
                                   uint32_t __unused algo, const void *data,
                                   uint32_t data_len);

TEE_Result ImportRSAKey(const uint8_t *modulus, size_t modulus_len,
                        const uint8_t *exponent, size_t exponent_len,
                        TEE_ObjectHandle *pubkey);

int ConvertPubKeyToPEM(uint8_t *modulus_bin, size_t modulus_len,
                       uint8_t *exponent_bin, size_t exponent_len,
                       uint8_t *pem_buf, size_t pem_buf_size);

TEE_Result LoadKeyToKMS(char *pubkey_pem_buffer, uint32_t pubkey_pem_len,
                        int32_t *keyid);
TEE_Result SearchKeyFromKMS(const char *description, int64_t *keyid);
TEE_Result HSMDigestVerify(uint32_t algo, uint8_t *keyid_buf,
                           uint32_t keyid_size, uint8_t *msg, uint32_t msg_len,
                           uint8_t *sig, uint32_t sig_len);

TEE_Result GenerateSignatureByKMS(uint32_t algo, uint32_t salt, void *data,
                                  uint32_t *data_len);

int ConvertPrivateKeyToPEM(const uint8_t *der_key, size_t der_key_len,
                           uint8_t *pem_buf, size_t pem_buf_size);

TEE_Result HSMDigestSign(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size,
                         uint32_t __unused salt, uint8_t *msg, uint32_t msg_len,
                         uint8_t *sig, uint32_t *sig_len);
TEE_Result LoadECPrivKeyToKMS(char *prikey_pem_buffer, uint32_t prikey_pem_len,
                              int32_t *keyid);
TEE_Result LoadRSAPrivKeyToKMS(char *prikey_pem_buffer, uint32_t prikey_pem_len,
                               int32_t *keyid);
TEE_Result GetCurrentLifecycle(uint32_t *lifecyle);
TEE_Result LoadAESKeyToHSM(uint8_t *key, uint32_t key_len, int32_t *keyid,
                           const char *description);
TEE_Result LoadRSAPrivKeyToKMSGetKMSKeyid(uint32_t *inout_value,
                                          uint32_t key_id);
#endif  // TA_SEC_SERVICE_STORE_DATA_H_
