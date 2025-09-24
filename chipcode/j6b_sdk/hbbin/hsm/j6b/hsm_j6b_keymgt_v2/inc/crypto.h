/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        crc16.h
 * @brief       caculate crc16
 * @details     caculate crc16
 * @todo        Pending Reviews
 * @author      peng.liu@horizon.ai
 * @date        2022-3-16
 * @version     v0.0.1
 */
#ifndef CRYPTO_H_
#define CRYPTO_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
enum alg_type_e {
	ALG_AES_128 = 0,

	ALG_AES_256,
	ALG_SM4,
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
int32_t gcm_encrypt(enum alg_type_e alg, uint8_t *plaintext, uint32_t plaintext_len,
		    uint8_t *aad, uint32_t aad_len,
		    uint8_t *key,
		    uint8_t *iv, uint32_t iv_len,
		    uint8_t *ciphertext,
		    uint8_t *tag);

int32_t gcm_decrypt(enum alg_type_e alg, uint8_t *ciphertext, uint32_t ciphertext_len,
		    uint8_t *aad, uint32_t aad_len,
		    uint8_t *tag,
		    uint8_t *key,
		    uint8_t *iv, uint32_t iv_len,
		    uint8_t *plaintext);

int32_t aes256_cmac(enum alg_type_e alg, uint8_t *key, const uint8_t *plain,
		    uint32_t plain_bytes, uint8_t *mac);

#endif /* CRYPTO_H_ */
