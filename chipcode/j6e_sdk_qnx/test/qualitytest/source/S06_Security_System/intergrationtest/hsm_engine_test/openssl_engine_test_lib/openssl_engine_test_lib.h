#ifndef TEST_LIB_H
#define TEST_LIB_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
/* #include <sys/syscall.h> */

#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/engine.h>
#include <openssl/ssl.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>

#include <hsm_engine.h>

#include <hb_st_key_manager.h>
#include <logging.h>
#include "key_manager.h"

#include "utils.h"

#define EVP_PKEY_set_alias_type EVP_PKEY_set_type

/* #define gettid() syscall(__NR_gettid) */
#define gettid() (0)

#ifndef SZ_1M
#define SZ_1M		0x100000
#endif
#ifndef SZ_64K
#define SZ_64K      0x10000U
#endif

#define SZ_128K		0x00020000

#define SZ_4M		0x400000
#define SZ_8M		0x800000
#define SZ_16M		0x1000000
#define SZ_100M		0x6400000
#define SZ_1G		0x40000000

typedef enum curve_name_t {
    P_CURVE_256 = 0,
    P_CURVE_384,
    P_CURVE_521,
    P_CURVE_SM2,
    X_CURVE_25519,
    X_CURVE_448,
    CURVE_TYPE_MAX,
} curve_name;

#define ARRAY_SIZE(arr) (int)(sizeof(arr) / sizeof(arr[0]))

int test_dynamic_load_hsm_engine(ENGINE **e);
void test_dynamic_free_hsm_engine(ENGINE *e);
void test_static_load_hsm_engine(void);

int test_ccm_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *key, int keylen,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len, int stream);

int test_ccm_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *key, int keylen,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len, int stream);
int test_ccm_openssl_aad_0(const EVP_CIPHER *cipher);

int test_cmac(const EVP_CIPHER *c, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen);
int test_cmac_openssl(const EVP_CIPHER *c, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen);
int test_ccm_no_openssl_bykeyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len);

int test_digest(const EVP_MD *md, ENGINE *e, uint32_t len);

int test_gcm_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
						unsigned char *src, int src_len,
						const unsigned char *aad, int aad_len,
						const unsigned char *key, int keylen,
						const unsigned char *iv, int iv_len,
						const unsigned char *tag, int tag_len, int stream);
			
int test_gcm_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *key, int keylen,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len, int stream);

int test_gcm_no_openssl_test_bykeyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len);

int test_hmac(const EVP_MD *md, ENGINE *e, uint32_t len, uint8_t *key, uint32_t keylen);
int test_hmac_bykeyid(const EVP_MD *md, ENGINE *e, uint32_t len, key_serial_t keyid);

int test_ecdh_derive_gen(ENGINE *e, curve_name curve, int keylen);
int test_ecdh_derive_openssl(ENGINE *e, curve_name curve, int keylen);

int test_ecdsa_digest_sign_verify_openssl(ENGINE *e, curve_name curve, const EVP_MD *md, const unsigned char *msg, size_t msg_len);

int test_ecdsa_digest_sign_verify_gen(ENGINE *e, curve_name curve, const EVP_MD *md, const unsigned char *msg, size_t msg_len);

int test_ecdsa_pkey_sign_verify_openssl(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len);
int test_ecdsa_pkey_sign_verify_openssl_2(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len);

int test_ecdsa_pkey_sign_verify_gen(ENGINE *e, curve_name curve, const unsigned char *digest, size_t digest_len);
int test_ecdsa_digest_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, const EVP_MD *md, const unsigned char *msg, size_t msg_len);
int test_ecdsa_pkey_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, const unsigned char *digest, size_t digest_len);

int test_x25519_derive_std(ENGINE *e);
int test_ecx_derive_gen(ENGINE *e, int nid, int keylen);
int test_ecx_derive_openssl(ENGINE *e, int nid, int keylen);

int test_ed25519_std(ENGINE *e);
int test_eddsa_sign_verify_openssl(ENGINE *e, curve_name curve, unsigned char *msg, int msg_len);
int test_eddsa_sign_verify_gen(ENGINE *e, curve_name curve, int ph_flag, size_t context_len, unsigned char *msg, int msg_len);
int test_eddsa_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, int ph_flag, size_t context_len, unsigned char *msg, int msg_len);
int test_rsa_encrypt_decrypt_openssl(ENGINE *e, EVP_PKEY *openssl_pkey,  int keybitlen, const EVP_MD *md, 
						const unsigned char *plain_text, size_t plain_text_len, int padMode, const unsigned char *label, int label_len);
