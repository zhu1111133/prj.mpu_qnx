#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>
#include <openssl/evp.h>
#include <openssl/provider.h>
#include <openssl/core_dispatch.h>
#include <openssl/core_names.h>

#include <hb_st_key_manager.h>
#include <hsm_provider.h>

extern OSSL_LIB_CTX *g_libctx;
extern const char *provider_name;

int test_provider_load(OSSL_LIB_CTX **libctx_p);
void test_provider_free(OSSL_LIB_CTX **libctx);

int digest_message(const char *algorithm_name, const unsigned char *message, size_t message_len,
        unsigned char *digest, unsigned int *digest_len);

int hmac_message(key_serial_t keyid, const unsigned char *message, size_t message_len, unsigned char *mac, size_t *mac_len,
                 const char *algorithm_name);

int skcipher_encrypt(unsigned char *key, int key_len, unsigned char *plaintext, int plaintext_len,
                     unsigned char *iv, int iv_len, unsigned char *ciphertext, const char *algorithm_name);
int skcipher_decrypt(unsigned char *key, int key_len, unsigned char *ciphertext, int ciphertext_len,
                     unsigned char *iv, int iv_len, unsigned char *plaintext, const char *algorithm_name);

int ccm_encrypt(unsigned char *plaintext, int plaintext_len,
                unsigned char *aad, int aad_len,
                unsigned char *key, int key_len,
                unsigned char *iv, int iv_len,
                unsigned char *ciphertext,
                unsigned char *tag, int tag_len,
                const char *algorithm_name);

int ccm_decrypt(unsigned char *ciphertext, int ciphertext_len,
                unsigned char *aad, int aad_len,
                unsigned char *key, int key_len,
                unsigned char *iv, int iv_len,
                unsigned char *plaintext,
                unsigned char *tag, int tag_len,
                const char *algorithm_name);

int rsa_enc_test(key_serial_t keyid);

int rsa_sign_test(key_serial_t keyid);

int ed25519_sign_test(key_serial_t keyid);
int x25519_test(key_serial_t local_keyid, key_serial_t peer_keyid, key_serial_t *derived_keyid, const char *algorithm_name);

