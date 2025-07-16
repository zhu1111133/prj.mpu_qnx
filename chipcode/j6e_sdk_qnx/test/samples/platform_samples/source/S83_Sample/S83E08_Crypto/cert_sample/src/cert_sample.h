#include <openssl/conf.h>
#include <openssl/engine.h>
#include <openssl/ssl.h>
#include <openssl/pem.h>
#include <openssl/x509.h>
#include <openssl/err.h>

#include <hb_st_key_manager.h>
#ifdef __linux__
#include <hsm_engine.h>
#endif

#ifdef __QNX__
#include <hsm_crypto_interface.h>
int rsa_sign_hsm_crypto(uint32_t algo, uint32_t mode,
								const unsigned char *src, size_t src_len,
								unsigned char *key, uint32_t keylen,
								unsigned char *out, size_t *out_len, int saltlen);
#endif
int rsa_digest_sign(ENGINE *e, const EVP_MD *md, key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *signature, size_t *signature_len, int pad_mode);
int rsa_digest_verify(ENGINE *e, EVP_PKEY *pkey, const EVP_MD *md, key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *signature, size_t signature_len, int pad_mode);


