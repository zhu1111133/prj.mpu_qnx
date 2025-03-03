#include <openssl/evp.h>
#include <openssl/engine.h>

#define FPGA_ENV	1
#define COMPARE_WITH_OPENSSL_TEST	1

//#define SHORT_CICD_TEST_TIME	1

#define TEE_ALG_SHA256                          0x50000004
#define HSM_KEY_TYPE_HMAC            			37

#define aes_128_key 	0
#define aes_192_key 	1
#define aes_256_key 	2
#define sm4_key			3
#define sha224_key		4
#define sha256_key		5
#define sha384_key		6
#define sha512_key		7
#define sha3_224_key	8
#define sha3_256_key	9
#define sha3_384_key	10
#define sha3_512_key	11
#define sm3_key			12
#define ecc_p256_key	13
#define ecc_p384_key	14
#define ecc_p521_key	15
#define sm2_dsa_key		16
#define sm2_pke_key		17
#define sm2_kep_key		18
#define rsa_2048_key	19
#define rsa_3072_key	20
#define rsa_4096_key	21
#define ed25519_key		22
#define ed448_key		23
#define x25519_key		24
#define x448_key		25

extern key_serial_t test_keyid[x448_key + 1];

int64_t crypto_km_init(void);
int64_t crypto_km_deinit(void);

/* keytype:hb_key_type */
key_serial_t crypto_import_key(uint32_t keytype, const uint8_t *key, uint32_t key_bitlen, uint32_t key_payloadlen);
key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen);
int crypto_invalidate_key(key_serial_t keyid);
int crypto_export_key(key_serial_t keyid, char *buffer, uint32_t *len);
//修改为派生后，比较派生结果
int test_share_secret_compare(ENGINE *e, key_serial_t hsm_sc_keyid1, key_serial_t hsm_sc_keyid2, 
									  char *openssl_sc, int openssl_sc_len);
int openssl_generate_ec_pkey_key(int nid, EVP_PKEY **key);
int openssl_generate_rsa_pkey_key(int key_bitlen, EVP_PKEY **key);
int openssl_generate_ecx_pkey_key(int nid, EVP_PKEY **key);
char* pkey_private_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len);
char* pkey_public_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len);
EVP_PKEY* pem_to_pkey_key(const char* pem_key);
void print_rsa_key(EVP_PKEY *key);
int raw_key_to_pem(int type, const uint8_t * prikey, uint32_t prikey_len, const uint8_t * pubkey, uint32_t pubkey_len, 
						uint8_t *pem_data, int *pem_len);

int test_generate_key();
int test_invalid_key();

extern uint8_t std_sym_key[32];