int test_rsa_encrypt_decrypt_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, 
						const unsigned char *plain_text, size_t plain_text_len, int padMode, const unsigned char *label, int label_len);
int test_rsa_digest_sign_verify_openssl(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *msg, int msg_len);

int test_rsa_digest_sign_verify_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *msg, int msg_len);

int test_rsa_pkey_sign_verify_openssl(ENGINE *e, EVP_PKEY *openssl_pkey, int keybitlen, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len);

int test_rsa_pkey_sign_verify_gen(ENGINE *e, int key_bitlen, key_serial_t	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len);
int test_rsa_key(ENGINE *e, key_serial_t 	keyid, const EVP_MD *md, int padmod, int salt_len,
													unsigned char *digest, int digest_len);
int test_sm2_decrypt_data_std(ENGINE *e);

int test_sm2_encrypt_decrypt_import(ENGINE *e, char *pem_pubkey, int pem_pubkey_len, 
											const unsigned char *pem_prikey, int pem_prikey_len,
											unsigned char *plain_text, size_t plain_text_len);
int test_sm2_encrypt_decrypt_openssl(ENGINE *e, unsigned char *plain_text, size_t plain_text_len);

int test_sm2_encrypt_decrypt_gen(ENGINE *e, unsigned char *plain_text, size_t plain_text_len);
int test_sm2_encrypt_decrypt_gen_bykeyid(ENGINE *e, key_serial_t 	keyid, unsigned char *plain_text, size_t plain_text_len);

int test_sm2_derive_gen(ENGINE *e, unsigned char *initiator_id, int initiator_id_len,
								unsigned char *responder_id, int responder_id_len, int keylen);
int test_sm2_digest_verify_std(ENGINE *e);
int test_sm2_digest_sign_verify_gen(ENGINE *e, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len);
int test_sm2_verify_std(ENGINE *e);
int test_sm2_sign_verify_gen(ENGINE *e, const unsigned char *digest, int digest_len, const unsigned char *usr, int usr_len);
int test_skcipher_aes_128(ENGINE *e, const EVP_CIPHER *cipher, int padding);
int test_sm2_sign_verify_openssl(ENGINE *e, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len);
int test_sm2_digest_sign_verify_gen_bykeyid(ENGINE *e, key_serial_t keyid, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len);
int test_sm2_sign_verify_gen_bykeyid(ENGINE *e, key_serial_t keyid, const unsigned char *digest, int digest_len, const unsigned char *usr, int usr_len);

int test_skcipher_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
									unsigned char *src, int src_len, int keylen,
									const unsigned char *iv, int iv_len,
									int pad, int stream);

int test_skcipher_compare_with_openssl_keyid(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, 
											unsigned char *key1, unsigned char *key2, int keylen,
											key_serial_t keyid1, key_serial_t keyid2,
											const unsigned char *iv, int iv_len,
											int pad);
int test_skcipher_compare_with_openssl_keyid_samebuffer(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, 
											unsigned char *key1, unsigned char *key2, int keylen,
											key_serial_t keyid1, key_serial_t keyid2,
											const unsigned char *iv, int iv_len,
											int pad);

int test_skcipher_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
						unsigned char *src, int src_len, int keylen,
						const unsigned char *iv, int iv_len,
						int pad, int stream);
int test_skcipher_xts_with_openssl(const EVP_CIPHER *cipher, int src_len);
int test_skcipher_xts_with_hsm(ENGINE *e, const EVP_CIPHER *cipher, int src_len);
int test_skcipher_by_keyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
						unsigned char *src, int src_len, 
						const unsigned char *iv, int iv_len,
						int pad);

int test_hmac_oneshot(const EVP_MD *md, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen);

int test_cmac_with_keyid(const EVP_CIPHER *c, ENGINE *e, uint32_t len, key_serial_t keyid);
int hsm_crypto_suspend_test(ENGINE *e);
int test_hmac_steps(const EVP_MD *md, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen);

#ifdef __cplusplus
}
#endif/* End of the 'extern "C"' block */

#endif /* TEST_LIB_H */
