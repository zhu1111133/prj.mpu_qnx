#include <hb_st_key_manager.h>
#include <hb_crypto.h>

int gmac_test(uint32_t algo, key_serial_t keyid, uint8_t *iv, uint32_t iv_len,
              uint8_t *message, size_t msg_len, uint8_t *gmac, size_t gmac_len);

int sm9_encrypt_test(key_serial_t keyid, uint8_t *pt, size_t pt_len);

int sm9_sign_test(key_serial_t keyid, uint8_t *msg, size_t msg_len);

int sm9_keyexchange_test(key_serial_t masterkeyid);

int ecies_encrypt_test(uint32_t algo, key_serial_t keyid, uint8_t *pt, size_t pt_len);

int invalidate_key(key_serial_t keyid);

