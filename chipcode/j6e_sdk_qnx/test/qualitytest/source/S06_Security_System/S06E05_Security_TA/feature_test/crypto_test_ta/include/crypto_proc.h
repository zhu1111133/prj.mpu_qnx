#ifndef TA_CRYPTO_TEST_TA_CRYPTO_PROC_H
#define TA_CRYPTO_TEST_TA_CRYPTO_PROC_H

#include <tee_internal_api.h>
#include "crypto_ta.h"

enum op_mode {
	EN_MODE_ENCRYPT = 0,	/**< encrypt */
	EN_MODE_DECRYPT = 1,	/**< decrypt */
	EN_MODE_SIGN = 2,		/**< sign */
	EN_MODE_VERIFY = 3,		/**< verify */
	EN_MODE_MAC = 4,		/**< hmac/gmac/cmac */
	EN_MODE_DIGEST = 5,		/**< hash */
	EN_MODE_DERIVE = 6		/**< key exchange */
};

#define KEY_ID_LENGTH	sizeof(key_serial_t)

TEE_Result test_md_digest(void);
TEE_Result test_skcipher_crypt(uint32_t task_id);
TEE_Result test_aead_crypt(uint32_t task_id);
TEE_Result test_akcipher_crypt(uint32_t task_id);
TEE_Result test_kpp(uint32_t task_id);
TEE_Result test_sm9(uint32_t task_id);

#endif /*TA_CRYPTO_TEST_TA_CRYPTO_PROC_H*/
