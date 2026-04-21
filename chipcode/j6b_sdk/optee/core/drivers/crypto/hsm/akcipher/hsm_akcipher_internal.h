 
/**
 * @file hsm_akcipher_internal.h
 *
 * @NO{S06E08C02I}
 * @ASIL{B}
 */

/**
 * @brief  encrypt data with akcipher
 *
 * @param[in] enc_msg: pointer of the Hsm_MsgSrvType to be sended to HSM which contain the params of the encrypt operation
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dest output data
 * @param[out] dest_len length of returned output data in bytes
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_akcipher_encrypt(Hsm_MsgSrvType *enc_msg, uint8_t *src, size_t src_len,
					  					uint8_t *dest, size_t *dest_len);

/**
 * @brief  decrypt data with akcipher
 *
 * @param[in] dec_msg: pointer of the Hsm_MsgSrvType to be sended to HSM which contain the params of the decrypt operation 
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dest output data
 * @param[out] dest_len length of returned output data in bytes
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_akcipher_decrypt(Hsm_MsgSrvType *dec_msg, uint8_t *src, size_t src_len,
					  					uint8_t *dest, size_t *dest_len);


/**
 * @brief  generate the signature for the hashed message
 *
 * @param[in] sign_msg: pointer of the Hsm_MsgSrvType to be sended to HSM which contain the params of the sign operation
 * @param[in] msg message data
 * @param[in] msg_len length of message data in bytes
 * @param[out] sig sign data
 * @param[out] sig_len length of returned sign data in bytes
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_akcipher_sign(Hsm_MsgSrvType *sign_msg, uint8_t *msg, size_t msg_len,
					  				uint8_t *sig, size_t *sig_len);

/**
 * @brief  verify a signature of the hased message is valid or not
 *
 * @param[in] verify_msg: pointer of the Hsm_MsgSrvType to be sended to HSM which contain the params of the verify operation
 * @param[in] msg message data
 * @param[in] msg_len length of message data in bytes
 * @param[in] sig sign data
 * @param[in] sig_len length of sign buffer
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_akcipher_verify(Hsm_MsgSrvType *verify_msg, uint8_t *msg, size_t msg_len,
					  				 uint8_t *sig, size_t sig_len);

