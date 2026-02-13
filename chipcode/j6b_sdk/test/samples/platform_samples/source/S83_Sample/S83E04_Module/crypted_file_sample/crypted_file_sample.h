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
int skcipher_encrypt(unsigned char *key, int key_len, unsigned char *plaintext,
		     int plaintext_len, unsigned char *iv, int iv_len,
		     unsigned char *ciphertext, const char *algorithm_name);
int skcipher_decrypt(unsigned char *key, int key_len, unsigned char *ciphertext,
		     int ciphertext_len, unsigned char *iv, int iv_len,
		     unsigned char *plaintext, const char *algorithm_name);
int64_t import_keyfile(const char *filepath);
int invalidate_key(key_serial_t keyid);
